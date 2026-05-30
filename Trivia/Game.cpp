#include "Game.h"
#include "SqliteDatabase.h"

static unsigned int nextGameId = 1;//Game id

Game::Game(const std::vector<std::string>& players):
	m_gameId(nextGameId++)
{
	GameData defaultGameData {};
	for (const auto& player : players)
	{
		m_players.insert({ player, defaultGameData });
	}
}

Question Game::getQuestionForUser()
{
	
}

void Game::submitAnswer()
{
}

void Game::removePlayer(const std::string& user)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	auto it = std::find(m_players.begin(), m_players.end(), user);
	if (it != m_players.end())
	{
		m_players.erase(it);
	}
}

unsigned int Game::getGameId() const
{
	return m_gameId;
}