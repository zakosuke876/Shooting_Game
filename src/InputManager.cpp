#include <cstring>
#include "InputManager.h"
#include "DxLib.h"

void InputManager::Update() {

	// 前フレームの状態をコピー
	memcpy(prevKey, currentKey, sizeof(currentKey));

	// 今のフレームの状態で上書き
	GetHitKeyStateAll(currentKey);
}

bool InputManager::IsDown(int keyCode) const {

	// キー入力範囲外の場合処理しない
	if (keyCode < 0 || keyCode >= KEY_COUNT) return false;

	// 特定のキーが押されている場合
	return currentKey[keyCode] != 0;
}

bool InputManager::IsPressed(int keyCode) const {

	// キー入力範囲外の場合処理しない
	if (keyCode < 0 || keyCode >= KEY_COUNT) return false;

	// 今押されていて、かつ前フレーム押されていない場合
	if (currentKey[keyCode] && !prevKey[keyCode]) return true;

	return false;
}

bool InputManager::IsDecidePressed() const {

	return IsPressed(KEY_INPUT_RETURN);
}

bool InputManager::IsCancelPressed() const {

	return IsPressed(KEY_INPUT_ESCAPE);
}
