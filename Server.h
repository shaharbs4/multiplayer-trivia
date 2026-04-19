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

class Server
{
public:
	Server();
	~Server();
	void serve(int port);
	// getters
	std::map<std::string, SOCKET>& getConnectedUsers();
	std::mutex& getConnectedUsersLock();
private:

	void acceptClient();
	void clientHandler(SOCKET clientSocket);
	//my functions
	void clientUpdate(SOCKET sc, std::string firstUserName);
	//end of my functions
	SOCKET _serverSocket;


};

