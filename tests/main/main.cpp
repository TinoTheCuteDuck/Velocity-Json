#include "json/jsonParser.hpp"

#include <iostream>

using namespace Velocity::Json;

int main() {
    JsonValue json = JsonParser::load(std::string("{\"Duck\": 2}"));

    std::cout << json["Duck"].get<int>() << std::endl;

    return 0;
}