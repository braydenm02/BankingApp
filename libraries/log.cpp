#include <iostream>
#include "../json.hpp"

using json = nlohmann::json;

int print(const std::string &message)
{
    std::cout << message;
    return 0; // Return 0 to indicate success
}

int println(const std::string &message)
{
    std::cout << message << std::endl;
    return 0; // Return 0 to indicate success
}

int println(const json &message)
{
    std::cout << message.dump() << std::endl;
    return 0; // Return 0 to indicate success
}