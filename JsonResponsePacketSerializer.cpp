#include "JsonResponsePacketSerializer.h"

using json = nlohmann::json;

std::vector<char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse errResponse)
{
    std::vector<char>() serialized;
    json j = errResponse; //convert it to json
    std::string s = j.dump(); //convert it into string

    return ;
}
