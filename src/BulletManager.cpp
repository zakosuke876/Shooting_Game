#include "BulletManager.h"

void BulletManager::ShootRequest(float startX, float startY) {

	// 配列を回す
	for (auto& b : bullets)
	{
		// アクティブな弾はスキップ
		if (b.IsActive()) continue;

		b.Shoot(startX, startY);
		return;
	}
}

void BulletManager::Update() {

	for (auto& b : bullets)
	{
		// 非アクティブな弾はスキップ
		if (!b.IsActive()) continue;

		b.Update();
	}
}

void BulletManager::Draw() const {

	for (const auto& b : bullets)
	{
		// 非アクティブな弾はスキップ
		if (!b.IsActive()) continue;

		b.Draw();
	}
}
