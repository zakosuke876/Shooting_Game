#include "StageController.h"
#include "EnemyManager.h"

StageController::StageController(EnemyManager& enemyManager) 
	: enemyManager(enemyManager)
{
	hasSpawned = false;
}

void StageController::Update() {

	if (!hasSpawned)
	{
		hasSpawned = true;

		WaveSpawn();
	}
}

void StageController::WaveSpawn() {

	for (int i = 0; i < wave1.enemyCount; i++)
	{
		enemyManager.Spawn(wave1.type, wave1.baseX + wave1.space * i, wave1.baseY);
	}
}
