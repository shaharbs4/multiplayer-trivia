#include "JsonRequestPacketDeserializer.h"
#include "LoginRequestHandler.h"
#include "json.hpp"
using json = nlohmann::json;

// Deserialize a login request from a byte buffer to json.
loginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());

    //string to json
    json j = json::parse(jsonStr);

    loginRequest req;
    req.username = j["username"];
    req.password = j["password"];

    return req;
}

// Deserialize a signup request from a byte buffer to json.
signupRequest JsonRequestPacketDeserializer::deserializeSignupRequest(const std::vector<char>& buffer)
{
    //bytes to string
    std::string jsonStr(buffer.begin(), buffer.end());
    
    //string to json
    json j = json::parse(jsonStr);

    signupRequest req;
    req.username = j["username"];
    req.password = j["password"];
    req.email = j["email"];

    return req;
}
