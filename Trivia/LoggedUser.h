#pragma once
#include <string>

class LoggedUser
{
public:
	LoggedUser() = default;
	LoggedUser(const std::string& username);
	const std::string& getUsername() const;
	bool operator==(const LoggedUser& other) const;//for finding the user in the vector of logged users when logging out

private:
	std::string m_username;
};