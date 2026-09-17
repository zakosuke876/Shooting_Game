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

void GameData::RestoreSaveData(int savedHighScore, int savedCurrency, int savedHpLevel, int savedShotLevel, int savedAttackLevel, bool savedPenetrateUnlocked, bool savedHomingUnlocked) {

	highScore         = savedHighScore;
	currency          = savedCurrency;
	hpLevel           = savedHpLevel;
	shotLevel         = savedShotLevel;
	attackLevel       = savedAttackLevel;
	penetrateUnlocked = savedPenetrateUnlocked;
	homingUnlocked    = savedHomingUnlocked;
}

// 装備中の弾を次の解放済みの種類へ切り替える
void GameData::SetBullet() {

	// 現在の装備を起点にする
	int index = static_cast<int>(attackBullet);

	// 最大で全種類分回す
	for (int i = 0; i < static_cast<int>(CurrentAttackBullet::Count); i++)
	{
		// 次の種類へ(末尾の場合先頭へ)
		index = (index + 1) % static_cast<int>(CurrentAttackBullet::Count);

		CurrentAttackBullet bulletCandidate = static_cast<CurrentAttackBullet>(index);

		// 解放済みだけ採用。未解放は飛ばす
		if (IsBulletUnlocked(bulletCandidate))
		{
			attackBullet = bulletCandidate;

			break;
		}
	}
}

// 指定した弾の種類が解放済みかを返す
bool GameData::IsBulletUnlocked(CurrentAttackBullet bullet) const {

	switch (bullet)
	{
		case CurrentAttackBullet::Straight:  return true;
		case CurrentAttackBullet::Penetrate: return penetrateUnlocked;
		case CurrentAttackBullet::Homing:    return homingUnlocked;
		default:                             return false;
	}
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

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;

	penetrateUnlocked = true;

	return true;
}

bool GameData::BuyHomingUnlock(int cost) {

	// 手持ちの通貨残高が足りなければ失敗
	if (currency < cost) return false;

	currency -= cost;

	homingUnlocked = true;

	return true;
}
