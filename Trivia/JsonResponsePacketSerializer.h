#pragma once
#include "structs.h"
#include <cstring>

class JsonResponsePacketSerializer
{
public:
	static std::vector<char> serializeResponse(const ErrorResponse& errResponse);
	static std::vector<char> serializeResponse(const LoginResponse& loginResponse);
	static std::vector<char> serializeResponse(const SignupResponse& signupResponse);

	static std::vector<char> serializeResponse(const LogoutResponse& logoutResponse);
	static std::vector<char> serializeResponse(const GetRoomsResponse& getRoomResponse);
	static std::vector<char> serializeResponse(const GetPlayersInRoomResponse& getPlayersInRoomResponse);
	static std::vector<char> serializeResponse(const JoinRoomResponse& joinRoomResponse);
	static std::vector<char> serializeResponse(const CreateRoomResponse& createRoomResponse);
	static std::vector<char> serializeResponse(const GetHighScoreResponse& getHighScoreResponse);
	static std::vector<char> serializeResponse(const GetPersonalStatsResponse& getPersonalStatsResponse);

private:
	static void buildBuffer(const std::string& jsonString, unsigned char responseCode, std::vector<char>& protocol);
};