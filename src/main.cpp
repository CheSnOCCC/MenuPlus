#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>

using namespace geode::prelude;

class VerticalVolumeSlider : public CCLayer {
protected:
    bool m_isMusic = true;
    bool m_dragging = false;
    float m_barHeight = 95.f;
    float m_baseX = 36.f;
    CCScale9Sprite* m_fill = nullptr;
    CCSprite* m_thumb = nullptr;
    CCNode* m_watchNode = nullptr;
    CCNode* m_iconNode = nullptr;

public:
    static VerticalVolumeSlider* create(bool isMusic, float baseX) {
        auto ret = new VerticalVolumeSlider();
        if (ret && ret->init(isMusic, baseX)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    void setWatchAndIcon(CCNode* watch, CCNode* icon) {
        m_watchNode = watch;
        m_iconNode = icon;
    }

    bool isNodeHidden(CCNode* node) {
        if (!node) return false;
        if (!node->isVisible()) return true;
        if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(node)) {
            if (rgba->getOpacity() < 20) return true;
        }
        return false;
    }

    bool isHudHidden() {
        auto p = this->getParent();
        if (!p) return true;
        if (auto title = p->getChildByIDRecursive("level-name")) {
            if (isNodeHidden(title)) return true;
        }
        if (m_watchNode) {
            if (isNodeHidden(m_watchNode)) return true;
            if (m_watchNode->getChildrenCount() > 0) {
                if (auto first = typeinfo_cast<CCNode*>(m_watchNode->getChildren()->objectAtIndex(0))) {
                    if (isNodeHidden(first)) return true;
                }
            }
        }
        return false;
    }

    bool isTimeWarpOpen() {
        auto p = this->getParent();
        if (!p) return false;
        if (auto tw = p->getChildByIDRecursive("time-warp-slider")) {
            if (tw->isVisible()) return true;
        }
        bool found = false;
        std::function<void(CCNode*)> scan = [&](CCNode* node) {
            if (!node || found) return;
            if (typeinfo_cast<Slider*>(node) && node->isVisible()) {
                auto id = node->getID();
                if (id != "music-slider" && id != "sfx-slider") {
                    found = true;
                    return;
                }
            }
            if (node->getChildren()) {
                for (auto c : CCArrayExt<CCNode*>(node->getChildren())) {
                    scan(c);
                }
            }
        };
        scan(p);
        return found;
    }

    bool init(bool isMusic, float baseX) {
        if (!CCLayer::init()) return false;
        m_isMusic = isMusic;
        m_baseX = baseX;
        this->setContentSize({ 34.f, m_barHeight + 24.f });
        this->ignoreAnchorPointForPosition(false);
        this->setAnchorPoint({ 0.5f, 0.5f });

        float cx = 17.f;
        float bottomY = 12.f;

        auto groove = CCScale9Sprite::create("square02b_001.png");
        groove->setColor({ 15, 15, 22 });
        groove->setOpacity(220);
        groove->setContentSize({ 32.f, m_barHeight });
        groove->setScaleX(0.32f);
        groove->setAnchorPoint({ 0.5f, 0.f });
        groove->setPosition({ cx, bottomY });
        this->addChild(groove, 1);

        m_fill = CCScale9Sprite::create("square02b_001.png");
        m_fill->setColor({ 0, 220, 255 });
        m_fill->setOpacity(255);
        m_fill->setScaleX(0.26f);
        m_fill->setAnchorPoint({ 0.5f, 0.f });
        m_fill->setPosition({ cx, bottomY });
        this->addChild(m_fill, 2);

        m_thumb = CCSprite::create("sliderthumb.png");
        if (!m_thumb) m_thumb = CCSprite::createWithSpriteFrameName("sliderthumb.png");
        if (m_thumb) {
            m_thumb->setScale(0.75f);
            m_thumb->setPosition({ cx, bottomY });
            this->addChild(m_thumb, 3);
        }

        auto engine = FMODAudioEngine::sharedEngine();
        float vol = m_isMusic ? engine->getBackgroundMusicVolume() : engine->getEffectsVolume();
        updateVisuals(vol);

        this->setTouchMode(kCCTouchesOneByOne);
        this->setTouchEnabled(true);
        this->setTouchPriority(-500);

        return true;
    }

    void visit() override {
        if (isHudHidden()) {
            if (m_iconNode) m_iconNode->setVisible(false);
            return;
        }
        if (m_iconNode) m_iconNode->setVisible(true);

        float targetX = isTimeWarpOpen() ? (m_baseX + 86.f) : m_baseX;
        this->setPositionX(targetX);
        if (m_iconNode) {
            if (auto ip = m_iconNode->getParent()) {
                m_iconNode->setPosition(ip->convertToNodeSpace({ targetX, 38.f }));
            }
        }

        CCLayer::visit();
    }

    void updateVisuals(float val) {
        val = std::clamp(val, 0.f, 1.f);
        float bottomY = 12.f;
        float h = m_barHeight * val;

        if (m_fill) {
            if (h < 2.f) {
                m_fill->setVisible(false);
            } else {
                m_fill->setVisible(true);
                m_fill->setContentSize({ 32.f, std::max(32.f, h / 0.35f) });
                m_fill->setScaleY(h / m_fill->getContentSize().height);
            }
        }
        if (m_thumb) {
            m_thumb->setPositionY(bottomY + h);
        }
    }

    void applyTouch(CCTouch* touch) {
        auto local = this->convertToNodeSpace(touch->getLocation());
        float val = (local.y - 12.f) / m_barHeight;
        val = std::clamp(val, 0.f, 1.f);

        auto engine = FMODAudioEngine::sharedEngine();
        if (m_isMusic) {
            engine->setBackgroundMusicVolume(val);
        } else {
            engine->setEffectsVolume(val);
        }
        updateVisuals(val);
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        if (!this->isVisible() || isHudHidden()) return false;
        auto local = this->convertToNodeSpace(touch->getLocation());
        auto size = this->getContentSize();
        if (local.x >= -6.f && local.x <= size.width + 6.f && local.y >= 0.f && local.y <= size.height) {
            m_dragging = true;
            applyTouch(touch);
            return true;
        }
        return false;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) override {
        if (m_dragging) applyTouch(touch);
    }

    void ccTouchEnded(CCTouch*, CCEvent*) override {
        m_dragging = false;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_dragging = false;
    }
};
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

            auto centerMenu = self->getChildByIDRecursive("center-button-menu");
            if (centerMenu) {
                centerMenu->setLayout(nullptr);
                centerMenu->setAnchorPoint({ 0.f, 0.f });
                centerMenu->setPosition({ 0.f, 0.f });

                float cx = winSize.width / 2.f;

                auto playBtn = centerMenu->getChildByID("play-button");
                auto exitBtn = centerMenu->getChildByID("exit-button");
                auto practiceBtn = centerMenu->getChildByID("practice-button");
                auto editBtn = centerMenu->getChildByID("edit-button");
                if (!editBtn) editBtn = centerMenu->getChildByID("editor-button");

                CCNode* restartBtn = centerMenu->getChildByID("restart-button");
                if (!restartBtn) restartBtn = centerMenu->getChildByID("restart-level-button");
                if (!restartBtn) {
                    for (auto child : CCArrayExt<CCNode*>(centerMenu->getChildren())) {
                        if (child != playBtn && child != exitBtn && child != practiceBtn && child != editBtn) {
                            if (child->getID().find("restart") != std::string::npos || child->getPositionX() > cx) {
                                restartBtn = child;
                                break;
                            }
                        }
                    }
                }

                if (playBtn) {
                    playBtn->setPosition({ cx, 172.f });
                    playBtn->setScale(0.82f);
                }
                if (exitBtn) {
                    exitBtn->setPosition({ cx - 95.f, 118.f });
                    exitBtn->setScale(0.72f);
                }
                if (restartBtn) {
                    restartBtn->setPosition({ cx + 95.f, 118.f });
                    restartBtn->setScale(0.72f);
                }

                if (editBtn && practiceBtn) {
                    practiceBtn->setPosition({ cx - 34.f, 108.f });
                    practiceBtn->setScale(0.65f);
                    editBtn->setPosition({ cx + 34.f, 108.f });
                    editBtn->setScale(0.65f);
                } else if (practiceBtn) {
                    practiceBtn->setPosition({ cx, 98.f });
                    practiceBtn->setScale(0.72f);
                }
            }

            if (auto musicSlider = self->getChildByIDRecursive("music-slider")) {
                musicSlider->setVisible(false);
            }
            if (auto sfxSlider = self->getChildByIDRecursive("sfx-slider")) {
                sfxSlider->setVisible(false);
            }

            float musicColX = 36.f;
            float sfxColX = 82.f;

            auto vMusic = VerticalVolumeSlider::create(true, musicColX);
            vMusic->setPosition({ musicColX, 114.f });
            vMusic->setID("menuplus-music-slider"_spr);
            self->addChild(vMusic, 25);

            auto vSfx = VerticalVolumeSlider::create(false, sfxColX);
            vSfx->setPosition({ sfxColX, 114.f });
            vSfx->setID("menuplus-sfx-slider"_spr);
            self->addChild(vSfx, 25);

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

            vMusic->setWatchAndIcon(centerMenu, musicIcon);
            vSfx->setWatchAndIcon(centerMenu, sfxIcon);

            if (musicIcon) {
                musicIcon->setScale(0.75f);
                if (auto p = musicIcon->getParent()) {
                    musicIcon->setPosition(p->convertToNodeSpace({ musicColX, 38.f }));
                }
            }
            if (sfxIcon) {
                sfxIcon->setScale(0.75f);
                if (auto p = sfxIcon->getParent()) {
                    sfxIcon->setPosition(p->convertToNodeSpace({ sfxColX, 38.f }));
                }
            }
        });
    }
};

class $modify(MenuPlusLevels, LevelSelectLayer) {
    void onEnter() {
        LevelSelectLayer::onEnter();

        if (this->getChildByID("menuplus-level-card"_spr)) return;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto levelCard = CCScale9Sprite::create("square02b_001.png");
        levelCard->setColor({ 15, 15, 22 });
        levelCard->setOpacity(185);
        levelCard->setContentSize({ 350.f, 200.f });
        levelCard->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 8.f });
        levelCard->setID("menuplus-level-card"_spr);
        this->addChild(levelCard, 0);

        if (auto infoMenu = this->getChildByIDRecursive("info-menu")) {
            infoMenu->setPosition({ 26.f, winSize.height - 62.f });
            infoMenu->setScale(0.85f);
        }

        for (auto child : CCArrayExt<CCNode*>(this->getChildren())) {
            if (auto menu = typeinfo_cast<CCMenu*>(child)) {
                if (menu->getPositionY() < 45.f && menu->getChildrenCount() == 1) {
                    menu->setVisible(false);
                }
            }
        }
    }
};
