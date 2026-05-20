#include "RequestHandlerFactory.h"

RequestHandlerFactory::RequestHandlerFactory(IDatabase& database)
	: m_loginManager(database), m_database(database), m_roomManager(), m_statisticsManager(database)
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

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(const RoomData& roomData, const LoggedUser& user)
{
	RoomMemberRequestHandler* handler = new RoomMemberRequestHandler(roomData, user, m_roomManager, *this);
	return handler;
}	

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(const RoomData& roomData, const LoggedUser& user)
{
	RoomAdminRequestHandler* handler = new RoomAdminRequestHandler(roomData, user, m_roomManager, *this);
	return handler;
}
