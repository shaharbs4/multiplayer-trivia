#include "Communicator.h"


/*
Create server socket.
input: none
output: none
*/
Communicator::Communicator(RequestHandlerFactory& handlerfactory):
	m_handlerfactory(handlerfactory)
{

	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	m_serverSocket = socket(AF_INET,  SOCK_STREAM,  IPPROTO_TCP); 

	if (m_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
}

/*
Destroy server and free resources.
input: none
output: none
*/
Communicator::~Communicator()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(m_serverSocket);
	}
	catch (...) {}
}

/*
Start serving clients on given port.
input: port number
output: none
*/
void Communicator::startHandleRequests()
{
	
	struct sockaddr_in sa = { 0 };
	
	sa.sin_port = htons(PORT); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");
	
	// Start listening for incoming requests of clients
	if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");

	std::cout << "Listening on port " << PORT << std::endl;


	std::cout << "Waiting for client connection request" << std::endl;
	std::thread listener(&Communicator::bindAndListen, this); //  thread that will forevr isten and accept
	listener.join();

}


/*
Accept incoming client connections in a loop.
input: none
output: none
*/
void Communicator::bindAndListen()
{
	while (true)
	{
		// this accepts the client and create a specific socket from server to this client
		// the process will not continue until a client connects to the server
		SOCKET client_socket = accept(m_serverSocket, NULL, NULL);
		if (client_socket == INVALID_SOCKET)
			throw std::exception(__FUNCTION__);

		std::cout << "Client accepted. Server and client can speak" << std::endl;
		//Each client that connects (accept) will be registered in map::std on the server.

		{
			std::lock_guard<std::mutex> lgCLients(m_lockClients);
			m_clients.insert({ client_socket, m_handlerfactory.createLoginRequestHandler() });//the first handler for each client will be the login handler
		}
		// the function that handle the conversation with the client
		std::thread user(&Communicator::handleNewClient, this, client_socket);
		user.detach(); // fprgetiing him. let him live on his own
	}
}

/*
Handle communication with a single client.
input: client socket
output: none
*/
void Communicator::handleNewClient(SOCKET clientSocket)
{
	while (true)
	{
		std::vector<char> header(5);
		int bytesRead = recv(clientSocket, header.data(), 5, 0);// 5 bytes for header: 1 byte for request ID and 4 bytes for data length

		if (bytesRead == 0)
		{
			std::cout << "client disconnected" << std::endl;
			break;
		}

		//data length
		int length =
			((unsigned char)header[1] << 24) |
			((unsigned char)header[2] << 16) |
			((unsigned char)header[3] << 8) |
			((unsigned char)header[4]);

		// read the json data from the client
		std::vector<char> jsonBuffer(length);
		int res = recv(clientSocket, jsonBuffer.data(), length, 0);
		if (res == 0)
		{
			std::cout << "client disconnected" << std::endl;
			return;
		}

		// create request info for the handler
		RequestInfo requestInfo = {
			(unsigned char)header[0],//id
			time(nullptr),//receivalTime
			jsonBuffer//buffer
		};

		try
		{
			IRequestHandler* handler;
			{
				std::lock_guard<std::mutex> lgCLients(m_lockClients);
				handler = m_clients.at(clientSocket);
			}

			RequestResult result;
			result.newHandler = nullptr;

			if (!handler->isRequestRelevant(requestInfo))
			{
				result.newHandler = handler; // stay the same handle
				result.response = JsonResponsePacketSerializer::serializeResponse(ErrorResponse{ "Request is no relevant!" }, ERROR_RESPONSE);
			}
			else
			{
				result = handler->handleRequest(requestInfo);// handle the request and get the result
			}

			// send the response back to the client and update the handler for this client
			send(clientSocket, result.response.data(), result.response.size(), 0);
			{
				std::lock_guard<std::mutex> lgCLients(m_lockClients);
				
				// prevents a use-after-free bug: if login failed, the handler returns itself as the next handler.
				// dleting it and storing its address again would crash the server on the next request.
				if (result.newHandler != m_clients[clientSocket])
				{
					//delete old handler if the handler changed
					delete m_clients[clientSocket];
					m_clients.erase(clientSocket);
					m_clients.insert({ clientSocket, result.newHandler });//insert new one
				}
			}
		}
		catch (std::exception& e)
		{
			std::cout << "Error: " << e.what() << std::endl;
		}
	}
	// when the client disconnects, free the resources of this client
	std::lock_guard<std::mutex> lgCLients(m_lockClients);
	delete m_clients[clientSocket];
	m_clients.erase(clientSocket);
	closesocket(clientSocket);
}

