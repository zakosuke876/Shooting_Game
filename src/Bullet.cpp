#include "Bullet.h"
#include "GameConfig.h"
#include "DxLib.h"

// プールの空き弾を、発射位置と向き(速度)にセットして起動する
void Bullet::Shoot(float startX, float startY, float startVX, float startVY, PlayerBulletPattern pattern, int startAttack) {

	// プールの使用されていない弾を、発射位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
	vX = startVX;
	vY = startVY;

	// 再利用の弾も即ヒット可能で開始
	lastHitTimer = NEXT_HIT_TIME;
	bulletPattern = pattern;
	attack = startAttack;
}

void Bullet::Update() {

	if (!isActive) return;

	if (lastHitTimer < NEXT_HIT_TIME) lastHitTimer++;

	x += vX;
	y += vY;

	// 画面外に出たら非アクティブ化
	if (IsOutOfScreen()) isActive = false;
}

void Bullet::Draw() const {

	if (!isActive) return;

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), GetColor(255, 255, 255), TRUE);
}

bool Bullet::IsOutOfScreen() const {

	return x < 0 || x > GameConfig::SCREEN_WIDTH ||
		   y < 0 || y > GameConfig::SCREEN_HEIGHT;
}
