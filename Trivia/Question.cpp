#include "Question.h"

Question::Question(const std::string& question, const std::vector<std::string>& answers, int correctAnswerId):
	m_question(question), m_possibleAnswers(answers), m_correctAnswerID(correctAnswerId)
{
}

const std::string& Question::getQuestion() const
{
	return m_question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
	return m_possibleAnswers;
}

int Question::getCorrectAnswerID() const
{
	return m_correctAnswerID;
}