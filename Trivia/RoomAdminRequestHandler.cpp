#include "RoomAdminRequestHandler.h"
#include <iostream>

RoomAdminRequestHandler::RoomAdminRequestHandler(const RoomData& roomData, const LoggedUser& user, RoomManager& roomManager, RequestHandlerFactory& handlerFactory)
	: m_room(roomData), m_user(user), m_roomManager(roomManager), m_handlerFactory(handlerFactory)
{
}

bool RoomAdminRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
	return requestInfo.id == CLOSE_ROOM_REQUEST || requestInfo.id == START_GAME_REQUEST || requestInfo.id == GET_ROOM_STATE_REQUEST;
}

RequestResult RoomAdminRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
	RequestResult res;
	switch (requestInfo.id)
	{
	case CLOSE_ROOM_REQUEST:
		res = closeRoom(requestInfo);
		break;
	case START_GAME_REQUEST:
		res = startGame(requestInfo);
		break;
	case GET_ROOM_STATE_REQUEST:
		res = getRoomState(requestInfo);
		break;
	default:
		break;
	}
	return res;;
}

RequestResult RoomAdminRequestHandler::closeRoom(const RequestInfo& requestInfo)
{
	RequestResult res;
	m_roomManager.deleteRoom(m_room.getData().id);
	CloseRoomResponse response = { Status::SUCCESS };
	res.response = JsonResponsePacketSerializer::serializeResponse(response, CLOSE_ROOM_RESPONSE);
	res.newHandler = m_handlerFactory.createMenuRequestHandler(m_user);
	return res;
}

RequestResult RoomAdminRequestHandler::startGame(const RequestInfo& requestInfo)
{
	RequestResult res;
	RoomData roomData = m_roomManager.getRoom(m_room.getData().id).getData();
	roomData.status = Status::SUCCESS; // active
	m_roomManager.getRoom(m_room.getData().id).setData(roomData);
	StartGameResponse response = { Status::SUCCESS };
	res.response = JsonResponsePacketSerializer::serializeResponse(response, START_GAME_RESPONSE);
	res.newHandler = this; // will change later to handler of in game
	return res;
}

RequestResult RoomAdminRequestHandler::getRoomState(const RequestInfo& requestInfo)
{
	RequestResult res;
	try
	{
		Room& room = m_roomManager.getRoom(m_room.getData().id);
		RoomData roomData = room.getData();
		std::vector<std::string> players = room.getAllUsers();
		GetRoomStateResponse response = { Status::SUCCESS, static_cast<bool>(roomData.status), players, roomData.numOfQuestionsInGame, roomData.timePerQuestion };
		res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_ROOM_STATE_RESPONSE);
		res.newHandler = this;
	}
	catch (const std::exception&) // will happen when the admin already closed the room so the room is deleted and the getRoom function throws an exception
	{
		GetRoomStateResponse response = { Status::FAIL, false, {}, 0, 0 };
		res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_ROOM_STATE_RESPONSE);
		res.newHandler = m_handlerFactory.createMenuRequestHandler(m_user); // when they see the failure then they will call LeaveRoom and have their requestHandler updated
	}
	return res;
}
