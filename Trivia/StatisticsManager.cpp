#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDatabase& database):
	m_database(database)
{
}

std::vector<std::string> StatisticsManager::getHighScore()
{
    std::vector<std::string> result;

    auto scores = m_database.getHighScores();

    for (const auto& scorePair : scores)
    {
        const std::string& username = scorePair.first;
        int score = scorePair.second;
        result.push_back(username + ": " + std::to_string(score));
    }

    return result;
}

std::vector<std::string> StatisticsManager::getUserStatistics(const std::string& username)
{
    std::vector<std::string> stats;

    int games = m_database.getNumOfPlayerGames(username);
    int correct = m_database.getNumOfCorrectAnswers(username);
    int total = m_database.getNumOfTotalAnswers(username);
    float avgTime = m_database.getPlayerAverageAnswerTime(username);

    stats.push_back("Games Played: " + std::to_string(games));
    stats.push_back("Correct Answers: " + std::to_string(correct));
    stats.push_back("Total Answers: " + std::to_string(total));
    stats.push_back("Average Answer Time: " + std::to_string(avgTime));

    return stats;
}
