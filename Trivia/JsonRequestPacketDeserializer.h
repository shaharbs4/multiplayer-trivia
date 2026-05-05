#pragma once
#include "structs.h"

class JsonRequestPacketDeserializer
{
public:
	static LoginRequest deserializeLoginRequest(const std::vector<char>& buffer);
	static SignupRequest deserializeSignupRequest(const std::vector<char>& buffer);
	static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(const std::vector<char>& buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<char>& buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<char>& buffer);
};