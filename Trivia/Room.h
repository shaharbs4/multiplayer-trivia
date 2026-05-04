#pragma once
#include "structs.h"
#include "LoggedUser.h"
#include <mutex>

class Room
{
public:
	Room(const RoomData& metadata);
	~Room() = default;

	void addUser(const LoggedUser& user);
	void removeUser(const LoggedUser& user);
	std::vector<std::string> getAllUsers();
	RoomData getData() const;

private:
	RoomData m_metadata;
	std::vector<LoggedUser> m_users;
	mutable std::mutex m_lockUsers;//mutable because getData is const but it needs to lock the users to get the data
};