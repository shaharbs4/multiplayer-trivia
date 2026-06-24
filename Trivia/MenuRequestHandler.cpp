#include "MenuRequestHandler.h"
#include "RoomManager.h"
#include <iostream>

static int nextRoomId = 1;

MenuRequestHandler::MenuRequestHandler(LoggedUser user, RequestHandlerFactory& handlerFactory):
	m_user(user), m_handlerFactory(handlerFactory)
{
}

// empty handler for now
bool MenuRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
    return requestInfo.id == LOGOUT_REQUEST || requestInfo.id == HIGH_SCORE_REQUEST || requestInfo.id == GET_ROOMS_REQUEST 
        || requestInfo.id == GET_PLAYERS_IN_ROOM_REQUEST || requestInfo.id == GET_PERSONAL_STATS_REQUEST || requestInfo.id == JOIN_ROOM_REQUEST || requestInfo.id == CREATE_ROOM_REQUEST || requestInfo.id == ADD_QUESTION_REQUEST;
}

RequestResult MenuRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
    RequestResult res;
    switch (requestInfo.id)
    {
    case LOGOUT_REQUEST:
        res = signout(requestInfo);
        break;
    case GET_ROOMS_REQUEST:
        res = getRooms(requestInfo);
        break;
    case GET_PLAYERS_IN_ROOM_REQUEST:
        res = getPlayersInRoom(requestInfo);
        break;
    case GET_PERSONAL_STATS_REQUEST:
        res = getPersonalStats(requestInfo);
        break;
    case HIGH_SCORE_REQUEST:
        res = getHighScore(requestInfo);
        break;
    case JOIN_ROOM_REQUEST:
        res = joinRoom(requestInfo);
        break;
    case CREATE_ROOM_REQUEST:
        res = createRoom(requestInfo);
        break;
    case ADD_QUESTION_REQUEST:
		res = addQuestion(requestInfo);
        break;
    default:
        break;
    }
    return res;
}

RequestResult MenuRequestHandler::signout(const RequestInfo& requestInfo)
{
    RequestResult res;
    m_handlerFactory.getLoginManager().logout(m_user.getUsername());
    LogoutResponse response = { Status::SUCCESS };
    res.response = JsonResponsePacketSerializer::serializeResponse(response, LOGOUT_RESPONSE);
    res.newHandler = m_handlerFactory.createLoginRequestHandler();//return login handler
    return res;
}

RequestResult MenuRequestHandler::getRooms(const RequestInfo& requestInfo)
{
	RequestResult res;
	std::vector<RoomData> rooms = m_handlerFactory.getRoomManager().getRooms();
	GetRoomsResponse response = { Status::SUCCESS, rooms };
	res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_ROOMS_RESPONSE);
    res.newHandler = this;
	return res;
}

RequestResult MenuRequestHandler::getPlayersInRoom(const RequestInfo& requestInfo)
{
    RequestResult res;
    GetPlayersInRoomRequest getPlayersInRoomRequest = JsonRequestPacketDeserializer::deserializeRequest<GetPlayersInRoomRequest>(requestInfo.buffer);
    std::vector<std::string> players = m_handlerFactory.getRoomManager().getRoom(getPlayersInRoomRequest.roomId).getAllUsers();
    GetPlayersInRoomResponse response = { Status::SUCCESS, players };
    res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_PLAYERS_IN_ROOM_RESPONSE);
    res.newHandler = this;
    return res;
}

RequestResult MenuRequestHandler::getPersonalStats(const RequestInfo& requestInfo)
{
    RequestResult res;
    std::vector<std::string> statistics = m_handlerFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
    GetPersonalStatsResponse response = { Status::SUCCESS, statistics };
    res.response = JsonResponsePacketSerializer::serializeResponse(response, GET_PERSONAL_STATS_RESPONSE);
    res.newHandler = this;
    return res;
}

RequestResult MenuRequestHandler::getHighScore(const RequestInfo& requestInfo)
{
    RequestResult res;
    std::vector<std::string> statistics = m_handlerFactory.getStatisticsManager().getHighScore();
    GetHighScoreResponse response = { Status::SUCCESS, statistics };
    res.response = JsonResponsePacketSerializer::serializeResponse(response, HIGH_SCORE_RESPONSE);
    res.newHandler = this;
    return res;
}

RequestResult MenuRequestHandler::joinRoom(const RequestInfo& requestInfo)
{
    RequestResult res;
    JoinRoomRequest joinRoomRequest = JsonRequestPacketDeserializer::deserializeRequest<JoinRoomRequest>(requestInfo.buffer);
    bool isFull = m_handlerFactory.getRoomManager().getRoom(joinRoomRequest.roomId).addUser(m_user);//add the user to the room
    JoinRoomResponse response = { (isFull) ? Status::SUCCESS : Status::FAIL };
	res.response = JsonResponsePacketSerializer::serializeResponse(response, JOIN_ROOM_RESPONSE);
	//if the room is full, return menu handler, else return room member handler
    res.newHandler = (response.status == Status::SUCCESS) ? m_handlerFactory.createRoomMemberRequestHandler(joinRoomRequest.roomId, m_user) : static_cast<IRequestHandler*>(this);
    return res;
}

RequestResult MenuRequestHandler::createRoom(const RequestInfo& requestInfo)
{
    RequestResult res;
    CreateRoomRequest createRoomRequest = JsonRequestPacketDeserializer::deserializeRequest<CreateRoomRequest>(requestInfo.buffer);
    int roomId = nextRoomId++;
    RoomData roomData = { roomId, createRoomRequest.roomName, createRoomRequest.maxUsers, createRoomRequest.questionCount, createRoomRequest.answerTimeout, Status::FAIL };
    m_handlerFactory.getRoomManager().createRoom(roomData, m_user);//create the room and add the user to it
    CreateRoomResponse response = { Status::SUCCESS, roomId};
    res.response = JsonResponsePacketSerializer::serializeResponse(response, CREATE_ROOM_RESPONSE);
    res.newHandler = m_handlerFactory.createRoomAdminRequestHandler(roomId, m_user);
    std::cout << "roomcreated";
    return res;
}

RequestResult MenuRequestHandler::addQuestion(const RequestInfo& requestInfo)
{
    RequestResult res;
    AddQuestionRequest addQuestionRequest = JsonRequestPacketDeserializer::deserializeRequest<AddQuestionRequest>(requestInfo.buffer);
	Question question = { addQuestionRequest.question, addQuestionRequest.answers, addQuestionRequest.correctAnswerId };
    m_handlerFactory.getStatisticsManager().addQuestion(question);
    AddQuestionResponse response = { Status::SUCCESS };
    res.response = JsonResponsePacketSerializer::serializeResponse(response, ADD_QUESTION_RESPONSE);
    res.newHandler = this;
	return res;
}
