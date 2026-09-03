#include "Enemy.h"
#include "GameConfig.h"
#include "DxLib.h"

void Enemy::Spawn(float startX, float startY) {
	
	isActive = true;
	x = startX;
	y = startY;
}

void Enemy::Update() {

	if (!isActive) return;

	x += vX;
	y += vY;

	if (IsOutOfScreen()) isActive = false;
}

void Enemy::Draw() const {

	if (!isActive) return;

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), GetColor(0, 255, 0), TRUE);
}

bool Enemy::IsOutOfScreen() const {

	// 画面下端から出た場合true
	return y > GameConfig::SCREEN_HEIGHT;
}
