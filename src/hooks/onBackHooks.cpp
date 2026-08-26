#include <Geode/Geode.hpp>
#include "../Variables.hpp"
using namespace geode::prelude;

// QOLMod compat/interop
#include <Geode/modify/CCKeypadDispatcher.hpp>
class $modify(CCKeypadDispatcher) {
	bool dispatchKeypadMSG(cocos2d::ccKeypadMSGType type) {
		// log::info("type: {}", static_cast<int>(type));
		// log::info("is kTypeBackClicked: {}", type == ccKeypadMSGType::kTypeBackClicked);
		if (CCNode* firstChild = CCScene::get()->getChildByIndex(0); firstChild && type == ccKeypadMSGType::kTypeBackClicked && (Variables::isFromRedash || CCScene::get()->getUserFlag("from-redash"_spr))) {
			const std::string_view firstChildName = geode::cocos::getObjectName(firstChild);
			if (firstChildName == "GauntletSelectLayer") {
				static_cast<GauntletSelectLayer*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "SecretRewardsLayer") {
				static_cast<SecretRewardsLayer*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "SecretLayer2") {
				static_cast<SecretLayer2*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "BetterGauntletSelectLayer" && firstChild->getChildByID("back-menu") && firstChild->getChildByID("back-menu")->getChildByType<CCMenuItemSpriteExtra>(0)) {
				CCDirector::get()->popSceneWithTransition(.5f, kPopTransitionFade);
				return true;
			}
		}
		return CCKeypadDispatcher::dispatchKeypadMSG(type);
	}
};

#ifndef GEODE_IS_IOS
#include <Geode/modify/CCKeyboardDispatcher.hpp>
class $modify(CCKeyboardDispatcher) {
	bool dispatchKeyboardMSG(enumKeyCodes key, bool isKeyDown, bool isKeyRepeat, double ts) {
		// log::info("key: {}", static_cast<int>(key));
		// log::info("is KEY_Escape: {}", key == KEY_Escape);
		// log::info("isKeyDown: {}", isKeyDown);
		// log::info("isKeyRepeat: {}", isKeyRepeat);
		// log::info("ts: {}", ts);
		if (CCNode* firstChild = CCScene::get()->getChildByIndex(0); firstChild && key == KEY_Escape && (Variables::isFromRedash || CCScene::get()->getUserFlag("from-redash"_spr)) && isKeyDown) {
			const std::string_view firstChildName = geode::cocos::getObjectName(firstChild);
			if (firstChildName == "GauntletSelectLayer") {
				static_cast<GauntletSelectLayer*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "SecretRewardsLayer") {
				static_cast<SecretRewardsLayer*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "SecretLayer2") {
				static_cast<SecretLayer2*>(firstChild)->onBack(nullptr);
				return true;
			}
			if (firstChildName == "BetterGauntletSelectLayer" && firstChild->getChildByID("back-menu") && firstChild->getChildByID("back-menu")->getChildByType<CCMenuItemSpriteExtra>(0)) {
				CCDirector::get()->popSceneWithTransition(.5f, kPopTransitionFade);
				return true;
			}
		}
		return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isKeyRepeat, ts);
	}
};
#endif

#include <Geode/modify/GauntletSelectLayer.hpp>
class $modify(GauntletSelectLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash) return GauntletSelectLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretRewardsLayer.hpp>
class $modify(SecretRewardsLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash || m_secondaryLayer) return SecretRewardsLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretLayer2.hpp>
class $modify(SecretLayer2) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash) return SecretLayer2::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (geode::utils::string::toLower(static_cast<std::string>(FMODAudioEngine::get()->getActiveMusic(0))) != geode::utils::string::toLower(static_cast<std::string>(GameManager::get()->getMenuMusicFile()))) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};
