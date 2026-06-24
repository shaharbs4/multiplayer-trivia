#pragma once
#include <string>
#include <vector>
#include <list>
#include "structs.h"
#include "Question.h"

class IDatabase
{
public:
	virtual ~IDatabase() = default;
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual bool doesUserExist(const std::string& userName) = 0;
	virtual bool doesPasswordMatch(const std::string& userName, const std::string& password) = 0;	
	virtual bool addNewUser(const std::string& userName, const std::string& password, const std::string& email) = 0;
	// v2 methods
	virtual std::list<Question> getQuestions(const unsigned int count) = 0;
	virtual float getPlayerAverageAnswerTime(const std::string& username) = 0;
	virtual int getNumOfCorrectAnswers(const std::string& username) = 0;
	virtual int getNumOfTotalAnswers(const std::string& username) = 0;
	virtual int getNumOfPlayerGames(const std::string& username) = 0;
	virtual std::vector<std::pair<std::string, double>> getHighScores() = 0;
	//v4 methods
	virtual void submitGameStatistics(const GameData& gameData) = 0;
	//bonus methods
	virtual void addQuestion(const Question& question) = 0;
};