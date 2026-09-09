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
void Enemy::Spawn(float startX, float startY, EnemyType type) {
	
	// プールの使用されていない敵を、出現位置にセットして起動する
	isActive = true;
	x = startX;
	y = startY;
	enemyType = type;
	attackPattern = TypeToPattern(enemyType);
	bodyColor = GetPatternColor(attackPattern);
	stats = GetEnemyStats(enemyType);
	hp = stats.hp;
	vY = stats.speed;
}

// 移動しつつ、一定間隔で自分の種別のパターンを発射する
void Enemy::Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY) {

	if (!isActive) return;

	x += vX;
	y += vY;

	shotTimer++;

	if (shotTimer >= stats.shotInterval)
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

	DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(RADIUS), bodyColor, TRUE);
}

void Enemy::TakeDamage(int damage) {

	hp -= damage;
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
		case EnemyType::Straight: return EnemyStats{ 3, 1, 60, 100, 3.0f };
		case EnemyType::Chaser:   return EnemyStats{ 2, 1, 70, 200, 5.0f };
		case EnemyType::Bouncer:  return EnemyStats{ 4, 1, 90, 300, 4.0f };
		default:                  return EnemyStats{ 3, 1, 60, 100, 3.0f };
	}
}
