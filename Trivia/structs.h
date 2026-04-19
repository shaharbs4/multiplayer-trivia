#pragma once
#include <ctime>
#include <vector>
struct RequestInfo
{
	char id;
	time_t receivalTime;
	std::vector<char> buffer;
};

struct RequestResult
{
	std::vector<char> respone;


};