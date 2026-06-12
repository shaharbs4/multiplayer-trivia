#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandler.h"

RoomMemberRequestHandler::RoomMemberRequestHandler(unsigned int roomId, const LoggedUser& user, RoomManager& roomManager, RequestHandlerFactory& handlerFactory) :
	m_roomId(roomId), m_user(user), m_roomManager(roomManager), m_handlerFactory(handlerFactory)
{
}

bool RoomMemberRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
	return requestInfo.id == LEAVE_ROOM_REQUEST || requestInfo.id == GET_ROOM_STATE_REQUEST;
}

RequestResult RoomMemberRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
	RequestResult res;
	switch (requestInfo.id)
	{
	case LEAVE_ROOM_REQUEST:
		res = leaveRoom(requestInfo);
		break;
	case GET_ROOM_STATE_REQUEST:
		res = getRoomState(requestInfo);
		break;
	default:
		break;
	}
	return res;
}

RequestResult RoomMemberRequestHandler::leaveRoom(const RequestInfo& requestInfo)
{
	RequestResult res;
	m_handlerFactory.getRoomManager().getRoom(m_roomId).removeUser(m_user);//remove the user from the room
	LeaveRoomResponse response = { Status::SUCCESS };
	res.response = JsonResponsePacketSerializer::serializeResponse(response, LEAVE_ROOM_RESPONSE);
	res.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);//return menu handler
	return res;
}



RequestResult RoomMemberRequestHandler::getRoomState(const RequestInfo& requestInfo)
{
	RequestResult res;
	try
	{
		Room& room = m_roomManager.getRoom(m_roomId);
		RoomData roomData = room.getData();
		std::vector<std::string> players = room.getAllUsers();
		GetRoomStateResponse response = { Status::SUCCESS, static_cast<bool>(roomData.status), players, roomData.numOfQuestionsInGame, roomData.timePerQuestion };
		res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_ROOM_STATE_RESPONSE);
		if (room.getData().status == Status::SUCCESS) // if the game has already begun then we need to update the handler to the game handler
		{
			res.newHandler = m_handlerFactory.createGameRequestHandler(LoggedUser(m_user), m_roomId);
		}
		else
		{
			res.newHandler = this; // game has not begun -> stay in the roommemberhandler
		}
	}
	catch (const std::exception&) // will happen when the admin already closed the room so the room is deleted and the getRoom function throws an exception
	{
		GetRoomStateResponse response = { Status::FAIL, false, {}, 0, 0 };
		res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_ROOM_STATE_RESPONSE);
		res.newHandler = m_handlerFactory.createMenuRequestHandler(m_user); // when they see the failure then they will call LeaveRoom and have their requestHandler updated
	}
	return res;
}
