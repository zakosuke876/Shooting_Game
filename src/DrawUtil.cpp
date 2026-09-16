#include <cstring>
#include <cstdarg>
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
