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

    loginRequest loginRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(requestInfo.buffer);

    LoginStatus loginStatus = { m_loginManager.login(loginRequest.username, loginRequest.password) };

    LoginResponse response = { static_cast<unsigned int>(loginStatus) };
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}

RequestResult LoginRequestHandler::signup(RequestInfo requestInfo)
{
    RequestResult out;
    out.newHandler = nullptr; // TODO

    signupRequest signUpRequest = JsonRequestPacketDeserializer::deserializeSignupRequest(requestInfo.buffer);

    SignUpStatus signUpStatus = { m_loginManager.signup(signUpRequest.username, signUpRequest.password, signUpRequest.email) };

    SignupResponse response = { static_cast<unsigned int>(signUpStatus) };
    out.response = JsonResponsePacketSerializer::serializeResponse(response);
    return out;
}
