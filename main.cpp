#include "WSAInitializer.h"
#include "Server.h"
int main()
{
    WSAInitializer wsaInit;
    Server trivia;
    trivia.run();

    return 0;
}