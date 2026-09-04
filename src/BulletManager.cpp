#include "BulletManager.h"

void BulletManager::ShootRequest(float startX, float startY) {

	// 非アクティブな弾を1つ探して発射する。無ければ何もしない
	for (auto& b : bullets)
	{
		if (b.IsActive()) continue;

		b.Shoot(startX, startY);

		// 1回の発射要求で1発だけ発射するため、撃ったら終了
		return;
	}
}

void BulletManager::Update() {

	for (auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Update();
	}
}

void BulletManager::Draw() const {

	for (const auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Draw();
	}
}
