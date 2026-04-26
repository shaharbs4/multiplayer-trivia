#pragma once
#include <string>
#include <vector>

class IDatabse
{
public:
	virtual ~IDatabse() = default;
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual bool doesUserExist(const std::string& userName) = 0;
	virtual bool doesPasswordMatch(const std::string& userName, const std::string& password) = 0;
	virtual bool addNewUser(const std::string& userName, const std::string& password, const std::string& email) = 0;
};