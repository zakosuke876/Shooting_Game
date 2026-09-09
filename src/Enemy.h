#pragma once
#include "EnemyBulletManager.h"

// 敵の種類。攻撃・色・ステータスは種類から導出する。
enum class EnemyType {
	Straight,  // 直線攻撃
	Chaser,    // エイム攻撃
	Bouncer,   // 反射攻撃
	Count      // 末尾
};

// 種別ごとの固定ステータス
struct EnemyStats {
	int hp;           // 最大HP
	int damage;       // 接触した際のダメージ
	int shotInterval; // 発射間隔
	int score;        // 倒したときに加算するスコア
	float speed;      // 移動速度
};

// 種類→攻撃パターンへ変換（撃つ時・色を出す時に使う）
AttackPattern TypeToPattern(EnemyType type);

// 乱数から種類を1つ返す（EnemyManagerがスポーンで使用）
EnemyType RandomEnemyType(Random& random);

// 1体の敵。EnemyManagerのプールで管理される
class Enemy {
public:

	void Spawn(float startX, float startY, EnemyType type);
	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY);
	void Draw() const;
	void TakeDamage(int damage);

	bool IsDead() const { return hp <= 0; }
	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetAttack() const { return stats.damage; }
	int GetScore() const { return stats.score; }
	float GetRadius() const { return RADIUS; }
	void Deactivate() { isActive = false; }

private:

	// 敵が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	EnemyStats GetEnemyStats(EnemyType type);

	float x = 0.0f;
	float y = 0.0f;

	float vX = 0.0f;
	float vY = 0.0f;  // 敵は上から下に動くため正で動かす

	// 現在HP(stats.hpは初期値)
	int hp = 0;

	// この敵の種別ステータス（Spawnで設定）
	EnemyStats stats{};

	// 種類
	EnemyType enemyType = EnemyType::Straight;

	// 種類から導出した攻撃パターン
	AttackPattern attackPattern = AttackPattern::Straight;

	// 種類から導出した本体色
	int bodyColor = 0;

	// false = 死亡
	bool isActive = false;

	static constexpr float RADIUS = 16.0f;

	// 発射間隔を計測するタイマー
	int shotTimer = 0;
};
