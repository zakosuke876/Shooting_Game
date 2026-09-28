#include <algorithm>
#include <cmath>
#include "Boss.h"
#include "EnemyBulletManager.h"
#include "Random.h"
#include "SpriteManager.h"
#include "Color.h"
#include "Dxlib.h"

void Boss::Spawn(float startX, float startY) {

	x = startX;
	y = startY;

	hp = MAX_HP;
}

void Boss::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random) {

	UpdateMovement(random);

	shotTimer++;

	// 噴射アニメのタイマーを進める
	thrusterTimer++;

	// 一定間隔で発射。パターンは乱数で選び、生成はFireに任せる
	if (shotTimer >= SHOT_INTERVAL)
	{
		// 攻撃パターンを乱数で選ぶ（RandomAttackPatternをEnemyと共用）
		AttackPattern pattern = RandomAttackPattern(random);
		enemyBulletManager.Fire(pattern, x, y, playerX, playerY, random);
		shotTimer = 0;
	}
}

// 噴射→機体の順に描画する
void Boss::Draw(const SpriteManager& spriteManager) const {

	DrawThruster(spriteManager);

	// 中心原点でボススプライトを描画
	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, 0.0, spriteManager.GetBossHandle(), TRUE);
}

// 機体の後ろにジェット噴射をループ再生
void Boss::DrawThruster(const SpriteManager& spriteManager) const {

	// タイマーからコマ番号を算出
	int index = (thrusterTimer / spriteManager.GetThrusterFrameDuration()) % spriteManager.GetThrusterFrameCount();

	// 左右2つの噴射口に同じコマを描画
	DrawRotaGraph(static_cast<int>(x - THRUSTER_OFFSET_X), static_cast<int>(y - THRUSTER_OFFSET_Y), THRUSTER_SCALE, DX_PI, spriteManager.GetThrusterHandle(index), TRUE);
	DrawRotaGraph(static_cast<int>(x + THRUSTER_OFFSET_X), static_cast<int>(y - THRUSTER_OFFSET_Y), THRUSTER_SCALE, DX_PI, spriteManager.GetThrusterHandle(index), TRUE);
}

void Boss::DrawGauge() const {

	// HPゲージ全体の描画
	DrawBox(GAUGE_LEFT_X, GAUGE_TOP, GAUGE_LEFT_X + GAUGE_WIDTH, GAUGE_BOTTOM, ColorRed(), TRUE);

	// 残HPの割合。整数除算を避けるためfloatにキャストしてから割る(clampで0～1に収める)
	float progress = std::clamp(static_cast<float> (hp) / MAX_HP, 0.0f, 1.0f);
	int gaugeWidth = static_cast<int>(GAUGE_WIDTH * progress);

	DrawBox(GAUGE_LEFT_X, GAUGE_TOP, GAUGE_LEFT_X + gaugeWidth, GAUGE_BOTTOM, ColorGreen(), TRUE);
}

void Boss::TakeDamage(int damage) {

	hp -= damage;
}

// 領域内をランダムに移動する（目標点方式）。
void Boss::UpdateMovement(Random& random) {

	// 領域内をランダムに移動。Waiting(停止)→目標抽選→Moving(移動)→到着→Waiting を繰り返す
	if (moveState == MoveState::Waiting)
	{
		// 停止中はタイマーを進める
		moveWaitTimer++;

		if (moveWaitTimer >= WAIT_DURATION)
		{
			// 次の目標を1つ抽選して移動へ
			targetPosX = static_cast<float>(random.GetRandomNum(static_cast<int>(RADIUS), GameConfig::SCREEN_WIDTH - static_cast<int>(RADIUS)));
			targetPosY = static_cast<float>(random.GetRandomNum(MOVE_AREA_TOP + static_cast<int>(RADIUS), MOVE_AREA_BOTTOM - static_cast<int>(RADIUS)));
			moveState = MoveState::Moving;
		}
	}
	else
	{
		float dx = targetPosX - x;
		float dy = targetPosY - y;

		float distance = std::sqrt(dx * dx + dy * dy);

		if (distance <= SPEED)
		{
			x = targetPosX;
			y = targetPosY;
			moveState = MoveState::Waiting;
			moveWaitTimer = 0;
		}
		else
		{
			vX = dx / distance * SPEED;
			vY = dy / distance * SPEED;

			x += vX;
			y += vY;
		}
	}
}
