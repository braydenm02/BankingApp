/*
 * connect.cpp
 *
 *  Created on: 2024-06-01
 * Connect to a SQLite database and execute a simple query to retrieve data.
 */

#include <iostream>
#include <sqlite3.h>
#include <string>
#include <array>
#include "./libraries/log.cpp"
#include "./json.hpp"
using namespace std;
using json = nlohmann::json;

class sqlCommands
{
    int main(int argc, char *argv[])
    {
        return 0;
    }

    static int callback(void *data, int argc, char **argv, char **azColName)
    {
        for (int i = 0; i < argc; i++)
        {
            cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << endl;
        }
        cout << endl;
        return 0;
    }

public:
    // Execute a simple SQL query to the database
    static void EXEC_SQL(const string &dbname, const char *sql, const array<string, 2> &params)
    {
        // sqlite3 *db;
    }

    // Execute a simple SQL query to the database and return the results
    static int GET_SQL(const string &dbname, const char *sql, const array<string, 2> &params)
    {
        sqlite3 *db;
        char *errMsg = 0;

        int exit = sqlite3_open(dbname.c_str(), &db);
        if (exit)
        {
            println(string("Error opening database: ") + sqlite3_errmsg(db));
            return exit;
        }
        else
        {
            exit = sqlite3_exec(db, sql, callback, 0, &errMsg);
            if (exit != SQLITE_OK)
            {
                println(string("SQL error: ") + errMsg);
                sqlite3_free(errMsg);
            }
            else
            {
                println(string("SQL query executed successfully"));
            }
        }
        return exit;
    }
};

class DatabaseConnector
{
private:
    static string dbName;
    static string dbUser;
    static string dbPass;

    static void hashPassword(const string &password)
    {
        // Use php_default_hash_cost for hashing the password
        // This is a placeholder for the actual hashing implementation
        cout << "Hashing password with cost: " << 10 << endl; // Example cost
    }

    static void verifyPassword(const string &password, const string &hash)
    {
        // Use php_default_hash_cost for verifying the password
        // This is a placeholder for the actual verification implementation
        cout << "Verifying password with cost: " << 10 << endl; // Example cost
    }

    static int verifyCredentials(const string &username, const string &password)
    {
        return 0; // Return 0 to indicate success
    }

    static json respond(const int &status, const string message, const json &data)
    {
        json response;
        response["status"] = status;
        response["message"] = message;
        response["data"] = data;
        return response;
    }
    int connectToDatabase(const char *database, const char *user, const char *password)
    {
        dbName = database;
        dbUser = user;
        dbPass = password;
        string command = "SELECT * FROM users WHERE user = '" + dbUser + "' AND pass = '" + dbPass + "'";
        return sqlCommands::GET_SQL(dbName, command.c_str(), {dbUser, dbPass});
    }

public:
    int authorize(const string &username, const string &password)
    {
        return connectToDatabase(dbName.c_str(), username.c_str(), password.c_str());
    }
    // function get() returns a json object containing the results of a SQL query
    json get(const char *sql)
    {
        // This is a placeholder for the actual implementation of the get() function
        // It should execute the SQL query and return the results as a json object
        sqlCommands::GET_SQL(dbName, sql, {"", ""});
        return respond(200, "Query executed successfully", json::array());
    }

    int test()
    {
        return 8;
    }
};

string DatabaseConnector::dbName = "Login.db";
string DatabaseConnector::dbUser = "";
string DatabaseConnector::dbPass = "";