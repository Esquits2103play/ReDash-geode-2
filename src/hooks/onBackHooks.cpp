#include <Geode/Geode.hpp>
#include "../Variables.hpp"
using namespace geode::prelude;

#include <Geode/modify/GauntletSelectLayer.hpp>
class $modify(GauntletSelectLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash) return GauntletSelectLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (FMODAudioEngine::get()->getActiveMusic(0) != GameManager::get()->getMenuMusicFile()) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretRewardsLayer.hpp>
class $modify(SecretRewardsLayer) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash || m_secondaryLayer) return SecretRewardsLayer::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (FMODAudioEngine::get()->getActiveMusic(0) != GameManager::get()->getMenuMusicFile()) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};

#include <Geode/modify/SecretLayer2.hpp>
class $modify(SecretLayer2) {
	void onBack(cocos2d::CCObject* sender) {
		if (!Variables::isFromRedash) return SecretLayer2::onBack(sender);
		CCDirector::sharedDirector()->popSceneWithTransition(.5, kPopTransitionFade);
		if (FMODAudioEngine::get()->getActiveMusic(0) != GameManager::get()->getMenuMusicFile()) GameManager::get()->fadeInMenuMusic();
		Variables::isFromRedash = false;
	}
};
