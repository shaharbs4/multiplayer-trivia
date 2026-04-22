#include "JsonResponsePacketSerializer.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonResponsePacketSerializer.h"

using json = nlohmann::json;

std::vector<char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse errResponse)
{
    std::vector<char> protocol;
    json j = errResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

    uint32_t messageLen = jsonString.length(); //uint32->making sure it is exactly 4 bytes
    char bytes[4]; // bytes[0] = least significant bit. bytes[3] = most significant bit
    std::memcpy(bytes, &messageLen, 4); //splitting up the 4 bytes
    protocol.push_back(ERROR_RESPONSE); // first byte is the code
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
    return protocol;
}

std::vector<char> JsonResponsePacketSerializer::serializeResponse(LoginResponse loginResponse)
{
    std::vector<char> protocol;
    json j = loginResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

    uint32_t messageLen = jsonString.length(); //uint32->making sure it is exactly 4 bytes
    char bytes[4]; // bytes[0] = least significant bit. bytes[3] = most significant bit
    std::memcpy(bytes, &messageLen, 4); //splitting up the 4 bytes
    protocol.push_back(LOGIN_RESPONSE); // first byte is the code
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
    return protocol;
}

std::vector<char> JsonResponsePacketSerializer::serializeResponse(SignupResponse signupResponse)
{
    std::vector<char> protocol;
    json j = signupResponse; //convert it to json
    std::string jsonString = j.dump(); //convert json into string

    uint32_t messageLen = jsonString.length(); //uint32->making sure it is exactly 4 bytes
    char bytes[4]; // bytes[0] = least significant bit. bytes[3] = most significant bit
    std::memcpy(bytes, &messageLen, 4); //splitting up the 4 bytes
    protocol.push_back(SIGNUP_RESPONSE); // first byte is the code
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
    return protocol;
}
