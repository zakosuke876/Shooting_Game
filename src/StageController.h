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
	// (タイプ / 生成数 / 生成する経過フレーム / X座標 / Y座標(停止位置) / 横間隔)
	static constexpr std::array<Wave, 19> stage1 = { {
		{EnemyType::Straight, 1, 200,  500.0f,  150.0f, 500.0f},
		{EnemyType::Straight, 1, 200,  750.0f,  150.0f, 200.0f},
		{EnemyType::Bouncer,  2, 450,  1000.0f, 200.0f, 50.0f},
		{EnemyType::Straight, 1, 450,  1000.0f, 100.0f, 50.0f},
		{EnemyType::Chaser,   1, 550,  200.0f,  200.0f, 50.0f},
		{EnemyType::Straight, 2, 1000, 550.0f,  200.0f, 50.0f},
		{EnemyType::Chaser,   2, 1060, 550.0f,  150.0f, 50.0f},
		{EnemyType::Straight, 1, 1300, 300.0f,  200.0f, 50.0f},
		{EnemyType::Straight, 1, 1360, 300.0f,  150.0f, 50.0f},
		{EnemyType::Chaser,   1, 1420, 500.0f,  200.0f, 50.0f},
		{EnemyType::Chaser,   1, 1480, 500.0f,  150.0f, 50.0f},
		{EnemyType::Bouncer,  1, 1540, 700.0f,  200.0f, 50.0f},
		{EnemyType::Bouncer,  1, 1600, 700.0f,  150.0f, 50.0f},
		{EnemyType::Chaser,   2, 1800, 100.0f,  150.0f, 50.0f},
		{EnemyType::Chaser,   2, 1800, 100.0f,  100.0f, 50.0f},
		{EnemyType::Bouncer,  2, 1900, 800.0f,  150.0f, 50.0f},
		{EnemyType::Bouncer,  2, 1900, 800.0f,  100.0f, 50.0f},
		{EnemyType::Chaser,   3, 2000, 100.0f,  100.0f, 50.0f},
		{EnemyType::Chaser,   3, 2000, 1000.0f, 100.0f, 50.0f},
		//{EnemyType::Bouncer, 2, 3600, 300.0f, 300.0f, 500.0f},
		//{EnemyType::Chaser, 3, 5400, 200.0f, 300.0f, 200.0f},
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
