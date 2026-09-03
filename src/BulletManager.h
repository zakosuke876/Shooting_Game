#pragma once
#include <array>
#include "Bullet.h"

class BulletManager {
public:

	void ShootRequest(float startX, float startY);
	void Update();
	void Draw() const;

private:

	static constexpr int BULLET_MAX = 64;

	std::array<Bullet, BULLET_MAX> bullets;
};
