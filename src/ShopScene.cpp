#include "ShopScene.h"
#include "InputManager.h"
#include "DxLib.h"

Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

void ShopScene::Draw(const GameData& gameData) const {

	DrawString(600, 300, "Shop", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));
}
