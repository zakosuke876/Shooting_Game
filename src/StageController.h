#pragma once
#include <array>
#include "Enemy.h"

// 前方宣言
class EnemyManager;

// ステージ番号に応じて、時間経過でウェーブを生成する。
class StageController {
public:

	StageController(EnemyManager& enemyManager);
	void Update();
	void SetStageNumber(int num);

	// 全ウェーブを生成し終えたかを返す
	bool IsWaveFinished() const { return nextWaveIndex >= currentWaveCount; }

private:

	// 敵を特定タイミングで生成させる。Gameが所有する実体を参照で借りる
	EnemyManager& enemyManager;

	// 1ウェーブ分の配置データ
	struct Wave {
		EnemyType type = EnemyType::Straight;
		int enemyCount = 0; // 生成数
		int startFrame = 0; // 生成する経過フレーム
		float baseX = 0.0f;
		float baseY = 0.0f;
		float space = 0.0f; // 横間隔
	};

	// 各ステージごとのウェーブ情報
	static constexpr std::array<Wave, 4> stage1 = { {
		{EnemyType::Straight, 2, 180, 200.0f, 200.0f, 50.0f},
		{EnemyType::Straight, 2, 200, 200.0f, 250.0f, 50.0f},
		{EnemyType::Bouncer, 2, 360, 300.0f, 300.0f, 500.0f},
		{EnemyType::Chaser, 3, 540, 200.0f, 300.0f, 200.0f},
	} };

	static constexpr std::array<Wave, 4> stage2 = { {
		{EnemyType::Straight, 1, 180, 200.0f, 300.0f, 150.0f},
		{EnemyType::Straight, 1, 360, 300.0f, 300.0f, 500.0f},
		{EnemyType::Chaser, 1, 540, 200.0f, 300.0f, 200.0f},
		{EnemyType::Chaser, 7, 900, 200.0f, 300.0f, 200.0f},
	} };

	// 選択中ステージのウェーブ情報の先頭ポインタ
	const Wave* currentWaves = nullptr;

	// 選択中ステージのウェーブ総数を表す
	int currentWaveCount = 0;

	// 1ウェーブ分の敵を生成
	void WaveSpawn(const Wave& wave);

	// ステージ開始からの経過フレーム
	int waveTimer = 0;

	// 次に生成するウェーブの添え字
	int nextWaveIndex = 0;
};
