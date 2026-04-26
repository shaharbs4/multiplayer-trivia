#pragma once
#include <string>
#include <vector>

class IDatabse
{
public:
	virtual ~IDatabse() = default;
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual int doesUserExist(const std::string& userName) = 0;
	virtual int doesPasswordMatch(const std::string& userName, const std::string& password) = 0;
	virtual int addNewUser(const std::string& userName, const std::string& password, const std::string& email) = 0;
};