#include <algorithm>
#include "Boss.h"
#include "EnemyBulletManager.h"
#include "Random.h"
#include "Dxlib.h"

void Boss::Spawn(float startX, float startY) {

	x = startX;
	y = startY;

	hp = MAX_HP;
}

void Boss::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random) {

	x += vX;

	if (x - RADIUS < 0 || x + RADIUS > GameConfig::SCREEN_WIDTH) vX = -vX;

	x = std::clamp(x, RADIUS, GameConfig::SCREEN_WIDTH - RADIUS);

	shotTimer++;

	// 一定間隔で発射。撃ち方はFireに任せ、ボスはパターンと座標を渡すだけ
	if (shotTimer >= SHOT_INTERVAL)
	{
		int num = random.GetRandomNum(0, 2);

		AttackPattern pattern = GetPattern(num);

		enemyBulletManager.Fire(pattern, x, y, playerX, playerY);
		shotTimer = 0;
	}
}

void Boss::Draw() const {

	// HPゲージ全体の描画
	DrawBox(GAUGE_LEFT_X, GAUGE_TOP, GAUGE_LEFT_X + GAUGE_WIDTH, GAUGE_BOTTOM, GetColor(255, 0, 0), TRUE);

	// 残HPの割合。整数除算を避けるためfloatにキャストしてから割る(clampで0～1に収める)
	float progress = std::clamp(static_cast<float> (hp) / MAX_HP, 0.0f, 1.0f);
	int gaugeWidth = static_cast<int>(GAUGE_WIDTH * progress);

	DrawBox(GAUGE_LEFT_X, GAUGE_TOP, GAUGE_LEFT_X + gaugeWidth, GAUGE_BOTTOM, GetColor(0, 255, 0), TRUE);

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), GetColor(255, 0, 0), TRUE);
}

void Boss::TakeDamage(int damage) {

	hp -= damage;
}

AttackPattern Boss::GetPattern(int num) {

	switch (num)
	{	
		case 0:

			return AttackPattern::Straight;

		case 1:

			return AttackPattern::Aimed;

		case 2:

			return AttackPattern::Reflect;

		default:

			return AttackPattern::Straight;
	}
}
