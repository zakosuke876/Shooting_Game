#pragma once
#include <vector>

// upgrades.jsonから読み込む強化のマスタデータ（コスト等）。読み取り専用
class MasterData {
public:

	bool Load();

	// 指定レベルのHP強化コストを返す。範囲外は-1
	int GetHpCost(int level) const {

		if (level < 0 || level >= static_cast<int>(hpCosts.size())) return -1;

		return hpCosts[level];
	}

	// これ以上HP強化できないか(コスト表の段数を越えたか)
	bool IsHpMaxed(int level) const {

		return level >= static_cast<int>(hpCosts.size());
	}

	// 指定レベルのショット強化コストを返す。範囲外は-1
	int GetShotCost(int level) const {

		if (level < 0 || level >= static_cast<int>(shotCosts.size())) return -1;

		return shotCosts[level];
	}

	// これ以上ショット強化できないか(コスト表の段数を越えたか)
	bool IsShotMaxed(int level) const {

		return level >= static_cast<int>(shotCosts.size());
	}

private:

	// レベル別のHP強化コスト表（upgrades.jsonから読み込む）
	std::vector<int> hpCosts;

	// レベル別のショット強化コスト表（upgrades.jsonから読み込む）
	std::vector<int> shotCosts;

	static constexpr const char* MASTER_FILE = "upgrades.json";
};
