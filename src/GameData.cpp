#include "GameData.h"

void GameData::AddScore(int amount) {

	score += amount;
}

void GameData::ResetScore() {

	score = 0;
}

void GameData::SettleScore() {

	if (score > highScore) highScore = score;

	currency += score / SCORE_TO_CURRENCY;
}

void GameData::RestoreSaveData(int savedHighScore, int savedCurrency, int savedHpLevel) {

	highScore = savedHighScore;
	currency = savedCurrency;
	hpLevel = savedHpLevel;
}

bool GameData::BuyHpUpgrade(int cost) {

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;
	hpLevel++;

	return true;
}
