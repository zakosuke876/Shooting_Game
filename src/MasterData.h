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

	// 指定レベルの攻撃力強化コストを返す。範囲外は-1
	int GetAttackCost(int level) const {

		if (level < 0 || level >= static_cast<int>(attackCosts.size())) return -1;

		return attackCosts[level];
	}

	// これ以上攻撃力強化できないか(コスト表の段数を越えたか)
	bool IsAttackMaxed(int level) const {

		return level >= static_cast<int>(attackCosts.size());
	}

	// 貫通弾アンロックのコストを返す(アンロックは単価1つ・レベル表ではない)
	int GetPenetrateCost() const { return penetrateCost; }

	// 追尾弾アンロックのコストを返す(アンロックは単価1つ・レベル表ではない)
	int GetHomingCost() const { return homingCost; }

private:

	// レベル別のHP強化コスト表（upgrades.jsonから読み込む）
	std::vector<int> hpCosts;

	// レベル別のショット強化コスト表（upgrades.jsonから読み込む）
	std::vector<int> shotCosts;

	// レベル別の攻撃力強化コスト表（upgrades.jsonから読み込む）
	std::vector<int> attackCosts;

	// 貫通弾アンロックのコスト(upgrades.jsonから読み込む)
	int penetrateCost = 0;

	// 追尾弾アンロックのコスト(upgrades.jsonから読み込む)
	int homingCost = 0;

	static constexpr const char* MASTER_FILE = "upgrades.json";
};
