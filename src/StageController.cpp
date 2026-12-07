#include "StageController.h"
#include "EnemyManager.h"
#include "DxLib.h"

StageController::StageController(EnemyManager& enemyManager) 
	: enemyManager(enemyManager)
{

}

void StageController::Update() {

	waveTimer++;

	if (nextWaveIndex < WAVE_MAX && waveTimer >= waves[nextWaveIndex].startFrame)
	{
		WaveSpawn(waves[nextWaveIndex]);
		nextWaveIndex++;
	}
}

void StageController::WaveSpawn(const Wave& wave) {

	for (int i = 0; i < wave.enemyCount; i++)
	{
		enemyManager.Spawn(wave.type, wave.baseX + wave.space * i, wave.baseY);
	}
}
