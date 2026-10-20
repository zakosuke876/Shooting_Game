#pragma once

class Entity {
public:

	float GetX() const { return x; }
	float GetY() const { return y; }
	bool IsDead() const { return hp <= 0; }


protected:

	float x = 0.0f;
	float y = 0.0f;

	int hp = 0;
};
