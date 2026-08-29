#include "../../src/json/JsonParser.hpp"

#include <iostream>

int main() {
    JsonValue json = JsonParser::load(std::string("Hello World"));

    if (json.type == JsonValue::JsonType::Error) {
        std::cerr << json.get<JsonError>().error << std::endl;
    } else {
        std::cout << json[0].get<std::string>() << std::endl;
    }

    return 0;
}