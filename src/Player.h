#pragma once
#include "GameConfig.h"

// 前方宣言
class InputManager;

class Player {
public:

	void Update(const InputManager& inputManager);
	void Draw() const;

	float GetX() const { return x; }
	float GetY() const { return y; }

private:

	// 移動範囲を制限
	void ClampPosition();

	float x = GameConfig::SCREEN_WIDTH / 2.0f;
	float y = GameConfig::SCREEN_HEIGHT / 2.0f;

	static constexpr float SPEED = 5.0f;

	static constexpr float HALF_BODY = 16.0f;
};
