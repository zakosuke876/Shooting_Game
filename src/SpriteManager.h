#pragma once
#include <array>
#include "Enemy.h"
#include "AttackPattern.h"

class SpriteManager {
public:

	SpriteManager();
	~SpriteManager();
	SpriteManager(const SpriteManager&) = delete;
	SpriteManager& operator = (const SpriteManager&) = delete;

	int GetPlayerHandle() const { return playerHandle; }
	int GetPlayerBulletHandle() const { return playerBulletHandle; }
	int GetBossHandle() const { return bossHandle; }

	int GetEnemyHandle(EnemyType type) const { return enemyHandles[static_cast<int>(type)]; }
	int GetEnemyBulletHandle(AttackPattern pattern) const { return enemyBulletHandles[static_cast<int>(pattern)]; }

private:

	// 敵種別ごとの画像ハンドル。EnemyTypeの値を添え字にする
	std::array<int, static_cast<int>(EnemyType::Count)> enemyHandles{};

	// enemyHandlesと同じ並び(EnemyTypeの宣言順)で対応させる
	static constexpr const char* ENEMY_PATHS[] = { "assets/EnemyStraight.png", "assets/EnemyChaser.png", "assets/EnemyBouncer.png" };

	int playerHandle = -1;
	static constexpr const char* PLAYER_PATH = "assets/Player.png";

	int playerBulletHandle = -1;
	static constexpr const char* PLAYER_BULLET_PATH = "assets/PlayerBullet.png";

	// 攻撃種別ごとの画像ハンドル。AttackPatternの値を添え字にする
	std::array<int, static_cast<int>(AttackPattern::Count)> enemyBulletHandles{};

	// enemyBulletHandlesと同じ並び(AttackPatternの宣言順)で対応させる
	static constexpr const char* ENEMY_BULLET_PATHS[] = { "assets/EnemyBulletStraight.png", "assets/EnemyBulletAimed.png", "assets/EnemyBulletReflect.png" };

	int bossHandle = -1;
	static constexpr const char* BOSS_PATH = "assets/Boss.png";
};
