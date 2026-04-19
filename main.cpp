#pragma comment (lib, "ws2_32.lib")

#include "Helper.h"
#include "Server.h"
#include "WSAInitializer.h"
#include <format>


int main()
{
	WSAInitializer wsaInit;
	Server myServer;
	try
	{
		
		myServer.serve(8876);
	}
	catch (std::exception& e)
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}
	while (true) // main thread
	{
		std::queue <std::array <std::string, 3>>& messageQueue = myServer.getMessageQueue();
		std::mutex& messageQueueLock = myServer.getMessageQueueLock();
		std::condition_variable& messageQueueCV = myServer.getMessageQueueCV();
		std::map<std::string, SOCKET>& connectedUsers = myServer.getConnectedUsers();
		std::mutex& connectedUsersLock = myServer.getConnectedUsersLock();
		std::string allUserString;

		std::cout << "main thread started waiting" << std::endl;
		std::unique_lock<std::mutex> ulQ(messageQueueLock);
		messageQueueCV.wait(ulQ); // waiting until I get notified
		// now i locked the message queue and i can continue reading from the messages.
		std::cout << "MAIN THead was notified" << std::endl;

		
		while (!messageQueue.empty())
		{
			// writing all the messages into their designated files
			std::array<std::string, 3> currentMessage = messageQueue.front();

			std::string firstAlpha = (currentMessage[0] < currentMessage[1]) ? currentMessage[0] : currentMessage[1]; // returns the name that is first alphabetically
			std::string secondAlpha = (firstAlpha == currentMessage[0]) ? currentMessage[1] : currentMessage[0]; // second one isn't the first one
			std::string fileName = firstAlpha + "&" + secondAlpha + ".txt";

			std::ofstream conversationLog;
			conversationLog.open(fileName, std::ios::app);
			std::string formattedString = "&MAGSH_MESSAGE&&Author&" + currentMessage[0] + "&DATA&" + currentMessage[2]; // [0] = author. [2] = message
			conversationLog << formattedString;
			conversationLog.close();

			// Initialize fileContent to fix uninitialized local variable warning
			std::stringstream fileContent;
			std::ifstream readingFile(fileName);
			if (readingFile) {
				fileContent << readingFile.rdbuf(); // This "dumps" the whole file into the stream
			}
			
			connectedUsersLock.lock();
			for (auto it = connectedUsers.begin(); it != connectedUsers.end(); ++it)
			{
				allUserString += it->first;
				if (std::next(it) != connectedUsers.end())
				{
					allUserString += "&";
				}
			}

			Helper::send_update_message_to_client(connectedUsers[currentMessage[0]], fileContent.str(), currentMessage[1], allUserString);
			messageQueue.pop();
		}

	}
	system("PAUSE");
	return 0;
}