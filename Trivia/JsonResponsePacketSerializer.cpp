#include "JsonResponsePacketSerializer.h"

using json = nlohmann::json;

std::vector<char> JsonResponsePacketSerializer::serializeResponse(const ErrorResponse& errResponse)
{
    std::vector<char> protocol;
    json j = errResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

    buildBuffer(jsonString, ERROR_RESPONSE, protocol);

    return protocol;
}

std::vector<char> JsonResponsePacketSerializer::serializeResponse(const LoginResponse& loginResponse)
{
    std::vector<char> protocol;
    json j = loginResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

	buildBuffer(jsonString, LOGIN_RESPONSE, protocol);

    return protocol;
}

std::vector<char> JsonResponsePacketSerializer::serializeResponse(const SignupResponse& signupResponse)
{
    std::vector<char> protocol;
    json j = signupResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

    buildBuffer(jsonString, SIGNUP_RESPONSE, protocol);

    return protocol;
}

void JsonResponsePacketSerializer::buildBuffer(const std::string& jsonString, unsigned char responseCode, std::vector<char>& protocol)
{
    uint32_t messageLen = jsonString.length(); //uint32->making sure it is exactly 4 bytes
    char bytes[4] = { 0 }; // bytes[0] = least significant bit. bytes[3] = most significant bit
    std::memcpy(bytes, &messageLen, 4); //splitting up the 4 bytes
    protocol.push_back(responseCode); // first byte is the code
    for (int i = 0; i < 4; i++)
    {
        // next 4 bytes are the message length
        protocol.push_back(bytes[i]); //NOTE: remember the order in which the int bytes are stored when interpreting the message length
    }
    for (int i = 0; i < messageLen; i++)
    {
        // rest is message
        protocol.push_back(jsonString[i]);
	}
}
