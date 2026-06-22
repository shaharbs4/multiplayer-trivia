#include <iostream>
#include "structs.h"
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
		default:
			break;// already checked in isRequestRelevant
	}
	return res;
}

RequestResult GameRequestHandler::getQuestion(const RequestInfo& requestInfo)
{
	RequestResult res;
	GetQuestionResponse getQuestionResponse;
	try
	{
		Question currentQuestion = m_gameManager.getGame(m_gameID).getQuestionForUser(m_user);
		std::vector<std::string> answersVec = currentQuestion.getPossibleAnswers();
		std::map<unsigned int, std::string> answersmap;
		int index = 1;
		for (auto it = answersVec.begin(); it != answersVec.end(); it++, index++)
		{
			answersmap.insert({ index, *it });
		}
		getQuestionResponse = { Status::SUCCESS, currentQuestion.getQuestion(), answersmap };

	}
	catch (const std::exception& e)
	{
		getQuestionResponse = { Status::FAIL, "", {} };
	}
	res.response = JsonResponsePacketSerializer::serializeResponse(getQuestionResponse, GET_QUESTION_RESPONSE);
	res.newHandler = this;
	return res;
}

RequestResult GameRequestHandler::submitAnswer(const RequestInfo& requestInfo)
{
	RequestResult res;
	SubmitAnswerRequest submitAnswerRequest = JsonRequestPacketDeserializer::deserializeRequest<SubmitAnswerRequest>(requestInfo.buffer);
	SubmitAnswerResponse submitAnswerResponse = { Status::SUCCESS, m_gameManager.getGame(m_gameID).submitAnswer(m_user, submitAnswerRequest) };

	res.response = JsonResponsePacketSerializer::serializeResponse(submitAnswerResponse, SUBMIT_ANSWER_RESPONSE);
	res.newHandler = this;
	return res;
}

RequestResult GameRequestHandler::getGameResults(const RequestInfo& requestInfo)
{
	RequestResult res;
	GetGameResultsResponse getGameResultsResponse;
	getGameResultsResponse.status = Status::SUCCESS;
	std::vector<PlayerResults> playerResults;
	for (const GameData& gamedata : m_gameManager.getGame(m_gameID).getPlayersData())
	{
		playerResults.push_back({ gamedata.username, gamedata.correctAnswerCount, gamedata.wrongAnswerCount, gamedata.averageAnswerTime });
	}
	getGameResultsResponse.results = playerResults;
	std::cout << "[STATS] Sending results to client:" << std::endl;
	for (const auto& r : playerResults)
	{
		std::cout << "  Player=" << r.username
			<< " correct=" << r.correctAnswerCount
			<< " wrong=" << r.wrongAnswerCount
			<< " avgTime=" << r.averageAnswerTime << std::endl;
	}
	res.response = JsonResponsePacketSerializer::serializeResponse(getGameResultsResponse, GET_GAME_RESULTS_RESPONSE);
	res.newHandler = this;
	return res;
}    

RequestResult GameRequestHandler::leaveGame(const RequestInfo& requestInfo)
{
	RequestResult res;
	LeaveGameResponse leaveGameResponse{ Status::SUCCESS };

	m_gameManager.submitGameStatsToDB(m_gameManager.getGame(m_gameID));

	std::cout << "[INFO] User '" << m_user << "' is leaving game " << m_gameID << std::endl;
	m_gameManager.getGame(m_gameID).removePlayer(m_user);
	m_handlerFactory.getRoomManager().getRoom(m_gameID).removeUser(m_user);
	if (m_gameManager.getGame(m_gameID).isRoomEmpty())//if the game is empty after the user left- delete the game
	{
		std::cout << "[INFO] Game " << m_gameID << " is empty after user '" << m_user << "' left. Deleting game." << std::endl;
		m_gameManager.deleteGame(m_gameID); // this will also submit the game statistics to the database
	}
	res.response = JsonResponsePacketSerializer::serializeResponse(leaveGameResponse, LEAVE_GAME_RESPONSE);
	res.newHandler = m_handlerFactory.createMenuRequestHandler(m_user); // after leaving the game the user goes back to the menu
	return res;
}
