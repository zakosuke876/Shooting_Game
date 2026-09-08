#include "Bullet.h"
#include "GameConfig.h"
#include "DxLib.h"

void Bullet::Shoot(float startX, float startY) {

	// プールの使用されていない弾を、発射位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
}

void Bullet::Update() {

	if (!isActive) return;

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
