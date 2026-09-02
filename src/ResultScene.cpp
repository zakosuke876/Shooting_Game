#include "ResultScene.h"
#include "InputManager.h"
#include "DxLib.h"

Scene ResultScene::Update(const InputManager& inputManager) {

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Shop;
	return Scene::Result;
}

void ResultScene::Draw() const {

	DrawString(600, 300, "Result", GetColor(255, 255, 255));

	DrawString(1000, 650, "Press SPACE", GetColor(255, 255, 255));
}
