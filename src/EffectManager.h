#pragma once
#include <array>
#include "Effect.h"

// 前方宣言
class SpriteManager;
class SoundManager;

// エフェクトのオブジェクトプール。再生し終えたら自動で空きへ戻る
class EffectManager {
public:
	
	EffectManager(SoundManager& sm);
	void Update();
	void Draw(const SpriteManager& spriteManager) const;
	void Spawn(Effect::EffectType type, float startX, float startY);

private:

	// 再生を依頼する
	SoundManager& soundManager;

	// 同時再生できる爆発の最大数
	static constexpr int EXPLOSION_EFFECT_MAX = 20;

	// 爆発のプール本体
	std::array<Effect, EXPLOSION_EFFECT_MAX> explosionEffects;

	// 同時再生できるヒットエフェクトの最大数
	static constexpr int HIT_EFFECT_MAX = 30;

	// ヒットエフェクトのプール本体
	std::array<Effect,HIT_EFFECT_MAX> hitEffects;

	// 同フレーム複数撃破で爆発音がならないよう、1フレーム1回だけの再生にする
	bool playedThisFrameExplosion = false;

	
};
