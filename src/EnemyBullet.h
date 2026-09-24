#pragma once
#include "AttackPattern.h"

// 前方宣言
class SpriteManager;

// 弾の動き方（直進か反射か）
enum class EnemyBulletPattern {
	Straight, // 直進
	Reflect   // 壁で反射する
};

// 1発の敵弾。EnemyBulletManagerのプールで管理され、自機に当たる。
// 発射時に速度ベクトルを受け取り、任意方向へ飛ぶ（まっすぐ/自機狙いを向きで表現）
class EnemyBullet {
public:

	// 動き方・残り反射回数・攻撃種別を受け取る（反射やスプライト選択のために発射時に渡される）
	void Shoot(float startX, float startY, float startVX, float startVY, EnemyBulletPattern pattern, int startReflectCount, AttackPattern startAttackPattern);
	void Update();
	void Draw(const SpriteManager& spriteManager) const;

	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetAttack() const { return ATTACK; }
	float GetRadius() const { return RADIUS; }
	void Deactivate() { isActive = false; }

private:

	// 弾が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	float x = 0.0f;
	float y = 0.0f;

	// 速度ベクトル。発射時に受け取る（向きで攻撃パターンを表現するため固定にしない）
	float vX = 0.0f;
	float vY = 0.0f;

	// false = 未使用の弾
	bool isActive = false;

	static constexpr int ATTACK = 2;

	static constexpr float RADIUS = 5.0f;

	// 弾が反射できる残り回数(直進弾では未使用)
	int reflectCount = 0;

	// この弾の動き方。既定は直進（未初期化を避ける）
	EnemyBulletPattern bulletPattern = EnemyBulletPattern::Straight;

	AttackPattern attackPattern = AttackPattern::Straight;
};
