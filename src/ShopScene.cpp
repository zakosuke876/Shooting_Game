#include "ShopScene.h"
#include "InputManager.h"
#include "DxLib.h"

Scene ShopScene::Update(const InputManager& inputManager) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

void ShopScene::Draw() const {

	DrawString(600, 300, "Shop", GetColor(255, 255, 255));

	DrawString(1000, 650, "Press SPACE", GetColor(255, 255, 255));
}
