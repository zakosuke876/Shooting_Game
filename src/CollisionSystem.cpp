#include "CollisionSystem.h"
#include "BulletManager.h"
#include "Bullet.h"
#include "EnemyManager.h"
#include "Enemy.h"

void CollisionSystem::Update(BulletManager& bulletManager, EnemyManager& enemyManager) {

	for (auto& b : bulletManager.GetBullets())
	{
		if (!b.IsActive()) continue;

		for (auto& e : enemyManager.GetEnemies())
		{
			if (!e.IsActive()) continue;

			if (CheckBulletHit(b, e))
			{
				b.Deactivate();
				e.Deactivate();

				// 弾は1体倒したら消える。残りの敵とは判定しない
				break;
			}
		}
	}
}

bool CollisionSystem::CheckBulletHit(const Bullet& bullet, const Enemy& enemy) const {

	float dx = enemy.GetX() - bullet.GetX();
	float dy = enemy.GetY() - bullet.GetY();

	float distanceSq = dx * dx + dy * dy;

	// sqrtは重いので、距離・半径和も2乗のまま比較して回避する
	float totalRadius = bullet.GetRadius() + enemy.GetRadius();

	return (distanceSq < totalRadius * totalRadius);
}
