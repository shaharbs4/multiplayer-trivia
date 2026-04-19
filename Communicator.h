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

#define PORT 6767
class Communicator
{
public:
	Communicator();
	~Communicator();
	void serve();
private:

	void acceptClient();
	void clientHandler(SOCKET clientSocket);
	SOCKET _serverSocket;


};

