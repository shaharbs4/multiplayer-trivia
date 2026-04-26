#include "LoginRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"


LoginRequestHandler::LoginRequestHandler(LoginManager& loginManager)
    : m_loginManager(loginManager)
{
}

bool LoginRequestHandler::isRequestRelevant(const RequestInfo requestInfo)
{
	return requestInfo.id == LOGIN || requestInfo.id == SIGNUP;
}

RequestResult LoginRequestHandler::handleRequest(const RequestInfo requestInfo)
{
    RequestResult res;

    if (requestInfo.id == LOGIN)
    {
        res = login(requestInfo);

    }
    else if (requestInfo.id == SIGNUP)
    {
        res = signup(requestInfo);
    }

    return res;
}

RequestResult LoginRequestHandler::login(RequestInfo requestInfo)
{
    RequestResult out;
    out.newHandler = nullptr; // TODO

    // this function will deserialize request info. execute the commands and return the result with s serialized buffer and a pointer to the next handle
    
    LoginResponse success = { static_cast<unsigned int>(LoginStatus::SUCCESS) }; // no sure about this
    out.response = JsonResponsePacketSerializer::serializeResponse(success);
    return out;
}

RequestResult LoginRequestHandler::signup(RequestInfo requestInfo)
{
    RequestResult out;
    out.newHandler = nullptr; // TODO

    // this function will deserialize request info. execute the commands and return the result with s serialized buffer and a pointer to the next handle

    SignupResponse success = { static_cast<unsigned int>(SignUpStatus::SUCCESS) }; // no sure about this
    out.response = JsonResponsePacketSerializer::serializeResponse(success);
    return out;
}
