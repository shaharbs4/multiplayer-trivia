#include "Game.h"

static unsigned int nextGameId = 1;//Game id

Game::Game(std::vector<const LoggedUser&> players):
	m_gameId(nextGameId++)
{
	GameData defaultGameData {};
	for (const auto& player : players)
	{
		m_players.insert({ player, defaultGameData });
	}
}

Question Game::getQuestionForUser(const LoggedUser& user)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	return m_players.at(user).currentQuestion;
}

void Game::submitAnswer()
{
}

void Game::removePlayer(const LoggedUser& user)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	auto it = std::find(m_players.begin(), m_players.end(), user);
	if (it != m_players.end())
	{
		m_players.erase(it);
	}
}