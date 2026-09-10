#pragma once
#include "GameConfig.h"

// 前方宣言
class InputManager;

// 自機。WASDで移動し画面内に制限される。HPを持ち0で死亡する
class Player {
public:

	void Update(const InputManager& inputManager);
	void Draw() const;
	void TakeDamage(int damage);

	// 強化レベルに応じて、最大HPを設定し、満タンにする
	void ApplyHpLevel(int level);

	// 強化レベルに応じて、最大発射弾数を設定する
	void ApplyShotLevel(int level);

	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetRadius() const { return HALF_BODY; }
	bool IsDead() const { return hp <= 0; }
	int GetHp() const { return hp; }
	int GetShotCount() const { return shotCount; }

private:

	// 移動範囲を制限
	void ClampPosition();

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	// 強化無しの初期HP
	static constexpr int BASE_HP = 3;

	// 1レベルごとの増加量
	static constexpr int HP_PER_LEVEL = 2;

	int hp = BASE_HP;

	// 強化無しの初期発射数(1発＝直進のみ)
	static constexpr int BASE_SHOT_COUNT = 1;

	// 1レベルごとの増加数。2ずつ増やし方向数を奇数にすることで、左右対称の扇を保てる
	static constexpr int SHOT_COUNT_PER_LEVEL = 2;

	// 現在の同時発射数(方向数)
	int shotCount = BASE_SHOT_COUNT;

	static constexpr float SPEED = 5.0f;

	// 自機の半径（描画・当たり判定に使用）
	static constexpr float HALF_BODY = 16.0f;
};
