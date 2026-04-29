#pragma once
#include "IDatabase.h"
#include "LoggedUser.h"
#include "structs.h"
#include <mutex>
class LoginManager
{
public:
	LoginManager(IDatabase* db);
	~LoginManager() = default;
	SignUpStatus signup(const std::string& username, const std::string& password, const std::string& email);
	LoginStatus login(const std::string& username, const std::string& password);
	void logout(const std::string& username);

private:
	IDatabase* m_database;
	std::vector<LoggedUser> m_loggedUsers; 
	std::mutex m_lockUsers;
};