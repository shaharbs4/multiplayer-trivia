#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "structs.h"

class RoomAdminRequestHandler : public IRequestHandler
{
public:
	RoomAdminRequestHandler(const RoomData& roomData, const LoggedUser& user, RequestHandlerFactory& handlerFactory);
	~RoomAdminRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo& requestInfo) override;
	RequestResult handleRequest(const RequestInfo& requestInfo) override;

private:
	Room m_room;
	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFactory;

	RequestResult closeRoom(const RequestInfo& requestInfo);
	RequestResult startGame(const RequestInfo& requestInfo);
	RequestResult getRoomState(const RequestInfo& requestInfo);
};