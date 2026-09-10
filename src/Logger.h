#pragma once
#include <string>
#include <fstream>

// 簡易ログ
inline void WriteLog(const std::string& message) {

	//	追記モードで開く。開けなければ何もしない
	std::ofstream file("log.txt", std::ios::app);
	if (!file) return;

	file << message << "\n";
}
