#pragma once
#include "Enemy.h"

// 前方宣言
class EnemyManager;

// ウェーブ制の進行を担う。ウェーブデータを持ち、生成→全滅→次、を回す
class WaveManager {
public:

	void Update(EnemyManager& enemyManager);
	bool IsAllWavesCleared() const;

private:

	// 1体の湧き情報(種類+位置)
	struct SpawnEnemy {
		EnemyType enemyType;
		float x;
		float y;
	};

	// ウェーブ0の敵たち
	static constexpr SpawnEnemy WAVE0[] = {
		{EnemyType::Straight, 300.0f, 150.0f},
		{EnemyType::Straight, 300.0f, 100.0f},
		{EnemyType::Straight, 300.0f, 50.0f},
	};

	// 1ウェーブ=敵配列の先頭+個数
	struct Wave {
		const SpawnEnemy* enemies;
		int count;
	};

	static constexpr Wave WAVES[] = {
		{WAVE0, 3},
	};

	// 今のウェーブ番号
	int currentWave = 0;

	// 今のウェーブの敵を湧かし終えたか
	bool spawned = false;
};
