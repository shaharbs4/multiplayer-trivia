#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "structs.h"
#include "JsonResponsePacketSerializer.h"
#include "GameManager.h"

class RequestHandlerFactory;

class GameRequestHandler : public IRequestHandler
{
public:
	GameRequestHandler(unsigned int gameID, const std::string& user, GameManager& gameManager, RequestHandlerFactory& handlerFactory);
	~GameRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo& requestInfo) override;
	RequestResult handleRequest(const RequestInfo& requestInfo) override;


private:
	unsigned int m_gameID;
	std::string m_user;
	GameManager& m_gameManager;
	RequestHandlerFactory& m_handlerFactory;

	RequestResult getQuestion(const RequestInfo& requestInfo);
	RequestResult submitAnswer(const RequestInfo& requestInfo);
	RequestResult getGameResults(const RequestInfo& requestInfo);
	RequestResult leaveGame(const RequestInfo& requestInfo);


};