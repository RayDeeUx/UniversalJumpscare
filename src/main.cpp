#include "UniversalJumpscareSprite.hpp"
#include "Settings.hpp"
#include "Manager.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

$on_game(TexturesUnloaded) {
	Manager::get()->unjus = nullptr;
	Manager::get()->jumpscares.clear();
	Manager::loadStuff();
}

$on_game(TexturesLoaded) {
	if (Manager::get()->calledAlready) Utils::pickUNJUS();
}

$on_mod(Loaded) {
	(void) Mod::get()->registerCustomSettingType("jumpscaresfolder", &MyButtonSettingV3::parse);
	(void) Mod::get()->registerCustomSettingType("additionaljumpscaresfolder", &MyButtonSettingV3::parse);
	Manager* manager = Manager::get();
	Manager::loadStuff(); // avoid segfaults
	Mod::get()->setLoggingEnabled(Mod::get()->getSettingValue<bool>("logging"));

	std::error_code ea, eb, ec;
	if (!std::filesystem::exists(Mod::get()->getConfigDir().toStdPath().unwrapOr(std::filesystem::path{}), eb)) std::filesystem::create_directory(Mod::get()->getConfigDir().toStdPath().unwrapOr(std::filesystem::path{}), ec);

	const std::filesystem::path& jumpscareAudio = Mod::get()->getSettingValue<asp::fs::Path>("jumpscareAudio").toStdPath().unwrapOr(std::filesystem::path{});
	if (std::filesystem::exists(jumpscareAudio, ea) && Manager::acceptableAudioFileExtension(jumpscareAudio)) {
		manager->currentAudio = jumpscareAudio;
		manager->system->createSound(asp::fs::Path::fromStdPath(jumpscareAudio).string().c_str(), FMOD_DEFAULT, nullptr, &manager->sound);
	}
	manager->channel->setVolume(static_cast<float>(std::clamp<int>(static_cast<int>(Mod::get()->getSettingValue<int64_t>("jumpscareAudioVolume")), 0, 100)) / 100.f);

	listenForSettingChanges<bool>("enabled", [](const bool isEnabled) {
		const UniversalJumpscareSprite* unjus = Utils::getUNJUS();
		if (!isEnabled && unjus) return Utils::removeUNJUS();
		if (isEnabled && !unjus) return Utils::addUNJUS(Manager::get()->currentImage);
	});
	listenForSettingChanges<asp::fs::Path>("jumpscareImage", [](asp::fs::Path path) {
		if (Manager::get()->randomizeJumpscares) return;
		Utils::removeUNJUS();
		const std::filesystem::path& stdPath = path.toStdPath().unwrapOr(std::filesystem::path{});
		if (!Manager::acceptableImageFileExtension(stdPath)) return;
		Manager::get()->currentImage = stdPath;
		Utils::addUNJUS(stdPath);
	});
	listenForSettingChanges<int64_t>("probabilityNumeratorClickBased", [](const int64_t newNumeratorClickBased) {
		Manager::calculateProbability(newNumeratorClickBased, Mod::get()->getSettingValue<int64_t>("probabilityDenominatorClickBased"), JumpscareType::GameplayClick);
	});
	listenForSettingChanges<int64_t>("probabilityDenominatorClickBased", [](const int64_t newDenominatorClickBased) {
		Manager::calculateProbability(Mod::get()->getSettingValue<int64_t>("probabilityNumeratorClickBased"), newDenominatorClickBased, JumpscareType::GameplayClick);
	});
	listenForSettingChanges<int64_t>("probabilityNumeratorDeathBased", [](const int64_t newNumeratorDeathBased) {
		Manager::calculateProbability(newNumeratorDeathBased, Mod::get()->getSettingValue<int64_t>("probabilityDenominatorDeathBased"), JumpscareType::GameplayDeath);
	});
	listenForSettingChanges<int64_t>("probabilityDenominatorDeathBased", [](const int64_t newDenominatorDeathBased) {
		Manager::calculateProbability(Mod::get()->getSettingValue<int64_t>("probabilityNumeratorDeathBased"), newDenominatorDeathBased, JumpscareType::GameplayDeath);
	});
	listenForSettingChanges<int64_t>("probabilityNumerator", [](const int64_t newNumerator) {
		Manager::calculateProbability(newNumerator, Mod::get()->getSettingValue<int64_t>("probabilityDenominator"), JumpscareType::RandomTimer);
	});
	listenForSettingChanges<int64_t>("probabilityDenominator", [](const int64_t newDenominator) {
		Manager::calculateProbability(Mod::get()->getSettingValue<int64_t>("probabilityNumerator"), newDenominator, JumpscareType::RandomTimer);
	});
	listenForSettingChanges<double>("probabilityFrequency", [](const double probabilityFrequency) {
		Manager::get()->probabilityFrequency = std::clamp<double>(probabilityFrequency, .016667, 1000);
	});
	listenForSettingChanges<std::string>("jumpscareImageFillMode", [](const std::string&) {
		if (UniversalJumpscareSprite* unjus = Utils::getUNJUS(); unjus) Utils::setUNJUSScale(unjus);
	});
	listenForSettingChanges<bool>("forceHideIfJumpscareStillActive", [](const bool forceHideIfJumpscareStillActiveNew) {
		Manager::get()->forceHideIfJumpscareStillActive = forceHideIfJumpscareStillActiveNew;
	});
	listenForSettingChanges<bool>("hideInLevelEditorLayer", [](const bool hideInLevelEditorLayerNew) {
		Manager::get()->hideInLevelEditorLayer = hideInLevelEditorLayerNew;
	});
	listenForSettingChanges<bool>("hideEverywhereElse", [](const bool hideEverywhereElseNew) {
		Manager::get()->hideEverywhereElse = hideEverywhereElseNew;
	});
	listenForSettingChanges<std::string>("visibilityInPlayLayer", [](const std::string& visibilityInPlayLayerNew) {
		Manager::get()->visibilityInPlayLayer = geode::utils::string::toLower(visibilityInPlayLayerNew);
	});
	listenForSettingChanges<asp::fs::Path>("jumpscareAudio", [](asp::fs::Path jumpscareAudioNew) {
		Manager* manager = Manager::get();
		manager->channel->stop();
		FMOD::Sound* originalSound = manager->sound;

		manager->currentAudio = std::filesystem::path{};
		const std::filesystem::path& jumpscareAudioNewSTD = jumpscareAudioNew.toStdPath().unwrapOr(std::filesystem::path{});

		if (jumpscareAudioNew.exists() && Manager::acceptableAudioFileExtension(jumpscareAudioNewSTD)) {
			manager->currentAudio = jumpscareAudioNewSTD;
			manager->system->createSound(jumpscareAudioNew.string().c_str(), FMOD_DEFAULT, nullptr, &manager->sound);
		}
		originalSound->release();
	});
	listenForSettingChanges<int64_t>("jumpscareAudioVolume", [](const int64_t jumpscareAudioVolumeNew) {
		Manager::get()->jumpscareAudioVolume = static_cast<float>(std::clamp<int>(static_cast<int>(jumpscareAudioVolumeNew), 0, 100)) / 100.f;
	});
	listenForSettingChanges<double>("jumpscareFadeOutTime", [](const double jumpscareFadeOutTimeNew) {
		Manager::get()->jumpscareFadeOutTime = std::clamp<float>(static_cast<float>(jumpscareFadeOutTimeNew), .01f, 15.f);
	});
	listenForSettingChanges<double>("jumpscareFadeOutDelay", [](const double jumpscareFadeOutDelayNew) {
		Manager::get()->jumpscareFadeOutDelay = std::clamp<float>(static_cast<float>(jumpscareFadeOutDelayNew), .0f, 15.f);
	});
	listenForSettingChanges<asp::fs::Path>("jumpscaresFolder", [](asp::fs::Path) {
		Manager::loadOtherJumpscares();
	});
	listenForSettingChanges<asp::fs::Path>("additionalJumpscaresFolder", [](asp::fs::Path) {
		Manager::loadOtherJumpscares();
	});
	listenForSettingChanges<bool>("randomizeJumpscares", [](const bool randomizeJumpscares) {
		Manager::loadOtherJumpscares();
		Manager::get()->randomizeJumpscares = randomizeJumpscares;
		if (!Utils::modEnabled()) return;
		if (UniversalJumpscareSprite* unjus = Utils::getUNJUS(); unjus && randomizeJumpscares) {
			unjus->unscheduleAllSelectors();
			unjus->setOpacity(0);
			Utils::replaceUNJUS(unjus, Manager::get());
		} else if (!randomizeJumpscares) {
			Utils::removeUNJUS();
			Utils::addUNJUS(Mod::get()->getSettingValue<asp::fs::Path>("jumpscareImage").toStdPath().unwrapOr(std::filesystem::path{}));
		}
	});
	listenForSettingChanges<bool>("jumpscareOnRandomTimer", [](const bool jumpscareOnRandomTimer) {
		Manager::get()->jumpscareOnRandomTimer = jumpscareOnRandomTimer;
	});
	listenForSettingChanges<bool>("jumpscareOnClick", [](const bool jumpscareOnClick) {
		Manager::get()->jumpscareOnClick = jumpscareOnClick;
	});
	listenForSettingChanges<bool>("jumpscareOnDeath", [](const bool jumpscareOnDeath) {
		Manager::get()->jumpscareOnDeath = jumpscareOnDeath;
	});
	listenForSettingChanges<bool>("enabled", [](const bool enabled) {
		Utils::removeUNJUS();
		if (!enabled) return;
		Manager::loadOtherJumpscares();
		if (!Manager::get()->randomizeJumpscares) {
			Utils::addUNJUS(Mod::get()->getSettingValue<asp::fs::Path>("jumpscareImage").toStdPath().unwrapOr(std::filesystem::path{}));
		} else {
			Utils::replaceUNJUS(nullptr, Manager::get());
		}
	});
	listenForSettingChanges<bool>("logging", [](const bool logging) {
		Mod::get()->setLoggingEnabled(logging);
	});
}