#pragma once
#include "GameConfig.h"

// 前方宣言
class EnemyBulletManager;
class Random;
enum class AttackPattern;

// ステージ終盤に出現するボス。HP制で、移動しながら攻撃パターンをランダムに撃つ
class Boss {
public:

	void Spawn(float startX, float startY);
	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random);
	void Draw() const;
	void TakeDamage(int damage);

	bool IsDead() const { return hp <= 0; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetRadius() const { return RADIUS; }
	int GetAttack() const { return ATTACK; }

private:

	// 乱数で選んだ値(0〜2)を攻撃パターンに変換する
	AttackPattern GetAttackPattern(int num);

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	float vX = 5.0f;
	float vY = 0.0f;

	// 最大HP
	static constexpr int MAX_HP = 10;
	int hp = MAX_HP;

	// 自機接触した時に与えるダメージ
	static constexpr int ATTACK = 3;

	// 発射間隔を計測するタイマー
	int shotTimer = 0;

	// 弾発射までの時間
	// 60fps × 3秒 = 発射間隔3秒
	static constexpr int SHOT_INTERVAL = 60 * 3;

	static constexpr float RADIUS = 30.0f;

	// HPを表すゲージの定数
	static constexpr int GAUGE_LEFT_X = 130;

	// ゲージの横幅
	static constexpr int GAUGE_WIDTH = 1020;

	// ゲージの縦幅
	static constexpr int GAUGE_TOP = 30;
	static constexpr int GAUGE_BOTTOM = 80;
};
