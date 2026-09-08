#include <cmath>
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

void EnemyBulletManager::Fire(AttackPattern pattern, float fromX, float fromY, float targetX, float targetY) {

	float vX = 0.0f;
	float vY = 0.0f;

	switch (pattern)
	{
		case AttackPattern::Straight:

			vX = 0.0f;
			vY = SHOT_SPEED;

			break;

		case AttackPattern::Aimed:
		{
			float dx = targetX - fromX;
			float dy = targetY - fromY;

			float distance = std::sqrt(dx * dx + dy * dy);

			if (distance > 0.0f)
			{
				vX = dx / distance * SHOT_SPEED;
				vY = dy / distance * SHOT_SPEED;
			}
			else
			{
				vX = 0.0f;
				vY = SHOT_SPEED;
			}
			break;
		}
	}

	ShootRequest(fromX, fromY, vX, vY);
}
