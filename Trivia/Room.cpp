#include "Room.h"

Room::Room(const RoomData& metadata):
	m_metadata(metadata)
{
}

bool Room::addUser(const LoggedUser& user)
{
	std::lock_guard<std::mutex> lock(m_lockUsers);
	if (m_users.size() < m_metadata.maxPlayers) // cheking if the room is full
	{
		m_users.push_back(user);
		return true;
	}
	return false; // room is full
}

void Room::removeUser(const LoggedUser& user)
{
	std::lock_guard<std::mutex> lock(m_lockUsers);
	auto it = std::find(m_users.begin(), m_users.end(), user);
	if (it != m_users.end())
	{
		m_users.erase(it);
	}
}

std::vector<std::string> Room::getAllUsers() const
{
	std::vector<std::string> usernames;
	{
		std::lock_guard<std::mutex> lock(m_lockUsers);
		for (const auto& user : m_users)
		{
			usernames.push_back(user.getUsername());
		}
	}
	return usernames;
}

RoomData Room::getData() const
{
	std::lock_guard<std::mutex> lock(m_lockUsers);
	return m_metadata;
}

void Room::setData(const RoomData& roomData)
{
	m_metadata = roomData;
}
