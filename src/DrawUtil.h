#pragma once

// 指定yに、現在のフォントで水平中央ぞろえして文字列を描く(サイズは呼び出し側がSetFontSizeで指定)
void DrawStringCentered(int y, const char* str, unsigned int color);

// 書式付き文字列を中央ぞろえで描く
void DrawFormatStringCentered(int y, unsigned int color, const char* format, ...);

void DrawGauge(int x, int y, int w, int h, int hp, int maxHp, unsigned int bgColor, unsigned int fgColor);
