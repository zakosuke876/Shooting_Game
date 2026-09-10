#include <fstream>
#include "MasterData.h"
#include "json.hpp"

bool MasterData::Load() {
	
	// マスタが無ければ初回起動とみなす
	std::ifstream file(MASTER_FILE);

	if (!file.is_open()) return false;

	try
	{
		nlohmann::json j;

		file >> j;

		// HP強化は必須項目。無ければ失敗
		if (!j.contains("hpUpgrade")) return false;

		// 配列をvectorへ変換
		hpCosts = j["hpUpgrade"]["costs"].get<std::vector<int>>();

		if (j.contains("shotUpgrade"))
		{
			shotCosts = j["shotUpgrade"]["costs"].get<std::vector<int>>();
		}

		return true;
	}
	catch (const nlohmann::json::exception&)
	{
		// 破損・キー欠損の場合
		return false;
	}
}
