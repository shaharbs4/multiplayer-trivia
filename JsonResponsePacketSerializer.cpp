#include "JsonResponsePacketSerializer.h"

using json = nlohmann::json;
std::vector<char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse errResponse)
{
    std::vector<char> serialized;
    json j = errResponse; //convert it to json
    std::string jsonString = j.dump(); //convert it into string

    uint32_t messageLen = jsonString.length(); //uint32->making sure it is exactly 4 bytes
    char bytes[4]; // bytes[0] = least significant bit. bytes[3] = most significant bit
    std::memcpy(bytes, &messageLen, 4); //splitting up the 4 bytes
    serialized.push_back(ERROR_RESPONSE);
    for (int i = 0; i < 4; i++)
    {
        serialized.push_back(bytes[i]); //NOTE: remember the order in which the int bytes are stored
    }
    for (int i = 0; i < messageLen; i++)
    {
        serialized.push_back(jsonString[i]);
    }
    return serialized;
}
