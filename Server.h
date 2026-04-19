#pragma once

#include <WinSock2.h>
#include <Windows.h>
#include <string>
#include <iostream>
#include <queue>
#include <map>
#include <array>
#include <sstream> 
#include <thread>
#include <format>
#include <fstream>
#include <mutex>
#include "Helper.h"

class Server
{
public:
	Server();
	~Server();
	void serve(int port);
	// getters
	std::queue < std::array<std::string, 3>>& getMessageQueue();
	std::mutex& getMessageQueueLock();
	std::condition_variable& getMessageQueueCV();
	std::map<std::string, SOCKET>& getConnectedUsers();
	std::mutex& getConnectedUsersLock();
private:

	void acceptClient();
	void clientHandler(SOCKET clientSocket);
	//my functions
	std::string logIn(SOCKET sc);
	void clientUpdate(SOCKET sc, std::string firstUserName);
	//end of my functions
	SOCKET _serverSocket;

	std::map<std::string, SOCKET> _connectedUsers; 
	std::mutex _connectedUsersLock;

	std::queue < std::array <std::string, 3> > _messageQueue; // template of array is: {src, dest, message}

	std::mutex _messageQueueLock; 
	std::condition_variable _messageQueueCV;

};

