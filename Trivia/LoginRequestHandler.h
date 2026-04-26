#pragma once
#include "IRequestHandler.h"
#include "LoginManager.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	LoginRequestHandler(LoginManager& loginManager);
	~LoginRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo requestInfo) override;
	RequestResult handleRequest(const RequestInfo requestInfo) override;

private:
	LoginManager& m_loginManager;
	RequestResult login(RequestInfo requestInfo);
	RequestResult signup(RequestInfo requestInfo);
};