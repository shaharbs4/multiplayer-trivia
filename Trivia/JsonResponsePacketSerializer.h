#pragma once
#include "structs.h"
#include <cstring>

class JsonResponsePacketSerializer
{
public:
	template <typename T>
	static std::vector<char> serializeResponse(const T& response, int code);

private:
	static void buildBuffer(const std::string& jsonString, unsigned char responseCode, std::vector<char>& protocol);
};

using json = nlohmann::json;

template<typename T>
inline std::vector<char> JsonResponsePacketSerializer::serializeResponse(const T& response, int code)
{
	std::vector<char> protocol;
	json j = response; //convert it to json
	std::string jsonString = j.dump(); //convert json into string

	buildBuffer(jsonString, code, protocol);

	return protocol;
}
