#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "layers/ImportPopup.h"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    void onImgToGD(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (selected && selected->count() == 1) {
            auto importPopup = ImportPopup::create(selected);
            if (importPopup) {
                importPopup->show();
            }
        } else {
            FLAlertLayer::create(
                "Info",
                "You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
                "OK"
            )->show();
        }
    }

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        CCSprite* spr = CCSprite::createWithSpriteFrameName("geometrize2gd.png"_spr);
        if (!spr) {
            spr = CCSprite::create("geometrize2gd.png"_spr);
        }
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }
        if (!spr) {
            return true;
        }

        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyEditorUI::onImgToGD)
        );
        btn->setID("geometrize2gd-btn"_spr);

        if (auto* editBar = typeinfo_cast<EditButtonBar*>(this->getChildByID("edit-button-bar"))) {
            if (editBar->m_buttonArray) {
                editBar->m_buttonArray->addObject(btn);
                auto rows = GameManager::sharedState()->getIntGameVariable("0049");
                auto columns = GameManager::sharedState()->getIntGameVariable("0050");
                editBar->reloadItems(rows, columns);
                return true;
            }
        }

        if (this->m_editButtonBar && this->m_editButtonBar->m_buttonArray) {
            this->m_editButtonBar->m_buttonArray->addObject(btn);
            auto rows = GameManager::sharedState()->getIntGameVariable("0049");
            auto columns = GameManager::sharedState()->getIntGameVariable("0050");
            this->m_editButtonBar->reloadItems(rows, columns);
            return true;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({winSize.width - 35.f, winSize.height / 2.f});
        menu->addChild(btn);
        this->addChild(menu, 10);

        return true;
    }
};
