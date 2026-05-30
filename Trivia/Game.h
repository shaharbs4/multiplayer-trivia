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

	Question getQuestionForUser();
	void submitAnswer();
	void removePlayer(const std::string& user);
	unsigned int getGameId() const;
	const std::map<std::string, GameData>& getPlayersData() const;

private:
	std::vector<Question> m_questions;
	std::map<std::string, GameData> m_players;
	unsigned int m_gameId;
	std::mutex m_lockGame;//to protect the game data when multiple players are playing and submitting answers at the same time

	void submitGameStatsToDB(GameData& gameData);

	static unsigned int nextGameId;
};
