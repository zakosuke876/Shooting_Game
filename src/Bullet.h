#pragma once

// 1発の弾。BulletManagerのプールで生成。再利用される
class Bullet {
public:

	// 発射位置と向き(速度ベクトル)を指定して弾を起動する。プールから再利用される
	void Shoot(float startX, float startY, float startVX, float startVY);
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
	float vY = 0.0f;

	// false = 未使用の弾
	bool isActive = false;

	static constexpr int ATTACK = 1;

	static constexpr float RADIUS = 5.0f;
};

