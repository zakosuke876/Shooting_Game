#include <algorithm>
#include "CollisionSystem.h"
#include "BulletManager.h"
#include "Bullet.h"
#include "EnemyManager.h"
#include "Enemy.h"
#include "Player.h"
#include "Boss.h"
#include "EnemyBulletManager.h"
#include "EffectManager.h"

// 弾×敵・自機×敵の判定をまとめ、撃破スコアを返す
int CollisionSystem::Update(BulletManager& bulletManager, EnemyManager& enemyManager, Player& player, EffectManager& effectManager) {

	// 弾×敵：撃破スコアを受け取る
	int score = CheckBulletEnemyCollision(bulletManager, enemyManager, effectManager);

	// 自機×敵：接触ダメージ
	CheckPlayerEnemyCollision(player, enemyManager);

	return score;
}

void CollisionSystem::CheckBossCollision(BulletManager& bulletManager, Player& player, Boss& boss) {

	float cx = boss.GetX();
	float cy = boss.GetY() + boss.GetHitBoxOffsetY();

	float left   = cx - boss.GetHalfWidth();
	float right  = cx + boss.GetHalfWidth();
	float top    = cy - boss.GetHalfHeight();
	float bottom = cy + boss.GetHalfHeight();

	// 弾とボスとの当たり判定
	for (auto& b : bulletManager.GetBullets())
	{
		if (!b.IsActive()) continue;

		if (IsRectCircleHit(left, right, top, bottom, b.GetX(), b.GetY(), b.GetRadius()))
		{
			// 貫通は間隔中だけ飛ばす
			if (b.GetType() == PlayerBulletPattern::Penetrate && !b.IsAttackHit()) continue;

			// 弾の攻撃力分ダメージ
			boss.TakeDamage(b.GetAttack());

			// 貫通弾はボスを貫通する(消さない)。通常弾はここで消す
			if (b.GetType() != PlayerBulletPattern::Penetrate)
			{
				b.Deactivate();
			}
			else
			{
				b.ResetAttackTimer();
			}
		}
	}

	// 自機とボスとの当たり判定
	if (IsRectCircleHit(left, right, top, bottom, player.GetX(), player.GetY(), player.GetRadius()))
	{
		// 自機に衝突攻撃力分のダメージ
		player.TakeDamage(boss.GetAttack());
	}
}

// 敵弾×自機。ヒットした弾は消し、自機に弾の攻撃力分ダメージを与える
void CollisionSystem::CheckEnemyBulletCollision(EnemyBulletManager& enemyBulletManager, Player& player) {

	// 敵弾と自機の当たり判定
	for (auto& e : enemyBulletManager.GetBullets())
	{
		if (!e.IsActive()) continue;

		if (IsCircleHit(e.GetX(), e.GetY(), e.GetRadius(), player.GetX(), player.GetY(), player.GetRadius()))
		{
			e.Deactivate();

			// 自機に敵攻撃力分のダメージ
			player.TakeDamage(e.GetAttack());
		}
	}
}

// 弾×敵の判定。被弾でHPを減らし、撃破時のみスコアを加算して合計を返す
int CollisionSystem::CheckBulletEnemyCollision(BulletManager& bulletManager, EnemyManager& enemyManager, EffectManager& effectManager) {

	// このフレームで敵を撃破して得たスコアの合計
	int scoreEarned = 0;

	// 弾と敵との当たり判定
	for (auto& b : bulletManager.GetBullets())
	{
		if (!b.IsActive()) continue;

		// 当てたフレームだけ間隔を始める
		bool hasHit = false;

		for (auto& e : enemyManager.GetEnemies())
		{
			if (!e.IsActive()) continue;

			// 通常弾は消す／貫通弾は消さずタイマーで多段ヒットを防ぐ
			if (IsCircleHit(b.GetX(), b.GetY(), b.GetRadius(), e.GetX(), e.GetY(), e.GetRadius()))
			{
				// 貫通は間隔中だけ飛ばす
				if (b.GetType() == PlayerBulletPattern::Penetrate && !b.IsAttackHit()) continue;

				e.TakeDamage(b.GetAttack());

				// ヒットエフェクトを生成
				effectManager.Spawn(Effect::EffectType::HitSpark, b.GetX(), b.GetY());

				if (e.IsDead())
				{
					e.Deactivate();

					// 撃破位置に爆発を生成
					effectManager.Spawn(Effect::EffectType::Explosion, e.GetX(), e.GetY());

					scoreEarned += e.GetScore();
				}

				// 貫通弾は消さず次の敵へ(1発で複数体に当たる)。通常弾はここで消す
				if (b.GetType() != PlayerBulletPattern::Penetrate)
				{
					// 弾を消す
					b.Deactivate();

					// 1回当たったら終了
					break;
				}
				else
				{
					hasHit = true;
				}
			}
		}

		// 内側ループを抜けて1回だけ 同フレームで重なる複数敵には全部ダメージが入る
		if (b.GetType() == PlayerBulletPattern::Penetrate && hasHit) b.ResetAttackTimer();
	}

	return scoreEarned;
}

// 自機×敵の接触判定。接触した敵は消し、自機に敵の攻撃力分ダメージ
void CollisionSystem::CheckPlayerEnemyCollision(Player& player, EnemyManager& enemyManager) {

	// 自機と敵との当たり判定
	for (auto& e : enemyManager.GetEnemies())
	{
		if (!e.IsActive()) continue;

		if (IsCircleHit(player.GetX(), player.GetY(), player.GetRadius(), e.GetX(), e.GetY(), e.GetRadius()))
		{
			// 敵の攻撃力分ダメージ
			player.TakeDamage(e.GetAttack());
		}
	}
}

bool CollisionSystem::IsCircleHit(float x1, float y1, float r1, float x2, float y2, float r2) const {

	float dx = x2 - x1;
	float dy = y2 - y1;

	float distanceSq = dx * dx + dy * dy;

	// sqrtは重いので2乗のまま比較して回避する
	float totalRadius = r1 + r2;

	return (distanceSq < totalRadius * totalRadius);
}

bool CollisionSystem::IsRectCircleHit(float left, float right, float top, float bottom, float x, float y, float radius) const {

	float closestX = std::clamp(x, left, right);
	float closestY = std::clamp(y, top, bottom);

	float dX = x - closestX;
	float dY = y - closestY;

	return (dX * dX + dY * dY < radius * radius);
}
