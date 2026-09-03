#pragma once
#include <array>
#include "Enemy.h"

class EnemyManager {
public:

	void Update();
	void Draw() const;

private:

	void SpawnEnemy(float startX, float startY);

	static constexpr int ENEMY_MAX = 16;

	std::array<Enemy, ENEMY_MAX> enemies;

	int spawnTimer = 0;

	// 60fpsのため、60で1秒
	static constexpr int SPAWN_INTERVAL = 90;
};
