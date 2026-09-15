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
	void Shoot(float startX, float startY, float startVX, float startVY, PlayerBulletPattern pattern, int startAttack);
	void Update();
	void Draw() const;

	bool IsActive() const { return isActive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetAttack() const { return attack; }
	float GetRadius() const { return RADIUS; }
	void Deactivate() { isActive = false; }

	// この弾の挙動を返す(CollisionSystemが貫通判定に使う)
	PlayerBulletPattern GetType() const { return bulletPattern; }

	// 今ダメージを与えて良いか
	bool IsAttackHit() const { return lastHitTimer >= NEXT_HIT_TIME; }

	void ResetAttackTimer() { lastHitTimer = 0; }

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

	// この弾のダメージ。Shootで設定される(攻撃力強化が反映される)
	int attack = 0;

	// 弾が最後に当たった瞬間からの時間経過を計測する
	// (発射直後から当てられるようにNEXT_HIT_TIMEで開始)
	int lastHitTimer = NEXT_HIT_TIME;

	// 再度攻撃が当たるまでの時間(10フレーム)
	static constexpr int NEXT_HIT_TIME = 10;

	static constexpr float RADIUS = 5.0f;
};

