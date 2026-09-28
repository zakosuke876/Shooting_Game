#include "SpriteManager.h"
#include "DxLib.h"

SpriteManager::SpriteManager()
	: playerHandle(LoadGraph(PLAYER_PATH)), playerBulletHandle(LoadGraph(PLAYER_BULLET_PATH)), bossHandle(LoadGraph(BOSS_PATH))
{
	// パスと同じ並びで種別ごとに読み込む
	for (int i = 0; i < static_cast<int>(EnemyType::Count); i++)
	{
		enemyHandles[i] = LoadGraph(ENEMY_PATHS[i]);
	}

	for (int i = 0; i < static_cast<int>(AttackPattern::Count); i++)
	{
		enemyBulletHandles[i] = LoadGraph(ENEMY_BULLET_PATHS[i]);
	}

	for (int i = 0; i < THRUSTER_FRAME_COUNT; i++)
	{
		thrusterHandles[i] = LoadGraph(THRUSTER_PATHS[i]);
	}

	for (int i = 0; i < EXPLOSION_FRAME_COUNT; i++)
	{
		explosionHandles[i] = LoadGraph(EXPLOSION_PATHS[i]);
	}
}

SpriteManager::~SpriteManager() {

	if (playerHandle != -1) DeleteGraph(playerHandle);

	if (playerBulletHandle != -1) DeleteGraph(playerBulletHandle);

	if (bossHandle != -1) DeleteGraph(bossHandle);

	for (int i = 0; i < static_cast<int>(EnemyType::Count); i++)
	{
		if (enemyHandles[i] != -1) DeleteGraph(enemyHandles[i]);
	}

	for (int i = 0; i < static_cast<int>(AttackPattern::Count); i++)
	{
		if (enemyBulletHandles[i] != -1) DeleteGraph(enemyBulletHandles[i]);
	}

	for (int i = 0; i < THRUSTER_FRAME_COUNT; i++)
	{
		if (thrusterHandles[i] != -1) DeleteGraph(thrusterHandles[i]);
	}

	for (int i = 0; i < EXPLOSION_FRAME_COUNT; i++)
	{
		if (explosionHandles[i] != -1) DeleteGraph(explosionHandles[i]);
	}
}
