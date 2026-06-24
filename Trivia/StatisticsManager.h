#pragma once
#include "SqliteDatabase.h"

class StatisticsManager
{
public:
	StatisticsManager(IDatabase& database);
	~StatisticsManager() = default;
	std::vector<std::string> getHighScore();
	std::vector<std::string> getUserStatistics(const std::string& username);
	void addQuestion(const Question& question);

private:
	IDatabase& m_database;
};