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

        CCNode* btnSprite = CCSprite::createWithSpriteFrameName("geometrize2gd.png"_spr);
        if (!btnSprite) {
            btnSprite = CCSprite::create("geometrize2gd.png"_spr);
        }
        if (!btnSprite) {
            btnSprite = ButtonSprite::create("G2GD", "goldFont.fnt", "GJ_button_01.png", 0.8f);
        } else {
            limitNodeSize(btnSprite, {34.f, 34.f}, 1.f, 0.1f);
        }

        auto* btn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyEditorUI::onImgToGD)
        );
        btn->setID("geometrize2gd-btn"_spr);

        auto* menu = CCMenu::create();
        menu->setID("geometrize2gd-menu"_spr);
        menu->setPosition({74.f, 155.f});
        menu->addChild(btn);
        this->addChild(menu, 10);

        return true;
    }
};
