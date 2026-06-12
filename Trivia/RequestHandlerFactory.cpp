#include "RequestHandlerFactory.h"

RequestHandlerFactory::RequestHandlerFactory(IDatabase& database)
	: m_loginManager(database), m_database(database), m_roomManager(), m_statisticsManager(database), m_gameManager(database)
{
}

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
	LoginRequestHandler* handler = new LoginRequestHandler(*this);
	return handler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
	return m_loginManager;
}

MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler(const LoggedUser& user)
{
    MenuRequestHandler* handler = new MenuRequestHandler(user, *this);
    return handler;
}

StatisticsManager& RequestHandlerFactory::getStatisticsManager()
{
	return m_statisticsManager;
}

RoomManager& RequestHandlerFactory::getRoomManager()
{
	return m_roomManager;
}

GameManager& RequestHandlerFactory::getGameManager()
{
	return m_gameManager;
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(unsigned int roomId, const LoggedUser& user)
{
	RoomMemberRequestHandler* handler = new RoomMemberRequestHandler(roomId, user, m_roomManager, *this);
	return handler;
}	

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(unsigned int roomId, const LoggedUser& user)
{
	RoomAdminRequestHandler* handler = new RoomAdminRequestHandler(roomId, user, m_roomManager, *this);
	return handler;
}

GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(const LoggedUser& user)
{
	GameRequestHandler* handler = new GameRequestHandler(Game::getNextGameId(), user.getUsername(), m_gameManager, *this);
	std::cout << Game::getNextGameId() << "next game id" << std::endl;
	return handler;
}

