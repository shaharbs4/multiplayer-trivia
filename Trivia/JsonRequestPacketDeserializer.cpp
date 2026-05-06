#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "json.hpp"
using json = nlohmann::json;

// Deserialize a login request from a byte buffer to json.
LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());

    //string to json
    json j = json::parse(jsonStr);

    LoginRequest req {
        j.at("username"),
		j.at("password")
    };

    return req;
}

// Deserialize a signup request from a byte buffer to json.
SignupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());
    
    //string to json
    json j = json::parse(jsonStr);

    SignupRequest req {
		j.at("username"),
		j.at("password"),
        j.at("email")
	};

    return req;
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());

    //string to json
    json j = json::parse(jsonStr);

    GetPlayersInRoomRequest req{
        j.at("roomId")
    };

    return req;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());

    //string to json
    json j = json::parse(jsonStr);

    JoinRoomRequest req{
        j.at("roomId")
    };

    return req;
}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());

    //string to json
    json j = json::parse(jsonStr);

    CreateRoomRequest req{
        j.at("roomName"),
        j.at("maxUsers"),
        j.at("questionCount"),
        j.at("answerTimeout")
    };

    return req;
}
