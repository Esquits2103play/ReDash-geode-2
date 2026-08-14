#include <Geode/Geode.hpp>
#include <Geode/modify/CreatorLayer.hpp>
#include "../Variables.hpp"
using namespace geode::prelude;

class $modify(CreatorLayer) {
	void onChallenge(CCObject* sender) {
		if (sender && (sender->getTag() == 20260814 || typeinfo_cast<CCNode*>(sender) && typeinfo_cast<CCNode*>(sender)->getUserFlag("please-set-from-redash"_spr))) {
			auto popup = ChallengesPage::create();
			popup->show();
			if (!Variables::didGetGJChallenge) {
				Variables::challengesPages.push_back(popup);
				popup->retain();
			}
			return;
		}
		CreatorLayer::onChallenge(sender);
	}
	void onTreasureRoom(CCObject* sender) {
		if (sender && (sender->getTag() == 20260814 || typeinfo_cast<CCNode*>(sender) && typeinfo_cast<CCNode*>(sender)->getUserFlag("please-set-from-redash"_spr))) {
			Variables::isFromRedash = true;
			CCScene* scene = SecretRewardsLayer::scene(false);
			scene->setUserFlag("from-redash"_spr, true);
			CCDirector::get()->pushScene(CCTransitionFade::create(.5, scene));
		}
		if (GameStatsManager::get()->getStat("21") < 5) Variables::isFromRedash = false;
	}
	void onSecretVault(CCObject* sender) {
		if (sender && (sender->getTag() == 20260814 || typeinfo_cast<CCNode*>(sender) && typeinfo_cast<CCNode*>(sender)->getUserFlag("please-set-from-redash"_spr))) {
			Variables::isFromRedash = true;
			CCScene* scene = SecretLayer2::scene();
			scene->setUserFlag("from-redash"_spr, true);
			CCDirector::get()->pushScene(CCTransitionFade::create(.5, scene));
		}
		if (GameStatsManager::get()->getStat("13") < 0x32) Variables::isFromRedash = false;
	}
};
