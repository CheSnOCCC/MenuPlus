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

            float musicColX = winSize.width - 102.f;
            float sfxColX = winSize.width - 52.f;

            auto setupVerticalSlider = [](CCNode* sliderNode, float targetWorldX, float targetWorldY) {
                if (!sliderNode) return;
                if (auto slider = typeinfo_cast<Slider*>(sliderNode)) {
                    if (slider->m_touchLogic) {
                        slider->m_touchLogic->setRotation(-90.f);
                        slider->m_touchLogic->setScale(0.55f);
                        slider->m_touchLogic->setPosition(slider->convertToNodeSpace({ targetWorldX, targetWorldY }));
                    }
                }
            };

            setupVerticalSlider(self->getChildByIDRecursive("music-slider"), musicColX, 115.f);
            setupVerticalSlider(self->getChildByIDRecursive("sfx-slider"), sfxColX, 115.f);

            CCNode* musicIcon = self->getChildByIDRecursive("music-icon");
            if (!musicIcon) musicIcon = self->getChildByIDRecursive("music-label");

            CCNode* sfxIcon = self->getChildByIDRecursive("sfx-icon");
            if (!sfxIcon) sfxIcon = self->getChildByIDRecursive("sfx-label");

            if (!musicIcon || !sfxIcon) {
                std::vector<CCNode*> foundSprites;
                std::function<void(CCNode*)> findSprites = [&](CCNode* node) {
                    if (!node || !node->getChildren()) return;
                    for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
                        if (typeinfo_cast<CCSprite*>(child) && node == self.data()) {
                            auto wp = node->convertToWorldSpace(child->getPosition());
                            if (wp.y > 40.f && wp.y < 100.f && wp.x < winSize.width * 0.65f) {
                                foundSprites.push_back(child);
                            }
                        }
                        findSprites(child);
                    }
                };
                findSprites(self.data());
                std::sort(foundSprites.begin(), foundSprites.end(), [](CCNode* a, CCNode* b) {
                    return a->getPositionX() < b->getPositionX();
                });
                if (foundSprites.size() >= 1) musicIcon = foundSprites[0];
                if (foundSprites.size() >= 2) sfxIcon = foundSprites[1];
            }

            if (musicIcon) {
                musicIcon->setScale(0.75f);
                if (auto p = musicIcon->getParent()) {
                    musicIcon->setPosition(p->convertToNodeSpace({ musicColX, 42.f }));
                }
            }
            if (sfxIcon) {
                sfxIcon->setScale(0.75f);
                if (auto p = sfxIcon->getParent()) {
                    sfxIcon->setPosition(p->convertToNodeSpace({ sfxColX, 42.f }));
                }
            }
        });
    }
};
