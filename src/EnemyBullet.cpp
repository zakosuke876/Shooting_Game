#include <algorithm>
#include <cmath>
#include "EnemyBullet.h"
#include "SpriteManager.h"
#include "GameConfig.h"
#include "DxLib.h"

// 発射位置・速度・動き方・回数・攻撃種別をセットして起動する
void EnemyBullet::Shoot(float startX, float startY, float startVX, float startVY, EnemyBulletPattern pattern, int startReflectCount, AttackPattern startAttackPattern) {

	// プールの使用されていない弾を、発射位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
	vX = startVX;
	vY = startVY;
	bulletPattern = pattern;
	reflectCount = startReflectCount;
	attackPattern = startAttackPattern;
}

// 動き方で分岐。直進は画面外で消滅、反射は4辺で跳ね返り、回数で消滅する
void EnemyBullet::Update() {

	if (!isActive) return;

	switch (bulletPattern)
	{
		case EnemyBulletPattern::Straight:

			x += vX;
			y += vY;

			// 画面外に出たら非アクティブ化
			if (IsOutOfScreen()) isActive = false;

			break;

		case EnemyBulletPattern::Reflect:

			x += vX;
			y += vY;

			if (x - RADIUS < 0 || x + RADIUS > GameConfig::SCREEN_WIDTH)
			{
				reflectCount--;

				// 反射可能回数が0の場合弾を消す
				if (reflectCount < 0)
				{
					Deactivate();
				}
				vX = -vX;
			}

			if (y - RADIUS < 0 || y + RADIUS > GameConfig::SCREEN_HEIGHT)
			{
				reflectCount--;

				// 反射可能回数が0の場合弾を消す
				if (reflectCount < 0)
				{
					Deactivate();
				}
				vY = -vY;
			}

			// clampで端へのめり込みを防ぐ
			x = std::clamp(x, RADIUS, GameConfig::SCREEN_WIDTH  - RADIUS);
			y = std::clamp(y, RADIUS, GameConfig::SCREEN_HEIGHT - RADIUS);

			break;
	}
}

void EnemyBullet::Draw(const SpriteManager& spriteManager) const {

	if (!isActive) return;

	float angle = atan2f(vX, -vY);

	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, angle, spriteManager.GetEnemyBulletHandle(attackPattern), TRUE);
}

bool EnemyBullet::IsOutOfScreen() const {

	return x < 0 || x > GameConfig::SCREEN_WIDTH ||
		   y < 0 || y > GameConfig::SCREEN_HEIGHT;
}
