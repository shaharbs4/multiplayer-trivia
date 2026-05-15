#include "WSAInitializer.h"
#include "Server.h"
#include "IDatabase.h"
#include "SqliteDatabase.h"


int main()
{
    WSAInitializer wsaInit;
    SqliteDatabase db("triviaDB.db");
    Server trivia(db);
    trivia.run();

    return 0;
}