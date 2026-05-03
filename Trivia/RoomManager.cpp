#include "RoomManager.h"

void RoomManager::createRoom(const RoomData& metadata, const LoggedUser& owner)
{
	Room newRoom(metadata);
	newRoom.addUser(owner);
	std::lock_guard<std::mutex> lock(m_lockRooms);
	m_rooms.emplace(std::piecewise_construct, std::forward_as_tuple(metadata.id), std::forward_as_tuple(metadata));//the only way it worked
}

void RoomManager::deleteRoom(unsigned int ID)
{
	std::lock_guard<std::mutex> lock(m_lockRooms);
	auto it = m_rooms.find(ID);
	if (it == m_rooms.end())
		throw std::runtime_error("Room not found");

	m_rooms.erase(ID);
}

RoomStatus RoomManager::getRoomStatus(unsigned int ID)
{
	std::lock_guard<std::mutex> lock(m_lockRooms);
	auto it = m_rooms.find(ID);
	if (it == m_rooms.end())
		throw std::runtime_error("Room not found");
	
	return it->second.getData().status;
}

std::vector<RoomData> RoomManager::getRooms()
{
	std::vector<RoomData> rooms;
	std::lock_guard<std::mutex> lock(m_lockRooms);
	for (const auto& pair : m_rooms)
	{
		rooms.push_back(pair.second.getData());
	}
	return rooms;
}

const Room& RoomManager::getRoom(unsigned int ID)
{
	std::lock_guard<std::mutex> lock(m_lockRooms);
	auto it = m_rooms.find(ID);
	if (it == m_rooms.end())
		throw std::runtime_error("Room not found");
	
	return it->second;
}
