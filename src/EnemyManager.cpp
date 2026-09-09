#include "EnemyManager.h"
#include "GameConfig.h"
#include "Random.h"
#include "DxLib.h"

void EnemyManager::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random) {

	// 停止中は新規出現が止まる。既存の敵は動かし続ける
	if (!spawnStopped)
	{
		spawnTimer++;

		// 一定フレーム経過ごとに1体出現させる
		if (spawnTimer >= SPAWN_INTERVAL)
		{
			SpawnEnemy(GameConfig::SCREEN_WIDTH / 2, 0.0f, random);
			spawnTimer = 0;
		}
	}

	for (auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Update(enemyBulletManager, playerX, playerY, random);
	}
}

// 空き枠を見つけてから種別を決めて出現させる（満杯時は乱数を引かない）
void EnemyManager::SpawnEnemy(float startX, float startY, Random& random) {

	// 非アクティブな敵を1体探して出現させる。無ければ何もしない
	for (auto& e : enemies)
	{
		if (e.IsActive()) continue;

		// 種類を抽選する
		EnemyType type = RandomEnemyType(random);

		e.Spawn(startX, startY, type);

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
