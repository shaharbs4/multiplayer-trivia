#include "LoginManager.h"
#include <algorithm>

LoginManager::LoginManager(IDatabase& db)
	: m_database(db)
{
}

SignUpStatus LoginManager::signup(const std::string& username, const std::string& password, const std::string& email)
{
	bool userCreated = m_database.doesUserExist(username); //checking it worked
	if (!userCreated)
	{
		m_database.addNewUser(username, password, email);
		std::lock_guard<std::mutex> lgUsers(m_lockUsers);
		m_loggedUsers.push_back(LoggedUser(username));
		return SignUpStatus::SUCCESS;
	}
	else
	{
		return SignUpStatus::FAIL;
	}
}

LoginStatus LoginManager::login(const std::string& username, const std::string& password)
{
	bool userExist = m_database.doesUserExist(username);
	if (!userExist)
	{
		return LoginStatus::USER_NOT_EXIST;
	}
	bool correctPassword = m_database.doesPasswordMatch(username, password);
	if (!correctPassword)
	{
		return LoginStatus::WRONG_PASSWORD;
	}
	// no problem
	std::lock_guard<std::mutex> lgUsers(m_lockUsers);
	m_loggedUsers.push_back(LoggedUser(username));
	return LoginStatus::SUCCESS;
}

void LoginManager::logout(const std::string& username)
{
	std::lock_guard<std::mutex> lgUsers(m_lockUsers);

	auto it = std::find(m_loggedUsers.begin(), m_loggedUsers.end(), LoggedUser(username));
	if (it != m_loggedUsers.end())
	{
		m_loggedUsers.erase(it);
	}
}
