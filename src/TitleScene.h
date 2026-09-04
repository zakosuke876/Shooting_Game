#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;
class GameData;

class TitleScene : public SceneBase {
public:

	~TitleScene() override = default;
	Scene Update(const InputManager& inputManager, GameData& gameData) override;
	void Draw(const GameData& gameData) const override;

private:



};
