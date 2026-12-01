#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// ==========================================
// 1. ГЛАВНОЕ МЕНЮ (оставляем текущую базу)
// ==========================================
class $modify(MenuPlusMain, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        if (auto title = this->getChildByID("main-title")) {
            title->setPosition({ winSize.width / 2.f, winSize.height - 42.f });
            title->setScale(0.9f);
        }

        if (auto closeMenu = this->getChildByID("close-menu")) {
            closeMenu->setPosition({ 25.f, winSize.height - 25.f });
        }

        if (auto mainMenu = this->getChildByID("main-menu")) {
            mainMenu->setLayout(nullptr);
            mainMenu->setPosition({ 0.f, 0.f });

            if (auto playBtn = mainMenu->getChildByID("play-button")) {
                playBtn->setPosition({ winSize.width * 0.46f, winSize.height * 0.56f });
                playBtn->setScale(1.1f);
            }
            if (auto iconBtn = mainMenu->getChildByID("icon-kit-button")) {
                iconBtn->setPosition({ winSize.width * 0.28f, winSize.height * 0.44f });
                iconBtn->setScale(0.95f);
            }
            if (auto editorBtn = mainMenu->getChildByID("editor-button")) {
                editorBtn->setPosition({ winSize.width * 0.62f, winSize.height * 0.36f });
                editorBtn->setScale(0.95f);
            }
        }

        if (auto bottomMenu = this->getChildByID("bottom-menu")) {
            bottomMenu->setPosition({ winSize.width / 2.f, 35.f });
            bottomMenu->setScale(0.85f);
            bottomMenu->updateLayout();
        }

        if (auto socialMenu = this->getChildByID("social-media-menu")) socialMenu->setVisible(false);
        if (auto moreGames = this->getChildByID("more-games-menu")) moreGames->setVisible(false);

        return true;
    }
};

// ==========================================
// 2. НОВОЕ МЕНЮ ПАУЗЫ (Side-Panel Style)
// ==========================================
class $modify(MenuPlusPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // 1. Создаем темную полупрозрачную подложку слева
        auto sidePanel = CCScale9Sprite::create("square02b_001.png");
        sidePanel->setColor({ 15, 15, 22 }); // Глубокий темно-синий/черный оттенок
        sidePanel->setOpacity(210);          // Полупрозрачность
        sidePanel->setContentSize({ 110.f, winSize.height - 24.f });
        sidePanel->setPosition({ 67.f, winSize.height / 2.f });
        sidePanel->setID("menuplus-side-panel"_spr);
        this->addChild(sidePanel, 1);

        // 2. Выстраиваем главные кнопки (Resume, Restart, Practice, Exit) столбиком внутри панели
        if (auto centerMenu = this->getChildByID("center-button-menu")) {
            // Задаем вертикальный колонный лейаут через встроенный ColumnLayout Geode
            auto layout = ColumnLayout::create()
                ->setGap(12.f)
                ->setAxisReverse(true)
                ->setAxisAlignment(AxisAlignment::Center);

            centerMenu->setLayout(layout);
            centerMenu->setContentSize({ 90.f, winSize.height - 40.f });
            centerMenu->setPosition({ 67.f, winSize.height / 2.f });
            centerMenu->setScale(0.75f); // Делаем кнопки аккуратными под ширину панели
            centerMenu->updateLayout();
            centerMenu->setZOrder(5);

            // Плавный выезд панели и кнопок слева при нажатии паузы
            sidePanel->setPositionX(-60.f);
            sidePanel->runAction(CCEaseExponentialOut::create(
                CCMoveTo::create(0.3f, { 67.f, winSize.height / 2.f })
            ));

            centerMenu->setPositionX(-60.f);
            centerMenu->runAction(CCEaseExponentialOut::create(
                CCMoveTo::create(0.3f, { 67.f, winSize.height / 2.f })
            ));
        }

        // 3. Переносим название уровня в правый верхний угол
        if (auto levelName = this->getChildByID("level-name")) {
            levelName->setAnchorPoint({ 1.f, 0.5f }); // Выравнивание по правому краю
            levelName->setPosition({ winSize.width - 25.f, winSize.height - 30.f });
            levelName->setScale(0.75f);
        }

        // 4. Делаем прогресс-бары компактнее и сдвигаем вправо вверх под название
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

        // 5. Ползунки громкости (Музыка и Звуки) сдвигаем правее внизу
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
