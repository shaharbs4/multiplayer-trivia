#include "SqliteDatabase.h"
#include <iostream>
#include <vector>

typedef std::vector<std::vector<std::string>> table;

int callback(void* data, int argc, char** argv, char**)
{
    auto* tableData = static_cast<table*>(data);
    std::vector<std::string> row;

    for (int i = 0; i < argc; i++)//read each column of the row, and push it to the row vector
        row.push_back(argv[i] ? argv[i] : "NULL");

    tableData->push_back(row);
    return 0;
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

    char* errMsg = nullptr;

    sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, &errMsg);// Enable foreign keys support

    int res;

    // Create tables if not exist
    res = sqlite3_exec(m_db,
        "CREATE TABLE IF NOT EXISTS USERS ("
        "USERNAME TEXT PRIMARY KEY NOT NULL,"
        "PASSWORD TEXT NOT NULL,"
        "EMAIL TEXT NOT NULL);",
        nullptr, nullptr, &errMsg);
    if (res != SQLITE_OK)
        return false;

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

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);

    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return !t.empty();
}

bool SqliteDatabase::doesPasswordMatch(const std::string& userName, const std::string& password)
{
    table t;

    std::string sql =
        "SELECT 1 FROM USERS WHERE USERNAME = '" + userName +
        "' AND PASSWORD = '" + password + "';";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), callback, &t, &errMsg);

    if (res != SQLITE_OK)
        throw std::runtime_error(errMsg);

    return !t.empty();
}

bool SqliteDatabase::addNewUser(const std::string& userName, const std::string& password, const std::string& email)
{
    std::string sql =
        "INSERT INTO USERS (USERNAME, PASSWORD, EMAIL) VALUES ('" +
        userName + "', '" + password + "', '" + email + "');";

    char* errMsg = nullptr;

    int res = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);

    if (res != SQLITE_OK)
    {
        std::cout << "Error: " << errMsg << std::endl;
        return false;
    }

    return true;
}
