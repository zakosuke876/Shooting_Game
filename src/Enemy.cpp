#include <cmath>
#include "Enemy.h"
#include "GameConfig.h"
#include "Random.h"
#include "SpriteManager.h"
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

// 出現時に種類を適用。位置は目的地を受け取り、画面外から降下で画面内に出現させる
void Enemy::Spawn(float targetX, float targetY, EnemyType type, int level) {

	// プールの使用されていない敵を、出現位置にセットして起動する
	isActive = true;
	x = targetX;

	// 画面上端の外から登場させて降下させる
	y = START_Y;
	targetPosX = targetX;
	targetPosY = targetY;
	moveWaitTimer = WAIT_DURATION;
	enemyType = type;
	attackPattern = TypeToPattern(enemyType);
	bodyColor = GetPatternColor(attackPattern);
	stats = GetEnemyStats(enemyType);
	moveState = MoveState::Descending;

	// レベル分HPを強化
	hp = stats.hp + (level * HP_GROW_RATE);
	vY = stats.speed;
}

// 移動しつつ、一定間隔で自分の種別のパターンを発射する
void Enemy::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random) {

	if (!isActive) return;

	// 降下中は移動のみ。到着したら徘徊へ遷移
	if (moveState == MoveState::Descending)
	{
		y += vY;

		if (y >= targetPosY && moveState == MoveState::Descending)
		{
			y = targetPosY;
			moveState = MoveState::Waiting;
		}
	}
	else
	{
		// 徘徊中だけ移動を進める
		UpdateMovement(random);
	}

	// 降下中は撃たせない。徘徊に入ってから発射する
	if (moveState != MoveState::Descending)
	{
		shotTimer++;

		if (shotTimer >= stats.shotInterval)
		{
			enemyBulletManager.Fire(attackPattern, x, y, playerX, playerY, random);
			shotTimer = 0;
		}
	}
}

// 種別ごとのスプライトを中心原点で描画する
void Enemy::Draw(const SpriteManager& spriteManager) const {

	if (!isActive) return;

	// 種別ごとのスプライトで描画
	DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 1.0, 0.0, spriteManager.GetEnemyHandle(enemyType), TRUE);
}

void Enemy::TakeDamage(int damage) {

	hp -= damage;
}

// 領域内をランダムに移動する（目標点方式）。
void Enemy::UpdateMovement(Random& random) {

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
}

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
