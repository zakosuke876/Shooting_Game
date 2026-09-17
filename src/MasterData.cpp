#include <fstream>
#include "MasterData.h"
#include "json.hpp"
#include "Logger.h"

bool MasterData::Load() {
	
	// マスタが無ければ初回起動とみなす
	std::ifstream file(MASTER_FILE);

	if (!file.is_open())
	{
		WriteLog("MasterData::Load - upgrades.json を開けません");
		return false;
	}

	try
	{
		nlohmann::json j;

		file >> j;

		// HP強化は必須項目。無ければ失敗
		if (!j.contains("hpUpgrade"))
		{
			WriteLog("MasterData::Load - hpUpgrade キーがありません");
			return false;
		}

		// 配列をvectorへ変換
		hpCosts = j["hpUpgrade"]["costs"].get<std::vector<int>>();

		if (j.contains("shotUpgrade"))
		{
			shotCosts = j["shotUpgrade"]["costs"].get<std::vector<int>>();
		}
		else
		{
			WriteLog("MasterData::Load - shotUpgrade なし(ショット強化なしで続行)");
		}

		if (j.contains("attackUpgrade"))
		{
			attackCosts = j["attackUpgrade"]["costs"].get <std::vector<int>>();
		}
		else
		{
			WriteLog("MasterData::Load - attackUpgrade なし(攻撃力強化なしで続行)");
		}

		if (j.contains("penetrateUnlock"))
		{
			penetrateCost = j["penetrateUnlock"]["cost"].get<int>();
		}
		else
		{
			WriteLog("MasterData::Load - penetrateUnlock なし(貫通アンロックなしで続行)");
		}

		if (j.contains("homingUnlock"))
		{
			homingCost = j["homingUnlock"]["cost"].get<int>();
		}
		else
		{
			WriteLog("MasterData::Load - homingUnlock なし(追尾アンロックなしで続行)");
		}

		return true;
	}
	catch (const nlohmann::json::exception& e)
	{
		WriteLog(std::string("MasterData::Load - JSON例外: ") + e.what());
		// 破損・キー欠損の場合
		return false;
	}
}
