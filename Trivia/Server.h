#pragma once
#include "Communicator.h"
#include "RequestHandlerFactory.h"
#include "IDatabase.h"

class Server
{
public:
    Server(IDatabase& database);
    void run();

private:
    Communicator m_communicator;
    RequestHandlerFactory m_handlerfactory;
    IDatabase& m_database;
};
