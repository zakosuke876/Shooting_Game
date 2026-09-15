#pragma once

// 指定yに、現在のフォントで水平中央ぞろえして文字列を描く(サイズは呼び出し側がSetFontSizeで指定)
void DrawStringCentered(int y, const char* str, unsigned int color);
