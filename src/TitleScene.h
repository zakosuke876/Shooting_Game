#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;
class MasterData;
class Random;

class TitleScene : public SceneBase {
public:

	~TitleScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData, const MasterData& masterData, Random& random) override;
	void Draw(const GameData& gameData, const MasterData& masterData) const override;

private:



};
