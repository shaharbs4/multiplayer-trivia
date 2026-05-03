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
	FAIL=0,
	SUCCESS
};

struct ErrorResponse
{
	std::string message;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ErrorResponse, message) // this automatically generates to_json and from_json functions for custom types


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

enum CODES
{
	LOGIN_RESPONSE = 1,
	SIGNUP_RESPONSE,
	ERROR_RESPONSE,
	SIGNUP = 100,
	LOGIN,
	HIGH_SCORE_REQUEST,
	LOGOUT_REQUEST,
	GET_ROOM_REQUEST
};