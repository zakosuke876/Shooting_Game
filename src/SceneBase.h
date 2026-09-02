#pragma once
#include "Scene.h"

// 前方宣言
class InputManager;

class SceneBase {
public:

	// 戻り値 = 次のシーン
	virtual Scene Update(const InputManager& inputManager) = 0;
	virtual void Draw() const = 0;
	virtual ~SceneBase() = default;
};
