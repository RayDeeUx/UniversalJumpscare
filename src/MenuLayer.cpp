#include <Geode/modify/MenuLayer.hpp>
#include "Manager.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

$on_game(Loaded) {
	if (Manager::get()->calledAlready) return;
	Utils::pickUNJUS();
	Manager::get()->calledAlready = true;
}