#include "EffectManager.h"
#include "SpriteManager.h"
#include "SoundManager.h"
#include "DxLib.h"

EffectManager::EffectManager(SoundManager& sm)
	: soundManager(sm)
{ 
}

void EffectManager::Update() {

	// 毎フレームリセット
	playedThisFrameExplosion = false;

	for (auto& e : explosionEffects)
	{
		if (!e.IsActive()) continue;

		e.Update();
	}
}

void EffectManager::Draw(const SpriteManager& spriteManager) const {

	for (const auto& e : explosionEffects)
	{
		if (!e.IsActive()) continue;

		e.Draw(spriteManager);
	}
}

// 空いている枠を1つ探して、指定座標で爆発を再生する
void EffectManager::Spawn(float startX, float startY) {

	for (auto& e : explosionEffects)
	{
		if (e.IsActive()) continue;

		e.PlayExplosion(startX, startY);

		// 爆発エフェクトを出したとき、かつ現フレームで未再生なら1回だけ鳴らす
		if (!playedThisFrameExplosion)
		{
			soundManager.PlaySe(SoundManager::SeType::Explosion);
			playedThisFrameExplosion = true;
		}

		break;
	}
}
