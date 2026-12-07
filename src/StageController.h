#pragma once
#include <array>
#include "Enemy.h"

// 前方宣言
class EnemyManager;

class StageController {
public:

	StageController(EnemyManager& enemyManager);
	void Update();

private:

	// 敵を特定タイミングで生成させる。Gameが所有する実体を参照で借りる
	EnemyManager& enemyManager;

	struct Wave {
		EnemyType type = EnemyType::Straight;
		int enemyCount = 0;
		int startFrame = 0;
		float baseX = 0.0f;
		float baseY = 0.0f;
		float space = 0.0f;
	};

	static constexpr int WAVE_MAX = 3;

	static constexpr std::array<Wave, WAVE_MAX> waves = { {
		{EnemyType::Straight, 6, 300, 30.0f, 300.0f, 150.0f},
		{EnemyType::Chaser, 3, 600, 50.0f, 250.0f, 80.0f},
		{EnemyType::Bouncer, 5, 900, 100.0f, 350.0f, 200.0f},
	} };

	void WaveSpawn(const Wave& wave);

	int waveTimer = 0.0f;

	int nextWaveIndex = 0;
};
