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

