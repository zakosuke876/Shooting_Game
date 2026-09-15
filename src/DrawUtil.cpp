#include <cstring>
#include "DrawUtil.h"
#include "GameConfig.h"
#include "Dxlib.h"

void DrawStringCentered(int y, const char* str, unsigned int color) {

	int len = static_cast<int>(strlen(str));

	// 現在のフォントサイズでの描画幅を測る
	int w   = GetDrawStringWidth(str, len);
	int x = (GameConfig::SCREEN_WIDTH - w) / 2;

	DrawString(x, y, str, color);
}
