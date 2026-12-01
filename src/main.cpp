#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// ==========================================
// 1. ГЛАВНОЕ МЕНЮ (Единый столб слева)
// ==========================================
class $modify(MenuPlusMain, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float panelX = 56.f;
        float panelCenterY = winSize.height / 2.f - 8.f;

        // 1. Темная полупрозрачная панель слева под весь столб (4 кнопки)
        auto leftPanel = CCScale9Sprite::create("square02b_001.png");
        leftPanel->setColor({ 15, 15, 22 });
        leftPanel->setOpacity(205);
        leftPanel->setContentSize({ 88.f, 255.f });
        leftPanel->setPosition({ panelX, panelCenterY });
        leftPanel->setID("menuplus-main-panel"_spr);
        this->addChild(leftPanel, 1);

        // 2. Выстраиваем Play, Иконки и Редактор столбом сверху вниз
        if (auto mainMenu = this->getChildByID("main-menu")) {
            mainMenu->setLayout(nullptr);
            mainMenu->setAnchorPoint({ 0.f, 0.f });
            mainMenu->setPosition({ 0.f, 0.f });
            mainMenu->setContentSize(winSize);
            mainMenu->setZOrder(5);

            // Play (1-я сверху)
            if (auto playBtn = mainMenu->getChildByID("play-button")) {
                playBtn->setPosition({ panelX, panelCenterY + 86.f });
                playBtn->setScale(0.62f);
            }
            // Иконки (2-я сверху)
            if (auto iconBtn = mainMenu->getChildByID("icon-kit-button")) {
                iconBtn->setPosition({ panelX, panelCenterY + 24.f });
                iconBtn->setScale(0.68f);
            }
            // Редактор (3-я сверху)
            if (auto editorBtn = mainMenu->getChildByID("editor-button")) {
                editorBtn->setPosition({ panelX, panelCenterY - 36.f });
                editorBtn->setScale(0.68f);
            }
        }

        // 3. Профиль с никнеймом ставим 4-м в самый низ этого же столба слева
        if (auto profileMenu = this->getChildByID("profile-menu")) {
            profileMenu->setPosition({ panelX, panelCenterY - 94.f });
            profileMenu->setScale(0.68f);
            profileMenu->setZOrder(5);
        }
        if (auto userName = this->getChildByID("player-username")) {
            userName->setPosition({ panelX, panelCenterY - 68.f });
            userName->setScale(0.52f);
            userName->setZOrder(6);
        }

        // 4. Кнопка выхода [X] в левом верхнем углу над панелью
        if (auto closeMenu = this->getChildByID("close-menu")) {
            closeMenu->setPosition({ 24.f, winSize.height - 20.f });
            closeMenu->setScale(0.8f);
        }

        // 5. Заголовок GD центрируем по свободной правой области
        if (auto title = this->getChildByID("main-title")) {
            title->setPosition({ winSize.width / 2.f + 38.f, winSize.height - 40.f });
            title->setScale(0.82f);
        }

        // 6. Нижнюю панель центрируем правее столба
        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            bottomMenu->setPosition({ winSize.width / 2.f + 38.f, 32.f });
            bottomMenu->setScale(0.78f);
            bottomMenu->updateLayout();
        }

        // Прячем лишний визуальный шум
        if (auto socialMenu = this->getChildByID("social-media-menu")) socialMenu->setVisible(false);
        if (auto moreGames = this->getChildByID("more-games-menu")) moreGames->setVisible(false);

        return true;
    }
};

// ==========================================
// 2. МЕНЮ ПАУЗЫ (Столб слева)
// ==========================================
class $modify(MenuPlusPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        float panelX = 67.f;

        // Темная полупрозрачная подложка слева
        auto sidePanel = CCScale9Sprite::create("square02b_001.png");
        sidePanel->setColor({ 15, 15, 22 });
        sidePanel->setOpacity(210);
        sidePanel->setContentSize({ 110.f, winSize.height - 24.f });
        sidePanel->setPosition({ panelX, winSize.height / 2.f });
        sidePanel->setID("menuplus-side-panel"_spr);
        this->addChild(sidePanel, 1);

        // Главные кнопки паузы столбиком слева
        if (auto centerMenu = this->getChildByID("center-button-menu")) {
            auto layout = ColumnLayout::create()
                ->setGap(12.f)
                ->setAxisReverse(true)
                ->setAxisAlignment(AxisAlignment::Center);

            centerMenu->setLayout(layout);
            centerMenu->setContentSize({ 90.f, winSize.height - 40.f });
            centerMenu->setPosition({ panelX, winSize.height / 2.f });
            centerMenu->setScale(0.75f);
            centerMenu->updateLayout();
            centerMenu->setZOrder(5);

            // Плавный выезд слева
            sidePanel->setPositionX(-60.f);
            sidePanel->runAction(CCEaseExponentialOut::create(
                CCMoveTo::create(0.3f, { panelX, winSize.height / 2.f })
            ));

            centerMenu->setPositionX(-60.f);
            centerMenu->runAction(CCEaseExponentialOut::create(
                CCMoveTo::create(0.3f, { panelX, winSize.height / 2.f })
            ));
        }

        // Название уровня в правый верхний угол
        if (auto levelName = this->getChildByID("level-name")) {
            levelName->setAnchorPoint({ 1.f, 0.5f });
            levelName->setPosition({ winSize.width - 25.f, winSize.height - 30.f });
            levelName->setScale(0.75f);
        }

        // Прогресс-бары правее и выше
        const char* barIDs[] = {
            "normal-progress-bar", "normal-progress-label", "normal-mode-label",
            "practice-progress-bar", "practice-progress-label", "practice-mode-label"
        };
        for (auto id : barIDs) {
            if (auto node = this->getChildByID(id)) {
                node->setPositionX(node->getPositionX() + 75.f);
                node->setPositionY(node->getPositionY() + 15.f);
                node->setScale(node->getScale() * 0.85f);
            }
        }

        // Ползунки громкости правее внизу
        const char* audioIDs[] = {
            "music-slider", "music-label",
            "sfx-slider", "sfx-label"
        };
        for (auto id : audioIDs) {
            if (auto node = this->getChildByID(id)) {
                node->setPositionX(node->getPositionX() + 65.f);
                node->setScale(node->getScale() * 0.85f);
            }
        }
    }
};
