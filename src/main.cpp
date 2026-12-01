#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) {
			return false;
		}

		// Создаем кнопку со стандартным спрайтом игры
		auto myButton = CCMenuItemSpriteExtra::create(
			CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
			this,
			menu_selector(MyMenuLayer::onMyButton)
		);

		// Находим нижнее меню и добавляем туда кнопку
		auto menu = this->getChildByID("bottom-menu");
		if (menu) {
			menu->addChild(myButton);
			myButton->setID("my-custom-button"_spr);
			menu->updateLayout();
		}

		return true;
	}

	void onMyButton(CCObject*) {
		FLAlertLayer::create(
			"Geode 6.1.0",
			"Мод успешно работает!",
			"ОК"
		)->show();
	}
};
