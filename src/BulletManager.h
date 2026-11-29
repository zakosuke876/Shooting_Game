#pragma once
#include <array>
#include "Bullet.h"

// 前方宣言
class EnemyManager;
class Boss;
class SpriteManager;

// 弾のオブジェクトプール。起動時に固定数を確保し、生存フラグで使いまわす。
// 実行中に生成/破棄しないため処理が軽く、安定する
class BulletManager {
public:

	// 発射位置から bulletCount 発を扇状に撃つ(方向数は呼び出し側が指定)
	void ShootRequest(float startX, float startY, int bulletCount, PlayerBulletPattern pattern, int attack);
	void Update(const EnemyManager& enemyManager, const Boss& boss, bool bossActive);
	void Draw(const SpriteManager& spriteManager) const;

	// 衝突判定用にプール配列を参照で渡す
	auto& GetBullets() { return bullets; }

private:

	// プールの最大同時弾数
	static constexpr int BULLET_MAX = 64;

	// 最大数ぶんを最初に用意して使い回す
	std::array<Bullet, BULLET_MAX> bullets;

	// 隣り合う弾の角度差(度)
	static constexpr float ANGLE_STEP_DEG = 30.0f;

	// 弾速
	static constexpr float SPEED = 20.0f;

	// 度→ラジアン変換に使う
	static constexpr float PI = 3.14159265f;

	// 追尾弾が敵を捕捉する半径
	static constexpr float DETECT_RANGE = 250.0f;
};
