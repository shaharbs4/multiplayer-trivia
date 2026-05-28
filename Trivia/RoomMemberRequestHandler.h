#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "structs.h"

class RoomMemberRequestHandler : public IRequestHandler
{
public:
	RoomMemberRequestHandler(unsigned int roomId, const LoggedUser& user, RoomManager& roomManager, RequestHandlerFactory& handlerFactory);
	~RoomMemberRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo& requestInfo) override;
	RequestResult handleRequest(const RequestInfo& requestInfo) override;

private:
	unsigned int m_roomId;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handlerFactory;
	
	RequestResult leaveRoom(const RequestInfo& requestInfo);
	RequestResult getRoomState(const RequestInfo& requestInfo);
};
