#include <algorithm>
#include "EnemyManager.h"
#include "GameConfig.h"
#include "Random.h"
#include "DxLib.h"

void EnemyManager::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random, int level, bool bossActive) {

	// エンドレスのみ時間経過で自動生成
	// ステージ制の場合は止めてStageControllerがウェーブ生成する
	if (autoSpawn)
	{
		// ボス戦中は湧きを緩める(LV2相当の頻度)
		int spawnLevel = bossActive ? BOSS_SPAWN_LEVEL : level;

		int spawnInterval = SPAWN_INTERVAL - (SPAWN_INTERVAL_GROW_RATE * spawnLevel);
		spawnInterval = std::clamp(spawnInterval, SPAWN_INTERVAL_MIN, SPAWN_INTERVAL);

		spawnTimer++;

		// 一定フレーム経過ごとに1体出現させる
		if (spawnTimer >= spawnInterval)
		{
			SpawnEnemy(random, level);
			spawnTimer = 0;
		}
	}

	for (auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Update(enemyBulletManager, playerX, playerY, random);
	}
}

// 敵の種類・座標を決めて共通 Spawn で生成
void EnemyManager::SpawnEnemy(Random& random, int level) {

	// エンドレスの最大出現数に達したら新たに生成しない
	if (GetActiveCount() >= ENEMY_ENDLESS_MAX) return;

	// 種類を抽選する
	EnemyType type = RandomEnemyType(random);

	// Enemyの半径を取得
	// 全敵で半径は同じなので[0]から取得
	float radius = enemies[0].GetRadius();

	// X座標はランダム。端で画面外へめり込まないように半径分内側にする
	float posX = static_cast<float>(random.GetRandomNum(static_cast<int>(radius), GameConfig::SCREEN_WIDTH - static_cast<int>(radius)));

	Spawn(type, posX, ENTRY_LINE_Y, level);
}

void EnemyManager::Spawn(EnemyType type, float x, float y, int level, bool stay) {

	// 非アクティブな敵を1体探して出現させる。無ければ何もしない
	for (auto& e : enemies)
	{
		if (e.IsActive()) continue;

		e.Spawn(x, y, type, level, stay);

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

// 現在存在している敵の数を返す
int EnemyManager::GetActiveCount() const {

	int count = 0;

	for (const auto& e : enemies)
	{
		if (e.IsActive()) count++;
	}

	return count;
}

void EnemyManager::Draw(const SpriteManager& spriteManager) const {

	for (const auto& e : enemies)
	{
		if (!e.IsActive()) continue;

		e.Draw(spriteManager);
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
