#pragma once
#include <ctime>
#include <vector>
#include <string>
#include "json.hpp"

class IRequestHandler;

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

struct SignupRequest
{
	std::string username;
	std::string password;
	std::string email;
};

struct GetPlayersInRoomRequest
{
	unsigned int roomId;
};

struct JoinRoomRequest
{
	unsigned int roomId;
};

struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeout;
};

struct LoginResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LoginResponse, status) // this automatically generates to_json and from_json functions for custom types

enum class LoginStatus
{
	USER_NOT_EXIST = 0,
	WRONG_PASSWORD,
	SUCCESS
};
struct SignupResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SignupResponse, status) // this automatically generates to_json and from_json functions for custom types

enum class SignUpStatus
{
	FAIL = 0,
	SUCCESS
};

struct ErrorResponse
{
	std::string message;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ErrorResponse, message) // this automatically generates to_json and from_json functions for custom types

enum class RoomStatus
{
	ACTIVE = 0,
	INACTIVE
};

struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	RoomStatus status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RoomData, id, name, maxPlayers, numOfQuestionsInGame, timePerQuestion, status)// this automatically generates to_json and from_json functions for custom types

struct LogoutResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LogoutResponse, status)// this automatically generates to_json and from_json functions for custom types


struct JoinRoomResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JoinRoomResponse, status)// this automatically generates to_json and from_json functions for custom types


struct CreateRoomResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CreateRoomResponse, status)// this automatically generates to_json and from_json functions for custom types


struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetRoomsResponse, status, rooms)// this automatically generates to_json and from_json functions for custom types


struct GetPlayersInRoomResponse
{
	std::vector<std::string> players;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetPlayersInRoomResponse, players)// this automatically generates to_json and from_json functions for custom types


struct GetHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetHighScoreResponse, status, statistics)// this automatically generates to_json and from_json functions for custom types


struct GetPersonalStatsResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GetPersonalStatsResponse, status, statistics)// this automatically generates to_json and from_json functions for custom types


struct Question
{
	std::string difficulty;
	std::string category;
	std::string question;
	std::string correctAnswer;
	std::string incorrectAnswer1;
	std::string incorrectAnswer2;
	std::string incorrectAnswer3;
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

	//requests
	SIGNUP_REQUEST = 100,
	LOGIN_REQUEST,
	HIGH_SCORE_REQUEST,
	LOGOUT_REQUEST,
	GET_ROOMS_REQUEST,
	GET_PLAYERS_IN_ROOM_REQUEST,
	GET_PERSONAL_STATS_REQUEST,
	JOIN_ROOM_REQUEST
};