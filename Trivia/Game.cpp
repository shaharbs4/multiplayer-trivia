#include "Game.h"
#include "SqliteDatabase.h"

Game::Game(const std::vector<std::string>& players, unsigned int id):
	m_gameId(id)
{
	std::cout << m_gameId << " GAME ID" << std::endl;
	for (const auto& player : players)
	{
		GameData playerData{};
		playerData.username = player;
		m_players.insert({ player, playerData });
	}
}

void Game::setQuestions(const std::list<Question>& questions)
{
	for (const auto& question : questions)
	{
		m_questions.push_back(question);
	}
}

bool Game::isGameOverForUser(const std::string& username)
{
	std::lock_guard<std::mutex> lock(m_lockGame);

	auto it = m_players.find(username);

	if (it != m_players.end())
	{
		return it->second.isActive;
	}
	return false;
}

Question Game::getQuestionForUser(const std::string& username)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	if (m_players.at(username).questionNum >= m_questions.size())
		throw std::runtime_error("No more questions available for user '" + username + "'");

	m_players.at(username).currentQuestion = m_questions[m_players.at(username).questionNum++];// user next question
	return m_players.at(username).currentQuestion;
}

int Game::submitAnswer(const std::string& username, const SubmitAnswerRequest& submitAnswerRequest)
{
	std::lock_guard<std::mutex> lock(m_lockGame);
	unsigned int oldQuestionCount = m_players.at(username).correctAnswerCount + m_players.at(username).wrongAnswerCount;
	m_players.at(username).averageAnswerTime = (m_players.at(username).averageAnswerTime * oldQuestionCount + submitAnswerRequest.answerTime) / (oldQuestionCount + 1);

	unsigned int correctId = m_players.at(username).currentQuestion.getCorrectAnswerID();
	std::cout << "[STATS] User '" << username << "' submitted answerId=" << submitAnswerRequest.answerId
		<< ", correctId=" << correctId
		<< " -> " << (submitAnswerRequest.answerId == correctId ? "CORRECT" : "WRONG") << std::endl;
	if (submitAnswerRequest.answerId == correctId)
	{
		m_players.at(username).correctAnswerCount++;
	}
	else
		m_players.at(username).wrongAnswerCount++;
	std::cout << "[STATS] Running totals for '" << username << "': correct="
		<< m_players.at(username).correctAnswerCount
		<< ", wrong=" << m_players.at(username).wrongAnswerCount
		<< ", avgTime=" << m_players.at(username).averageAnswerTime << std::endl;
	return correctId;
}

void Game::removePlayer(const std::string& user)
{
	std::lock_guard<std::mutex> lock(m_lockGame);

	auto it = m_players.find(user);

	if (it != m_players.end())
	{
		it->second.isActive = false;
	}
}

bool Game::isRoomEmpty() const
{
	for (const auto& player : m_players)
	{
		if (player.second.isActive)
			return false;
	}
	return true;
}

unsigned int Game::getGameId() const
{
	return m_gameId;
}

std::vector<GameData> Game::getPlayersData()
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


