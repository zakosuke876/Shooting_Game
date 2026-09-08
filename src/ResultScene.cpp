#include "ResultScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "DxLib.h"

Scene ResultScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Shop;
	return Scene::Result;
}

void ResultScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	DrawString(600, 300, "Result", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));

	DrawFormatString(600, 400, GetColor(255, 255, 255), "SCORE:%d", gameData.GetScore());

	DrawFormatString(600, 500, GetColor(255, 255, 255), "HIGHSCORE:%d", gameData.GetHighScore());

	DrawFormatString(600, 600, GetColor(255, 255, 255), "COIN:%d", gameData.GetCurrency());
}
