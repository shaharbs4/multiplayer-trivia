#pragma once
#include <ctime>
#include <vector>
#include <string>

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

struct SignupResponse
{
	unsigned int status;
};

struct ErrorResponse
{
	std::string message;
};