#include "ShopScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "DxLib.h"

Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	if (inputManager.IsPressed(KEY_INPUT_Z))
	{
		int hpLevel = gameData.GetHpLevel();

		// 最大レベル未満の時だけ購入
		if (!masterData.IsHpMaxed(hpLevel))
		{
			gameData.BuyHpUpgrade(masterData.GetHpCost(hpLevel));
		}
	}

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

void ShopScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	DrawFormatString(600, 350, GetColor(255,255,255), "COIN: %d", gameData.GetCurrency());
    DrawFormatString(600, 400, GetColor(255,255,255), "HP Lv: %d", gameData.GetHpLevel());

    if (masterData.IsHpMaxed(gameData.GetHpLevel()))
        DrawString(600, 450, "Z: HP UP  MAX", GetColor(255,255,255));
    else
        DrawFormatString(600, 450, GetColor(255,255,255), "Z: HP UP (cost %d)",
                         masterData.GetHpCost(gameData.GetHpLevel()));

    DrawString(600, 500, "SPACE: back", GetColor(255,255,255));
}
