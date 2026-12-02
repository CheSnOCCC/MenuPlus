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

        Ref<PauseLayer> self = this;
        queueInMainThread([self] {
            auto winSize = CCDirector::sharedDirector()->getWinSize();

            if (auto rightMenu = self->getChildByIDRecursive("right-button-menu")) {
                rightMenu->setLayout(nullptr);
                rightMenu->setAnchorPoint({ 0.f, 0.f });
                rightMenu->setPosition({ 0.f, 0.f });
                for (int i = 0; i < rightMenu->getChildrenCount(); i++) {
                    if (auto btn = typeinfo_cast<CCNode*>(rightMenu->getChildren()->objectAtIndex(i))) {
                        btn->setPosition({ 68.f, winSize.height - 28.f - i * 40.f });
                    }
                }
            }
            else {
                for (auto child : CCArrayExt<CCNode*>(self->getChildren())) {
                    if (auto menu = typeinfo_cast<CCMenu*>(child)) {
                        for (auto item : CCArrayExt<CCNode*>(menu->getChildren())) {
                            auto wp = menu->convertToWorldSpace(item->getPosition());
                            if (wp.x > winSize.width - 65.f && wp.y > winSize.height * 0.45f) {
                                menu->setLayout(nullptr);
                                item->setPosition(menu->convertToNodeSpace({ 68.f, wp.y }));
                            }
                        }
                    }
                }
            }

            std::vector<Slider*> sliders;
            for (auto child : CCArrayExt<CCNode*>(self->getChildren())) {
                if (auto slider = typeinfo_cast<Slider*>(child)) {
                    sliders.push_back(slider);
                }
            }
            std::sort(sliders.begin(), sliders.end(), [](Slider* a, Slider* b) {
                return a->getPositionX() < b->getPositionX();
            });

            float audioX = winSize.width - 82.f;
            for (size_t i = 0; i < sliders.size(); i++) {
                float oldX = sliders[i]->getPositionX();
                float oldY = sliders[i]->getPositionY();
                float newY = 66.f - i * 30.f;

                for (auto child : CCArrayExt<CCNode*>(self->getChildren())) {
                    if (child != sliders[i] && !typeinfo_cast<CCMenu*>(child) && !typeinfo_cast<Slider*>(child)) {
                        if (std::abs(child->getPositionY() - oldY) < 15.f && child->getPositionX() < oldX && child->getPositionX() > oldX - 130.f) {
                            child->setScale(0.75f);
                            child->setPosition({ audioX - 78.f, newY });
                        }
                    }
                }

                sliders[i]->setScale(0.62f);
                sliders[i]->setPosition({ audioX, newY });
            }
        });
    }
};
