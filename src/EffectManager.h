#pragma once
#include <array>
#include "Effect.h"

// 前方宣言
class SpriteManager;

// 爆発エフェクトのオブジェクトプール。再生し終えたら自動で空きへ戻る
class EffectManager {
public:

	void Update();
	void Draw(const SpriteManager& spriteManager) const;
	void Spawn(float startX, float startY);

private:

	// 同時再生できる爆発の最大数
	static constexpr int EXPLOSION_EFFECT_MAX = 20;

	// 爆発のプール本体
	std::array<Effect, EXPLOSION_EFFECT_MAX> explosionEffects;
};
