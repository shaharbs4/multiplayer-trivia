#pragma once
#include "structs.h"
#include "Room.h"
#include "Game.h"
#include "IDatabase.h"

class GameManager
{
public:
	GameManager(IDatabase& database);
	~GameManager() = default;
	void createGame(const RoomData& roomData);
	void deleteGame(unsigned int gameId);

private:
	IDatabase& m_database;
	std::vector<Game> m_games;

	void submitGameStatsToDB(const GameData& gameData);
};

