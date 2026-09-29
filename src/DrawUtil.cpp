#include <cstring>
#include <cstdarg>
#include <algorithm>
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

void DrawFormatStringCentered(int y, unsigned int color, const char* format, ...) {

	// 整形結果を入れる固定バッファ
	char buf[256];

	va_list ap;

	// formatの直後から可変長を読み始める
	va_start(ap, format);

	// 書式を走査し可変長を順に埋めてbufへ整形
	vsnprintf(buf, sizeof(buf), format, ap);
	va_end(ap);

	DrawStringCentered(y, buf, color);
}

void DrawGauge(int x, int y, int w, int h, int hp, int maxHp, unsigned int bgColor, unsigned int fgColor) {

	DrawBox(x, y, x + w, y + h, bgColor, TRUE);

	float hpRate = std::clamp(static_cast<float>(hp) / maxHp, 0.0f, 1.0f);
	int gaugeWidth = static_cast<int>(w * hpRate);

	DrawBox(x, y, x + gaugeWidth, y + h, fgColor, TRUE);
}
