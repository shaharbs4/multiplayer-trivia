#pragma comment (lib, "ws2_32.lib")
#include "Server.h"
#include "Communicator.h"
#include <format>



Server::Server(IDatabase* database):
	m_database(database), m_handlerfactory(database), m_communicator(m_handlerfactory)
{
}

void Server::run()
{

	try
	{
		std::thread server(&Communicator::startHandleRequests, &m_communicator);
		server.detach();
	}
	catch (std::exception& e)
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}
	while (true) // main thread
	{
		std::cout << "main thread ;) " << std::endl;
		std::string console;
		std::cin >> console;
		if (console == "EXIT")
		{
			exit(0);
		}
	}
}
