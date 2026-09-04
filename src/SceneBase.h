#pragma once
#include "Scene.h"

// 前方宣言
class InputManager;
class GameData;

class SceneBase {
public:

	// 戻り値 = 次のシーン
	virtual Scene Update(const InputManager& inputManager, GameData& gameData) = 0;
	virtual void Draw(const GameData& gameData) const = 0;
	virtual ~SceneBase() = default;
};
