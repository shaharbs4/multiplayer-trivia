#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "structs.h"
#include "JsonResponsePacketSerializer.h"
#include "GameManager.h"

class GameRequestHandler : public IRequestHandler
{
public:
	GameRequestHandler(const Game& game, const std::string& user, GameManager& gameManager, RequestHandlerFactory& handlerFactory);
	~GameRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo& requestInfo) override;
	RequestResult handleRequest(const RequestInfo& requestInfo) override;


private:
	Game m_game;
	std::string m_user;
	GameManager& m_gameManager;
	RequestHandlerFactory& m_handlerFactory;
};