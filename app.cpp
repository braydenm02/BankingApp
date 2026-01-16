#include <iostream>
#include <string>
#include <limits>
#include "connect.cpp"
using namespace std;

class HelloWorld
{
public:
    void printLn(string *str)
    {
        std::cout << *str << std::endl;
    }

    bool verifyPassword(string *input, string *key)
    {
        return *input == *key;
    }
};

int main(int argc, char *argv[])
{
    DatabaseConnector dbConnector;
    string sqlQuery;
    string pass = "password123";
    string newString = "Hello, World!";
    string _username = "";
    string _password = "";
    HelloWorld hw;
    hw.printLn(&newString);
    if (argc > 1)
    {
        _username = argv[1];
    }
    if (argc > 2)
    {
        _password = argv[2];
    }
    bool hasCredentials = !_username.empty() && !_password.empty();
    if (hasCredentials)
    {
        if (hw.verifyPassword(&_password, &pass))
        {
            println(string("Access granted."));
        }
        else
        {
            println(string("Access denied. Incorrect password."));
        }
    }
    else
    {
        if (_username.empty())
        {
            print("Enter Username: ");
            cin >> _username;
        }
        if (_password.empty())
        {
            print("Enter Password: ");
            cin >> _password;
        }
    }

    if (dbConnector.authorize(_username, _password) != 0)
    {
        println(string("Authorization failed."));
        return 1;
    }

    string sql = "";
    while (sql != "exit")
    {
        print("Enter SQL query (or 'exit' to quit): ");
        getline(cin, sql);
        if (sql == "exit")
        {
            println(string("Exiting..."));
            return 0;
        }
        println(dbConnector.get(sql.c_str()).dump());
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return 0;
}
