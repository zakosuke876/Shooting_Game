#pragma once

// 前方宣言
class GameData;

class SaveSystem {
public:

	bool Save(const GameData& gameData);
	bool Load(GameData& gameData);

private:

	static constexpr const char* SAVE_FILE = "save.json";
};
