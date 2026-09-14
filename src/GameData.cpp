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

void GameData::RestoreSaveData(int savedHighScore, int savedCurrency, int savedHpLevel, int savedShotLevel, int savedAttackLevel, bool savedPenetrateUnlocked) {

	highScore = savedHighScore;
	currency  = savedCurrency;
	hpLevel   = savedHpLevel;
	shotLevel = savedShotLevel;
	attackLevel = savedAttackLevel;
	penetrateUnlocked = savedPenetrateUnlocked;
}

bool GameData::BuyHpUpgrade(int cost) {

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;
	hpLevel++;

	return true;
}

bool GameData::BuyShotUpgrade(int cost) {

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;
	shotLevel++;

	return true;
}

bool GameData::BuyAttackUpgrade(int cost) {

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;
	attackLevel++;

	return true;
}

bool GameData::BuyPenetrateUnlock(int cost) {

	// 通貨不足、または既に解放済みなら失敗
	if (currency < cost || IsPenetrateUnlocked()) return false;

	currency -= cost;

	penetrateUnlocked = true;

	return true;
}
