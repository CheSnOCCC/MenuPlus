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
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        std::vector<Slider*> sliders;
        std::vector<CCSprite*> audioIcons;

        for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
            if (auto menu = typeinfo_cast<CCMenu*>(child)) {
                int count = menu->getChildrenCount();
                if (count > 0) {
                    if (auto firstBtn = typeinfo_cast<CCNode*>(menu->getChildren()->objectAtIndex(0))) {
                        auto worldPos = menu->convertToWorldSpace(firstBtn->getPosition());
                        if (worldPos.x > winSize.width - 75.f && worldPos.y > winSize.height / 2.f) {
                            menu->setLayout(nullptr);
                            menu->setAnchorPoint({ 0.f, 0.f });
                            menu->setPosition({ 0.f, 0.f });
                            menu->setContentSize(winSize);

                            for (int i = 0; i < count; i++) {
                                if (auto btn = typeinfo_cast<CCNode*>(menu->getChildren()->objectAtIndex(i))) {
                                    btn->setPosition({ 64.f, winSize.height - 28.f - i * 38.f });
                                    btn->setScale(0.85f);
                                }
                            }
                        }
                    }
                }
            }
            else if (auto slider = typeinfo_cast<Slider*>(child)) {
                sliders.push_back(slider);
            }
            else if (auto spr = typeinfo_cast<CCSprite*>(child)) {
                if (spr->getPositionY() < 95.f && spr->getPositionY() > 40.f && spr->getPositionX() < winSize.width - 100.f) {
                    audioIcons.push_back(spr);
                }
            }
        }

        std::sort(sliders.begin(), sliders.end(), [](Slider* a, Slider* b) {
            return a->getPositionX() < b->getPositionX();
        });
        std::sort(audioIcons.begin(), audioIcons.end(), [](CCSprite* a, CCSprite* b) {
            return a->getPositionX() < b->getPositionX();
        });

        float audioX = winSize.width - 88.f;
        for (size_t i = 0; i < sliders.size(); i++) {
            float rowY = 58.f - i * 28.f;
            sliders[i]->setScale(0.65f);
            sliders[i]->setPosition({ audioX + 10.f, rowY });

            if (i < audioIcons.size()) {
                audioIcons[i]->setScale(0.75f);
                audioIcons[i]->setPosition({ audioX - 66.f, rowY });
            }
        }
    }
};
