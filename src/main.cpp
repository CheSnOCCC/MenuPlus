#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(MenuPlusMain, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float panelX = 56.f;
        float panelCenterY = winSize.height / 2.f - 12.f;

        auto leftPanel = CCScale9Sprite::create("square02b_001.png");
        leftPanel->setColor({ 15, 15, 22 });
        leftPanel->setOpacity(205);
        leftPanel->setContentSize({ 88.f, 265.f });
        leftPanel->setPosition({ panelX, panelCenterY });
        leftPanel->setID("menuplus-main-panel"_spr);
        this->addChild(leftPanel, 1);

        if (auto mainMenu = this->getChildByID("main-menu")) {
            mainMenu->setLayout(nullptr);
            mainMenu->setAnchorPoint({ 0.f, 0.f });
            mainMenu->setPosition({ 0.f, 0.f });
            mainMenu->setContentSize(winSize);
            mainMenu->setZOrder(5);

            if (auto playBtn = mainMenu->getChildByID("play-button")) {
                playBtn->setPosition({ panelX, panelCenterY + 90.f });
                playBtn->setScale(0.62f);
            }
            if (auto iconBtn = mainMenu->getChildByID("icon-kit-button")) {
                iconBtn->setPosition({ panelX, panelCenterY + 28.f });
                iconBtn->setScale(0.68f);
            }
            if (auto editorBtn = mainMenu->getChildByID("editor-button")) {
                editorBtn->setPosition({ panelX, panelCenterY - 32.f });
                editorBtn->setScale(0.68f);
            }
        }

        if (auto profileMenu = this->getChildByID("profile-menu")) {
            profileMenu->setLayout(nullptr);
            profileMenu->setAnchorPoint({ 0.f, 0.f });
            profileMenu->setPosition({ 0.f, 0.f });
            profileMenu->setContentSize(winSize);
            profileMenu->setZOrder(5);

            if (profileMenu->getChildrenCount() > 0) {
                if (auto btn = typeinfo_cast<CCNode*>(profileMenu->getChildren()->objectAtIndex(0))) {
                    btn->setPosition({ panelX, panelCenterY - 102.f });
                    btn->setScale(0.75f);
                }
            }
        }
        if (auto userName = this->getChildByID("player-username")) {
            userName->setAnchorPoint({ 0.5f, 0.5f });
            userName->setPosition({ panelX, panelCenterY - 72.f });
            userName->setScale(0.52f);
            userName->setZOrder(6);
        }

        if (auto closeMenu = this->getChildByID("close-menu")) {
            closeMenu->setLayout(nullptr);
            closeMenu->setAnchorPoint({ 0.f, 0.f });
            closeMenu->setPosition({ 0.f, 0.f });
            closeMenu->setContentSize(winSize);
            closeMenu->setZOrder(10);

            if (closeMenu->getChildrenCount() > 0) {
                if (auto closeBtn = typeinfo_cast<CCNode*>(closeMenu->getChildren()->objectAtIndex(0))) {
                    closeBtn->setPosition({ panelX, winSize.height - 20.f });
                    closeBtn->setScale(0.75f);
                }
            }
        }

        if (auto title = this->getChildByID("main-title")) {
            title->setPosition({ winSize.width / 2.f + 18.f, winSize.height - 40.f });
            title->setScale(0.82f);
        }

        float bottomX = winSize.width / 2.f + 12.f;
        float bottomY = 30.f;

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            bottomMenu->setPosition({ bottomX, bottomY });
            bottomMenu->setScale(0.78f);
            bottomMenu->setZOrder(5);
            bottomMenu->updateLayout();

            float panelWidth = bottomMenu->getContentSize().width * 0.78f + 22.f;
            auto bottomPanel = CCScale9Sprite::create("square02b_001.png");
            bottomPanel->setColor({ 15, 15, 22 });
            bottomPanel->setOpacity(205);
            bottomPanel->setContentSize({ panelWidth, 52.f });
            bottomPanel->setPosition({ bottomX, bottomY });
            bottomPanel->setID("menuplus-bottom-panel"_spr);
            this->addChild(bottomPanel, 1);
        }

        if (auto socialMenu = this->getChildByID("social-media-menu")) socialMenu->setVisible(false);
        if (auto moreGames = this->getChildByID("more-games-menu")) moreGames->setVisible(false);

        return true;
    }
};

class $modify(MenuPlusPause, PauseLayer) {
    bool init(bool unfocused) {
        if (!PauseLayer::init(unfocused)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float panelX = 56.f;

        auto sidePanel = CCScale9Sprite::create("square02b_001.png");
        sidePanel->setColor({ 15, 15, 22 });
        sidePanel->setOpacity(215);
        sidePanel->setContentSize({ 88.f, winSize.height - 24.f });
        sidePanel->setPosition({ panelX, winSize.height / 2.f });
        sidePanel->setID("menuplus-pause-panel"_spr);
        this->addChild(sidePanel, 1);

        if (auto centerMenu = this->getChildByID("center-button-menu")) {
            auto layout = ColumnLayout::create()
                ->setGap(10.f)
                ->setAxisReverse(true)
                ->setAxisAlignment(AxisAlignment::Center);

            centerMenu->setLayout(layout);
            centerMenu->setContentSize({ 80.f, winSize.height - 36.f });
            centerMenu->setPosition({ panelX, winSize.height / 2.f });
            centerMenu->setScale(0.68f);
            centerMenu->updateLayout();
            centerMenu->setZOrder(5);
        }

        if (auto leftMenu = this->getChildByID("left-button-menu")) {
            leftMenu->setPositionX(125.f);
            leftMenu->setScale(0.8f);
        }

        float infoX = winSize.width / 2.f + 35.f;

        auto infoCard = CCScale9Sprite::create("square02b_001.png");
        infoCard->setColor({ 15, 15, 22 });
        infoCard->setOpacity(215);
        infoCard->setContentSize({ 330.f, 210.f });
        infoCard->setPosition({ infoX, winSize.height / 2.f + 5.f });
        infoCard->setID("menuplus-info-card"_spr);
        this->addChild(infoCard, 1);

        if (auto levelName = this->getChildByID("level-name")) {
            levelName->setPosition({ infoX, winSize.height / 2.f + 82.f });
            levelName->setScale(0.75f);
            levelName->setZOrder(5);
        }

        const char* shiftIDs[] = {
            "normal-progress-bar", "normal-progress-label", "normal-mode-label",
            "practice-progress-bar", "practice-progress-label", "practice-mode-label",
            "music-slider", "music-label",
            "sfx-slider", "sfx-label"
        };
        for (auto id : shiftIDs) {
            if (auto node = this->getChildByID(id)) {
                node->setPositionX(node->getPositionX() + 35.f);
                node->setScale(node->getScale() * 0.85f);
                node->setZOrder(5);
            }
        }

        return true;
    }
};
