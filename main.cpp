#pragma comment (lib, "ws2_32.lib")

#include "Communicator.h"
#include "WSAInitializer.h"
#include <format>

int main()
{
	WSAInitializer wsaInit;
	Communicator myServer;
	try
	{
		
		myServer.startHandleRequests();
	}
	catch (std::exception& e)
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}
	while (true) // main thread
	{
		std::cout << "main thread started " << std::endl;
	}
	system("PAUSE");
	return 0;
}