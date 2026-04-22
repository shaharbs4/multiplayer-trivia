#pragma once
#include "structs.h"

class JsonRequestPacketDeserializer
{
	public:
	static loginRequest deserializeLoginRequest(const std::vector<char>& buffer);
	static signupRequest deserializeSignupRequest(const std::vector<char>& buffer);
};