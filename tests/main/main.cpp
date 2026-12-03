#include "json/jsonParser.hpp"

#include <iostream>

using namespace Velocity::Json;

int main() {
    JsonValue json = JsonParser::load(std::string("Hello World"));

    std::cout << json[0].get<std::string>() << std::endl;

    return 0;
}