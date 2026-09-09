#include "Enemy.h"
#include "GameConfig.h"
#include "DxLib.h"

void Enemy::Spawn(float startX, float startY, AttackPattern pattern) {
	
	// プールの使用されていない敵を、出現位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
	attackPattern = pattern;
}

// 移動しつつ、一定間隔で自分の種別のパターンを発射する
void Enemy::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY) {

	if (!isActive) return;

	x += vX;
	y += vY;

	shotTimer++;

	if (shotTimer >= SHOT_INTERVAL)
	{
		enemyBulletManager.Fire(attackPattern, x, y, playerX, playerY);
		shotTimer = 0;
	}

	// 画面外に出たら非アクティブ化
	if (IsOutOfScreen()) isActive = false;
}

// 種別ごとの色で描画（弾と同じGetPatternColorを使い色を揃える）
void Enemy::Draw() const {

	if (!isActive) return;

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), GetPatternColor(attackPattern), TRUE);
}

bool Enemy::IsOutOfScreen() const {

	// 画面下端から出た場合true
	return y > GameConfig::SCREEN_HEIGHT;
}
