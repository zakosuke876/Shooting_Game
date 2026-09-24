#include <cmath>
#include "BulletManager.h"
#include "EnemyManager.h"
#include "Boss.h"

// 中央(真上)を基準に、bulletCount 発を左右対称の角度で扇状に発射する。
void BulletManager::ShootRequest(float startX, float startY, int bulletCount, PlayerBulletPattern pattern, int attack) {

	for (int i = 0; i < bulletCount; i++)
	{
		// i番目の弾のずれ角。(count-1)/2 を引くことで中央=0°の左右対称になる
		float offsetDeg = (i - (bulletCount - 1) / 2.0f) * ANGLE_STEP_DEG;
		float rad = offsetDeg * PI / 180.0f;

		// 角度→速度ベクトルへ分解
		float vX = sinf(rad)  * SPEED;
		float vY = -cosf(rad) * SPEED;

		for (auto& b : bullets)
		{
			// 空き弾を1つ探して発射。1発ごとにbreakして次の方向へ
			if (b.IsActive()) continue;

			b.Shoot(startX, startY, vX, vY, pattern, attack);
			break;
		}
	}
}

// 敵情報を受け取り追尾弾へ橋渡しする
void BulletManager::Update(const EnemyManager& enemyManager, const Boss& boss, bool bossActive) {

	for (auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		// 既定は「狙う相手無し」追尾弾のみ近い敵を探して上書き
		float tX = 0.0f;
		float tY = 0.0f;
		float bestSq = DETECT_RANGE * DETECT_RANGE;
		bool hasTarget = false;

		if (b.GetType() == PlayerBulletPattern::Homing)
		{
			// 弾ごとに自分の位置基準で近い敵を問い合わせ
			const Enemy* e = enemyManager.FindNearEnemy(b.GetX(), b.GetY(), DETECT_RANGE);

			if (bossActive)
			{
				float dX = boss.GetX() - b.GetX();
				float dY = boss.GetY() - b.GetY();

				float distanceSq = dX * dX + dY * dY;

				if (distanceSq < bestSq)
				{
					tX = boss.GetX();
					tY = boss.GetY();
					bestSq = distanceSq;
					hasTarget = true;
				}
			}



			if (e != nullptr)
			{
				float dX = e->GetX() - b.GetX();
				float dY = e->GetY() - b.GetY();

				float distanceSq = dX * dX + dY * dY;

				if (distanceSq < bestSq)
				{
					tX = e->GetX();
					tY = e->GetY();
					bestSq = distanceSq;
					hasTarget = true;
				}
			}
		}

		b.Update(tX, tY, hasTarget);
	}
}

void BulletManager::Draw(const SpriteManager& spriteManager) const {

	for (const auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Draw(spriteManager);
	}
}
