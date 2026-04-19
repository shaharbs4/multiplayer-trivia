#pragma comment (lib, "ws2_32.lib")

#include "Server.h"
#include "WSAInitializer.h"
#include <format>

#define PORT 6767
int main()
{
	WSAInitializer wsaInit;
	Server myServer;
	try
	{
		
		myServer.serve(PORT);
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