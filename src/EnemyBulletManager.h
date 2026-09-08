#pragma once
#include <array>
#include "EnemyBullet.h"

enum class AttackPattern {
	Straight,
	Aimed
};

// 敵弾のオブジェクトプール。ボスと雑魚が共用する。
// 起動時に固定数を確保し、生存フラグで使いまわす。実行中に生成/破棄しない
class EnemyBulletManager {
public:


	void Update();
	void Draw() const;
	void Fire(AttackPattern pattern, float fromX, float fromY, float targetX, float targetY);

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }

private:

	void ShootRequest(float startX, float startY, float startVX, float startVY);

	// プールの最大同時弾数
	static constexpr int BULLET_MAX = 128;

	// 弾のスピード
	static constexpr float SHOT_SPEED = 6.0f;

	std::array<EnemyBullet, BULLET_MAX> bullets;
};
