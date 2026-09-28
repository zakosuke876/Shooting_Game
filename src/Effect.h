#pragma once

// 前方宣言
class SpriteManager;

// 1個の爆発エフェクト。EffectManagerのプールで管理され、単発再生して消える
class Effect {
public:

	void Update();
	void Draw(const SpriteManager& spriteManager) const;
	void PlayExplosion(float startX, float startY);

	bool IsActive() const { return isActive; }
	void Deactivate() { isActive = false; }

private:

	float x = 0.0f;
	float y = 0.0f;

	// 再生開始からの経過フレーム
	int timer = 0;

	bool isActive = false;
};
