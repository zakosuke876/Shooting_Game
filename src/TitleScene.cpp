#include "TitleScene.h"
#include "InputManager.h"
#include "MasterData.h"
#include "DrawUtil.h"
#include "DxLib.h"

Scene TitleScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Battle;
	return Scene::Title;
}

void TitleScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	SetFontSize(32);
	DrawStringCentered(300, "TITLE", GetColor(255, 255, 255));

	SetFontSize(20);
	DrawStringCentered(650, "Press SPACE", GetColor(255, 255, 255));

	// 既定サイズへ戻し他シーンへ影響させない
	SetFontSize(16);
}
