#pragma once

// シーンを跨いで保持するゲームデータ
class GameData {
public:

	void AddScore(int amount) { score += amount; }
	void ResetScore() { score = 0; }

	// プレイ終了時の精算：ハイスコア更新とスコアの通貨換算
	void SettleScore() {

		if (score > highScore) highScore = score;

		currency += score / SCORE_TO_CURRENCY;
	}

	int GetScore() const { return score; }
	int GetCurrency() const { return currency; }
	int GetHighScore() const { return highScore; }

private:

	int score = 0;

	// 強化に使う通貨残高
	int currency = 0;
	int highScore = 0;

	static constexpr int SCORE_TO_CURRENCY = 10;
};
