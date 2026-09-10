#pragma once


// プレイヤー弾の挙動(種類)。Straight＝通常、Penetrate＝敵に当たっても消えず貫通
enum class PlayerBulletPattern {
	Straight,  // 直線
	Penetrate  // 敵に当たっても貫通する
};

// 1発の弾。BulletManagerのプールで生成。再利用される
class Bullet {
public:

	// 発射位置・向き(速度)・挙動を指定して弾を起動する。プールから再利用される
	void Shoot(float startX, float startY, float startVX, float startVY, PlayerBulletPattern pattern);
	void Update();
	void Draw() const;

	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetAttack() const { return ATTACK; }
	float GetRadius() const { return RADIUS; }
	void Deactivate() { isActive = false; }

	// この弾の挙動を返す(CollisionSystemが貫通判定に使う)
	PlayerBulletPattern GetType() const { return bulletPattern; }

private:

	// 弾が画面外に出たかどうかを判定する
	bool IsOutOfScreen() const;

	float x = 0.0f;
	float y = 0.0f;

	float vX = 0.0f;
	float vY = 0.0f;

	// false = 未使用の弾
	bool isActive = false;

	// この弾の挙動
	PlayerBulletPattern bulletPattern = PlayerBulletPattern::Straight;

	static constexpr int ATTACK = 1;

	static constexpr float RADIUS = 5.0f;
};

