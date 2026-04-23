#pragma once
#include "IRequestHandler.h"
class LoginRequestHandler : public IRequestHandler
{
public:
	~LoginRequestHandler() override = default;
	bool isRequestRelevant(const RequestInfo requestInfo) override;
	RequestResult handleRequest(const RequestInfo requestInfo) override;
};