#include "StageController.h"
#include "EnemyManager.h"
#include "DxLib.h"

StageController::StageController(EnemyManager& enemyManager) 
	: enemyManager(enemyManager)
{

}

void StageController::Update() {

	waveTimer++;

	// nullガード/範囲内でかつ指定時刻が経過したら順番に1ウェーブずつ生成
	if (currentWaves != nullptr && nextWaveIndex < currentWaveCount
		&& waveTimer >= currentWaves[nextWaveIndex].startFrame)
	{
		WaveSpawn(currentWaves[nextWaveIndex]);
		nextWaveIndex++;
	}
}

// ステージ選択。進行状態をリセットし、番号に対応する配列を選ぶ
void StageController::SetStageNumber(int num) {

	waveTimer = 0;
	nextWaveIndex = 0;

	switch (num)
	{
		case 1: 
			
			currentWaves = stage1.data();

			currentWaveCount = static_cast<int>(stage1.size());

			break;

		case 2:

			currentWaves = stage2.data();

			currentWaveCount = static_cast<int>(stage2.size());

			break;

		default:

			currentWaves = nullptr;

			currentWaveCount = 0;

			break;
	}
}

void StageController::WaveSpawn(const Wave& wave) {

	for (int i = 0; i < wave.enemyCount; i++)
	{
		// ステージ制の敵は強化しない(level = 0)/到着時に停止して攻撃(stay = true)
		enemyManager.Spawn(wave.type, wave.baseX + wave.space * i, wave.baseY, 0, true);
	}
}
