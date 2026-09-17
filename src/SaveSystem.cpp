#include <fstream>
#include "SaveSystem.h"
#include "GameData.h"
#include "json.hpp"

// GameDataの永続値をJSONファイルへ保存する
bool SaveSystem::Save(const GameData& gameData) {
	
	// 保存する永続の値をJSONに詰める
	nlohmann::json j;
	j["currency"]          = gameData.GetCurrency();
	j["highScore"]         = gameData.GetHighScore();
	j["hpLevel"]           = gameData.GetHpLevel();
	j["shotLevel"]         = gameData.GetShotLevel();
	j["attackLevel"]       = gameData.GetAttackLevel();
	j["penetrateUnlocked"] = gameData.IsPenetrateUnlocked();
	j["homingUnlocked"]    = gameData.IsHomingUnlocked();

	// 書き込みモードで開く(既存ファイルは上書き)
	std::ofstream file(SAVE_FILE);

	// 開けなければ失敗
	if (!file) return false;

	// ファイルへ書き込む
	file << j.dump(4);

	return true;
}

// セーブファイルを読み込みGameDataへ復元する（無い/壊れ/欠損時は初期値）
bool SaveSystem::Load(GameData& gameData) {

	// ファイルが無ければ初回起動とみなす(GameDataは初期値)
	std::ifstream file(SAVE_FILE);

	if (!file.is_open()) return false;

	try
	{
		nlohmann::json j;

		file >> j;

		// キーが存在すればその値、無ければ規定値0(古い/不完全なセーブでも既存分は生かす)
		int highScore          = j.value("highScore", 0);
		int currency           = j.value("currency", 0);
		int hpLevel            = j.value("hpLevel", 0);
		int shotLevel          = j.value("shotLevel", 0);
		int attackLevel        = j.value("attackLevel", 0);
		bool penetrateUnlocked = j.value("penetrateUnlocked", false);
		bool homingUnlocked    = j.value("homingUnlocked", false);
		gameData.RestoreSaveData(highScore, currency, hpLevel, shotLevel, attackLevel, penetrateUnlocked, homingUnlocked);

		return true;
	}
	catch (const nlohmann::json::exception&)
	{
		// ファイル破損時は初期値で継続する
		return false;
	}
}
