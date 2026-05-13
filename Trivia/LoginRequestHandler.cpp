#include "LoginRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "RequestHandlerFactory.h"

#include <iostream>
LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& handlerfactory)
    : m_handlerfactory(handlerfactory)
{
}

bool LoginRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
    return requestInfo.id == LOGIN_REQUEST || requestInfo.id == SIGNUP_REQUEST;
}

RequestResult LoginRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
    RequestResult res;
    if (requestInfo.id == LOGIN_REQUEST)
    {
        res = login(requestInfo);
    }
    else if (requestInfo.id == SIGNUP_REQUEST)
    {
        res = signup(requestInfo);
    }

    return res;
}

RequestResult LoginRequestHandler::login(const RequestInfo& requestInfo)
{
    RequestResult out;
    out.newHandler = nullptr;//default to nullptr

    LoginRequest loginRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(requestInfo.buffer);
    
    LoginStatus loginStatus = { m_handlerfactory.getLoginManager().login(loginRequest.username, loginRequest.password) };

    LoginResponse response = { static_cast<unsigned int>(loginStatus) };
    //create a new handler for the user
	LoggedUser user(loginRequest.username);
    out.newHandler = (loginStatus == LoginStatus::SUCCESS) ? m_handlerfactory.createMenuRequestHandler(user) : static_cast<IRequestHandler*>(this);
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}

RequestResult LoginRequestHandler::signup(const RequestInfo& requestInfo)
{
    RequestResult out;
	out.newHandler = nullptr;//default to nullptr

    SignupRequest signUpRequest = JsonRequestPacketDeserializer::deserializeSignupRequest(requestInfo.buffer);

    SignUpStatus signUpStatus = { m_handlerfactory.getLoginManager().signup(signUpRequest.username, signUpRequest.password, signUpRequest.email) };

    SignupResponse response = { static_cast<unsigned int>(signUpStatus) };
    //create a new handler for the user
	LoggedUser user(signUpRequest.username);
    out.newHandler = (signUpStatus == SignUpStatus::SUCCESS) ? m_handlerfactory.createMenuRequestHandler(user) : static_cast<IRequestHandler*>(this);
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}
