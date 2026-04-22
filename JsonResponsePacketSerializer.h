#pragma once
#include "structs.h"

class JsonResponsePacketSerializer
{
public:
	static std::vector<char> serializeResponse(ErrorResponse errResponse); 
	static std::vector<char> serializeResponse(LoginResponse loginResponse);
	static std::vector<char> serializeResponse(SignupResponse signupResponse);
};