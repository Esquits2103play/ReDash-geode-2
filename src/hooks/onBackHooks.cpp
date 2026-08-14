#include <Geode/Geode.hpp>
#include "../Variables.hpp"
using namespace geode::prelude;

// QOLMod compat/interop
#include <Geode/modify/CCKeypadDispatcher.hpp>
class $modify(CCKeypadDispatcher) {
	bool dispatchKeypadMSG(cocos2d::ccKeypadMSGType type) {
		// log::info("type: {}", static_cast<int>(type));
		// log::info("is kTypeBackClicked: {}", type == ccKeypadMSGType::kTypeBackClicked);
		if (type == ccKeypadMSGType::kTypeBackClicked && CCScene::get()->getUserFlag("from-redash"_spr)) {
			CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
			if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
			return true;
		}
		return CCKeypadDispatcher::dispatchKeypadMSG(type);
	}
};

#include <Geode/modify/CCKeyboardDispatcher.hpp>
class $modify(CCKeyboardDispatcher) {
	bool dispatchKeyboardMSG(enumKeyCodes key, bool isKeyDown, bool isKeyRepeat, double ts) {
		// log::info("key: {}", static_cast<int>(key));
		// log::info("is KEY_Escape: {}", key == KEY_Escape);
		// log::info("isKeyDown: {}", isKeyDown);
		// log::info("isKeyRepeat: {}", isKeyRepeat);
		// log::info("ts: {}", ts);
		if (key == KEY_Escape && CCScene::get()->getUserFlag("from-redash"_spr) && isKeyDown && !isKeyRepeat) {
			CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
			if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
			return true;
		}
		return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isKeyRepeat, ts);
	}
};

#include <Geode/modify/GauntletSelectLayer.hpp>
class $modify(GauntletSelectLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash && !CCScene::get()->getUserFlag("from-redash"_spr)) return GauntletSelectLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretRewardsLayer.hpp>
class $modify(SecretRewardsLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if ((!Variables::isFromRedash && !CCScene::get()->getUserFlag("from-redash"_spr)) || m_secondaryLayer) return SecretRewardsLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretLayer2.hpp>
class $modify(SecretLayer2) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash && !CCScene::get()->getUserFlag("from-redash"_spr)) return SecretLayer2::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};
