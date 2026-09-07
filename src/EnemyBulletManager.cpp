#include "EnemyBulletManager.h"

void EnemyBulletManager::ShootRequest(float startX, float startY, float startVX, float startVY) {

	// 非アクティブな弾を1つ探して発射する。無ければ何もしない
	for (auto& b : bullets)
	{
		if (b.IsActive()) continue;

		b.Shoot(startX, startY, startVX, startVY);

		// 1回の発射要求で1発だけ発射するため、撃ったら終了
		return;
	}
}

void EnemyBulletManager::Update() {

	for (auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Update();
	}
}

void EnemyBulletManager::Draw() const {

	for (const auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Draw();
	}
}
