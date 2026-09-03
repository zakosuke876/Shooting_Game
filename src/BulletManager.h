#pragma once
#include <array>
#include "Bullet.h"

class BulletManager {
public:

	void ShootRequest(float startX, float startY);
	void Update();

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }
	void Draw() const;

private:

	static constexpr int BULLET_MAX = 64;

	std::array<Bullet, BULLET_MAX> bullets;
};
