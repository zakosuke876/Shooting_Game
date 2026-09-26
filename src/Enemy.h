#pragma once
#include "EnemyBulletManager.h"
#include "GameConfig.h"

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

// 前方宣言
class SpriteManager;

// 1体の敵。EnemyManagerのプールで管理される
class Enemy {
public:

	void Spawn(float targetX, float targetY, EnemyType type, int level);
	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random);
	void Draw(const SpriteManager& spriteManager) const;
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


	void UpdateMovement(Random& random);
	void DrawThruster(const SpriteManager& spriteManager) const;

	// 移動状態(降下)→徘徊(待機・移動)と遷移する
	enum class MoveState {
		Descending,  // 画面外から着地点まで降下中
		Moving,      // 抽選した目標点へ移動中
		Waiting,     // 停止して次の目標抽選を待機中
	};

	// 現在の移動状態
	MoveState moveState = MoveState::Descending;

	// 敵が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	EnemyStats GetEnemyStats(EnemyType type) const;

	float x = 0.0f;
	float y = 0.0f;

	static constexpr float START_Y = -100.0f;

	float vX = 0.0f;
	float vY = 0.0f;  // 敵は上から下に動くため正で動かす

	// 移動先の目標座標
	float targetPosX = 0.0f;
	float targetPosY = 0.0f;

	// // 待機時間の計測
	int moveWaitTimer = 0;

	// 到着後に停止する時間（5秒）
	static constexpr int WAIT_DURATION = 60 * 2;

	// 移動できる領域の下限（画面上部1/3に留める）
	static constexpr int MOVE_AREA_BOTTOM = GameConfig::SCREEN_HEIGHT / 3;

	// 現在HP(stats.hpは初期値)
	int hp = 0;

	// 1段階強化で上昇するHP量(level * HP_GROW_RATE)
	static constexpr int HP_GROW_RATE = 3;

	// この敵の種別ステータス（Spawnで設定）
	EnemyStats stats{};

	// 種類
	EnemyType enemyType = EnemyType::Straight;

	// 種類から導出した攻撃パターン
	AttackPattern attackPattern = AttackPattern::Straight;

	// false = 死亡
	bool isActive = false;

	static constexpr float RADIUS = 16.0f;

	// 発射間隔を計測するタイマー
	int shotTimer = 0;

	// 噴射アニメの経過フレーム
	int thrusterTimer = 0;

	// この敵の噴射配置
	struct ThrusterLayout {
		int count;     // 噴射口の数
		float offsetX; // 噴射を機体から左右へずらす値
		float offsetY; // 噴射を機体から上へずらす値
	};

	ThrusterLayout thrusterLayout{};

	ThrusterLayout GetThrusterLayout(EnemyType type) const;
};
