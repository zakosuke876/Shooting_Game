#include <cmath>
#include "EnemyBulletManager.h"

void EnemyBulletManager::ShootRequest(float startX, float startY, float startVX, float startVY, BulletPattern pattern, int reflectCount) {

	// 非アクティブな弾を1つ探して発射する。無ければ何もしない
	for (auto& b : bullets)
	{
		if (b.IsActive()) continue;

		b.Shoot(startX, startY, startVX, startVY, pattern, reflectCount);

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

// パターンごとに速度ベクトルを決め、最後にShootRequestで1発撃つ。
void EnemyBulletManager::Fire(AttackPattern pattern, float fromX, float fromY, float targetX, float targetY) {

	float vX = 0.0f;
	float vY = 0.0f;
	BulletPattern bulletPattern = BulletPattern::Straight;
	int reflectCount = 0;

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

			// 発射元→自機の方向を正規化して速度を掛ける（重なり時は0除算を避け真下へ）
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

		case AttackPattern::Reflect:

			// 反射は真下に飛ぶと左右移動が起きないため必ず斜め移動させる
			vX = REFLECT_SHOT_SPEED_X;
			vY = SHOT_SPEED;
			bulletPattern = BulletPattern::Reflect;
			reflectCount = REFLECT_COUNT;

			break;
	}

	ShootRequest(fromX, fromY, vX, vY, bulletPattern, reflectCount);
}
