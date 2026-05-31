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

void Game::setQuestionForUser(const std::string& username, Question question)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	auto it = m_players.find(username);
	if (it != m_players.end())
	{
		it->second.currentQuestion = question;
	}
	m_questions.push_back(question);
}

int Game::submitAnswer(const std::string& username)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	return m_players.at(username).currentQuestion.getCorrectAnswerID();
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

const std::vector<GameData>& Game::getPlayersData()
{
	std::vector<GameData> data;
	{
		std::lock_guard<std::mutex> lock(m_lockGame);
		for (const auto& player : m_players)
		{
			data.push_back(player.second);
		}
	}
	return data;
}
