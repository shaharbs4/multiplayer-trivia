#include "LoginRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "RequestHandlerFactory.h"

LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& handlerfactory)
    : m_handlerfactory(handlerfactory)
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

    loginRequest loginRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(requestInfo.buffer);

    LoginStatus loginStatus = { m_handlerfactory.getLoginManager().login(loginRequest.username, loginRequest.password) };

    LoginResponse response = { static_cast<unsigned int>(loginStatus) };
    // If sign up succeeded, create a new handler for the user, otherwise keep nullptr
    out.newHandler = (loginStatus == LoginStatus::SUCCESS) ? m_handlerfactory.createMenuRequestHandler() : nullptr;
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}

RequestResult LoginRequestHandler::signup(RequestInfo requestInfo)
{
    RequestResult out;

    signupRequest signUpRequest = JsonRequestPacketDeserializer::deserializeSignupRequest(requestInfo.buffer);

    SignUpStatus signUpStatus = { m_handlerfactory.getLoginManager().signup(signUpRequest.username, signUpRequest.password, signUpRequest.email) };

    SignupResponse response = { static_cast<unsigned int>(signUpStatus) };
    // If sign up succeeded, create a new handler for the user, otherwise keep nullptr
    out.newHandler = (signUpStatus == SignUpStatus::SUCCESS) ? m_handlerfactory.createMenuRequestHandler() : nullptr;
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}
