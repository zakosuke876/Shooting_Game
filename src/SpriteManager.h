#pragma once
#include <array>
#include "Enemy.h"
#include "GameData.h"
#include "AttackPattern.h"
#include "Effect.h"

class SpriteManager {
public:

	SpriteManager();
	~SpriteManager();
	SpriteManager(const SpriteManager&) = delete;
	SpriteManager& operator = (const SpriteManager&) = delete;

	int GetPlayerHandle() const { return playerHandle; }
	int GetPlayerBulletHandle() const { return playerBulletHandle; }
	int GetBossHandle() const { return bossHandle; }
	int GetBgHandle() const { return bgHandle; }

	int GetEnemyHandle(EnemyType type) const { return enemyHandles[static_cast<int>(type)]; }
	int GetEnemyBulletHandle(AttackPattern pattern) const { return enemyBulletHandles[static_cast<int>(pattern)]; }

	int GetThrusterFrameCount() const { return THRUSTER_FRAME_COUNT; }
	int GetThrusterFrameDuration() const { return THRUSTER_FRAME_DURATION; }
	int GetThrusterHandle(int index) const { return thrusterHandles[index]; }

	int GetExplosionFrameCount() const { return EXPLOSION_FRAME_COUNT; }
	int GetExplosionFrameDuration() const { return EXPLOSION_FRAME_DURATION; }
	int GetExplosionHandle(int index) const { return explosionHandles[index]; }

	int GetResultLogoHandle(GameData::GameResult result) const { return resultLogoHandles[static_cast<int>(result)]; }

	int GetHpBarFrameCount() const { return HP_BAR_FRAME_COUNT; }
	int GetHpBarFrameDuration() const { return HP_BAR_FRAME_DURATION; }
	int GetHpBarHandle(int index) const { return hpBarHandles[index]; }
	int GetHpBarGlowCycleCount() const { return HP_BAR_GLOW_CYCLE_COUNT; }
	int GetHpBarFullFrame() const { return HP_BAR_FULL_FRAME; }
	int GetHpBarGlowFrameCount() const { return HP_BAR_GLOW_FRAME_COUNT; }
	int GetHpBarEmptyFrame() const { return HP_BAR_EMPTY_FRAME; }

	// 種類・コマ番号から該当フレームの画像ハンドルを返す
	int GetEffectHandle(Effect::EffectType type, int index) const;

	// 1種類分の再生情報
	// 寿命判定とコマ算出に使う
	struct EffectTiming {
		int frameCount;    // コマ数
		int frameDuration; // 1コマの表示時間
	};

	// 種類ごとのコマ数・表示時間を返す
	// Effectクラスでインスタンス不要で使う。UpdateがSpriteManagerに依存せず寿命計算できる
	static EffectTiming GetEffectTiming(Effect::EffectType type);

private:


	// 敵種別ごとの画像ハンドル。EnemyTypeの値を添え字にする
	std::array<int, static_cast<int>(EnemyType::Count)> enemyHandles{};

	// enemyHandlesと同じ並び(EnemyTypeの宣言順)で対応させる
	static constexpr const char* ENEMY_PATHS[] = { "assets/image/EnemyStraight.png", "assets/image/EnemyChaser.png", "assets/image/EnemyBouncer.png" };

	int playerHandle = -1;
	static constexpr const char* PLAYER_PATH = "assets/image/Player.png";

	int playerBulletHandle = -1;
	static constexpr const char* PLAYER_BULLET_PATH = "assets/image/PlayerBullet.png";

	int bgHandle = -1;
	static constexpr const char* BG_PATH = "assets/image/bg.png";

	// ジェット噴射アニメーションのコマ数
	static constexpr int THRUSTER_FRAME_COUNT = 6;

	// 1コマの表示時間
	static constexpr int THRUSTER_FRAME_DURATION = 6;

	// ジェット噴射の画像ハンドル
	std::array<int, THRUSTER_FRAME_COUNT> thrusterHandles{};

	// コマ順に並べる
	static constexpr const char* THRUSTER_PATHS[] = { "assets/image/Thruster_1.png", "assets/image/Thruster_2.png", "assets/image/Thruster_3.png", "assets/image/Thruster_4.png","assets/image/Thruster_5.png", "assets/image/Thruster_6.png" };

	// 攻撃種別ごとの画像ハンドル。AttackPatternの値を添え字にする
	std::array<int, static_cast<int>(AttackPattern::Count)> enemyBulletHandles{};

	// enemyBulletHandlesと同じ並び(AttackPatternの宣言順)で対応させる
	static constexpr const char* ENEMY_BULLET_PATHS[] = { "assets/image/EnemyBulletStraight.png", "assets/image/EnemyBulletAimed.png", "assets/image/EnemyBulletReflect.png" };

	int bossHandle = -1;
	static constexpr const char* BOSS_PATH = "assets/image/Boss.png";

	// 爆発エフェクトのコマ数
	static constexpr int EXPLOSION_FRAME_COUNT = 12;

	// 1コマの表示時間
	static constexpr int EXPLOSION_FRAME_DURATION = 4;

	// 爆発の画像ハンドル
	std::array<int, EXPLOSION_FRAME_COUNT> explosionHandles{};

	// コマ順に並べる
	static constexpr const char* EXPLOSION_PATHS[] = { "assets/image/Explosion_1.png", "assets/image/Explosion_2.png", "assets/image/Explosion_3.png", "assets/image/Explosion_4.png", "assets/image/Explosion_5.png", "assets/image/Explosion_6.png", "assets/image/Explosion_7.png", "assets/image/Explosion_8.png", "assets/image/Explosion_9.png", "assets/image/Explosion_10.png", "assets/image/Explosion_11.png", "assets/image/Explosion_12.png" };

	// ヒットエフェクトの分割枚数
	static constexpr int HIT_EFFECT_FRAME_COUNT = 5;

	// ヒットエフェクトの画像ハンドル
	std::array<int, HIT_EFFECT_FRAME_COUNT> hitEffectHandles{};

	static constexpr const char* HIT_EFFECT_PATH = "assets/image/hit_spark.png";

	// 1コマの表示時間
	static constexpr int HIT_EFFECT_FRAME_DURATION = 3;

	// 分割(行・列)
	static constexpr int HIT_EFFECT_ROW_SPLIT = 1;
	static constexpr int HIT_EFFECT_COL_SPLIT = 5;

	static constexpr int HIT_EFFECT_WIDTH = 32;
	static constexpr int HIT_EFFECT_HEIGHT = 35;

	// 結果ごとのロゴ画像ハンドル
	std::array<int, static_cast<int>(GameData::GameResult::Count)> resultLogoHandles{};

	// GameResultの宣言順で対応させる
	static constexpr const char* RESULT_LOGO_PATHS[] = { "assets/image/GameClear.png", "assets/image/GameOver.png" };

	// HPバーの分割枚数
	static constexpr int HP_BAR_FRAME_COUNT = 24;

	std::array<int, HP_BAR_FRAME_COUNT> hpBarHandles{};

	static constexpr const char* HP_BAR_PATH = "assets/image/HpBar.png";

	// 1コマの表示時間
	static constexpr int HP_BAR_FRAME_DURATION = 10;

	// 分割(行・列)
	static constexpr int HP_BAR_ROW_SPLIT = 4;
	static constexpr int HP_BAR_COL_SPLIT = 6;

	static constexpr int HP_BAR_WIDTH  = 800;
	static constexpr int HP_BAR_HEIGHT = 160;

	// GLOW一周のステップ数(* DURATIONでフレーム)
	static constexpr int HP_BAR_GLOW_CYCLE_COUNT = 30;

	// HP満タン時はGlowアニメーションのコマ数再生し、以降は満タンコマで停止
	static constexpr int HP_BAR_GLOW_FRAME_COUNT = 5;

	// HPゲージ満タンのコマ番号
	static constexpr int HP_BAR_FULL_FRAME = 5;

	// HPゲージ空のコマ番号
	static constexpr int HP_BAR_EMPTY_FRAME = 20;
};
