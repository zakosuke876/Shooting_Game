#pragma once

// 前方宣言
class BulletManager;
class EnemyManager;
class Player;
class Boss;
class EnemyBulletManager;
class EffectManager;

class CollisionSystem {
public:

	int Update(BulletManager& bulletManager, EnemyManager& enemyManager, Player& player, EffectManager& effectManager);
	void CheckBossCollision(BulletManager& bulletManager, Player& player, Boss& boss);

	// 敵弾と自機の当たり判定
	void CheckEnemyBulletCollision(EnemyBulletManager& enemyBulletManager, Player& player);

private:

	bool IsCircleHit(float x1, float y1, float r1, float x2, float y2, float r2) const;

	bool IsRectCircleHit(float left, float right, float top, float bottom, float x, float y, float radius) const;

	// 弾×敵（撃破スコアを返す）
	int CheckBulletEnemyCollision(BulletManager& bulletManager, EnemyManager& enemyManager, EffectManager& effectManager);

	// 自機×敵（接触ダメージ）
	void CheckPlayerEnemyCollision(Player& player, EnemyManager& enemyManager);
};
