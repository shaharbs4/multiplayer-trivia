#include "GameManager.h"

GameManager::GameManager(IDatabase& database):
	m_database(database)
{
}

void GameManager::createGame(const Room& room)
{
	std::vector<std::string> players = room.getAllUsers();	

	std::lock_guard<std::mutex> lock(m_lockGames);

	m_games.push_back(std::make_unique<Game>(players));
}

void GameManager::deleteGame(unsigned int gameId)
{
	std::lock_guard<std::mutex> lock(m_lockGames);
	auto it = std::find_if(m_games.begin(), m_games.end(), [gameId](const std::unique_ptr<Game>& game) { return game->getGameId() == gameId; });//find the game with the given id
	if (it != m_games.end())
	{
		submitGameStatsToDB(**it);//submit the game statistics to the database before deleting the game
		m_games.erase(it);
	}
}

Question GameManager::getQuestionForUser(const std::string& username, Game& game)
{
	std::list<Question> questions = m_database.getQuestions(1);
	game.setQuestionForUser(username, questions.front());
	return questions.front();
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
	for (const auto& player : game.getPlayersData())
	{
		m_database.submitGameStatistics(player);
	}
}

