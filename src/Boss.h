#pragma once
#include "GameConfig.h"

// 前方宣言
class EnemyBulletManager;
class Random;
class SpriteManager;

// ステージ終盤に出現するボス。HP制で、移動しながら攻撃パターンをランダムに撃つ
class Boss {
public:

	void Spawn(float startX, float startY);
	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random);
	
	// ボス本体を描画
	void Draw(const SpriteManager& spriteManager) const;

	// HPゲージを描画
	void DrawHpGauge() const;

	void TakeDamage(int damage);

	bool IsDead() const { return hp <= 0; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetHalfWidth() const { return HALF_WIDTH; }
	float GetHalfHeight() const { return HALF_HEIGHT; }

	float GetHitBoxOffsetY() const { return HITBOX_OFFSET_Y; }

	int GetAttack() const { return ATTACK; }

private:


	void UpdateMovement(Random& random);
	void DrawThruster(const SpriteManager& spriteManager) const;

	// 移動状態
	enum class MoveState {
		Moving,   // 目標へ移動中
		Waiting   // 停止して次の移動を待機中
	};

	// 現在の移動状態
	MoveState moveState = MoveState::Waiting;

	// HPを表すゲージの定数
	static constexpr int HP_GAUGE_X = 130;
	static constexpr int HP_GAUGE_Y = 30;

	// ゲージの横幅
	static constexpr int HP_GAUGE_WIDTH = 1020;

	// ゲージの縦幅
	static constexpr int HP_GAUGE_HEIGHT = 50;

	// 移動できる領域の上限(HPゲージの下端より下に留める)
	static constexpr int MOVE_AREA_TOP = HP_GAUGE_Y + HP_GAUGE_HEIGHT + 20;

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	float vX = 5.0f;
	float vY = 0.0f;

	// 移動先の目標座標
	float targetPosX = 0.0f;
	float targetPosY = 0.0f;

	// 移動速度
	static constexpr float SPEED = 5.0f;

	// 待機時間の計測
	int moveWaitTimer = 0;

	// 到着後に停止する時間（2秒）
	static constexpr int WAIT_DURATION = 60 * 2;

	// 移動できる領域の下限（画面上部1/3に留める）
	static constexpr int MOVE_AREA_BOTTOM = GameConfig::SCREEN_HEIGHT / 2;

	// 最大HP
	static constexpr int MAX_HP = 100;
	int hp = MAX_HP;

	// 自機接触した時に与えるダメージ
	static constexpr int ATTACK = 3;

	// 発射間隔を計測するタイマー
	int shotTimer = 0;

	// 発射間隔
	// 60fps × 3秒 = 発射間隔3秒
	static constexpr int SHOT_INTERVAL = 60 * 3;

	static constexpr float RADIUS = 30.0f;

	// 矩形の当たり判定に使う
	static constexpr float HALF_WIDTH = 55.0f;
	static constexpr float HALF_HEIGHT = 35.0f;

	static constexpr float HITBOX_OFFSET_Y = -20.0f;

	// 噴射アニメの経過フレーム
	int thrusterTimer = 0;

	// 噴射を機体から左右へずらす値
	static constexpr float THRUSTER_OFFSET_X = 13.0f;

	// 噴射を機体から上へずらす値
	static constexpr float THRUSTER_OFFSET_Y = 63.0f;

	// 噴射スプライトの拡大倍率
	static constexpr float THRUSTER_SCALE = 1.2f;
};
