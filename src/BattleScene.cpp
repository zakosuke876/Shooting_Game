#include "BattleScene.h"
#include "InputManager.h"
#include "DxLib.h"

Scene BattleScene::Update(const InputManager& inputManager) {

	player.Update(inputManager);

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) bulletManager.ShootRequest(player.GetX(), player.GetY());

	bulletManager.Update();

	enemyManager.Update();

	collisionSystem.Update(bulletManager, enemyManager, player);

	// HPが0以下になったらリザルトへ遷移
	if (player.IsDead()) return Scene::Result;

	return Scene::Battle;
}

void BattleScene::Draw() const {

	player.Draw();

	bulletManager.Draw();

	enemyManager.Draw();

	DrawString(600, 300, "Battle", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));
}
