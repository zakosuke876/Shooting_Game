#pragma once
#include <array>
#include "Enemy.h"

// 敵のオブジェクトプール。起動時に固定数を確保し、一定間隔で出現させる
class EnemyManager {
public:

	void Update();
	void Draw() const;

	// 衝突判定用にプール配列を参照で渡す
	auto& GetEnemies() { return enemies; }

private:

	void SpawnEnemy(float startX, float startY);

	// プールの最大同時出現数
	static constexpr int ENEMY_MAX = 16;

	std::array<Enemy, ENEMY_MAX> enemies;

	int spawnTimer = 0;

	// 60fpsのため、60で1秒
	static constexpr int SPAWN_INTERVAL = 90;
};
