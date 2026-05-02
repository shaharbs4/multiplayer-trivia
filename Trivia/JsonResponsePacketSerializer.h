#pragma once
#include "structs.h"
#include <cstring>

class JsonResponsePacketSerializer
{
public:
	static std::vector<char> serializeResponse(const ErrorResponse& errResponse);
	static std::vector<char> serializeResponse(const LoginResponse& loginResponse);
	static std::vector<char> serializeResponse(const SignupResponse& signupResponse);

private:
	static void buildBuffer(const std::string& jsonString, unsigned char responseCode, std::vector<char>& protocol);
};