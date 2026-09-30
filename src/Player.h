#pragma once
#include "Bullet.h"
#include "GameConfig.h"

// 前方宣言
class InputManager;
class BulletManager;
class SpriteManager;
class SoundManager;

// 自機。WASDで移動し画面内に制限される。HPを持ち0で死亡する
class Player {
public:

	Player(SoundManager& sm);

	// 毎フレーム更新：移動と発射を行う
	void Update(const InputManager& inputManager, BulletManager& bulletManager);
	void Draw(const SpriteManager& spriteManager) const;
	void TakeDamage(int damage);

	// 強化レベルに応じて、最大HPを設定し、満タンにする
	void ApplyHpLevel(int level);

	// 強化レベルに応じて、最大発射弾数を設定する
	void ApplyShotLevel(int level);

	// 強化レベルに応じて、攻撃力を設定する
	void ApplyAttackLevel(int level);

	void ApplyBulletPattern(PlayerBulletPattern pattern);


	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetRadius() const { return HALF_BODY; }
	bool IsDead() const { return hp <= 0; }
	int GetHp() const { return hp; }
	int GetShotCount() const { return shotCount; }
	int GetAttackPower() const { return attack; }
	
private:

	SoundManager& soundManager;

	// 移動範囲を制限
	void ClampPosition();

	// 撃てる間隔なら、現在の方向数で弾を撃ちタイマーをリセットする
	void Fire(BulletManager& bulletManager);

	// 撃てるか。経過が発射間隔に達したか
	bool CanFire() const { return shotTimer >= SHOT_INTERVAL; }

	// 発射後にタイマーを0へ戻し、次の間隔まで撃てなくする
	void ResetTimer() { shotTimer = 0; }

	// 無敵中か
	bool IsInvincible() const { return invincibleTimer > 0; }

	void DrawThruster(const SpriteManager& spriteManager) const;

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	// 強化無しの初期HP
	static constexpr int BASE_HP = 3;
	int maxHp = 0;

	static constexpr int HP_GAUGE_X = 100;
	static constexpr int HP_GAUGE_Y = 680;

	// HPゲージの横幅
	static constexpr int HP_GAUGE_WIDTH = 150;

	// HPゲージの高さ
	static constexpr int HP_GAUGE_HEIGHT = 20;

	static constexpr int LABEL_MARGIN_X = 70;
	static constexpr int LABEL_OFFSET_Y = 3;

	static constexpr const char* HP_GAUGE_LABEL = "ENERGY";

	// 1レベルごとの増加量
	static constexpr int HP_PER_LEVEL = 2;

	int hp = BASE_HP;

	// 前回発射からの経過フレーム。SHOT_INTERVALに達すると撃てる
	int shotTimer = 0;

	// 発射間隔(フレーム)。小さいほど連射が速い(60 / 10 ＝ 約10発/秒)
	static constexpr int SHOT_INTERVAL = 60 / 10;

	// 強化無しの初期発射数(1発＝直進のみ)
	static constexpr int BASE_SHOT_COUNT = 1;

	// 1レベルごとの増加数。2ずつ増やし方向数を奇数にすることで、左右対称の扇を保てる
	static constexpr int SHOT_COUNT_PER_LEVEL = 2;

	// 現在の同時発射数(方向数)
	int shotCount = BASE_SHOT_COUNT;

	// 装備中の弾の挙動。発射時にShootRequestへ渡す
	PlayerBulletPattern currentPattern = PlayerBulletPattern::Straight;

	// 強化無しの初期攻撃力
	static constexpr int BASE_ATTACK = 1;

	// 1レベルごとの増加量
	static constexpr int ATTACK_PER_LEVEL = 1;

	// 現在の攻撃力。ApplyAttackLevelで強化レベルから決まる
	int attack = BASE_ATTACK;

	static constexpr float SPEED = 5.0f;

	// 自機の半径（描画・当たり判定に使用）
	static constexpr float HALF_BODY = 16.0f;

	// 無敵の残りフレーム(0で通常・ > 0 で無敵)
	int invincibleTimer = 0;

	// 被弾後の無敵時間(フレーム)。90フレーム = 1.5秒
	static constexpr int INVINCIBLE_TIME = 90;

	// 無敵中の点滅間隔(フレーム)
	static constexpr int BLINK_TIME = 10;

	// 噴射アニメの経過フレーム
	int thrusterTimer = 0;

	// 噴射を機体から左右へずらす値
	static constexpr float THRUSTER_OFFSET_X = 13.0f;

	// 噴射を機体から下へずらす値
	static constexpr float THRUSTER_OFFSET_Y = 42.0f;
};
