#include "ResultScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "SpriteManager.h"
#include "SoundManager.h"
#include "GameConfig.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

Scene ResultScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) {

	if (inputManager.IsDecidePressed())
	{
		soundManager.PlaySe(SoundManager::SeType::Decide);
		return Scene::Title;
	}
	return Scene::Result;
}

void ResultScene::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	backGround.Draw(spriteManager);

	DrawRotaGraph(RESULT_LOGO_X, RESULT_LOGO_Y, 1.0, 0.0, spriteManager.GetResultLogoHandle(gameData.GetResult()), TRUE);

	// 情報行
	SetFontSize(INFO_FONT_SIZE);
	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 0), ColorWhite(), "SCORE:%d", gameData.GetScore());

	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 1), ColorWhite(), "HIGHSCORE:%d", gameData.GetHighScore());

	DrawFormatStringCentered(INFO_BASE_Y + (INFO_SPACE * 2), ColorWhite(), "COIN:%d", gameData.GetCurrency());

	// 基底サイズへ戻す
	SetFontSize(GameConfig::BASE_FONT_SIZE);
	DrawStringCentered(MANUAL_TEXT_Y, MANUAL_TEXT, ColorWhite());
}

BgmSetting ResultScene::GetBgm() const {

	// ジングルなので1回だけ鳴らす(ループしない)
	return { BgmType::Result, false };
}
