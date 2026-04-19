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
Get reference to the message queue.
input: none
output: reference to internal message queue
*/
std::queue < std::array <std::string, 3> >& Server::getMessageQueue()
{
	return _messageQueue;
}

/*
Get reference to the message queue mutex.
input: none
output: reference to mutex protecting message queue
*/
std::mutex& Server::getMessageQueueLock()
{
	return _messageQueueLock;
}

/*
Get reference to the message queue condition variable.
input: none
output: reference to condition variable
*/
std::condition_variable& Server::getMessageQueueCV()
{
	return _messageQueueCV;
}

/*
Get reference to connected users map.
input: none
output: reference to map of username -> socket
*/
std::map<std::string, SOCKET>& Server::getConnectedUsers()
{
	return _connectedUsers;
}

/*
Get reference to the connected users mutex.
input: none
output: reference to mutex protecting connected users
*/
std::mutex& Server::getConnectedUsersLock()
{
	return _connectedUsersLock;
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
			code = Helper::getMessageTypeCode(clientSocket);

			switch (code)
			{
			case MT_CLIENT_LOG_IN:

				currentUserName = logIn(clientSocket);
				_connectedUsersLock.lock();
				for (auto it = _connectedUsers.begin(); it != _connectedUsers.end(); ++it)
				{
					allUserString += it->first;
					if (std::next(it) != _connectedUsers.end())
					{
						allUserString += "&"; 
					}
				}
				_connectedUsersLock.unlock();
				Helper::send_update_message_to_client(clientSocket, "", "", allUserString);	
				break;

			case MT_CLIENT_UPDATE:
				clientUpdate(clientSocket, currentUserName);
				break;
			
			case MT_CLIENT_FINISH:
				break;


			default:
				std::cout << "unknown command" << std::endl;
			}
		}
		catch (const std::exception& e)
		{
			closesocket(clientSocket);
		}
	}

}

/*
Log in a user and add to connected users map.
input: client socket
output: username string
*/
std::string Server::logIn(SOCKET sc)
{
	int userNameLen = Helper::getIntPartFromSocket(sc, 2);
	std::string userName = Helper::getStringPartFromSocket(sc, userNameLen);
	std::lock_guard<std::mutex> lgU(_connectedUsersLock);
	_connectedUsers[userName] = sc;
	return userName;	
}

/*
Read update message from client and push it to queue.
input: client socket, sender username
output: none
*/
void Server::clientUpdate(SOCKET sc, std::string firstUserName)
{
	int lenSecondUser = Helper::getIntPartFromSocket(sc, 2);
	std::string secondUsername = Helper::getStringPartFromSocket(sc, lenSecondUser);
	int lenNewMesssage = Helper::getIntPartFromSocket(sc, 5);
	std::string newMessage = Helper::getStringPartFromSocket(sc, lenNewMesssage);
	
	std::lock_guard<std::mutex> lg(_messageQueueLock);
	_messageQueue.push({ firstUserName, secondUsername, newMessage });
	_messageQueueCV.notify_one(); // everytime i write i notify
}
