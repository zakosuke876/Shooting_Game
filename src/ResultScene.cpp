#include "ResultScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "GameConfig.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

Scene ResultScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Shop;
	return Scene::Result;
}

void ResultScene::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	const char* title = (gameData.GetResult() == GameData::GameResult::Clear) ? "GAME CLEAR" : "GAME OVER";

	// 見出し
	SetFontSize(TITLE_FONT_SIZE);
	DrawStringCentered(TITLE_LABEL_Y, title, ColorWhite());

	// 情報行
	SetFontSize(INFO_FONT_SIZE);
	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 0), ColorWhite(), "SCORE:%d", gameData.GetScore());

	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 1), ColorWhite(), "HIGHSCORE:%d", gameData.GetHighScore());

	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 2), ColorWhite(), "COIN:%d", gameData.GetCurrency());

	// 基底サイズへ戻す
	SetFontSize(GameConfig::BASE_FONT_SIZE);
	DrawStringCentered(GUIDE_BASE_Y, "PRESS SPACE", ColorWhite());
}
