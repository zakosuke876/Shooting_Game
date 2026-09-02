#pragma once
#include "SceneBase.h"

// 前方宣言
class InputManager;

class TitleScene : public SceneBase {
public:

	Scene Update(const InputManager& inputManager) override;
	void Draw() const override;
	~TitleScene() override = default;

private:



};
