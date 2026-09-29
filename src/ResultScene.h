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

// リザルト画面。今回のスコア・通貨・ハイスコアを表示する
class ResultScene : public SceneBase {
public:

	~ResultScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random, SoundManager& soundManager) override;
	void Draw(const GameData& gameData, const MasterData& masterData, const SpriteManager& spriteManager) const override;
	BgmSetting GetBgm() const override;

private:

	// 結果ロゴの表示位置
	static constexpr int RESULT_LOGO_X = 650;
	static constexpr int RESULT_LOGO_Y = 200;

	// 情報行(スコア/ハイスコア/コイン)。BASE_Yを起点にSPACE刻みで並べる
	static constexpr int INFO_BASE_Y = 330;
	static constexpr int INFO_SPACE = 100;
	static constexpr int INFO_FONT_SIZE = 32;

	// 操作ガイドのY座標
	static constexpr int MANUAL_TEXT_Y = 650;

	static constexpr const char* MANUAL_TEXT = "Enter : タイトルへ";

	BackGround backGround;
};
