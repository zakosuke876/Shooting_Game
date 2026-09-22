#pragma once
#include <array>
#include "Enemy.h"

// 前方宣言
class Random;

// 敵のオブジェクトプール。起動時に固定数を確保し、一定間隔で出現させる
class EnemyManager {
public:

	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random);
	void Draw() const;

	// 新規スポーンを停止する。移行は敵が増えないが、既存の敵は動く
	void StopSpawn() { spawnStopped = true; }

	// 指定した種類を指定した位置に湧かす
	void Spawn(EnemyType type, float x, float y);

	// アクティブな敵がいるか
	bool HasActiveEnemy() const;

	// 衝突判定用にプール配列を参照で渡す
	auto& GetEnemies() { return enemies; }

	const Enemy* FindNearEnemy(float x, float y, float range) const;

private:

	void SpawnEnemy(Random& random);

	// スポーン停止フラグ
	bool spawnStopped = false;

	// プールの最大同時出現数
	static constexpr int ENEMY_MAX = 16;

	std::array<Enemy, ENEMY_MAX> enemies;

	int spawnTimer = 0;

	// 60fpsのため、60で1秒
	static constexpr int SPAWN_INTERVAL = 90;

	// 降下時の到着点
	static constexpr float ENTRY_LINE_Y = 100.0f;
};
