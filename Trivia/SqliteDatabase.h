#pragma once
#include "IDatabase.h"
extern "C" {
#include "sqlite3.h"
}
#include <string>
#include <vector>
#include <mutex>
#include <io.h>

typedef std::vector<std::vector<std::string>> Table;

class SqliteDatabase : public IDatabase
{
public:
	SqliteDatabase(const std::string& dbFile);
    virtual ~SqliteDatabase();

	bool open() override;
	bool close() override;
	bool doesUserExist(const std::string& userName) override;
	bool doesPasswordMatch(const std::string& userName, const std::string& password) override;
	bool addNewUser(const std::string& userName, const std::string& password, const std::string& email) override;
	std::list<Question> getQuestions(const unsigned int count) override;
	float getPlayerAverageAnswerTime(const std::string& username) override;
	int getNumOfCorrectAnswers(const std::string& username) override;
	int getNumOfTotalAnswers(const std::string& username) override;
	int getNumOfPlayerGames(const std::string& username) override;
	std::vector<std::pair<std::string, double>> getHighScores() override;
	void submitGameStatistics(const GameData& gameData) override;
	void addQuestion(const Question& question) override;

private:
	sqlite3* m_db;
	std::string m_dbFile;
	std::mutex m_lockDB;
    Table sqlGet(const char* sqlStatement);
	void sqlSet(const char* sqlStatement);
	void createDB();
};