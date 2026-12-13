#include "SpriteManager.h"
#include "DxLib.h"

SpriteManager::SpriteManager()
	: playerHandle(LoadGraph(PLAYER_PATH)), playerBulletHandle(LoadGraph(PLAYER_BULLET_PATH)), bossHandle(LoadGraph(BOSS_PATH)), bgHandle(LoadGraph(BG_PATH))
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

	for (int i = 0; i < static_cast<int>(GameData::GameResult::Count); i++)
	{
		resultLogoHandles[i] = LoadGraph(RESULT_LOGO_PATHS[i]);
	}

	LoadDivGraph(HP_BAR_PATH, HP_BAR_FRAME_COUNT, HP_BAR_COL_SPLIT, HP_BAR_ROW_SPLIT, HP_BAR_WIDTH, HP_BAR_HEIGHT, hpBarHandles.data());
	LoadDivGraph(HIT_EFFECT_PATH, HIT_EFFECT_FRAME_COUNT, HIT_EFFECT_COL_SPLIT, HIT_EFFECT_ROW_SPLIT, HIT_EFFECT_WIDTH, HIT_EFFECT_HEIGHT, hitEffectHandles.data());
}

SpriteManager::~SpriteManager() {

	if (playerHandle != -1) DeleteGraph(playerHandle);

	if (playerBulletHandle != -1) DeleteGraph(playerBulletHandle);

	if (bossHandle != -1) DeleteGraph(bossHandle);

	if (bgHandle != -1) DeleteGraph(bgHandle);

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

	for (int i = 0; i < static_cast<int>(GameData::GameResult::Count); i++)
	{
		if (resultLogoHandles[i] != -1) DeleteGraph(resultLogoHandles[i]);
	}

	for (int i = 0; i < HP_BAR_FRAME_COUNT; i++)
	{
		if (hpBarHandles[i] != -1) DeleteGraph(hpBarHandles[i]);
	}

	for (int i = 0; i < HIT_EFFECT_FRAME_COUNT; i++)
	{
		if (hitEffectHandles[i] != -1) DeleteGraph(hitEffectHandles[i]);
	}
}

int SpriteManager::GetEffectHandle(Effect::EffectType type, int index) const {

	switch (type)
	{
		case Effect::EffectType::Explosion: return explosionHandles[index];
		case Effect::EffectType::HitSpark: return hitEffectHandles[index];
	}

	// 未知の種類の場合の保険
	return explosionHandles[index];
}

SpriteManager::EffectTiming SpriteManager::GetEffectTiming(Effect::EffectType type) {

	switch (type)
	{
		case Effect::EffectType::Explosion: return { EXPLOSION_FRAME_COUNT, EXPLOSION_FRAME_DURATION };
		case Effect::EffectType::HitSpark: return { HIT_EFFECT_FRAME_COUNT, HIT_EFFECT_FRAME_DURATION };
	}

	// 未知の種類の場合の保険
	return { EXPLOSION_FRAME_COUNT, EXPLOSION_FRAME_DURATION };
}
