#pragma once
#include "structs.h"
#include "LoggedUser.h"
#include "SqliteDatabase.h"
#include <mutex>
#include "Question.h"

class Game
{
public:
	Game(std::vector<const LoggedUser&> players);
	~Game() = default;

	Question getQuestionForUser(const LoggedUser& user);
	void submitAnswer();
	void removePlayer(const LoggedUser& user);

private:
	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
	unsigned int m_gameId;
	std::mutex m_lockGame;//to protect the game data when multiple players are playing and submitting answers at the same time

	void submitGameStatsToDB(GameData& gameData);

	static unsigned int nextGameId;
};
