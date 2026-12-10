#pragma once
#include "SceneBase.h"
#include "Background.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;
class SpriteManager;
class SoundManager;

// メニューでモードを選び、GameDataに書き込んで遷移先を返す
class TitleScene : public SceneBase {
public:

	~TitleScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) override;
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const override;
	BgmSetting GetBgm() const override;

private:

	void DrawMenuRow(int num, int y, bool selected) const;

	// タイトルのメニュー項目
	enum class MenuButton {
		Stage1,
		Stage2,
		Endless,
		Shop,
		Exit,
		Count // 末尾(項目数)
	};

	// 選択中のメニュー項目
	int currentIndex = 0;

	static constexpr const char* TITLE_LABEL = "EVOLVE SHOOTING";

	static constexpr int TITLE_LABEL_Y = 150;

	static constexpr int TITLE_LABEL_FONT_SIZE = 40;

	static constexpr int MENU_BUTTON_Y = 300;

	static constexpr int MENU_SPACE = 80;

	static constexpr int MENU_FONT_SIZE = 32;

	static constexpr const char* MANUAL_TEXT = "↑↓ : 選択    Enter : 決定";

	static constexpr int MANUAL_TEXT_Y = 690;

	BackGround backGround;
};
