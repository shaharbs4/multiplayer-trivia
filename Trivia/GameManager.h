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
	void createGame(const Room& room);
	void deleteGame(unsigned int gameId);
	Game& getGame(unsigned int gameId);
	void submitGameStatsToDB(Game& game);

private:
	IDatabase& m_database;
	std::vector<std::unique_ptr<Game>> m_games;
	std::mutex m_lockGames;

	
};

