#include "BattleScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "DxLib.h"

Scene BattleScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData) {

	// プレイ開始時に1度だけ行う初期化（Updateは毎フレーム走るためフラグで1回に限定）
	if (!isInitialized)
	{
		gameData.ResetScore();
		player.ApplyHpLevel(gameData.GetHpLevel());
		isInitialized = true;
	}

	player.Update(inputManager);

	if (inputManager.IsPressed(KEY_INPUT_SPACE)) bulletManager.ShootRequest(player.GetX(), player.GetY());

	bulletManager.Update();

	enemyManager.Update();

	// 戻り値は弾で倒した敵数。1体SCORE_PER_ENEMY点に換算して加算
	int destroyed = collisionSystem.Update(bulletManager, enemyManager, player);
	gameData.AddScore(destroyed * SCORE_PER_ENEMY);

	// HPが0以下になったらリザルトへ遷移
	if (player.IsDead()) 
	{
		// スコアを通貨に換算し、ハイスコアを更新
		gameData.SettleScore();
		return Scene::Result;
	}
	return Scene::Battle;
}

void BattleScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	player.Draw();

	bulletManager.Draw();

	enemyManager.Draw();

	DrawString(600, 300, "Battle", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));

	DrawFormatString(10, 30, GetColor(255, 255, 255), "SCORE:%d", gameData.GetScore());
}
