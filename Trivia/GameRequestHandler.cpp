#include "GameRequestHandler.h"

GameRequestHandler::GameRequestHandler(unsigned int gameID, const std::string& user, GameManager& gameManager, RequestHandlerFactory& handlerFactory)
	: m_gameID(gameID), m_user(user), m_gameManager(gameManager), m_handlerFactory(handlerFactory)
{
}

bool GameRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
	return requestInfo.id == LEAVE_GAME_REQUEST || requestInfo.id == SUBMIT_ANSWER_REQUEST || requestInfo.id == GET_QUESTION_REQUEST || requestInfo.id == GET_GAME_RESULTS_REQUEST;
}

RequestResult GameRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
	RequestResult res;
	switch (requestInfo.id)
	{
		case GET_QUESTION_REQUEST:
			res = getQuestion(requestInfo);
			break;
		case SUBMIT_ANSWER_REQUEST:
			res = submitAnswer(requestInfo);
			break;
		case GET_GAME_RESULTS_REQUEST:
			res = getGameResults(requestInfo);
			break;
		case LEAVE_GAME_REQUEST:
			res = leaveGame(requestInfo);
			break;
		default: // already checked in isRequestRelevant
	}
}

RequestResult GameRequestHandler::getQuestion(const RequestInfo& requestInfo)
{
	return RequestResult();
}

RequestResult GameRequestHandler::submitAnswer(const RequestInfo& requestInfo)
{
	return RequestResult();
}

RequestResult GameRequestHandler::getGameResults(const RequestInfo& requestInfo)
{
	return RequestResult();
}

RequestResult GameRequestHandler::leaveGame(const RequestInfo& requestInfo)
{
	return RequestResult();
}
