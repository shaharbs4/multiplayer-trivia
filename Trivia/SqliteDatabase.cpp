#include "SqliteDatabase.h"
#include <iostream>

int callback(void* data, int argc, char** argv, char**)
{
    auto* tableData = static_cast<table*>(data);
    std::vector<std::string> row;

    for (int i = 0; i < argc; i++)//read each column of the row, and push it to the row vector
        row.push_back(argv[i] ? argv[i] : "NULL");

    tableData->push_back(row);
    return 0;
}

//Execute a SQL SELECT and return rows as strings
//input: sqlStatement - SQL query string
//output: vector of rows (each row is vector<string>); throws on error
table SqliteDatabase::sqlGet(const char* sqlStatement)
{
    table results;
    char* errMessage = nullptr;

    int res = sqlite3_exec(m_db, sqlStatement, callback, &results, &errMessage);
    if (res != SQLITE_OK)
    {
        throw std::runtime_error(errMessage);
    }

    return results;
}

//Execute a non query SQL command
//input: sqlStatement - SQL command string
//output: none; throws on error
void SqliteDatabase::sqlSet(const char* sqlStatement)
{
    char* errMessage = nullptr;
    int res = sqlite3_exec(m_db, sqlStatement, nullptr, nullptr, &errMessage);
    if (res != SQLITE_OK)
    {
        throw std::runtime_error(errMessage);
    }
}

SqliteDatabase::SqliteDatabase(const std::string& dbFile)
	: m_db(nullptr), m_dbFile(dbFile)
{
}

SqliteDatabase::~SqliteDatabase()
{
    close();
}

bool SqliteDatabase::open()
{
    if (sqlite3_open(m_dbFile.c_str(), &m_db) != SQLITE_OK)
    {
        std::cout << "Failed to open database!" << std::endl;
        return false;
    }

    std::string sql =
        "CREATE TABLE IF NOT EXISTS USERS ("
        "USERNAME TEXT PRIMARY KEY NOT NULL,"
        "PASSWORD TEXT NOT NULL,"
        "EMAIL TEXT NOT NULL);";

    sqlSet(sql.c_str());
    return true;
}

bool SqliteDatabase::close()
{
    if (m_db)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
    return true;
}

bool SqliteDatabase::doesUserExist(const std::string& userName)
{
    table t;
    std::string sql =
        "SELECT 1 FROM USERS WHERE USERNAME = '" + userName + "';";

    t = sqlGet(sql.c_str());

    return !t.empty();
}

bool SqliteDatabase::doesPasswordMatch(const std::string& userName, const std::string& password)
{
    table t;

    std::string sql =
        "SELECT 1 FROM USERS WHERE USERNAME = '" + userName +
        "' AND PASSWORD = '" + password + "';";

    t = sqlGet(sql.c_str());

    return !t.empty();
}

bool SqliteDatabase::addNewUser(const std::string& userName, const std::string& password, const std::string& email)
{
    std::string sql =
        "INSERT INTO USERS (USERNAME, PASSWORD, EMAIL) VALUES ('" +
        userName + "', '" + password + "', '" + email + "');";

    sqlSet(sql.c_str());

    return true;
}
