#pragma once
#include "IDatabase.h"
#include "LoggedUser.h"
#include "structs.h"

class LoginManager
{
public:
	LoginManager(IDatabse* db);
	~LoginManager() = default;
	SignUpStatus signup(const std::string& username, const std::string& password, const std::string& email);
	LoginStatus login(const std::string& username, const std::string& password);
	void logout(const std::string& username);

private:
	IDatabse* m_database;
	std::vector<LoggedUser> m_loggedUsers; 
};