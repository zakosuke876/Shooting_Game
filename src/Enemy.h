#pragma once
#include "EnemyBulletManager.h"

// 1体の敵。EnemyManagerのプールで管理される
class Enemy {
public:

	void Spawn(float startX, float startY, AttackPattern pattern);
	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY);
	void Draw() const;
	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetRadius() const { return RADIUS; }
	int GetAttack() const { return ATTACK; }
	void Deactivate() { isActive = false; }

private:

	// 敵が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	float x = 0.0f;
	float y = 0.0f;

	float vX = 0.0f;
	float vY = 3.0f;  // 敵は上から下に動くため正で動かす

	// false = 死亡
	bool isActive = false;

	// 自機に接触した時に与えるダメージ
	static constexpr int ATTACK = 1;

	static constexpr float RADIUS = 16.0f;

	// この敵の攻撃パターン。攻撃と本体色を決める
	AttackPattern attackPattern = AttackPattern::Straight;

	// 発射間隔を計測するタイマー
	int shotTimer = 0;

	// 発射間隔
	// 60fps × 2秒 = 発射間隔2秒
	static constexpr int SHOT_INTERVAL = 60 * 2;
};
