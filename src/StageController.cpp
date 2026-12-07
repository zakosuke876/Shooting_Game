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

	float x = 30.0f;
	float y = 300.0f;
	float space = 50.0f;

	for (int i = 0; i < 6; i++)
	{
		enemyManager.Spawn(EnemyType::Straight, x + space * i, y);
	}
}
