#include "LoginManager.h"

LoginManager::LoginManager(IDatabase* db)
	: m_database(db)
{
}

SignUpStatus LoginManager::signup(const std::string& username, const std::string& password, const std::string& email)
{
	bool userCreated = m_database->doesUserExist(username); //checking it worked
	if (!userCreated)
	{
		m_database->addNewUser(username, password, email);
		return SignUpStatus::SUCCESS;
	}
	else
	{
		return SignUpStatus::FAIL;
	}
}

LoginStatus LoginManager::login(const std::string& username, const std::string& password)
{
	bool userExist = m_database->doesUserExist(username);
	if (!userExist)
	{
		return LoginStatus::USER_NOT_EXIST;
	}
	bool correctPassword = m_database->doesPasswordMatch(username, password);
	if (!correctPassword)
	{
		return LoginStatus::WRONG_PASSWORD;
	}
	// no problem
	return LoginStatus::SUCCESS;
}

void LoginManager::logout(const std::string& username)
{
	for (auto it = m_loggedUsers.begin(); it != m_loggedUsers.end(); it++)
	{
		if (it->getUsername() == username)
		{
			m_loggedUsers.erase(it);
			break;
		}
	}
}
