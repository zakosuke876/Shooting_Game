#include "TitleScene.h"
#include "DxLib.h"
#include "InputManager.h"

Scene TitleScene::Update(const InputManager& inputManager) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Battle;
	return Scene::Title;
}

void TitleScene::Draw() const {

	DrawString(600, 300, "Title", GetColor(255, 255, 255));

	DrawString(1000, 650, "Press SPACE", GetColor(255, 255, 255));
}
