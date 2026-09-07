#pragma once

// 前方宣言
class BulletManager;
class EnemyManager;
class Player;
class Boss;
class EnemyBulletManager;

class CollisionSystem {
public:

	int Update(BulletManager& bulletManager, EnemyManager& enemyManager, Player& player);
	void CheckBossCollision(BulletManager& bulletManager, Player& player, Boss& boss);
	void CheckEnemyBulletCollision(EnemyBulletManager& enemyBulletManager, Player& player);

private:

	bool IsCircleHit(float x1, float y1, float r1, float x2, float y2, float r2) const;
};
