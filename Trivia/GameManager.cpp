#include "GameManager.h"

GameManager::GameManager(IDatabase& database):
	m_database(database)
{
}

void GameManager::createGame(const Room& room)
{
	std::vector<std::string> players = room.getAllUsers();	

	std::lock_guard<std::mutex> lock(m_lockGames);

	m_games.push_back(std::make_unique<Game>(players, room.getData().id));

	std::list<Question> questions = m_database.getQuestions(room.getData().numOfQuestionsInGame);
	m_games.back()->setQuestions(questions);
}

void GameManager::deleteGame(unsigned int gameId)
{
	std::lock_guard<std::mutex> lock(m_lockGames);
	auto it = std::find_if(m_games.begin(), m_games.end(), [gameId](const std::unique_ptr<Game>& game) { return game->getGameId() == gameId; });//find the game with the given id
	if (it != m_games.end())
	{
		std::cout << "[STATS] Submitting game statistics for gameId=" << gameId << " to database..." << std::endl;
		m_games.erase(it);
	}
}

Game& GameManager::getGame(unsigned int gameId)
{
	std::lock_guard<std::mutex> lock(m_lockGames);
	auto it = std::find_if(m_games.begin(), m_games.end(), [gameId](const std::unique_ptr<Game>& game) { return game->getGameId() == gameId; });
	if (it == m_games.end())
		throw std::runtime_error("Game not found");

	return **it;
}

void GameManager::submitGameStatsToDB(Game& game)
{
	if (game.getPlayersData().empty())
	{
		std::cout << "[STATS] No players in gameId=" << game.getGameId() << ", skipping statistics submission." << std::endl;
		return;
	}
	for (const auto& player : game.getPlayersData())
	{
		std::cout << "[STATS] Saving to DB: player=" << player.username
			<< " correct=" << player.correctAnswerCount
			<< " wrong=" << player.wrongAnswerCount
			<< " avgTime=" << player.averageAnswerTime << std::endl;
		m_database.submitGameStatistics(player);
	}
}

