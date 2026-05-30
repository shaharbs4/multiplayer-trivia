#include "GameManager.h"

GameManager::GameManager(IDatabase& database):
	m_database(database)
{
}

void GameManager::createGame(const RoomData& roomData)
{
	Room room(roomData);
	std::vector<std::string> players = room.getAllUsers();
	Game game(players);
	m_games.push_back(game);
}

void GameManager::deleteGame(unsigned int gameId)
{
	auto it = std::find_if(m_games.begin(), m_games.end(), [gameId](const Game& game) { return game.getGameId() == gameId; });//find the game with the given id
	if (it != m_games.end())
	{
		m_games.erase(it);
	}
}

void GameManager::submitGameStatsToDB(const GameData& gameData)
{
	for (const auto& player : players)
	{
		m_database.submitGameStatistics(player.username, gameData);
	}
}

