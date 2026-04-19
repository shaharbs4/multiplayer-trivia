#pragma once
#include <ctime>
#include <vector>
#include "IRequestHandler.h"

class IRequestHandler;

struct RequestInfo
{
	char id;
	time_t receivalTime;
	std::vector<char> buffer;
};

struct RequestResult
{
	std::vector<char> respone;
	IRequestHandler* newHandler;

};