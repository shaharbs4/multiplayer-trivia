#pragma once
#include "structs.h"
#include "Room.h"
#include <mutex>
#include <map>

class RoomManager
{
public:
	RoomManager() = default;
	~RoomManager() = default;
	void createRoom(const RoomData& metadata, const LoggedUser& owner);
	void deleteRoom(unsigned int ID);
	RoomStatus getRoomStatus(unsigned int ID);
	std::vector<RoomData> getRooms();
	const Room& getRoom(unsigned int ID);

private:
	std::map<unsigned int, Room> m_rooms;
	mutable std::mutex m_lockRooms;//mutable because getRoom is const but it needs to lock the rooms to get the data
};