#pragma once
#include <array>
#include "Bullet.h"

// 弾のオブジェクトプール。起動時に固定数を確保し、生存フラグで使いまわす。
// 実行中に生成/破棄しないため処理が軽く、安定する
class BulletManager {
public:

	void ShootRequest(float startX, float startY);
	void Update();

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }
	void Draw() const;

private:

	// プールの最大同時弾数
	static constexpr int BULLET_MAX = 64;

	std::array<Bullet, BULLET_MAX> bullets;
};
