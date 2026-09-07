#include "EnemyManager.h"
#include "GameConfig.h"
#include "DxLib.h"

void EnemyManager::Update() {

	// 停止中は新規出現が止まる。既存の敵は動かし続ける
	if (!spawnStopped)
	{
		spawnTimer++;

		// 一定フレーム経過ごとに1体出現させる
		if (spawnTimer >= SPAWN_INTERVAL)
		{
			SpawnEnemy(GameConfig::SCREEN_WIDTH / 2, 0.0f);
			spawnTimer = 0;
		}
	}

	for (auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Update();
	}
}

void EnemyManager::SpawnEnemy(float startX, float startY) {

	// 非アクティブな敵を1体探して出現させる。無ければ何もしない
	for (auto& e : enemies)
	{
		if (e.IsActive()) continue;

		e.Spawn(startX, startY);

		// 1回の呼び出しで1体だけ
		return;
	}
}

void EnemyManager::Draw() const {

	for (const auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Draw();
	}
}
