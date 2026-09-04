#include "CollisionSystem.h"
#include "BulletManager.h"
#include "Bullet.h"
#include "EnemyManager.h"
#include "Enemy.h"
#include "Player.h"

int CollisionSystem::Update(BulletManager& bulletManager, EnemyManager& enemyManager, Player& player) {

	// 敵を倒した数を保持するための変数
	int destroyedCount = 0;
	// 弾と敵との当たり判定
	for (auto& b : bulletManager.GetBullets())
	{
		if (!b.IsActive()) continue;

		for (auto& e : enemyManager.GetEnemies())
		{
			if (!e.IsActive()) continue;

			if (IsCircleHit(b.GetX(), b.GetY(), b.GetRadius(), e.GetX(), e.GetY(), e.GetRadius()))
			{
				b.Deactivate();
				e.Deactivate();
				
				// 倒した数を加算
				destroyedCount++;

				// 弾は1体倒したら消える。残りの敵とは判定しない
				break;
			}
		}
	}

	// 自機と敵との当たり判定
	for (auto& e : enemyManager.GetEnemies())
	{
		if (!e.IsActive()) continue;

		if (IsCircleHit(player.GetX(), player.GetY(), player.GetRadius(), e.GetX(), e.GetY(), e.GetRadius()))
		{
			// 敵の攻撃力分ダメージ
			player.TakeDamage(e.GetAttack());
			
			// 触れた敵は消える
			e.Deactivate();
		}
	}

	return destroyedCount;
}

bool CollisionSystem::IsCircleHit(float x1, float y1, float r1, float x2, float y2, float r2) const {

	float dx = x2 - x1;
	float dy = y2 - y1;

	float distanceSq = dx * dx + dy * dy;

	// sqrtは重いので2乗のまま比較して回避する
	float totalRadius = r1 + r2;

	return (distanceSq < totalRadius * totalRadius);
}
