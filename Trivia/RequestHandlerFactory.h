#pragma once
#include "LoginManager.h"
#include "LoginRequestHandler.h"
#include "IDatabase.h"
#include "MenuRequestHandler.h"
#include "RoomManager.h"
#include "StatisticsManager.h"
#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "GameRequestHandler.h"
#include "GameManager.h"
class MenuRequestHandler;
class RoomMemberRequestHandler;
class RoomAdminRequestHandler;
class GameRequestHandler;
class GameManager;


class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDatabase& database);
	~RequestHandlerFactory() = default;

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();

	MenuRequestHandler* createMenuRequestHandler(const LoggedUser& user);
	StatisticsManager& getStatisticsManager();
	RoomManager& getRoomManager();

	RoomMemberRequestHandler* createRoomMemberRequestHandler(unsigned int roomId, const LoggedUser& user);
	RoomAdminRequestHandler* createRoomAdminRequestHandler(unsigned int roomId, const LoggedUser& user);

	GameRequestHandler* createGameRequestHandler(const LoggedUser& user, unsigned int id);
	GameManager& getGameManager();

private:
	IDatabase& m_database;
	LoginManager m_loginManager;
	RoomManager m_roomManager;
	StatisticsManager m_statisticsManager;
	GameManager m_gameManager;
};