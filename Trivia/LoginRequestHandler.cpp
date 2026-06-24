#include "LoginRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "RequestHandlerFactory.h"
#include <iostream>
// for hashing bonus
#include <cryptopp/sha.h> 
#include <cryptopp/pwdbased.h>
#include <cryptopp/hex.h>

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

    LoginRequest loginRequest = JsonRequestPacketDeserializer::deserializeRequest<LoginRequest>(requestInfo.buffer);

	std::string passwordHash = hashPassword(loginRequest.password, loginRequest.username); // use username as salt
    Status loginStatus = { m_handlerfactory.getLoginManager().login(loginRequest.username, passwordHash) };

    LoginResponse response = { loginStatus };
    //create a new handler for the user
	LoggedUser user(loginRequest.username);
    out.newHandler = (loginStatus == Status::SUCCESS) ? m_handlerfactory.createMenuRequestHandler(user) : static_cast<IRequestHandler*>(this);
    out.response = JsonResponsePacketSerializer::serializeResponse(response, LOGIN_RESPONSE);
    return out;
}

RequestResult LoginRequestHandler::signup(const RequestInfo& requestInfo)
{
    RequestResult out;
	out.newHandler = nullptr;//default to nullptr

    SignupRequest signUpRequest = JsonRequestPacketDeserializer::deserializeRequest<SignupRequest>(requestInfo.buffer);

	std::string passwordHash = hashPassword(signUpRequest.password, signUpRequest.username); // use username as salt
    Status signUpStatus = { m_handlerfactory.getLoginManager().signup(signUpRequest.username, passwordHash, signUpRequest.email) };

    SignupResponse response = { signUpStatus };
    //create a new handler for the user
	LoggedUser user(signUpRequest.username);
    out.newHandler = (signUpStatus == Status::SUCCESS) ? m_handlerfactory.createMenuRequestHandler(user) : static_cast<IRequestHandler*>(this);
    out.response = JsonResponsePacketSerializer::serializeResponse(response, SIGNUP_RESPONSE);
    return out;
}

std::string LoginRequestHandler::hashPassword(const std::string& password, const std::string& salt)
{

    byte derived[32]; // 256 bits

    CryptoPP::PKCS5_PBKDF2_HMAC<CryptoPP::SHA256> pbkdf;
    pbkdf.DeriveKey(
        derived, sizeof(derived),
        0,
        (const byte*)password.data(), password.size(),
        (const byte*)salt.data(), salt.size(), // salt adds security
        100000  // iterations
    );

    // convert raw bytes to hex string for DB storage
    std::string hex;
    CryptoPP::HexEncoder encoder(new CryptoPP::StringSink(hex));
    encoder.Put(derived, sizeof(derived));
    encoder.MessageEnd();

    return hex; // 64-character hex string, safe to store as TEXT in SQLite
}
