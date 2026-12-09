#pragma once
#include "SceneBase.h"
#include "Player.h"
#include "BulletManager.h"
#include "EnemyManager.h"
#include "CollisionSystem.h"
#include "Boss.h"
#include "EnemyBulletManager.h"
#include "Background.h"
#include "EffectManager.h"
#include "StageController.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;
class SpriteManager;
class SoundManager;

// 戦闘シーン。プレイ中の各要素を統括し、進行とスコアを管理する
class BattleScene : public SceneBase {
public:

	BattleScene(SoundManager& sm);
	~BattleScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) override;
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const override;
	BgmSetting GetBgm() const override;

private:

	// 戦闘の進行状態
	// 敵の出現制御やボス出現の分岐を切り替える
	enum class BattlePhase {
		LowEnemy, // 雑魚と戦闘するフェーズ
		Boss,     // 雑魚を止め、ボスと戦闘するフェーズ
		Clear,    // ボス撃破でクリア
		GameOver  // 自機HP0でゲームオーバー
	};

	// フェーズ進行（タイマー加算・ボス戦移行）
	void UpdatePhase();

	// 全オブジェクトを更新する（当たり判定・勝敗は含まない）
	void UpdateEntities(const InputManager& inputManager, Random& random);

	// 勝敗を判定し次のシーンを返す（当たり判定の後に呼ぶ）
	Scene JudgeResult(GameData& gameData);

	// 当たり判定を処理し撃破スコアを加算する
	void HandleCollisions(GameData& gameData);

	// ステージ進行度バーを描画
	void DrawProgressBar() const;

	// 敵を倒した際に加算するスコア
	static constexpr int SCORE_PER_ENEMY = 10;

	// ボスを倒した(クリアした)際に加算するスコア
	static constexpr int BOSS_CLEAR_BONUS = 100;

	static constexpr int SCORE_X = 10;
	static constexpr int SCORE_Y = 30;

	// 初期化処理をしたかどうか
	bool isInitialized = false;

	// プレイヤーが死亡してからの時間を計測する
	int deathTimer = 0;

	// 死亡演出の長さ
	static constexpr int DEATH_DURATION = 80;

	// ステージの進行度を表すのに使う
	int stageTimer = 0;

	// 現在の戦闘フェーズ(初期はLowEnemy)
	BattlePhase currentPhase = BattlePhase::LowEnemy;

	// ボス出現までの時間
	// 60fps ボスまで90秒
	static constexpr int STAGE_DURATION = 60 * 90;

	// ボスの出現位置
	static constexpr int BOSS_SPAWN_X = GameConfig::SCREEN_WIDTH / 2;
	static constexpr int BOSS_SPAWN_Y = 150;

	// 20秒ごとに敵を強くする
	static constexpr int ENEMY_GROW_INTERVAL = 60 * 20;

	// 進行度を表すバーの定数
	// 描画X座標
	static constexpr int BAR_X = 1200;

	// バーの横幅
	static constexpr int BAR_WIDTH = 20;

	// マーカーを正方形にするため、横幅と同値
	static constexpr int MARKER_H = BAR_WIDTH;

	// バーの縦幅
	static constexpr int BAR_TOP = 120;
	static constexpr int BAR_BOTTOM = 600;

	// ポーズ中かどうか
	bool isPaused = false;

	// ポーズメニューの選択肢
	enum class PauseMenu {
		Close,     // 再開(ポーズを閉じる)
		TitleBack  // タイトルへ戻る
	};

	// 現在選んでいる選択肢
	PauseMenu pauseMenu = PauseMenu::Close;

	Scene UpdatePause(const InputManager& inputManager, SoundManager& soundManager);
	void DrawPause() const;

	static constexpr const char* PAUSE_HEADER          = "PAUSE";
	static constexpr const char* PAUSE_CLOSE_TEXT      = "閉じる";
	static constexpr const char* PAUSE_TITLE_BACK_TEXT = "タイトルへ戻る";

	static constexpr const int PAUSE_HEADER_Y = 100;
	static constexpr const int PAUSE_CLOSE_TEXT_Y = 450;
	static constexpr const int PAUSE_TITLE_BACK_TEXT_Y = 550;

	static constexpr const char* MANUAL_TEXT = "↑↓ : 選択    Enter : 決定    Esc : 再開";

	static constexpr int MANUAL_TEXT_Y = 690;

	// 不透明度。ポーズの下のゲーム画面を薄暗くする
	static constexpr int OVERLAY_ALPHA = 160;

	static constexpr int HEADER_FONT_SIZE = 32;
	static constexpr const int MENU_FONT_SIZE = 20;

	// 現在のモードがステージ制かを判別するフラグ
	bool isStageMode = false;

	Player player;
	BulletManager bulletManager;
	EnemyManager enemyManager;
	CollisionSystem collisionSystem;
	Boss boss;
	EnemyBulletManager enemyBulletManager;
	BackGround backGround;
	EffectManager effectManager;

	// EnemyManagerに注入するためEnemyManagerより後に宣言する
	StageController stageController;
};
