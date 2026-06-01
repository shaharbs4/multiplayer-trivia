#pragma once
#include "structs.h"
#include "LoggedUser.h"
#include "SqliteDatabase.h"
#include <mutex>
#include "Question.h"

class Game
{
public:
	Game(const std::vector<std::string>& players);
	~Game() = default;

	void setQuestionForUser(const std::string& username, Question question);
	int submitAnswer(const std::string& username, const SubmitAnswerRequest& submitAnswerRequest);
	void removePlayer(const std::string& user);
	bool isRoomEmpty() const;
	unsigned int getGameId() const;
	std::vector<GameData> getPlayersData();
	static unsigned int getNextGameId();

private:
	std::vector<Question> m_questions;
	std::map<std::string, GameData> m_players;
	unsigned int m_gameId;
	std::mutex m_lockGame;//to protect the game data when multiple players are playing and submitting answers at the same time

	static unsigned int nextGameId;
};
