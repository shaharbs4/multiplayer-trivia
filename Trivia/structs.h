#pragma once
#include <ctime>
#include <vector>
#include <string>
#include "json.hpp"
#include "Question.h"

class IRequestHandler;


struct AnswerOption
{
	std::string text;
	bool isCorrect;
};

enum class Status
{
	FAIL = 0,//inactive room
	SUCCESS//active room
};

struct RequestInfo
{
	char id;
	time_t receivalTime;
	std::vector<char> buffer;
};

struct RequestResult
{
	std::vector<char> response;
	IRequestHandler* newHandler = nullptr;

};

struct LoginRequest
{
	std::string username;
	std::string password;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LoginRequest, username, password) // this automatically generates to_json and from_json functions for custom types

struct SignupRequest
{
	std::string username;
	std::string password;
	std::string email;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SignupRequest, username, password, email) // this automatically generates to_json and from_json functions for custom types

struct GetPlayersInRoomRequest
{
	unsigned int roomId;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetPlayersInRoomRequest, roomId) // this automatically generates to_json and from_json functions for custom types

struct JoinRoomRequest
{
	unsigned int roomId;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JoinRoomRequest, roomId) // this automatically generates to_json and from_json functions for custom types

struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeout;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CreateRoomRequest, roomName, maxUsers, questionCount, answerTimeout) // this automatically generates to_json and from_json functions for custom types

struct SubmitAnswerRequest
{
	unsigned int answerId;
	float answerTime;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SubmitAnswerRequest, answerId, answerTime) // this automatically generates to_json and from_json functions for custom types

struct AddQuestionRequest
{
	std::string question;
	std::vector<std::string> answers;
	int correctAnswerId;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(AddQuestionRequest, question, answers, correctAnswerId) // this automatically generates to_json and from_json functions for custom types

struct LoginResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LoginResponse, status) // this automatically generates to_json and from_json functions for custom types


struct SignupResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SignupResponse, status) // this automatically generates to_json and from_json functions for custom types


struct ErrorResponse
{
	std::string message;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ErrorResponse, message) // this automatically generates to_json and from_json functions for custom types


struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RoomData, id, name, maxPlayers, numOfQuestionsInGame, timePerQuestion, status)// this automatically generates to_json and from_json functions for custom types

struct LogoutResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LogoutResponse, status)// this automatically generates to_json and from_json functions for custom types

struct JoinRoomResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JoinRoomResponse, status)// this automatically generates to_json and from_json functions for custom types


struct CreateRoomResponse
{
	Status status;
	unsigned int roomId;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CreateRoomResponse, status, roomId)// this automatically generates to_json and from_json functions for custom types


struct GetRoomsResponse
{
	Status status;
	std::vector<RoomData> rooms;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetRoomsResponse, status, rooms)// this automatically generates to_json and from_json functions for custom types


struct GetPlayersInRoomResponse
{
	Status status;
	std::vector<std::string> players;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetPlayersInRoomResponse, status, players)// this automatically generates to_json and from_json functions for custom types


struct GetHighScoreResponse
{
	Status status;
	std::vector<std::string> statistics;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetHighScoreResponse, status, statistics)// this automatically generates to_json and from_json functions for custom types


struct GetPersonalStatsResponse
{
	Status status;
	std::vector<std::string> statistics;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetPersonalStatsResponse, status, statistics)// this automatically generates to_json and from_json functions for custom types

struct CloseRoomResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CloseRoomResponse, status)// this automatically generates to_json and from_json functions for custom types

struct StartGameResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StartGameResponse, status)// this automatically generates to_json and from_json functions for custom types

struct GetRoomStateResponse
{
	Status status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int questionCount;
	unsigned int answerTimeout;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetRoomStateResponse, status, hasGameBegun, players, questionCount, answerTimeout)// this automatically generates to_json and from_json functions for custom types

struct LeaveRoomResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LeaveRoomResponse, status)// this automatically generates to_json and from_json functions for custom types

struct LeaveGameResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LeaveGameResponse, status)// this automatically generates to_json and from_json functions for custom types

struct GetQuestionResponse
{
	Status status;
	std::string question;
	std::map<unsigned int, std::string> answers;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetQuestionResponse, status, question, answers)// this automatically generates to_json and from_json functions for custom types

struct SubmitAnswerResponse
{
	Status status;
	unsigned int correctAnswerID;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SubmitAnswerResponse, status, correctAnswerID)// this automatically generates to_json and from_json functions for custom types

struct PlayerResults
{
	std::string username;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	float averageAnswerTime;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerResults, username, correctAnswerCount, wrongAnswerCount, averageAnswerTime)// this automatically generates to_json and from_json functions for custom types

struct GetGameResultsResponse
{
	Status status;
	std::vector<PlayerResults> results;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetGameResultsResponse, status, results)// this automatically generates to_json and from_json functions for custom types

struct AddQuestionResponse
{
	Status status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(AddQuestionResponse, status)// this automatically generates to_json and from_json functions for custom types

struct GameData
{
	std::string username;
	bool isActive = true;
	Question currentQuestion;
	unsigned int questionNum = 0;
	unsigned int correctAnswerCount = 0;
	unsigned int wrongAnswerCount = 0;
	float averageAnswerTime = 0;
};


enum CODES
{
	//responses
	LOGIN_RESPONSE = 1,
	SIGNUP_RESPONSE,
	ERROR_RESPONSE,
	LOGOUT_RESPONSE,
	GET_ROOMS_RESPONSE,
	GET_PLAYERS_IN_ROOM_RESPONSE,
	JOIN_ROOM_RESPONSE,
	CREATE_ROOM_RESPONSE,
	HIGH_SCORE_RESPONSE,
	GET_PERSONAL_STATS_RESPONSE,
	CLOSE_ROOM_RESPONSE,
	START_GAME_RESPONSE,
	GET_ROOM_STATE_RESPONSE,
	LEAVE_ROOM_RESPONSE,
	LEAVE_GAME_RESPONSE,
	GET_QUESTION_RESPONSE,
	SUBMIT_ANSWER_RESPONSE,
	GET_GAME_RESULTS_RESPONSE,
	ADD_QUESTION_RESPONSE,

	//requests
	SIGNUP_REQUEST = 100,
	LOGIN_REQUEST,
	HIGH_SCORE_REQUEST,
	LOGOUT_REQUEST,
	GET_ROOMS_REQUEST,
	GET_PLAYERS_IN_ROOM_REQUEST,
	GET_PERSONAL_STATS_REQUEST,
	JOIN_ROOM_REQUEST,
	CREATE_ROOM_REQUEST,
	CLOSE_ROOM_REQUEST,
	START_GAME_REQUEST,
	GET_ROOM_STATE_REQUEST,
	LEAVE_ROOM_REQUEST,
	LEAVE_GAME_REQUEST,
	GET_QUESTION_REQUEST,
	SUBMIT_ANSWER_REQUEST,
	GET_GAME_RESULTS_REQUEST,
	ADD_QUESTION_REQUEST
};