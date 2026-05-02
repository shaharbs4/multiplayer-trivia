#include "MenuRequestHandler.h"

// empty handler for now
bool MenuRequestHandler::isRequestRelevant(const RequestInfo& requestInfo)
{
    return true;
}

RequestResult MenuRequestHandler::handleRequest(const RequestInfo& requestInfo)
{
    RequestResult res{};
    return res;
}