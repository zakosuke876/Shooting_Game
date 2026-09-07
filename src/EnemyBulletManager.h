#pragma once
#include <array>
#include "EnemyBullet.h"

// 敵弾のオブジェクトプール。ボスと雑魚が共用する。
// 起動時に固定数を確保し、生存フラグで使いまわす。実行中に生成/破棄しない
class EnemyBulletManager {
public:

	void ShootRequest(float startX, float startY, float startVX, float startVY);
	void Update();
	void Draw() const;

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }

private:

	// プールの最大同時弾数
	static constexpr int BULLET_MAX = 128;

	std::array<EnemyBullet, BULLET_MAX> bullets;
};
