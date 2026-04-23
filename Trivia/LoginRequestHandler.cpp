#include "LoginRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"

bool LoginRequestHandler::isRequestRelevant(const RequestInfo requestInfo)
{
	return requestInfo.id == LOGIN || requestInfo.id == SIGNUP;
}

RequestResult LoginRequestHandler::handleRequest(const RequestInfo requestInfo)
{
    RequestResult res;

    if (requestInfo.id == LOGIN)
    {
        loginRequest loginReq = JsonRequestPacketDeserializer::deserializeLoginRequest(requestInfo.buffer);

		//need to create result for login request using serializer

    }
    else if (requestInfo.id == SIGNUP)
    {
        signupRequest signReq = JsonRequestPacketDeserializer::deserializeSignupRequest(requestInfo.buffer);

		//need to create result for signup request using serializer
    }

    return res;
}
