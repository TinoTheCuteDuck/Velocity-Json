#include "JsonParser.hpp"
#include <iostream>

int main() {
    JsonValue json = JsonParser::load("/home/Tino/Documents/Coding Projects/Json Parser/src/primitives.json");

    std::vector<std::string> vector = json["users"][0]["roles"].getVector<std::string>();

    for (const auto& user : vector) {
        std::cout << user << std::endl;
    }

    return 0;
}
