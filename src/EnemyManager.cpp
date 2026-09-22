#include <algorithm>
#include "EnemyManager.h"
#include "GameConfig.h"
#include "Random.h"
#include "DxLib.h"

void EnemyManager::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random, int level) {

	// レベルで湧き時間を短縮。下限でクランプ
	int spawnInterval = SPAWN_INTERVAL - (SPAWN_INTERVAL_GROW_RATE * level);
	spawnInterval = std::clamp(spawnInterval, SPAWN_INTERVAL_MIN, SPAWN_INTERVAL);

	// 停止中は新規出現が止まる。既存の敵は動かし続ける
	if (!spawnStopped)
	{
		spawnTimer++;

		// 一定フレーム経過ごとに1体出現させる
		if (spawnTimer >= spawnInterval)
		{
			SpawnEnemy(random, level);
			spawnTimer = 0;
		}

		/*// 一定フレーム経過ごとに1体出現させる
		if (spawnTimer >= SPAWN_INTERVAL)
		{
			SpawnEnemy(random);
			spawnTimer = 0;
		}*/
	}

	for (auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Update(enemyBulletManager, playerX, playerY, random);
	}
}

// 空き枠を見つけてから種別を決めて出現させる（満杯時は乱数を引かない）
void EnemyManager::SpawnEnemy(Random& random, int level) {

	// 非アクティブな敵を1体探して出現させる。無ければ何もしない
	for (auto& e : enemies)
	{
		if (e.IsActive()) continue;

		// 種類を抽選する
		EnemyType type = RandomEnemyType(random);

		// X座標はランダム。端で画面外へめり込まないように半径分内側にする
		float posX = random.GetRandomNum(static_cast<int>(e.GetRadius()), GameConfig::SCREEN_WIDTH - static_cast<int>(e.GetRadius()));

		e.Spawn(posX, ENTRY_LINE_Y, type, level);

		// 1回の呼び出しで1体だけ
		return;
	}
}

bool EnemyManager::HasActiveEnemy() const {

	for (const auto& e : enemies)
	{
		if (e.IsActive()) return true;
	}

	return false;
}

/*void EnemyManager::Spawn(EnemyType type, float x, float y) {

	for (auto& e : enemies)
	{
		if (e.IsActive()) continue;

		e.Spawn(x, y, type);

		return;
	}
}*/

void EnemyManager::Draw() const {

	for (const auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Draw();
	}
}

// 基準点からrange内で最も近いアクティブな敵を返す。いなければnullptr
const Enemy* EnemyManager::FindNearEnemy(float x, float y, float range) const {

	const Enemy* nearPtr = nullptr;

	// 上限兼、これまでの最短にする
	float bestSq = range * range;

	for (const Enemy& e : enemies)
	{
		if (!e.IsActive()) continue;
		float dX = e.GetX() - x;
		float dY = e.GetY() - y;

		float distanceSq = dX * dX + dY * dY;

		if (distanceSq < bestSq)
		{
			bestSq = distanceSq;
			nearPtr = &e;
		}
	}

	return nearPtr;
}
