#include "TitleScene.h"
#include "InputManager.h"
#include "MasterData.h"
#include "DxLib.h"

Scene TitleScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Battle;
	return Scene::Title;
}

void TitleScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	DrawString(600, 300, "Title", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));
}
