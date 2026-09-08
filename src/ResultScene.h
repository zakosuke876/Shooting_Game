#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;

// リザルト画面。今回のスコア・通貨・ハイスコアを表示する
class ResultScene : public SceneBase {
public:

	~ResultScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) override;
	void Draw(const GameData& gameData, const MasterData& masterData) const override;

private:



};
