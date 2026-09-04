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

	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetRadius() const { return HALF_BODY; }
	bool IsDead() const { return hp <= 0; }
	int GetHp() const { return hp; }

private:

	// 移動範囲を制限
	void ClampPosition();

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	static constexpr int MAX_HP = 3;
	int hp = MAX_HP;

	static constexpr float SPEED = 5.0f;

	// 自機の半径（描画・当たり判定に使用）
	static constexpr float HALF_BODY = 16.0f;
};
