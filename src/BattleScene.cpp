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

	if (stageTimer < STAGE_DURATION) stageTimer++;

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

	bulletManager.Draw();

	enemyManager.Draw();

	player.Draw();

	// ステージ進行度バー全体の描画
	DrawBox(BAR_X, BAR_TOP, BAR_X + BAR_WIDTH, BAR_BOTTOM, GetColor(50, 50, 50), TRUE);

	// ステージ進行度を、レール上を上昇する正方形マーカーで表示
	float progress = static_cast<float>(stageTimer) / STAGE_DURATION;

	// マーカー上端が動ける範囲
	int moveRange = (BAR_BOTTOM - BAR_TOP) - MARKER_H;

	// progressが上がるほど上端yを小さく＝下から上へ移動
	int markerTop = (BAR_BOTTOM - MARKER_H) - static_cast<int>(moveRange * progress);

	DrawBox(BAR_X, markerTop, BAR_X + BAR_WIDTH, markerTop + MARKER_H, GetColor(0, 255, 0), TRUE);

	DrawString(600, 300, "Battle", GetColor(255, 255, 255));

	DrawString(600, 650, "Press SPACE", GetColor(255, 255, 255));

	DrawFormatString(10, 30, GetColor(255, 255, 255), "SCORE:%d", gameData.GetScore());

	if (progress == 1)
	{
		DrawString(1000, 700, "ボスデール", GetColor(255, 255, 255));
	}
}
