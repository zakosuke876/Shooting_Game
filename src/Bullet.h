#pragma once

// 1発の弾。BulletManagerのプールで生成。再利用される
class Bullet {
public:

	void Shoot(float startX, float startY);
	void Update();
	void Draw() const;

	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetAttack() const { return ATTACK; }
	float GetRadius() const { return RADIUS; }
	void Deactivate() { isActive = false; }

private:

	// 弾が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	float x = 0.0f;
	float y = 0.0f;

	float vX = 0.0f;
	float vY = -8.0f; // DxLibはY軸が下向き。負で上に飛ぶ

	// false = 未使用の弾
	bool isActive = false;

	static constexpr int ATTACK = 1;

	static constexpr float RADIUS = 5.0f;
};

