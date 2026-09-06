#pragma once

// シーンを跨いで保持するゲームデータ。永続値はJSONに保存する
class GameData {
public:

	void AddScore(int amount) { score += amount; }
	void ResetScore() { score = 0; }

	// プレイ終了時の精算：ハイスコア更新とスコアの通貨換算
	void SettleScore() {

		if (score > highScore) highScore = score;

		currency += score / SCORE_TO_CURRENCY;
	}

	// セーブデータから永続値を復元する
	void RestoreSaveData(int savedHighScore, int savedCurrency, int savedHpLevel) {

		highScore = savedHighScore;
		currency  = savedCurrency;
		hpLevel   = savedHpLevel;
	}

	// HP強化を購入する。通貨が足りていれば消費してレベルを上げ、成否を返す
	bool BuyHpUpgrade(int cost) {

		// 手持ちの通貨残高が足りなければ失敗
		if (currency < cost) return false;

		currency -= cost;
		hpLevel++;

		return true;
	}

	int GetScore() const { return score; }
	int GetCurrency() const { return currency; }
	int GetHighScore() const { return highScore; }
	int GetHpLevel() const { return hpLevel; }

private:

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
};
