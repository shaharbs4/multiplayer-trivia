#pragma once
#include "structs.h"

class JsonRequestPacketDeserializer
{
public:
	template<typename T>
	static T deserializeRequest(const std::vector<char>& buffer);
};

using json = nlohmann::json;

template<typename T>
inline T JsonRequestPacketDeserializer::deserializeRequest(const std::vector<char>& buffer)
{
	//bytes to string
	std::string jsonStr(buffer.begin(), buffer.end());

	//string to json
	json j = json::parse(jsonStr);

	return j.get<T>();
}
