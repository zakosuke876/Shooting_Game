#include "SceneManager.h"
#include "InputManager.h"
#include "DxLib.h"

void SceneManager::Update(const InputManager& inputManager) {

	switch (currentScene)
	{
		case Scene::Title:
			
			// スペースキーを押すと次のシーンへ移動
			if (inputManager.IsPressed(KEY_INPUT_SPACE)) SceneChange(Scene::Battle);

			break;

		case Scene::Battle:

			if (inputManager.IsPressed(KEY_INPUT_SPACE)) SceneChange(Scene::Result);

			break;

		case Scene::Result:

			if (inputManager.IsPressed(KEY_INPUT_SPACE)) SceneChange(Scene::Shop);

			break;

		case Scene::Shop:

		    if (inputManager.IsPressed(KEY_INPUT_SPACE)) SceneChange(Scene::Title);


			break;
	}

	if (inputManager.IsPressed(KEY_INPUT_ESCAPE)) SceneChange(Scene::Title);
}

void SceneManager::Draw() const {

	switch (currentScene)
	{
		// 現在のシーン名を描画
		case Scene::Title:

			DrawFormatString(100, 100, GetColor(255, 255, 255), "Title");

			break;

		case Scene::Battle:

			DrawFormatString(100, 100, GetColor(255, 255, 255), "Battle");

			break;

		case Scene::Result:

			DrawFormatString(100, 100, GetColor(255, 255, 255), "Result");

			break;

		case Scene::Shop:

			DrawFormatString(100, 100, GetColor(255, 255, 255), "Shop");

		break;
	}
}

void SceneManager::SceneChange(Scene nextScene) {

	// 他のシーンへ遷移
	currentScene = nextScene;
}
