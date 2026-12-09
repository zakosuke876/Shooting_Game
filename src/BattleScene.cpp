#include "BattleScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "Background.h"
#include "SpriteManager.h"
#include "SoundManager.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

// このcpp内だけで使う変換関数
namespace {
	
	// 装備状態を弾の挙動へ変換する
	PlayerBulletPattern ToBulletPattern(GameData::CurrentAttackBullet bullet) {

		switch (bullet)
		{
			case GameData::CurrentAttackBullet::Straight:  return PlayerBulletPattern::Straight;
			case GameData::CurrentAttackBullet::Penetrate: return PlayerBulletPattern::Penetrate;
			case GameData::CurrentAttackBullet::Homing:    return PlayerBulletPattern::Homing;
			default:                                       return PlayerBulletPattern::Straight;
		}
	}
}

// 受け取ったSoundManagerは自分で持たず、Player・EffectManagerへ注入する
BattleScene::BattleScene(SoundManager& sm)
	: player(sm), effectManager(sm), stageController(enemyManager)
{
}

Scene BattleScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) {

	// プレイ開始時に1度だけ行う初期化（Updateは毎フレーム走るためフラグで1回に限定）
	if (!isInitialized)
	{
		// ゲームモードを取得
		// シーン遷移時にモードを反映
		GameData::GameMode mode = gameData.GetMode();

		// このバトルがステージ制か
		isStageMode = (mode == GameData::GameMode::Stage);
		
		// ステージ制なら時間経過の自動湧きを止める
		enemyManager.SetAutoSpawn(!isStageMode);

		// 選択されたステージ番号をStageControllerに反映
		stageController.SetStageNumber(gameData.GetStageNumber());

		gameData.ResetScore();

		// セーブの強化レベルを自機に反映する(HP・ショット方向数)
		player.ApplyHpLevel(gameData.GetHpLevel());
		player.ApplyShotLevel(gameData.GetShotLevel());
		player.ApplyAttackLevel(gameData.GetAttackLevel());

		// 装備中の弾の種類を変換して自機に反映する
		player.ApplyBulletPattern(ToBulletPattern(gameData.GetAttackBullet()));
		isInitialized = true;
	}

	// 死亡演出中だけ時間を進める
	if (currentPhase == BattlePhase::GameOver || currentPhase == BattlePhase::Clear)
	{
		deathTimer++;
	}

	// ESCでポーズを開閉する
	if (inputManager.IsCancelPressed()) isPaused = !isPaused;

	// ポーズ中はゲーム更新しない
	if (isPaused)
	{
		return UpdatePause(inputManager, soundManager);
	}

	if (currentPhase == BattlePhase::GameOver || currentPhase == BattlePhase::Clear)
	{
		effectManager.Update();
		return JudgeResult(gameData);
	}

	UpdatePhase();

	backGround.Update();

	UpdateEntities(inputManager, random);

	HandleCollisions(gameData);

	return JudgeResult(gameData);
}

// 時間経過でステージ進行を進め、ステージ制のみボス戦へ移行する
void BattleScene::UpdatePhase() {

	if (stageTimer < STAGE_DURATION) stageTimer++;

	// ステージ終了で一度だけボス戦へ移行する
	// 全ウェーブを出し切り、敵を全滅させたらボスへ
	if (isStageMode && currentPhase == BattlePhase::LowEnemy && stageController.IsWaveFinished() && !enemyManager.HasActiveEnemy())
	{
		currentPhase = BattlePhase::Boss;
		boss.Spawn(BOSS_SPAWN_X, BOSS_SPAWN_Y);
	}
}

// ポーズメニューの入力処理をする
Scene BattleScene::UpdatePause(const InputManager& inputManager, SoundManager& soundManager) {

	// カーソル位置を保持
	int cursorIndex = static_cast<int>(pauseMenu);

	if (inputManager.IsPressed(KEY_INPUT_UP))
	{
		pauseMenu = PauseMenu::Close;

		// カーソル位置が変わっていればSEを鳴らす
		// 端では位置が変わらないので、変化した時だけSEを鳴らす
		if (cursorIndex != static_cast<int>(pauseMenu)) soundManager.PlaySe(SoundManager::SeType::Cursor);
	}

	if (inputManager.IsPressed(KEY_INPUT_DOWN))
	{
		pauseMenu = PauseMenu::TitleBack;

		if (cursorIndex != static_cast<int>(pauseMenu)) soundManager.PlaySe(SoundManager::SeType::Cursor);
	}

	if (inputManager.IsDecidePressed())
	{
		soundManager.PlaySe(SoundManager::SeType::Decide);

		// タイトルへ戻るが選択されていれば遷移。それ以外はポーズを解除
		if (pauseMenu == PauseMenu::TitleBack) return Scene::Title;

		isPaused = false;
	}

	return Scene::Battle;
}

// 当たり判定をまとめて処理し、撃破スコアを加算する
void BattleScene::HandleCollisions(GameData& gameData) {

	int score = collisionSystem.Update(bulletManager, enemyManager, player, effectManager);

	// 撃破スコア合計をそのまま加算
	gameData.AddScore(score);

	collisionSystem.CheckEnemyBulletCollision(enemyBulletManager, player);

	// ボス戦の間だけボスの当たり判定を処理する
	if (currentPhase == BattlePhase::Boss) collisionSystem.CheckBossCollision(bulletManager, player, boss);
}

// 全オブジェクト（自機・自機弾・敵・ボス・敵弾・エフェクト）を毎フレーム更新する。
void BattleScene::UpdateEntities(const InputManager& inputManager, Random& random) {

	player.Update(inputManager, bulletManager);

	bulletManager.Update(enemyManager, boss, currentPhase == BattlePhase::Boss);

	// 経過時間からレベルを算出し、EnemyManagerへ渡す
	int level = stageTimer / ENEMY_GROW_INTERVAL;

	// ステージ制のみ敵をウェーブ生成
	// エンドレスは自動湧きになるので呼ばない
	if (isStageMode) stageController.Update();

	enemyManager.Update(enemyBulletManager, player.GetX(), player.GetY(), random, level, currentPhase == BattlePhase::Boss);

	// ボス戦の間だけ更新する。狙い撃ちのため自機座標を渡す
	if (currentPhase == BattlePhase::Boss) boss.Update(enemyBulletManager, player.GetX(), player.GetY(), random);

	enemyBulletManager.Update();

	effectManager.Update();
}

// 勝敗を判定して次のシーンを返す。ボス撃破でクリア、自機死亡でゲームオーバー
// 死亡判定は当たり判定の結果を見るため、Updateの末尾で呼ぶ
Scene BattleScene::JudgeResult(GameData& gameData) {

	// ボス撃破:爆発を出してクリア演出へ移る
	if (boss.IsDead() && currentPhase == BattlePhase::Boss)
	{
		deathTimer = 0;
		currentPhase = BattlePhase::Clear;
		effectManager.Spawn(boss.GetX(), boss.GetY());
		return Scene::Battle;
	}

	// 演出が終わったらリザルトへ遷移
	if (deathTimer >= DEATH_DURATION && currentPhase == BattlePhase::Clear)
	{
		gameData.AddScore(BOSS_CLEAR_BONUS);
		gameData.SettleScore();
		gameData.SetResult(GameData::GameResult::Clear);
		return Scene::Result;
	}

	// 初めて死んだフレーム:爆発をだして死亡演出へ移る
	if (player.IsDead() && currentPhase != BattlePhase::GameOver && currentPhase != BattlePhase::Clear)
	{
		deathTimer = 0;
		currentPhase = BattlePhase::GameOver;
		effectManager.Spawn(player.GetX(), player.GetY());
		return Scene::Battle;
	}

	// 演出が終わったらリザルトへ遷移
	if (deathTimer >= DEATH_DURATION && currentPhase == BattlePhase::GameOver)
	{
		// スコアを通貨に換算し、ハイスコアを更新
		gameData.SettleScore();
		gameData.SetResult(GameData::GameResult::Over);
		return Scene::Result;
	}
	
	return Scene::Battle;
}

void BattleScene::Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const {

	backGround.Draw(spriteManager);

	bulletManager.Draw(spriteManager);

	enemyManager.Draw(spriteManager);

	// ボス戦の間だけ描画する
	if (currentPhase == BattlePhase::Boss) boss.Draw(spriteManager);

	// 死亡演出中は自機を消す
	if (currentPhase != BattlePhase::GameOver) player.Draw(spriteManager);

	enemyBulletManager.Draw(spriteManager);

	effectManager.Draw(spriteManager);

	// 進行度バー描画は雑魚フェーズのみ行う
	if (currentPhase == BattlePhase::LowEnemy) DrawProgressBar();

	DrawFormatString(SCORE_X, SCORE_Y, ColorWhite(), "SCORE:%d", gameData.GetScore());

	// ボスHPゲージはボスフェーズのみ行う
	if (currentPhase == BattlePhase::Boss) boss.DrawHpGauge();

	if (isPaused)
	{
		DrawPause();
	}
}

void BattleScene::DrawPause() const {

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, OVERLAY_ALPHA);

	DrawBox(0, 0, GameConfig::SCREEN_WIDTH, GameConfig::SCREEN_HEIGHT, ColorBlack(), TRUE);

	// ブレンドモードを通常へ戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	SetFontSize(HEADER_FONT_SIZE);

	DrawStringCentered(PAUSE_HEADER_Y, PAUSE_HEADER, ColorRed());

	SetFontSize(MENU_FONT_SIZE);

	// 選択中の項目は色を変えて強調する
	DrawStringCentered(PAUSE_CLOSE_TEXT_Y, PAUSE_CLOSE_TEXT, SelectColor(pauseMenu == PauseMenu::Close));
	DrawStringCentered(PAUSE_TITLE_BACK_TEXT_Y, PAUSE_TITLE_BACK_TEXT, SelectColor(pauseMenu == PauseMenu::TitleBack));

	// フォントサイズを基準へ戻す
	SetFontSize(GameConfig::BASE_FONT_SIZE);

	DrawStringCentered(MANUAL_TEXT_Y, MANUAL_TEXT, ColorWhite());
}

void BattleScene::DrawProgressBar() const {

	// ステージ進行度バー全体の描画
	DrawBox(BAR_X, BAR_TOP, BAR_X + BAR_WIDTH, BAR_BOTTOM, ColorGray(), TRUE);

	// ステージ進行度を、レール上を上昇する正方形マーカーで表示
	float progress = static_cast<float>(stageTimer) / STAGE_DURATION;

	// マーカー上端が動ける範囲
	int moveRange = (BAR_BOTTOM - BAR_TOP) - MARKER_H;

	// progressが上がるほど上端yを小さく＝下から上へ移動
	int markerTop = (BAR_BOTTOM - MARKER_H) - static_cast<int>(moveRange * progress);

	DrawBox(BAR_X, markerTop, BAR_X + BAR_WIDTH, markerTop + MARKER_H, ColorGreen(), TRUE);
}

BgmSetting BattleScene::GetBgm() const {

	return { BgmType::Battle };
}
