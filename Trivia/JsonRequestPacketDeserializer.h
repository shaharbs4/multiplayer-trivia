#pragma once
#include "structs.h"

class JsonRequestPacketDeserializer
{
public:
	static LoginRequest deserializeLoginRequest(const std::vector<char>& buffer);
	static SignupRequest deserializeSignupRequest(const std::vector<char>& buffer);
};