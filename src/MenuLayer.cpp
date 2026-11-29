#include <Geode/modify/MenuLayer.hpp>
#include "Manager.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

$on_game(Loaded) {
	Manager* manager = Manager::get();

	if (!Utils::modEnabled()) return;
	if (Utils::getUNJUS()) return;

	if (manager->randomizeJumpscares) {
		auto iterator = Manager::pickRandomJumpscare(manager->jumpscares);
		if (iterator == manager->jumpscares.end()) {
			Utils::addUNJUS(Mod::get()->getSettingValue<asp::fs::Path>("jumpscareImage").toStdPath().unwrapOr(std::filesystem::path{}));
		} else {
			const auto&[imageFile, audioFile] = *iterator;
			manager->channel->stop();
			FMOD::Sound* originalSound = manager->sound;

			manager->currentImage = std::filesystem::path{};
			manager->currentAudio = std::filesystem::path{};

			std::error_code ea;
			if (std::filesystem::exists(imageFile, ea)) {
				manager->currentImage = imageFile;
				Utils::addUNJUS(imageFile);
			}

			std::error_code eb;
			if (std::filesystem::exists(audioFile, eb) && Manager::acceptableAudioFileExtension(audioFile)) {
				manager->currentAudio = audioFile;
				manager->system->createSound(asp::fs::Path::fromStdPath(audioFile).string().c_str(), FMOD_DEFAULT, nullptr, &manager->sound);
			}
			
			if (originalSound) {
				originalSound->release();
			}
		}
	} else {
		Utils::addUNJUS(Mod::get()->getSettingValue<asp::fs::Path>("jumpscareImage").toStdPath().unwrapOr(std::filesystem::path{}));
	}
}
