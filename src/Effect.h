#pragma once

// 前方宣言
class SpriteManager;

// 1個のエフェクト(爆発/ヒット)。EffectManagerのプールで管理され、単発再生して消える
class Effect {
public:

	// エフェクトの種類
	enum class EffectType {
		Explosion, // 死亡時の爆発
		HitSpark,  // ヒット時のエフェクト
	};

	void Update();
	void Draw(const SpriteManager& spriteManager) const;
	void PlayEffect(EffectType type, float startX, float startY);

	bool IsActive() const { return isActive; }
	void Deactivate() { isActive = false; }

private:

	float x = 0.0f;
	float y = 0.0f;

	// 再生開始からの経過フレーム
	int timer = 0;

	bool isActive = false;
	
	// このエフェクトの種類
	EffectType effectType = EffectType::Explosion;
};
