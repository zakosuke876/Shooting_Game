#include <cmath>
#include "Enemy.h"
#include "GameConfig.h"
#include "Random.h"
#include "DxLib.h"

AttackPattern TypeToPattern(EnemyType type) {

	switch (type)
	{
		case EnemyType::Straight: return AttackPattern::Straight; // 直進弾
		case EnemyType::Chaser:   return AttackPattern::Aimed;    // 自機狙い弾
		case EnemyType::Bouncer:  return AttackPattern::Reflect;  // 反射弾
		default:                  return AttackPattern::Straight;
	}
}

EnemyType RandomEnemyType(Random& random) {

	int num = random.GetRandomNum(0, static_cast<int>(EnemyType::Count) - 1);
	
	switch (num)
	{
		case 0:  return EnemyType::Straight;
		case 1:  return EnemyType::Chaser;
		case 2:  return EnemyType::Bouncer;
		default: return EnemyType::Straight;
	}
}

// 出現時に種類を適用。攻撃パターン・色は不変なのでここで1回だけ導出して保持する
/*void Enemy::Spawn(float startX, float startY, EnemyType type) {
	
	// プールの使用されていない敵を、出現位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
	moveWaitTimer = WAIT_DURATION;
	enemyType = type;
	attackPattern = TypeToPattern(enemyType);
	bodyColor = GetPatternColor(attackPattern);
	stats = GetEnemyStats(enemyType);
	hp = stats.hp;
	vY = stats.speed;
}*/

// 出現時に種類を適用。攻撃パターン・色は不変なのでここで1回だけ導出して保持する
void Enemy::Spawn(float targetX, float targetY, EnemyType type) {

	// プールの使用されていない敵を、出現位置にセットして起動する
	isActive = true;
	x = targetX;
	y = START_Y;
	targetPosX = targetX;
	targetPosY = targetY;
	moveWaitTimer = WAIT_DURATION;
	enemyType = type;
	attackPattern = TypeToPattern(enemyType);
	bodyColor = GetPatternColor(attackPattern);
	stats = GetEnemyStats(enemyType);
	moveState = MoveState::Moving;
	hp = stats.hp;
	vY = stats.speed;
}

// 移動しつつ、一定間隔で自分の種別のパターンを発射する
void Enemy::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random) {

	if (!isActive) return;

	if (moveState == MoveState::Moving) y += vY;

	if (y >= targetPosY && moveState == MoveState::Moving)
	{
		y = targetPosY;
		moveState = MoveState::Arrived;
	}

	if (moveState == MoveState::Arrived)
	{
		shotTimer++;

		if (shotTimer >= stats.shotInterval)
		{
			enemyBulletManager.Fire(attackPattern, x, y, playerX, playerY, random);
			shotTimer = 0;
		}
	}
}

// 種別ごとの色で描画（弾と同じGetPatternColorを使い色を揃える）
void Enemy::Draw() const {

	if (!isActive) return;

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), bodyColor, TRUE);
}

void Enemy::TakeDamage(int damage) {

	hp -= damage;
}

// 領域内をランダムに移動する（目標点方式）。
/*void Enemy::UpdateMovement(Random& random) {

	// 領域内をランダムに移動。Waiting(停止)→目標抽選→Moving(移動)→到着→Waiting を繰り返す
	if (moveState == MoveState::Waiting)
	{
		// 停止中はタイマーを進める
		moveWaitTimer++;

		if (moveWaitTimer >= WAIT_DURATION)
		{
			// 次の目標を1つ抽選して移動へ
			targetPosX = static_cast<float>(random.GetRandomNum(static_cast<int>(RADIUS), GameConfig::SCREEN_WIDTH - static_cast<int>(RADIUS)));
			targetPosY = static_cast<float>(random.GetRandomNum(static_cast<int>(RADIUS), MOVE_AREA_BOTTOM));
			moveState = MoveState::Moving;
		}
	}
	else
	{
		float dx = targetPosX - x;
		float dy = targetPosY - y;

		float distance = std::sqrt(dx * dx + dy * dy);

		// 1歩で届く距離になったら目標へ移動させて停止（行き過ぎ防止）
		if (distance <= stats.speed)
		{
			// 目標地点へ移動させる
			x = targetPosX;
			y = targetPosY;
			moveState = MoveState::Waiting;
			moveWaitTimer = 0;
		}
		else
		{
			vX = dx / distance * stats.speed;
			vY = dy / distance * stats.speed;

			x += vX;
			y += vY;
		}
	}
}*/

bool Enemy::IsOutOfScreen() const {

	// 画面下端から出た場合true
	return y > GameConfig::SCREEN_HEIGHT;
}

// 種類→ステータスの対応表。
EnemyStats Enemy::GetEnemyStats(EnemyType type) {

	switch (type)
	{
		// EnemyStats{ hp, damage, shotInterval, score, speed }
		case EnemyType::Straight: return EnemyStats{ 10, 1, 60, 100, 3.0f };
		case EnemyType::Chaser:   return EnemyStats{ 15, 1, 70, 200, 5.0f };
		case EnemyType::Bouncer:  return EnemyStats{ 15, 1, 90, 300, 4.0f };
		default:                  return EnemyStats{ 3, 1, 60, 100, 3.0f };
	}
}
