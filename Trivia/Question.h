#pragma once
#include <string>
#include <map>
#include <iostream>
#include <vector>

class Question
{
public:
	Question(const std::string& question, const std::vector<std::string>& answers, int correctAnswerId);
	Question() = default;
	~Question() = default;

	const std::string& getQuestion() const;
	std::vector<std::string> getPossibleAnswers() const;
	int getCorrectAnswerID() const;

private:
	std::string m_question;
	std::vector<std::string> m_possibleAnswers;
	int m_correctAnswerID;
};
