#include "EnemyManager.h"
#include "GameConfig.h"
#include "DxLib.h"

void EnemyManager::Update() {

	spawnTimer++;

	if (spawnTimer >= SPAWN_INTERVAL)
	{
		SpawnEnemy(GameConfig::SCREEN_WIDTH / 2, 0.0f);
		spawnTimer = 0;
	}

	for (auto& e : enemies)
	{
		// 非アクティブな敵はスキップ
		if (!e.IsActive()) continue;

		e.Update();
	}
}

void EnemyManager::SpawnEnemy(float startX, float startY) {

	for (auto& e : enemies)
	{
		// アクティブならスキップ
		if (e.IsActive()) continue;

		e.Spawn(startX, startY);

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
