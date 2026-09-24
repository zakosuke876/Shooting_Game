#include <cmath>
#include <algorithm>
#include "Bullet.h"
#include "SpriteManager.h"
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

void Bullet::Update(float targetX, float targetY, bool hasTarget) {

	if (!isActive) return;

	if (lastHitTimer < NEXT_HIT_TIME) lastHitTimer++;

	// 追尾：目標へ「毎フレーム少しずつ」向きを寄せる
	if (bulletPattern == PlayerBulletPattern::Homing && hasTarget)
	{
		// 目標への向き / 今の進行の向き
		float targetAngle  = atan2f(targetY - y, targetX - x);
		float currentAngle = atan2f(vY, vX);

		// 回すべき角度差。[-π,π]に正規化して近い方へ回す
		float diff = targetAngle - currentAngle;

		if (diff > PI)
		{
			diff -= 2.0f * PI;
		}
		else if (diff < -PI)
		{
			diff += 2.0f * PI;
		}

		// 1フレームの旋回量を上限で制限 = 弧を描いて追尾
		float maxTurnRad = MAX_TURN_DEG * PI / 180.0f;
		diff = std::clamp(diff, -maxTurnRad, maxTurnRad);

		// 回した新しい向きへ。速さは保ち向きだけ変更
		float newAngle = currentAngle + diff;
		float speed = sqrtf(vX * vX + vY * vY);
		vX = cosf(newAngle) * speed;
		vY = sinf(newAngle) * speed;
	}

	x += vX;
	y += vY;

	// 画面外に出たら非アクティブ化
	if (IsOutOfScreen()) isActive = false;
}

void Bullet::Draw(const SpriteManager& spriteManager) const {

	if (!isActive) return;

	// 速度ベクトルから進行方向の角度を求める
	float angle = atan2f(vX, -vY);

	// 中心原点でスプライトを描画
	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, angle, spriteManager.GetPlayerBulletHandle(), TRUE);
}

bool Bullet::IsOutOfScreen() const {

	return x < 0 || x > GameConfig::SCREEN_WIDTH ||
		   y < 0 || y > GameConfig::SCREEN_HEIGHT;
}
