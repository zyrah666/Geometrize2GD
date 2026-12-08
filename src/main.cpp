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

        const char* frameName = "geometrize2gd.png"_spr;
        if (!CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName)) {
            frameName = "GJ_plusBtn_001.png";
        }

        auto* btn = this->getSpriteButton(
            frameName,
            menu_selector(MyEditorUI::onImgToGD),
            nullptr,
            0.9f
        );

        if (btn && this->m_editButtonBar && this->m_editButtonBar->m_buttonArray) {
            this->m_editButtonBar->m_buttonArray->addObject(btn);
            auto rows = GameManager::sharedState()->getIntGameVariable("0049");
            auto columns = GameManager::sharedState()->getIntGameVariable("0050");
            this->m_editButtonBar->reloadItems(rows, columns);
        }

        return true;
    }
};
