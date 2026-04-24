#include "LoginManager.h"

SignUpStatus loginManager::signup(const std::string& username, const std::string& password, const std::string& email)
{
	m_database->addNewUser(username, password, email);
	bool userCreated = m_database->doesUserExist(username); //checking it worked
	if (userCreated)
	{
		return SignUpStatus::SUCCESS;
	}
	else
	{
		return SignUpStatus::FAIL;
	}
}
