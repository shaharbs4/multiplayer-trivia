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
	IRequestHandler* newHandler;

};

struct loginRequest
{
	std::string username;
	std::string password;
};

struct signupRequest
{
	std::string username;
	std::string password;
	std::string email;
};

enum CODES
{
	SIGNUP = 100,
	LOGIN
}

struct LoginResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LoginResponse, status)

struct SignupResponse
{
	unsigned int status;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SignupResponse, status)

struct ErrorResponse
{
	std::string message;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ErrorResponse, message)

enum code
{
	LOGIN_RESPONSE = 91,
	SIGNUP_RESPONSE = 92,
	ERROR_RESPONSE = 93

};