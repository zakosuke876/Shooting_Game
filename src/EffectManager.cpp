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


	for (auto& e : hitEffects)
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

	for (const auto& e : hitEffects)
	{
		if (!e.IsActive()) continue;

		e.Draw(spriteManager);
	}
}

// 種類に応じたプールの空き枠を探し、指定座標でエフェクトを生成する
void EffectManager::Spawn(Effect::EffectType type, float startX, float startY) {

	// 爆発エフェクトの場合
	if (type == Effect::EffectType::Explosion)
	{
		for (auto& e : explosionEffects)
		{
			if (e.IsActive()) continue;

			e.PlayEffect(type, startX, startY);

			// 爆発エフェクトを出したとき、かつ現フレームで未再生なら1回だけ鳴らす
			if (!playedThisFrameExplosion)
			{
				soundManager.PlaySe(SoundManager::SeType::Explosion);
				playedThisFrameExplosion = true;
			}

			break;
		}
	}
	else
	{
		for (auto& e : hitEffects)
		{
			if (e.IsActive()) continue;

			e.PlayEffect(type, startX, startY);

			break;
		}
	}
	
}
