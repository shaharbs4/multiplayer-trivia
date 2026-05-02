#pragma once

#include <WinSock2.h>
#include <Windows.h>
#include <string>
#include <iostream>
#include <thread>
#include <map>
#include "LoginRequestHandler.h"
#include "structs.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include <mutex>

constexpr int PORT = 6767;

class Communicator
{
public:
	Communicator(RequestHandlerFactory& handlerfactory);
	~Communicator();
	void startHandleRequests();

private:
	void bindAndListen();
	void handleNewClient(SOCKET clientSocket);

	RequestHandlerFactory& m_handlerfactory;
	SOCKET m_serverSocket;
	std::map<SOCKET, IRequestHandler*> m_clients;
	std::mutex m_lockClients;
};

