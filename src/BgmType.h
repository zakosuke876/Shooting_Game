#pragma once

enum class BgmType {
	Title,
	Battle,
	Result,
	Shop,
	Count, // トラック数(配列サイズ用)
	Silent // 無音状態を表す
};

// シーンが申告するBGMの鳴らし方(種類+ループ有無)
struct BgmSetting {
	BgmType bgmType;
	bool loop = true; // 既定はループ(リザルトのジングルのみ false)
};

