#include "Server.h"


/*
Create server socket.
input: none
output: none
*/
Server::Server()
{

	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	_serverSocket = socket(AF_INET,  SOCK_STREAM,  IPPROTO_TCP); 

	if (_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
}

/*
Destroy server and free resources.
input: none
output: none
*/
Server::~Server()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(_serverSocket);
	}
	catch (...) {}
}

/*
Start serving clients on given port.
input: port number
output: none
*/
void Server::serve(int port)
{
	
	struct sockaddr_in sa = { 0 };
	
	sa.sin_port = htons(port); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (bind(_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");
	
	// Start listening for incoming requests of clients
	if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");
	std::cout << "Listening on port " << port << std::endl;


	std::cout << "Waiting for client connection request" << std::endl;
	std::thread listener(&Server::acceptClient, this); //  thread that will forevr isten and accept
	listener.join();

}


/*
Accept incoming client connections in a loop.
input: none
output: none
*/
void Server::acceptClient()
{
	while (true)
	{
		// this accepts the client and create a specific socket from server to this client
		// the process will not continue until a client connects to the server
		SOCKET client_socket = accept(_serverSocket, NULL, NULL);
		if (client_socket == INVALID_SOCKET)
			throw std::exception(__FUNCTION__);

		std::cout << "Client accepted. Server and client can speak" << std::endl;
		// the function that handle the conversation with the client
		std::thread User(&Server::clientHandler, this, client_socket);
		User.detach(); // fprgetiing him. let him live on his own
	}
}

/*
Handle communication with a single client.
input: client socket
output: none
*/
void Server::clientHandler(SOCKET clientSocket)
{
	std::cout << "client accepted" << std::endl;

	std::string currentUserName;
	std::string allUserString;
	while (true)
	{
		int code;
		try
		{
		}
		catch (const std::exception& e)
		{
			closesocket(clientSocket);
		}
	}

}

