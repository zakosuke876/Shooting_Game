#include <algorithm>
#include "ShopScene.h"
#include "InputManager.h"
#include "GameData.h"
#include "MasterData.h"
#include "DrawUtil.h"
#include "Color.h"
#include "DxLib.h"

// ショップ操作：↑↓で項目選択、Enterで購入、SPACEでタイトルへ戻る
Scene ShopScene::Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) {

	// ↑↓行移動 / ←→列移動
	if (inputManager.IsPressed(KEY_INPUT_UP))
	{
		currentRow--;
	}

	if (inputManager.IsPressed(KEY_INPUT_DOWN))
	{
		currentRow++;
	}

	if (inputManager.IsPressed(KEY_INPUT_LEFT))
	{
		currentCol--;
		currentCol = std::clamp(currentCol, 0, ColCount() - 1);
	}

	if (inputManager.IsPressed(KEY_INPUT_RIGHT))
	{
		currentCol++;
		currentCol = std::clamp(currentCol, 0, ColCount() - 1);
	}

	// 上下のはみだしと、短い列へ移った際のはみだしもまとめてクランプする
	currentRow = std::clamp(currentRow, 0, RowCount(currentCol) - 1);

	// Enterキーで選択中の項目を購入
	if (inputManager.IsPressed(KEY_INPUT_RETURN)) BuyOrEquip(gameData, masterData);

	// Spaceでタイトルへ
	if (inputManager.IsPressed(KEY_INPUT_SPACE)) return Scene::Title;
	return Scene::Shop;
}

// 選択中の項目を、種類ごとに振り分けて購入する（最大レベル未満の時のみ）
void ShopScene::BuySelected(GameData& gameData, const MasterData& masterData) {

	switch (ItemAt(currentCol, currentRow))
	{
		case ShopItem::Hp:
		{
			int hpLevel = gameData.GetHpLevel();

			// 最大レベル未満の時だけ購入
			if (!masterData.IsHpMaxed(hpLevel))
			{
				gameData.BuyHpUpgrade(masterData.GetHpCost(hpLevel));
			}

			break;
		}

		case ShopItem::ShotCount:
		{
			int shotLevel = gameData.GetShotLevel();

			// 最大レベル未満の時だけ購入
			if (!masterData.IsShotMaxed(shotLevel))
			{
				gameData.BuyShotUpgrade(masterData.GetShotCost(shotLevel));
			}

			break;
		}

		case ShopItem::Attack:
		{
			int attackLevel = gameData.GetAttackLevel();

			// 最大レベル未満の時だけ購入
			if (!masterData.IsAttackMaxed(attackLevel))
			{
				gameData.BuyAttackUpgrade(masterData.GetAttackCost(attackLevel));
			}

			break;
		}

		case ShopItem::Penetrate:
		{
			// 解放済みでない時だけ購入
			if (!gameData.IsPenetrateUnlocked())
			{
				gameData.BuyPenetrateUnlock(masterData.GetPenetrateCost());
			}
	
			break;
		}
	
		default:
	
			break;
	}
}

void ShopScene::Draw(const GameData& gameData, const MasterData& masterData) const {

	DrawFormatString(600, 350, GetColor(255, 255, 255), "COIN: %d", gameData.GetCurrency());

	// 外 = 列、内 = 行。列ごとに見出しを描き、各セルを配置。選択中(col/row一致)だけ強調色にする
	for (int col = 0; col < ColCount(); col++)
	{
		int colX = COL_BASE_X + (col * COL_WIDTH);

		DrawString(colX, SECTION_Y, ColTitle(col), ColorWhite());

		for (int row = 0; row < RowCount(col); row++)
		{
			DrawItemRow(ItemAt(col, row), colX, ITEM_BASE_Y + (row * ITEM_ROW_HEIGHT), col == currentCol && row == currentRow, gameData, masterData);
		}
	}
}

void ShopScene::DrawItemRow(ShopItem item, int x, int y, bool selected, const GameData& gameData, const MasterData& masterData) const {

	const char* name = "";
	int level = 0;
	bool maxed = false;
	int cost = 0;
	bool unlocked = false;

	switch (item)
	{
		case ShopScene::ShopItem::Hp:

			name = "HP";
			level = gameData.GetHpLevel();
			maxed = masterData.IsHpMaxed(level);
			if (!maxed) cost = masterData.GetHpCost(level);

			break;


		case ShopScene::ShopItem::ShotCount:

			name = "SHOT";
			level = gameData.GetShotLevel();
			maxed = masterData.IsShotMaxed(level);
			if (!maxed) cost = masterData.GetShotCost(level);

			break;

		case ShopScene::ShopItem::Attack:

			name = "ATTACK";
			level = gameData.GetAttackLevel();
			maxed = masterData.IsAttackMaxed(level);
			if (!maxed) cost = masterData.GetAttackCost(level);

			break;

		case ShopScene::ShopItem::Penetrate:

			name = "PENETRATE";
			unlocked = gameData.IsPenetrateUnlocked();
			cost = masterData.GetPenetrateCost();

			break;

		case ShopScene::ShopItem::Equip:

			name = "BULLET";

			break;

		default:

			break;
	}

	UpgradeCategory category = GetCategory(item);

	int color = SelectColor(selected);

	// カテゴリで表示を出し分け
	switch (category)
	{
		case UpgradeCategory::Level:
		{
			if (maxed)
			{
				DrawFormatString(x, y, color, "%s Lv:%d MAX", name, level);
			}
			else
			{
				DrawFormatString(x, y, color, "%s Lv:%d (cost %d)", name, level, cost);
			}

			break;
		}

		case UpgradeCategory::Unlock:
		{
			if (unlocked)
			{
				DrawFormatString(x, y, color, "%s UNLOCKED", name);
			}
			else
			{
				DrawFormatString(x, y, color, "%s (cost %d)", name, cost);
			}

			break;
		}

		case UpgradeCategory::Equip:

			DrawFormatString(x, y, color, "%s: %s", name, BulletName(gameData));
	}	
}

// 各項目が「レベル型か解放(アンロック)型か」を返す。
ShopScene::UpgradeCategory ShopScene::GetCategory(ShopItem item) const {

	switch (item)
	{
		case ShopItem::Hp:        return UpgradeCategory::Level;
		case ShopItem::ShotCount: return UpgradeCategory::Level;
		case ShopItem::Attack:    return UpgradeCategory::Level;
		case ShopItem::Penetrate: return UpgradeCategory::Unlock;
		case ShopItem::Equip:     return UpgradeCategory::Equip;
		default: return UpgradeCategory::Level;
	}
}

void ShopScene::BuyOrEquip(GameData& gameData, const MasterData& masterData) {

	UpgradeCategory category = GetCategory(ItemAt(currentCol, currentRow));

	switch (category)
	{
		case UpgradeCategory::Level:

			BuySelected(gameData, masterData);

			break;


		case UpgradeCategory::Unlock:
			
			BuySelected(gameData, masterData);

			break;


		case UpgradeCategory::Equip:

			gameData.SetBullet();

			break;
	}
}

const char* ShopScene::BulletName(const GameData& gameData) const {

	auto bullet = gameData.GetAttackBullet();

	switch (bullet)
	{
		case GameData::CurrentAttackBullet::Straight:  return "STRAIGHT";
		case GameData::CurrentAttackBullet::Penetrate: return "PENETRATE";
		default:                                       return "";
	}
}

ShopScene::ShopItem ShopScene::ItemAt(int col, int row) const {

	return COLUMNS[col].items[row];
}

int ShopScene::ColCount() const {

	return static_cast<int>(std::size(COLUMNS));
}

int ShopScene::RowCount(int col) const {

	return COLUMNS[col].count;
}

const char* ShopScene::ColTitle(int col) const {

	return COLUMNS[col].title;	
}
