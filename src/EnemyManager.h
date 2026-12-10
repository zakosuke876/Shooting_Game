#pragma once
#include <array>
#include "Enemy.h"

// 前方宣言
class Random;
class SpriteManager;

// 敵のオブジェクトプール。起動時に固定数を確保し、一定間隔で出現させる
// 外部からの指定出現も行う
class EnemyManager {
public:

	void Update(EnemyBulletManager& enemyBulletManager, float playerX, float playerY, Random& random, int level, bool bossActive);
	void Draw(const SpriteManager& spriteManager) const;

	// 指定した種類を指定した位置に湧かす
	// level 省略時 = 0(強化無し)。/stay 省略時 = false(徘徊)
	void Spawn(EnemyType type, float x, float y, int level = 0, bool stay = false);

	// アクティブな敵がいるか
	bool HasActiveEnemy() const;

	// 衝突判定用にプール配列を参照で渡す
	auto& GetEnemies() { return enemies; }

	const Enemy* FindNearEnemy(float x, float y, float range) const;

	// 自動出現のON/OFF(ステージ制ではOFF)
	void SetAutoSpawn(bool enabled) { autoSpawn = enabled; }

private:

	void SpawnEnemy(Random& random, int level);

	int GetActiveCount() const;

	// プールの最大同時出現数
	static constexpr int ENEMY_MAX = 30;

	// エンドレスの場合の最大同時出現数
	static constexpr int ENEMY_ENDLESS_MAX = 16;

	std::array<Enemy, ENEMY_MAX> enemies;

	int spawnTimer = 0;

	// 60fpsのため、90 = 1.5秒
	static constexpr int SPAWN_INTERVAL = 90;

	// 1レベル上昇ごとに縮める間隔
	static constexpr int SPAWN_INTERVAL_GROW_RATE = 10;

	// 最短の湧き時間
	static constexpr int SPAWN_INTERVAL_MIN = 40;

	static constexpr int BOSS_SPAWN_LEVEL = 2;

	// 降下時の到着点
	static constexpr float ENTRY_LINE_Y = 100.0f;

	// 敵を時間経過で生成する(エンドレスモード時)
	bool autoSpawn = true;
};
