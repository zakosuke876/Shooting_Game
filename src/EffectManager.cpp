#include "EffectManager.h"
#include "SpriteManager.h"
#include "DxLib.h"

void EffectManager::Update() {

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

		break;
	}
}
