#include "JsonParser.hpp"

#include <fstream>
#include <iostream>
#include <functional>

JsonValue JsonParser::load(const std::string &filePath) {
    const std::string text = readFile(filePath);
    const std::vector<JsonToken> tokens = lex(text);
    const JsonValue value = parse(tokens);

    return value;
};

std::string JsonParser::readFile(const std::string &filePath) {
    std::ifstream file(filePath);
    if (!file.is_open())
        throw std::runtime_error("Json file not found: " + filePath);

    std::string line;
    std::string output;

    while (std::getline(file, line)) {
        output.append(line);
    }

    return output;
}

std::vector<JsonToken> JsonParser::lex(const std::string &text) {
    std::vector<JsonToken> tokens;

    for (size_t i = 0; i < text.length(); i++) {
        const char c = text[i];
        JsonToken token{.type = TokenType::Null, .value = std::string(1, c)};

        if (c == '{') {
            token.type = TokenType::BraceOpen;
        } else if (c == '}') {
            token.type = TokenType::BraceClose;
        } else if (c == '[') {
            token.type = TokenType::BracketOpen;
        } else if (c == ']') {
            token.type = TokenType::BracketClose;
        } else if (c == ':') {
            token.type = TokenType::Colon;
        } else if (c == ',') {
            token.type = TokenType::Comma;
        } else if (std::isspace(c)) {
            continue;
        } else if (c == '"') {
            bool found = false;
            for (size_t j = i + 1; j < text.size(); j++) {
                if (text[j] == '"') {
                    token.type = TokenType::String;
                    token.value = text.substr(i + 1, j - i - 1);
                    found = true;
                    i += j - i;
                    break;
                }
            }
            if (!found) {
                throw std::runtime_error("Expected \" to close String at index " + std::to_string(i));
            }
        } else if ((c >= '0' && c <= '9') || c == '-') {
            size_t j = i + 1;

            while (j < text.size()) {
                char next = text[j];

                if (!((next >= '0' && next <= '9') || next == '-' || next == '.' || next == '+' || next == 'e' || next == 'E'))
                    break;

                j++;
            }

            token.type = TokenType::Number;
            token.value = text.substr(i, j - i);
            i = j - 1;
        } else if (c == 't') {
            std::string string;
            for (size_t j = 0; j < 4; j++) {
                string += text[i + j];
            }

            if (string == "true") {
                token.type = TokenType::True;
                token.value = string;
                i += 3;
            } else {
                throw std::runtime_error("Expected true at index " + std::to_string(i) + " got: " + string);
            }
        } else if (c == 'f') {
            std::string string;
            for (size_t j = 0; j < 5; j++) {
                string += text[i + j];
            }

            if (string == "false") {
                token.type = TokenType::False;
                token.value = string;
                i += 4;
            } else {
                throw std::runtime_error("Expected false at index " + std::to_string(i) + " got: " + string);
            }
        } else if (c == 'n') {
            std::string string;
            for (size_t j = 0; j < 4; j++) {
                string += text[i + j];
            }

            if (string == "null") {
                token.type = TokenType::Null;
                token.value = string;
                i += 3;
            } else {
                throw std::runtime_error("Expected null at index " + std::to_string(i) + " got: " + string);
            }
        }

        tokens.push_back(token);
    }

    return tokens;
}

JsonValue JsonParser::parse(const std::vector<JsonToken> &tokens) {
    const auto &[type, value] = tokens.at(0);
    if (type != TokenType::BraceOpen && type != TokenType::BracketOpen) {
        throw std::runtime_error("Expected BraceOpen or BracketOpen to start the file");
    }

    ParseResult result = type == TokenType::BraceOpen
    ? parseObject(tokens, 0)
    : parseArray(tokens, 0);

    if (result.nextIndex != tokens.size())
        throw std::runtime_error("Unexpected tokens after JSON value");

    return result.value;
}

ParseResult JsonParser::parseObject(const std::vector<JsonToken> &tokens, const size_t index) {
    JsonValue object(std::unordered_map<std::string, JsonValue>{});

    size_t currentIndex = index;
    auto consume = [&] {
        if (currentIndex >= tokens.size())
            throw std::runtime_error("Attempted to index empty token");

        return tokens.at(currentIndex++);
    };

    if (consume().type != TokenType::BraceOpen) {
        throw std::runtime_error(
            "Expected BraceOpen at index " + std::to_string(currentIndex - 1) + " got " + tokens.at(currentIndex - 1).
            value);
    }

    while (currentIndex < tokens.size()) {
        JsonToken token = consume();

        if (token.type == TokenType::BraceClose) {
            return {.value = object, .nextIndex = currentIndex};
        }

        if (token.type == TokenType::Comma)
            token = consume();

        if (token.type != TokenType::String)
            throw std::runtime_error(
                "Unexpected character after object declaration at index " + std::to_string(currentIndex - 1) +
                " expected String got " + token.value);

        if (consume().type != TokenType::Colon) {
            throw std::runtime_error(
                "Expected colon after key at index " + std::to_string(currentIndex - 1) + " got " + tokens.at(
                    currentIndex - 1).value);
        }

        JsonToken value = consume();
        JsonValue extractedValue;
        if (value.type == TokenType::String || value.type == TokenType::Number || value.type == TokenType::True || value
            .type == TokenType::False || value.type == TokenType::Null) {
            switch (value.type) {
                case TokenType::String:
                    extractedValue = JsonValue(value.value);
                    break;
                case TokenType::Number:
                    // TODO: make to a proper value
                    extractedValue = JsonValue(std::stod(value.value));
                    break;
                case TokenType::True:
                    extractedValue = JsonValue(true);
                    break;
                case TokenType::False:
                    extractedValue = JsonValue(false);
                    break;
                case TokenType::Null:
                    extractedValue = JsonValue();
                    break;
                default: ;
            }
        } else if (value.type == TokenType::BraceOpen) {
            ParseResult result = parseObject(tokens, currentIndex - 1);
            extractedValue = result.value;
            currentIndex = result.nextIndex;
        } else if (value.type == TokenType::BracketOpen) {
            ParseResult result = parseArray(tokens, currentIndex - 1);
            extractedValue = result.value;
            currentIndex = result.nextIndex;
        } else {
            throw std::runtime_error(
                "Unexpected token at index " + std::to_string(currentIndex - 1) +
                " expected String, Number, True, False, Null, BraceOpen or BracketOpen got " + value.value);
        }

        JsonToken comma = consume();
        if (comma.type != TokenType::Comma && comma.type != TokenType::BraceClose) {
            throw std::runtime_error(
                "Expected Comma or BraceClose after value at index " + std::to_string(currentIndex - 1) + " got " +
                comma.value);
        }

        auto &map = std::get<std::unordered_map<std::string, JsonValue> >(object.value);
        map.emplace(token.value, extractedValue);

        if (comma.type == TokenType::BraceClose) {
            return {.value = object, .nextIndex = currentIndex};
        }
    }

    throw std::runtime_error("Expected BraceClose after finishing object");
}

ParseResult JsonParser::parseArray(const std::vector<JsonToken> &tokens, size_t index) {
    JsonValue object(std::vector<JsonValue>{});

    size_t currentIndex = index;
    auto consume = [&] {
        if (currentIndex >= tokens.size())
            throw std::runtime_error("Attempted to index empty token");

        return tokens.at(currentIndex++);
    };

    if (consume().type != TokenType::BracketOpen) {
        throw std::runtime_error(
            "Expected BracketOpen at index " + std::to_string(currentIndex - 1) + " got " + tokens.at(currentIndex - 1).
            value);
    }

    while (currentIndex < tokens.size()) {
        JsonToken token = consume();
        if (token.type == TokenType::BracketClose) {
            return {.value = object, .nextIndex = currentIndex};
        }

        if (token.type == TokenType::Comma)
            token = consume();

        JsonValue extractedValue;
        if (token.type == TokenType::String || token.type == TokenType::Number || token.type == TokenType::True || token
            .type == TokenType::False || token.type == TokenType::Null) {
            switch (token.type) {
                case TokenType::String:
                    extractedValue = JsonValue(token.value);
                    break;
                case TokenType::Number:
                    // TODO: make to a proper value
                    extractedValue = JsonValue(std::stod(token.value));
                    break;
                case TokenType::True:
                    extractedValue = JsonValue(true);
                    break;
                case TokenType::False:
                    extractedValue = JsonValue(false);
                    break;
                case TokenType::Null:
                    extractedValue = JsonValue();
                    break;
                default: ;
            }
        } else if (token.type == TokenType::BraceOpen) {
            ParseResult result = parseObject(tokens, currentIndex - 1);
            extractedValue = result.value;
            currentIndex = result.nextIndex;
        } else if (token.type == TokenType::BracketOpen) {
            ParseResult result = parseArray(tokens, currentIndex - 1);
            extractedValue = result.value;
            currentIndex = result.nextIndex;
        } else {
            throw std::runtime_error(
                "Unexpected token at index " + std::to_string(currentIndex - 1) +
                " expected String, Number, True, False, Null, BraceOpen or BracketOpen got " + token.value);
        }

        JsonToken comma = consume();
        if (comma.type != TokenType::Comma && comma.type != TokenType::BracketClose) {
            throw std::runtime_error(
                "Expected Comma or BracketClose after value at index " + std::to_string(currentIndex - 1) + " got " +
                comma.value);
        }

        auto &vector = std::get<std::vector<JsonValue> >(object.value);
        vector.push_back(extractedValue);
        if (comma.type == TokenType::BracketClose) {
            return {.value = object, .nextIndex = currentIndex};
        }
    }

    throw std::runtime_error("Expected BracketClose after finishing object");
}
