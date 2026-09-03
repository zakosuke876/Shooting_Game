#pragma once

// 前方宣言
class BulletManager;
class Bullet;
class EnemyManager;
class Enemy;

class CollisionSystem {
public:

	void Update(BulletManager& bulletManager, EnemyManager& enemyManager);

private:

	bool CheckBulletHit(const Bullet& bullet, const Enemy& enemy) const;
};
