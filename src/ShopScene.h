#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;

class ShopScene : public SceneBase {
public:

	~ShopScene() override = default;
	Scene Update(const InputManager& inputManager) override;
	void Draw() const override;

private:


};
