#pragma once

class SpriteManager {
public:

	SpriteManager();
	~SpriteManager();
	SpriteManager(const SpriteManager&) = delete;
	SpriteManager& operator = (const SpriteManager&) = delete;

	int GetPlayerHandle() const { return playerHandle; }

private:

	int playerHandle = -1;
	static constexpr const char* PLAYER_PATH = "assets/Player.png";
};
