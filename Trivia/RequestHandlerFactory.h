#pragma once
#include "LoginManager.h"
#include "LoginRequestHandler.h"
#include "IDatabase.h"
#include "MenuRequestHandler.h"

class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDatabase& database);
	~RequestHandlerFactory() = default;

	LoginRequestHandler* createLoginRequestHandler();
	LoginManager& getLoginManager();

	MenuRequestHandler* createMenuRequestHandler();

private:
	LoginManager m_loginManager;
	IDatabase& m_database;
};