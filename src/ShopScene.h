#pragma once
#include <iterator>
#include "SceneBase.h"
#include "Background.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;
class SpriteManager;
class SoundManager;

class ShopScene : public SceneBase {
public:

	~ShopScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) override;
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const override;
	BgmSetting GetBgm() const override;

private:

	enum class ShopItem {
		Hp,
		ShotCount,
		Attack,
		Penetrate,
		Homing,
		Equip,
		Count
	};

	enum class UpgradeCategory {
		Level,
		Unlock,
		Equip
	};

	// 1列を表す。参照と個数・見出しを持つ
	struct Column {
		const ShopItem* items; // 列の項目の並び
		int count;             // 項目数
		const char* title;     // 見出し
	};

	// 各列の項目の実体
	static constexpr ShopItem COL0_ITEMS[] = { ShopItem::Hp, ShopItem::ShotCount, ShopItem::Attack };

	static constexpr ShopItem COL1_ITEMS[] = { ShopItem::Penetrate, ShopItem::Homing, ShopItem::Equip };

	// レイアウト表。列数 = 要素数、各列の行数 = count
	static constexpr Column COLUMNS[] = {
		{ COL0_ITEMS, 3, "強化"},
		{ COL1_ITEMS, 3, "解放・装備"},
	};

	void BuySelected(GameData& gameData, const MasterData& masterData);

	void DrawItemRow(ShopItem item, int x, int y, bool selected, const GameData& gameData, const MasterData& masterData) const;

	UpgradeCategory GetCategory(ShopItem item) const;

	void BuyOrEquip(GameData& gameData, const MasterData& masterData);

	const char* BulletName(const GameData& gameData) const;

	ShopItem ItemAt(int col, int row) const;

	int ColCount() const;

	int RowCount(int col) const;

	const char* ColTitle(int col) const;

	const char* Description(ShopItem item) const;

	const char* BulletManual(const GameData& gameData) const;

	// 選択中の行
	int currentRow = 0;

	// 選択中の列
	int currentCol = 0;

	// 左列の基準
	static constexpr int COL_BASE_X = 200;

	// 列の間隔
	static constexpr int COL_WIDTH = 500;

	// セクション見出し
	static constexpr int SECTION_Y = 100;

	// 説明文
	static constexpr int DESC_Y = 600;

	// 弾の特徴を説明する
	static constexpr int BULLET_MANUAL_Y = 650;

	// 各列の項目の起点
	static constexpr int ITEM_BASE_Y = 200;

	// 行間隔
	static constexpr int ITEM_ROW_HEIGHT = 50;

	static constexpr const char* MANUAL_TEXT = "↑↓←→ : 選択    Enter : 決定    Esc : 戻る";

	static constexpr int MANUAL_TEXT_Y = 690;

	static constexpr int COIN_X = 40;

	static constexpr int COIN_Y = 30;

	static constexpr int COIN_FONT_SIZE = 25;

	BackGround backGround;
};

