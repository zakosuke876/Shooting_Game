#pragma once

// 1体の敵。EnemyManagerのプールで管理される
class Enemy {
public:

	void Spawn(float startX, float startY);
	void Update();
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
};
