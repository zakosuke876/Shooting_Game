#pragma once

// シーンを跨いで保持するゲームデータ。永続値はJSONに保存する
class GameData {
public:

	// ゲームの進行方式(ステージ制/エンドレス)
	enum class GameMode {
		Stage,   // ウェーブ制
		Endless, // 自動湧き
	};

	// 現在装備しているプレイヤー弾の種類
	enum class CurrentAttackBullet {
		Straight,  // 直進弾
		Penetrate, // 貫通弾
		Homing,    // 追尾弾
		Count      // 末尾
	};

	// プレイ結果。BattleSceneが記録、ResultSceneが見出しの出し分けに使う
	enum class GameResult {
		Clear,  // ボス撃破
		Over,   // 自機死亡
		Count   // 末尾
	};

	void AddScore(int amount);
	void ResetScore();

	// プレイ終了時の精算：ハイスコア更新とスコアの通貨換算
	void SettleScore();

	// セーブデータから永続値を復元する
	void RestoreSaveData(int savedHighScore, int savedCurrency, int savedHpLevel, int savedShotLevel, int savedAttackLevel, bool savedPenetrateUnlocked, bool savedHomingUnlocked);

	// 装備中の弾を次の解放済みの種類へ切り替える
	void SetBullet();

	// HP強化を購入する。通貨が足りていれば消費してレベルを上げ、成否を返す
	bool BuyHpUpgrade(int cost);

	// ショット強化を購入する。通貨が足りていれば消費してレベルを上げ、成否を返す
	bool BuyShotUpgrade(int cost);

	// 攻撃力強化を購入する。通貨が足りていれば消費してレベルを上げ、成否を返す
	bool BuyAttackUpgrade(int cost);

	// 貫通弾を解放購入する。未所有かつ通貨が足りる時だけ解放し、成否を返す
	bool BuyPenetrateUnlock(int cost);

	// 追尾弾を解放購入する。未所有かつ通貨が足りる時だけ解放し、成否を返す
	bool BuyHomingUnlock(int cost);

	int GetScore() const { return score; }
	int GetCurrency() const { return currency; }
	int GetHighScore() const { return highScore; }
	int GetHpLevel() const { return hpLevel; }
	int GetShotLevel() const { return shotLevel; }
	int GetAttackLevel() const { return attackLevel; }
	bool IsPenetrateUnlocked() const { return penetrateUnlocked; }
	bool IsHomingUnlocked() const { return homingUnlocked; }
	CurrentAttackBullet GetAttackBullet() const { return attackBullet; }
	GameResult GetResult() const { return result; }
	void SetResult(GameResult gameResult) { result = gameResult; }

	// ステージ制の場合はモードと何番目のステージかを同時に設定する
	void SelectStage(int number) { mode = GameMode::Stage; stageNumber = number; }
	
	// エンドレスに設定
	void SelectEndless() { mode = GameMode::Endless; stageNumber = ENDLESSMODE_NUM; }
	GameMode GetMode() const { return mode; }
	int GetStageNumber() const { return stageNumber; }

private:

	// 弾のタイプを保持する(デフォルトは直進弾)
	CurrentAttackBullet attackBullet = CurrentAttackBullet::Straight;

	// 指定した弾が解放済みか
	bool IsBulletUnlocked(CurrentAttackBullet bullet) const;

	// 今回のプレイのスコア（保存しない）
	int score = 0;

	// 強化に使う通貨残高（永続・JSONに保存）
	int currency = 0;

	// 最高記録（永続・JSONに保存）
	int highScore = 0;

	// スコア→通貨への変換レート
	static constexpr int SCORE_TO_CURRENCY = 10;

	// プレイヤーの最大HP設定に使うレベル(永続・JSONに保存)
	int hpLevel = 0;

	// ショットの方向数(同時発射数)を決めるレベル(永続・JSONに保存)
	int shotLevel = 0;

	// 弾の攻撃力を決めるレベル(永続・JSONに保存)
	int attackLevel = 0;

	// 貫通弾が解放済みか(永続・JSONに保存)
	bool penetrateUnlocked = false;

	// 追尾弾が解放済みか(永続・JSONに保存)
	bool homingUnlocked = false;

	// プレイ結果。初期値はOver
	GameResult result = GameResult::Over;

	// ゲームモード。初期値はエンドレスモード
	GameMode mode = GameMode::Endless;
	
	// エンドレス/未選択を表す値(有効なステージ番号は1以上)
	static constexpr int ENDLESSMODE_NUM = -1;

	// 選択中のステージ番号
	int stageNumber = ENDLESSMODE_NUM;
};
