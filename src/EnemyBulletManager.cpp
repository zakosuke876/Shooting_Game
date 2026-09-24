#include <cmath>
#include "EnemyBulletManager.h"
#include "Random.h"
#include "Dxlib.h"

// 攻撃パターンごとの色。直線 = 黄/エイム = 赤/反射 = 水色。敵本体の色付けでも再利用する
int GetPatternColor(AttackPattern pattern) {

	switch (pattern)
	{
		case AttackPattern::Straight: return GetColor(255, 255, 0);   // 黄
		case AttackPattern::Aimed:    return GetColor(255, 0, 0);     // 赤
		case AttackPattern::Reflect:  return GetColor(0, 200, 255);   // 水色
		default:                      return GetColor(255, 255, 255); // 白
	}
}

// 乱数から攻撃パターンを1つ返す。ボスと敵で共有し、乱数引きと変換を集約
AttackPattern RandomAttackPattern(Random& random) {

	int num = random.GetRandomNum(0, static_cast<int>(AttackPattern::Count) - 1);

	switch (num)
	{
		case 0:  return AttackPattern::Straight;
		case 1:  return AttackPattern::Aimed;
		case 2:  return AttackPattern::Reflect;
		default: return AttackPattern::Straight;
	}
}

void EnemyBulletManager::ShootRequest(float startX, float startY, float startVX, float startVY, EnemyBulletPattern pattern, int reflectCount, AttackPattern startAttackPattern) {

	// 非アクティブな弾を1つ探して発射する。無ければ何もしない
	for (auto& b : bullets)
	{
		if (b.IsActive()) continue;

		b.Shoot(startX, startY, startVX, startVY, pattern, reflectCount, startAttackPattern);

		// 1回の発射要求で1発だけ発射するため、撃ったら終了
		return;
	}
}

void EnemyBulletManager::Update() {

	for (auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Update();
	}
}

void EnemyBulletManager::Draw(const SpriteManager& spriteManager) const {

	for (const auto& b : bullets)
	{
		if (!b.IsActive()) continue;

		b.Draw(spriteManager);
	}
}

// パターンごとに速度ベクトルを決め、最後にShootRequestで1発撃つ。
void EnemyBulletManager::Fire(AttackPattern pattern, float fromX, float fromY, float targetX, float targetY, Random& random) {

	float vX = 0.0f;
	float vY = 0.0f;
	EnemyBulletPattern bulletPattern = EnemyBulletPattern::Straight;
	int reflectCount = 0;

	switch (pattern)
	{
		case AttackPattern::Straight:

			vX = 0.0f;
			vY = SHOT_SPEED;

			break;

		case AttackPattern::Aimed:
		{
			float dx = targetX - fromX;
			float dy = targetY - fromY;

			// 発射元→自機の方向を正規化して速度を掛ける（重なり時は0除算を避け真下へ）
			float distance = std::sqrt(dx * dx + dy * dy);

			if (distance > 0.0f)
			{
				vX = dx / distance * SHOT_SPEED;
				vY = dy / distance * SHOT_SPEED;
			}
			else
			{
				vX = 0.0f;
				vY = SHOT_SPEED;
			}
			break;
		}

		case AttackPattern::Reflect:
		{
			// 横初速を「大きさ + 符号」でランダムにする
			int speedX = random.GetRandomNum(REFLECT_SHOT_SPEED_MIN_X, REFLECT_SHOT_SPEED_MAX_X);
			vX = static_cast<float>(speedX);

			if (random.GetRandomNum(0, 1) == 1) vX = -vX;

			// 下向き速度は固定
			vY = SHOT_SPEED;
			bulletPattern = EnemyBulletPattern::Reflect;
			reflectCount = REFLECT_COUNT;

			break;
		}
	}

	ShootRequest(fromX, fromY, vX, vY, bulletPattern, reflectCount, pattern);
}
