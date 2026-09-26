#include "Color.h"
#include "DxLib.h"

unsigned int SelectColor(bool selected) {

	return selected ? ColorYellow() : ColorWhite();
}

// GetColorはDxLib初期化後でないと正しくないため、定数でなく使用時に呼ぶ関数にする
unsigned int ColorWhite() {

	return GetColor(255, 255, 255);
}

unsigned int ColorYellow() {

	return GetColor(255, 255, 0);
}

unsigned int ColorRed() {

	return GetColor(255, 0, 0);
}

unsigned int ColorBlack() {

	return GetColor(0, 0, 0);
}

unsigned int ColorGray() {

	return GetColor(50, 50, 50);
}

unsigned int ColorGreen() {

	return GetColor(0, 255, 0);
}
