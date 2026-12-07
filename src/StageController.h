#pragma once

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
};
