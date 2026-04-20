#pragma comment (lib, "ws2_32.lib")
#include "Server.h"
#include "Communicator.h"
#include <format>



void Server::run()
{

	try
	{

		m_communicator.startHandleRequests();
	}
	catch (std::exception& e)
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}
	while (true) // main thread
	{
		std::cout << "main thread started " << std::endl;
		std::string console;
		std::cin >> console;
		if (console == "EXIT")
		{
			exit(0);
		}
	}
}
