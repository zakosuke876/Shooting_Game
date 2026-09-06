#include "ShopScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "DxLib.h"

Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData) {

	if (inputManager.IsPressed(KEY_INPUT_Z)) gameData.BuyHpUpgrade(HP_UPGRADE_COST);

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

void ShopScene::Draw(const GameData& gameData) const {

	DrawString(600, 300, "Shop", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));


	DrawFormatString(600, 350, GetColor(255, 255, 255), "COIN: %d", gameData.GetCurrency());
	DrawFormatString(600, 400, GetColor(255, 255, 255), "HP Lv: %d", gameData.GetHpLevel());
	DrawFormatString(600, 450, GetColor(255, 255, 255), "Z: HP強化 (cost %d)", HP_UPGRADE_COST);
	DrawFormatString(600, 500, GetColor(255, 255, 255), "SPACE: modoru");
}
