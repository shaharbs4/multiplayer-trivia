#include "SqliteDatabase.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <iostream>

int callback(void* data, int argc, char** argv, char**)
{
    auto* tableData = static_cast<Table*>(data);
    std::vector<std::string> row;

    for (int i = 0; i < argc; i++)//read each column of the row, and push it to the row vector
        row.push_back(argv[i] ? argv[i] : "NULL");

    tableData->push_back(row);
    return 0;
}

//Execute a SQL SELECT and return rows as strings
//input: sqlStatement - SQL query string
//output: vector of rows (each row is vector<string>); throws on error
Table SqliteDatabase::sqlGet(const char* sqlStatement)
{
    Table results;
    char* errMessage = nullptr;
    std::lock_guard<std::mutex> lgDB(m_lockDB);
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
    std::lock_guard<std::mutex> lgDB(m_lockDB);
    int res = sqlite3_exec(m_db, sqlStatement, nullptr, nullptr, &errMessage);
    if (res != SQLITE_OK)
    {
        throw std::runtime_error(errMessage);
    }
}

SqliteDatabase::SqliteDatabase(const std::string& dbFile)
	: m_db(nullptr), m_dbFile(dbFile)
{
	this->open();
}

SqliteDatabase::~SqliteDatabase()
{
    close();
}

bool SqliteDatabase::open()
{

    std::unique_lock<std::mutex> ulDB(m_lockDB);
    int file_exist = _access(m_dbFile.c_str(), 0);
    if (sqlite3_open(m_dbFile.c_str(), &m_db) != SQLITE_OK)
    {
        std::cout << "Failed to open database!" << std::endl;
        return false;
    }
    if (file_exist != 0) //meaning the file doesn't exist. then we created the file and we init the tables
    {
        ulDB.unlock();
        createDB();
        std::cout << "New DataBase created!" << std::endl;
    }

    return true;
}
/*
function initializes DB
input: none
outptu: none
*/
void SqliteDatabase::createDB()
{
    std::string sqlStatement =
        "CREATE TABLE IF NOT EXISTS USERS "
        "("
            "USERNAME TEXT PRIMARY KEY NOT NULL,"
            "PASSWORD TEXT NOT NULL,"
            "EMAIL TEXT NOT NULL"
        ");";

    sqlSet(sqlStatement.c_str());

    sqlStatement =
        "CREATE TABLE IF NOT EXISTS QUESTIONS "
        "("
            "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
            "DIFFICULTY TEXT NOT NULL,"
            "CATEGORY TEXT NOT NULL," 
            "QUESTION TEXT NOT NULL,"
            "CORRECT_ANSWER TEXT NOT NULL,"
            "INCORRECT_ANSWER1 TEXT NOT NULL,"
            "INCORRECT_ANSWER2 TEXT NOT NULL,"
            "INCORRECT_ANSWER3 TEXT NOT NULL" 
        ");";

    sqlSet(sqlStatement.c_str());

    std::string questionLoaderScript = "python populate_questions.py " + m_dbFile; // the db file name will be the parameter for the script so that he know which db file to insert the questions
    // the system will run the command which will run the python script that fetches the questions from the api and inserts the data into the db
    system(questionLoaderScript.c_str()); 

    sqlStatement =
        "CREATE TABLE IF NOT EXISTS STATISTICS"
        "("
            "USERNAME TEXT PRIMARY KEY,"
            "TOTAL_ANSWERED INTEGER NOT NULL,"
            "CORRECTLY_ANSWERED INTEGER NOT NULL,"
            "AVG_ANSWER_TIME REAL NOT NULL," // real=float we will save the time in seconds
            "GAMES_COUNT INTEGER NOT NULL,"
            "FOREIGN KEY (USERNAME) REFERENCES USERS(USERNAME)"
        ");";

    sqlSet(sqlStatement.c_str());
}

bool SqliteDatabase::close()
{
    if (m_db)
    {
        std::lock_guard<std::mutex> lgDB(m_lockDB);
        sqlite3_close(m_db);
        m_db = nullptr;
    }
    return true;
}

bool SqliteDatabase::doesUserExist(const std::string& userName)
{
    Table t;
    std::string sqlStatement =
        "SELECT 1 FROM USERS WHERE USERNAME = '" + userName + "';";

    t = sqlGet(sqlStatement.c_str());

    return !t.empty();
}

bool SqliteDatabase::doesPasswordMatch(const std::string& userName, const std::string& password)
{
    Table t;

    std::string sqlStatement =
        "SELECT 1 FROM USERS WHERE USERNAME = '" + userName +
        "' AND PASSWORD = '" + password + "';";

    t = sqlGet(sqlStatement.c_str());

    return !t.empty();
}

bool SqliteDatabase::addNewUser(const std::string& userName, const std::string& password, const std::string& email)
{
    std::string sqlStatement =
        "INSERT INTO USERS (USERNAME, PASSWORD, EMAIL) VALUES ('" +
        userName + "', '" + password + "', '" + email + "');";

    sqlSet(sqlStatement.c_str());

    sqlStatement =
        "INSERT INTO STATISTICS (USERNAME, TOTAL_ANSWERED, CORRECTLY_ANSWERED, AVG_ANSWER_TIME, GAMES_COUNT) VALUES ('" +
        userName + "', 0, 0, 0.0, 0);";

	sqlSet(sqlStatement.c_str());//initialize the statistics for the new user

    return true;
}

std::list<Question> SqliteDatabase::getQuestions(const unsigned int count)
{
    std::list<Question> output;

    std::string sqlStatemet = "SELECT QUESTION, CORRECT_ANSWER, INCORRECT_ANSWER1, INCORRECT_ANSWER2, INCORRECT_ANSWER3 FROM QUESTIONS ORDER BY RANDOM() LIMIT " + std::to_string(count) + ";";
    Table questions = sqlGet(sqlStatemet.c_str());

    std::random_device rd;
    std::mt19937 gen(rd());

    for (const auto& row : questions)
    {
        std::string questionText = row[0];
        std::string correctAnswer = row[1];

        std::vector<std::string> answers =
        {
            row[1],
            row[2],
            row[3],
            row[4]
        };

        std::shuffle(answers.begin(), answers.end(), gen);//shuffle the answers

        int correctAnswerId = std::find(answers.begin(), answers.end(), correctAnswer) - answers.begin() + 1;//find the correct answer id
		// added +1 because we saved index 0-3 and he send answer1-4 so we need to add 1 to match the answer id that he send
        Question question(questionText, answers, correctAnswerId);
        output.push_back(question);
    }
    return output;
}

float SqliteDatabase::getPlayerAverageAnswerTime(const std::string& username)
{
    std::string sqlStatemet = "SELECT AVG_ANSWER_TIME FROM STATISTICS WHERE USERNAME= '" + username + "';"; // will return only one because username is primary key

    auto answer = sqlGet(sqlStatemet.c_str());
    if (answer.empty())
    {
        throw std::runtime_error("User '" + username + "' not found in statistics");
    }
    return std::stof(answer[0][0]); // converting to float
}

int SqliteDatabase::getNumOfCorrectAnswers(const std::string& username)
{
    std::string sqlStatemet = "SELECT CORRECTLY_ANSWERED FROM STATISTICS WHERE USERNAME= '" + username + "';"; // will return only one because username is primary key

    auto answer = sqlGet(sqlStatemet.c_str());
    if (answer.empty())
    {
        throw std::runtime_error("User '" + username + "' not found in statistics");
    }
    return std::stoi(answer[0][0]); // converting to int
}


int SqliteDatabase::getNumOfTotalAnswers(const std::string& username)
{
    std::string sqlStatemet = "SELECT TOTAL_ANSWERED FROM STATISTICS WHERE USERNAME= '" + username + "';"; // will return only one because username is primary key

    auto answer = sqlGet(sqlStatemet.c_str());
    if (answer.empty())
    {
        throw std::runtime_error("User '" + username + "' not found in statistics");
    }
    return std::stoi(answer[0][0]); // converting to int
}


int SqliteDatabase::getNumOfPlayerGames(const std::string& username)
{
    std::string sqlStatemet = "SELECT GAMES_COUNT FROM STATISTICS WHERE USERNAME= '" + username + "';"; // will return only one because username is primary key

    auto answer = sqlGet(sqlStatemet.c_str());
    if (answer.empty())
    {
        throw std::runtime_error("User '" + username + "' not found in statistics");
    }
    return std::stoi(answer[0][0]); // converting to int
}

std::vector<std::pair<std::string, double>> SqliteDatabase::getHighScores()
{
    std::vector<std::pair<std::string, double>> result;

    //calculate best 3 scores
    std::string sqlStatement =
        "SELECT USERNAME, "
        "COALESCE("
        "("
        "(CAST(CORRECTLY_ANSWERED AS REAL) / NULLIF(TOTAL_ANSWERED, 0)) * (800 + "
        "(1.5 / NULLIF(AVG_ANSWER_TIME, 0)) * 300)"
        "), 0) AS SCORE "
        "FROM STATISTICS "
        "ORDER BY SCORE DESC "
        "LIMIT 3;";


    Table table = sqlGet(sqlStatement.c_str());

    for (const auto& row : table)
    {
		if (row.size() >= 2)// Ensure there are at least two columns (username and score)
        {
            std::string username = row[0];
			double score = std::stod(row[1]);// Convert score to double

            result.push_back(std::make_pair(username, score));
        }
    }

    return result;
}

void SqliteDatabase::submitGameStatistics(const GameData& gameData)
{
    std::cout << "[STATS] SQLITDATABASE Submitting game statistics for user '" << gameData.username << "': correct=" << gameData.correctAnswerCount;
    std::string sqlStatement = 
        "UPDATE STATISTICS "
		"SET TOTAL_ANSWERED = TOTAL_ANSWERED + " + std::to_string(gameData.correctAnswerCount + gameData.wrongAnswerCount) + ", "
		"CORRECTLY_ANSWERED = CORRECTLY_ANSWERED + " + std::to_string(gameData.correctAnswerCount) + ", "
		"AVG_ANSWER_TIME = (AVG_ANSWER_TIME * GAMES_COUNT + " + std::to_string(gameData.averageAnswerTime) + ") / (GAMES_COUNT + 1), "
		"GAMES_COUNT = GAMES_COUNT + 1 "
        "WHERE USERNAME = '" + gameData.username + "';";

	sqlSet(sqlStatement.c_str());
}

void SqliteDatabase::addQuestion(const Question& question)
{
    std::string sqlStatement =
        "INSERT INTO QUESTIONS (DIFFICULTY, CATEGORY, QUESTION, CORRECT_ANSWER, INCORRECT_ANSWER1, INCORRECT_ANSWER2, INCORRECT_ANSWER3) VALUES ('"
        + std::string("medium") + "', '" // Assuming a default difficulty for now
        + std::string("general") + "', '" // Assuming a default category for now
        + question.getQuestion() + "', '"
        + question.getPossibleAnswers()[0] + "', '"
        + question.getPossibleAnswers()[1] + "', '"
        + question.getPossibleAnswers()[2] + "', '"
        + question.getPossibleAnswers()[3] + "');";

	sqlSet(sqlStatement.c_str());
}

