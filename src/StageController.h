#pragma once
#include "Enemy.h"

// 前方宣言
class EnemyManager;

class StageController {
public:

	StageController(EnemyManager& enemyManager);
	void Update();
	void WaveSpawn();

	
private:

	// 敵を特定タイミングで生成させる。Gameが所有する実体を参照で借りる
	EnemyManager& enemyManager;

	bool hasSpawned = false;

	struct Wave {
		EnemyType type = EnemyType::Straight;
		int enemyCount = 0;
		float baseX = 0.0f;
		float baseY = 0.0f;
		float space = 0.0f;
	};

	static constexpr Wave wave1 = { EnemyType::Straight, 6, 30.0f, 300.0f, 150.0f };
};
