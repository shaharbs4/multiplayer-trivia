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
	Question getQuestionForUser(const std::string& username, Game& game);
	Game& getGame(unsigned int gameId);

private:
	IDatabase& m_database;
	std::vector<std::unique_ptr<Game>> m_games;
	std::mutex m_lockGames;

	void submitGameStatsToDB(Game& game);
};

