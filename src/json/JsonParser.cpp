// ================================================================
// __      ________ _      ____   _____ _____ _________     __
// \ \    / /  ____| |    / __ \ / ____|_   _|__   __\ \   / /
//  \ \  / /| |__  | |   | |  | | |      | |    | |   \ \_/ /
//   \ \/ / |  __| | |   | |  | | |      | |    | |    \   /
//    \  /  | |____| |___| |__| | |____ _| |_   | |     | |
//     \/   |______|______\____/ \_____|_____|  |_|     |_|
//
//       _  _____  ____  _   _
//      | |/ ____|/ __ \| \ | |
//      | | (___ | |  | |  \| |
//  _   | |\___ \| |  | | . ` |
// | |__| |____) | |__| | |\  |
//  \____/|_____/ \____/|_| \_|
//
// The JSON parser used for Velocity Engine
// ================================================================

/*
    MIT License

    Copyright (c) 2026 TinoTheCuteDuck

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/

#include "../JsonParser.hpp"

#include <filesystem>
#include <fstream>
#include <functional>
#include <string>

JsonValue JsonParser::load(const std::filesystem::path &filePath) {
    std::vector<std::string> errors;
    const std::string text = readFile(filePath, errors);

    JsonLexer lexer(text, errors);
    const std::vector<JsonToken> tokens = lexer.lex();

    JsonValue value = parse(tokens, errors);

    if (!errors.empty()) {
        std::string errorMessage;

        for (const std::string &error : errors) {
            errorMessage.append(error);
            errorMessage.push_back('\n');
        }
        value = JsonValue(JsonError{.error = errorMessage});
    }

    return value;
};

JsonValue JsonParser::load(const std::string &json) {
    std::vector<std::string> errors;

    JsonLexer lexer(json, errors);
    const std::vector<JsonToken> tokens = lexer.lex();

    JsonValue value = parse(tokens, errors);

    if (!errors.empty()) {
        std::string errorMessage;

        for (const std::string &error : errors) {
            errorMessage.append(error);
            errorMessage.push_back('\n');
        }
        value = JsonValue(JsonError{.error = errorMessage});
    }

    return value;
}

std::string JsonParser::readFile(const std::filesystem::path &filePath, std::vector<std::string> &errors) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        errors.push_back("Json file " + filePath.string() + " not found");
        return "";
    }

    const std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::string output;
    output.resize(size);

    if (!file.read(&output[0], size)) {
        errors.push_back("Failed reading json file " + filePath.string());
        return "";
    }

    return output;
}

JsonLexer::JsonLexer(const std::string &text, std::vector<std::string> &errors) : text(text), errors(errors) {}

std::vector<JsonToken> JsonLexer::lex() {
    for (size_t i = 0; i < text.length(); i++) {
        column = i - charsBeforeLine + 1;

        const char c = text[i];
        token = {.type = TokenType::Null, .value = std::string(1, c), .line = line, .column = column};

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
        } else if (c == '\n') {
            line++;
            charsBeforeLine = i + 1;
            continue;
        } else if (c == ' ' || c == '\t' || c == '\r') {
            continue;
        } else if (c == '"') {
            if (!lexString(i))
                return tokens;

        } else if ((c >= '0' && c <= '9') || c == '-') {
            size_t j = i + 1;

            while (j < text.size()) {
                if (char next = text[j]; !((next >= '0' && next <= '9') || next == '-' || next == '.' || next == '+' || next == 'e' || next == 'E'))
                    break;

                j++;
            }
            std::string number = text.substr(i, j - i);
            if (!lexNumber(number))
                return tokens;

            token.type = TokenType::Number;
            token.value = number;

            i = j - 1;
        } else if (c == 't') {
            if (i + 4 > text.size()) {
                errors.push_back("Unexpected end of file at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }

            if (std::string string = text.substr(i, 4); string == "true") {
                token.type = TokenType::True;
                token.value = string;
                i += 3;
            } else {
                errors.push_back("Expected true at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }
        } else if (c == 'f') {
            if (i + 5 > text.size()) {
                errors.push_back("Unexpected end of file at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }

            if (std::string string = text.substr(i, 5); string == "false") {
                token.type = TokenType::False;
                token.value = string;
                i += 4;
            } else {
                errors.push_back("Expected false at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }
        } else if (c == 'n') {
            if (i + 4 > text.size()) {
                errors.push_back("Unexpected end of file at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }

            if (std::string string = text.substr(i, 4); string == "null") {
                token.type = TokenType::Null;
                token.value = string;
                i += 3;
            } else {
                errors.push_back("Expected null at line " + std::to_string(line) + " column " + std::to_string(column));
                return tokens;
            }
        } else {
            errors.push_back("Expected valid token at line " + std::to_string(line) + " column " + std::to_string(column) + " got: " + c);
            return tokens;
        }

        tokens.push_back(token);
    }

    return tokens;
}

bool JsonLexer::lexString(size_t &startIndex) {
    bool found = false;
    size_t backslashCount = 0;
    for (size_t j = startIndex + 1; j < text.size(); j++) {
        if (text[j] == '\\') {
            backslashCount++;
        } else if (text[j] == '\n' || text[j] == '\r') {
            errors.push_back("Unterminated String at line " + std::to_string(line) + " column " + std::to_string(column + (j - startIndex)));
            return false;
        } else if (static_cast<unsigned char>(text[j]) < 0x20) {
            errors.push_back("Unexpected control character at line " + std::to_string(line) + " column " + std::to_string(column + (j - startIndex)));
            return false;
        }else if (text[j] == '"' && backslashCount % 2 == 0) {
            std::string string = text.substr(startIndex + 1, j - startIndex - 1);

            if (!processEscapeSequences(string))
                return false;

            token.type = TokenType::String;
            token.value = string;
            found = true;
            startIndex = j;
            break;
        } else {
            backslashCount = 0;
        }
    }
    if (!found) {
        errors.push_back("Unterminated string at line " + std::to_string(line) + " column " + std::to_string(column));
        return false;
    }

    return true;
}

bool JsonLexer::processEscapeSequences(std::string &string) const {
    bool processedEscapeSequences = false;

    while (!processedEscapeSequences) {
        processedEscapeSequences = true;

        size_t backslashCount = 0;
        for (size_t k = 0; k < string.size(); k++) {
            if (string[k] == '\\') {
                backslashCount++;
                continue;
            }

            if (backslashCount % 2 != 1) {
                continue;
            }

            if (k >= string.size()) {
                errors.push_back("Expected valid escape character after \\ at line " + std::to_string(line) + " column " + std::to_string(column));
                return false;
            }

            if (string[k] == '"') {
                string.replace(k - 1, 2, 1, '\"');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == '/') {
                string.replace(k - 1, 2, 1, '/');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 'b') {
                string.replace(k - 1, 2, 1, '\b');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 'f') {
                string.replace(k - 1, 2, 1, '\f');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 'n') {
                string.replace(k - 1, 2, 1, '\n');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 'r') {
                string.replace(k - 1, 2, 1, '\r');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 't') {
                string.replace(k - 1, 2, 1, '\t');
                processedEscapeSequences = false;
                break;
            }

            if (string[k] == 'u') {
                if (k + 4 >= string.size()) {
                    errors.push_back("Incomplete unicode escape at line " + std::to_string(line) + " column " + std::to_string(column));
                    return false;
                }

                k++;
                std::string UTF8;
                size_t deleteLength = 6;

                bool success = processUnicode(string, UTF8, deleteLength, k);
                if (!success)
                    return false;

                string.replace(k - 2, deleteLength, UTF8);
                processedEscapeSequences = false;
                break;
            }

            errors.push_back("Invalid escape character at line " + std::to_string(line) + " column " + std::to_string(column));
            return false;
        }
    }

    for (size_t k = 0; k < string.size(); k++) {
        if (string[k] == '\\') {
            if (k + 1 >= string.size()) {
                errors.push_back("Attempted to escape nothing at line " + std::to_string(line) + " column " + std::to_string(column));
                return false;
            }

            if (string[k + 1] != '\\') {
                errors.push_back("Attempted to escape invalid operator at line " + std::to_string(line) + " column " + std::to_string(column));
                return false;
            }

            string.replace(k, 2, 1, '\\');
        }
    }


    return true;
}

bool JsonLexer::processUnicode(const std::string &string, std::string &UTF8, size_t &deleteLength, size_t currentIndex) const {
    const uint16_t first = unicodeToHex(string, currentIndex);
    uint32_t codePoint = first;

    constexpr uint16_t highSurrogateStart = 0xD800;
    constexpr uint16_t highSurrogateEnd = 0xDBFF;
    constexpr uint16_t lowSurrogateStart = 0xDC00;
    constexpr uint16_t lowSurrogateEnd = 0xDFFF;

    if (first >= lowSurrogateStart && first <= lowSurrogateEnd) {
        errors.push_back("Isolated low surrogate pair at line " + std::to_string(line) + " column " + std::to_string(column + currentIndex));
        return false;
    }

    currentIndex += 4;

    if (first >= highSurrogateStart && first <= highSurrogateEnd) {
        if (currentIndex + 5 >= string.size()) {
            errors.push_back("Isolated high surrogate pair at line " + std::to_string(line) + " column " + std::to_string(column + currentIndex));
            return false;
        }

        if (string[currentIndex] != '\\' || string[++currentIndex] != 'u') {
            errors.push_back("Expected low surrogate after high surrogate at line " + std::to_string(line) + " column " + std::to_string(column + currentIndex - 1));
            return false;
        }

        const uint16_t second = unicodeToHex(string, ++currentIndex);
        if (second < lowSurrogateStart || second > lowSurrogateEnd) {
            errors.push_back("Expected low surrogate after high surrogate at line " + std::to_string(line) + " column " + std::to_string(column + currentIndex - 2));
            return false;
        }

        codePoint = ((static_cast<uint32_t>(first) - 0xD800) << 10) + (static_cast<uint32_t>(second) - 0xDC00) + 0x10000;
        deleteLength = 12;
    }

    if (codePoint <= 0x7F) {
        UTF8 += static_cast<char>(codePoint);
    } else if (codePoint <= 0x7FF) {
        UTF8 += static_cast<char>(0xC0 | (codePoint >> 6));
        UTF8 += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else if (codePoint <= 0xFFFF) {
        UTF8 += static_cast<char>(0xE0 | (codePoint >> 12));
        UTF8 += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        UTF8 += static_cast<char>(0x80 | (codePoint & 0x3F));
    } else {
        UTF8 += static_cast<char>(0xF0 | (codePoint >> 18));
        UTF8 += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
        UTF8 += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
        UTF8 += static_cast<char>(0x80 | (codePoint & 0x3F));
    }

    return true;
}

uint16_t JsonLexer::unicodeToHex(const std::string &string, const size_t index) const {
    uint16_t codePoint = 0;

    for (int i = 0; i < 4; i++) {
        codePoint <<= 4;
        char character = string[index + i];
        int hexDigit;

        if (character >= '0' && character <= '9') {
            hexDigit = character - '0';
        } else if (character >= 'A' && character <= 'F') {
            hexDigit = character - 'A' + 10;
        } else if (character >= 'a' && character <= 'f') {
            hexDigit = character - 'a' + 10;
        } else {
            errors.push_back("Invalid hex character at line " + std::to_string(line) + " column " + std::to_string(column + index + i));
            return codePoint;
        }

        codePoint |= hexDigit;
    }
    return codePoint;
}

bool JsonLexer::lexNumber(const std::string &number) const {
    if (number[0] == '-') {
        if (1 < number.size() && number[1] >= '0' && number[1] <= '9') {
            size_t index = 1;
            size_t count = validateDigit(number, index);

            if (number[1] == '0' && count > 1) {
                errors.push_back("Unexpected digit after leading zero at line " + std::to_string(line) + " column " + std::to_string(column + 2));
                return false;
            }

            if (!validateFullNumber(number, index))
                return false;
        } else {
            errors.push_back("Expected digit after - at line " + std::to_string(line) + " column " + std::to_string(column));
            return false;
        }
    } else if (number[0] >= '0' && number[0] <= '9') {
        size_t index = 0;
        size_t count = validateDigit(number, index);

        if (number[0] == '0' && count > 1) {
            errors.push_back("Unexpected digit after leading zero at line " + std::to_string(line) + " column " + std::to_string(column + 1));
            return false;
        }

        if (!validateFullNumber(number, index))
            return false;
    } else {
        errors.push_back("Expected digit or - to start number at line " + std::to_string(line) + " column " + std::to_string(column));
        return false;
    }

    return true;
}

size_t JsonLexer::validateDigit(const std::string &number, size_t &index) {
    size_t count = 0;

    while (index < number.size() && number[index] >= '0' && number[index] <= '9') {
        count++;
        index++;
    }

    return count;
}

bool JsonLexer::validateExponent(const std::string &number, size_t &index) const {
    index++;
    if (index < number.size() && (number[index] == '+' || number[index] == '-')) {
        index++;
        if (validateDigit(number, index) == 0) {
            errors.push_back("Expected digit after exponent sign at line " + std::to_string(line) + " column " + std::to_string(column + index - 1));
            return false;
        }

        if (index != number.size()) {
            errors.push_back("Unexpected symbol after exponent at line " + std::to_string(line) + " column " + std::to_string(column + index));
            return false;
        }
    } else if (index < number.size() && (number[index] >= '0' && number[index] <= '9')) {
        validateDigit(number, index);

        if (index != number.size()) {
            errors.push_back("Unexpected symbol after exponent digit at line " + std::to_string(line) + " column " + std::to_string(column + index));
            return false;
        }
    } else {
        errors.push_back("Expected digit or exponent sign after declaring exponent at line " + std::to_string(line) + " column " + std::to_string(column + index - 1));
        return false;
    }

    return true;
}

bool JsonLexer::validateFullNumber(const std::string &number, size_t index) const {
    if (index < number.size() && number[index] == '.') {
        index++;

        if (validateDigit(number, index) == 0) {
            errors.push_back("Expected digit after period at line " + std::to_string(line) + " column " + std::to_string(column + index - 1));
            return false;
        }

        if (index < number.size() && (number[index] == 'e' || number[index] == 'E')) {
            if (!validateExponent(number, index))
                return false;
        }

        if (index < number.size()) {
            errors.push_back("Unexpected character at line " + std::to_string(line) + " column " + std::to_string(column + index));
            return false;
        }
    } else if (index < number.size() && (number[index] == 'e' || number[index] == 'E')) {
        if (!validateExponent(number, index))
            return false;
    } else if (index < number.size()) {
        errors.push_back("Unexpected character after digit at line " + std::to_string(line) + " column " + std::to_string(column + index));
        return false;
    }

    return true;
}

JsonValue JsonParser::parse(const std::vector<JsonToken> &tokens, std::vector<std::string> &errors) {
    if (!errors.empty()) {
        return JsonValue(std::unordered_map<std::string, JsonValue>{});
    }

    if (tokens.empty()) {
        errors.emplace_back("Unexpected empty JSON file");
        return JsonValue(std::unordered_map<std::string, JsonValue>{});
    }

    ParseResult result = extractValue(tokens.front(), 1, tokens, errors);

    if (!result.success)
        return result.value;

    if (result.nextIndex != tokens.size())
        errors.emplace_back("Expected end of file at line " + std::to_string(tokens[result.nextIndex].line) + " column " + std::to_string(tokens[result.nextIndex].column));

    return result.value;
}

ParseResult JsonParser::extractValue(const JsonToken &token, const size_t currentIndex, const std::vector<JsonToken> &tokens, std::vector<std::string> &errors) {
    if (token.type == TokenType::String || token.type == TokenType::Number || token.type == TokenType::True || token.type == TokenType::False || token.type == TokenType::Null) {
        switch (token.type) {
            case TokenType::String:
                return {.value = JsonValue(token.value), .nextIndex = currentIndex, .success = true};
            case TokenType::Number:
                double numberValue;
                try {
                    numberValue = std::stod(token.value);
                } catch (const std::exception &e) {
                    errors.push_back("Invalid number at line " + std::to_string(token.line) + " column " + std::to_string(token.column));
                    numberValue = -1;
                    return {.value = JsonValue(numberValue), .nextIndex = currentIndex, .success = false};
                }
                return {.value = JsonValue(numberValue), .nextIndex = currentIndex, .success = true};
            case TokenType::True:
                return {.value = JsonValue(true), .nextIndex = currentIndex, .success = true};
            case TokenType::False:
                return {.value = JsonValue(false), .nextIndex = currentIndex, .success = true};
            case TokenType::Null:
                return {.value = JsonValue(), .nextIndex = currentIndex, .success = true};
            default:;
        }
    } else if (token.type == TokenType::BraceOpen) {
        ParseResult result = parseObject(tokens, currentIndex - 1, errors);
        if (!result.success)
            return {.value = JsonValue(std::unordered_map<std::string, JsonValue>{}), .nextIndex = currentIndex, .success = false};
        return result;
    } else if (token.type == TokenType::BracketOpen) {
        ParseResult result = parseArray(tokens, currentIndex - 1, errors);
        if (!result.success)
            return {.value = JsonValue(std::vector<JsonValue>{}), .nextIndex = currentIndex, .success = false};
        return result;
    } else {
        errors.push_back("Expected JsonValue at line " + std::to_string(token.line) + " column " + std::to_string(token.column) + " got: " + token.value);
        return {.value = JsonValue(std::unordered_map<std::string, JsonValue>{}), .nextIndex = currentIndex, .success = false};
    }

    return {.value = JsonValue(std::unordered_map<std::string, JsonValue>{}), .nextIndex = currentIndex, .success = false};
}

ParseResult JsonParser::parseObject(const std::vector<JsonToken> &tokens, const size_t index, std::vector<std::string> &errors) {
    JsonValue object(std::unordered_map<std::string, JsonValue>{});

    size_t currentIndex = index;
    auto consume = [&] {
        if (currentIndex >= tokens.size()) {
            errors.emplace_back("Unexpected end of file");
            return tokens.at(0);
        }

        return tokens.at(currentIndex++);
    };

    if (JsonToken first = consume(); first.type != TokenType::BraceOpen) {
        errors.push_back("Expected BraceOpen to start object at line " + std::to_string(first.line) + " column " + std::to_string(first.column) + " got: " + first.value);
        return {.value = object, .nextIndex = currentIndex, .success = false};
    }

    while (currentIndex < tokens.size()) {
        JsonToken token = consume();

        if (token.type == TokenType::BraceClose) {
            return {.value = object, .nextIndex = currentIndex, .success = true};
        }

        if (token.type != TokenType::String) {
            errors.push_back("Unexpected character after object declaration at line " + std::to_string(token.line) + " column " + std::to_string(token.column) + " expected String got: " + token.value);
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }

        if (JsonToken colon = consume(); colon.type != TokenType::Colon) {
            errors.push_back("Expected colon after key at line " + std::to_string(colon.line) + " column " + std::to_string(colon.column) + " got: " + tokens.at(currentIndex - 1).value);
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }

        JsonToken value = consume();
        ParseResult result = extractValue(value, currentIndex, tokens, errors);
        if (!result.success)
            return {.value = JsonValue(), .nextIndex = currentIndex, .success = false};

        JsonValue extractedValue = result.value;
        currentIndex = result.nextIndex;

        JsonToken next = consume();
        auto &map = std::get<std::unordered_map<std::string, JsonValue>>(object.value);

        if (map.contains(token.value)) {
            errors.push_back("Duplicate key at line " + std::to_string(value.line) + " column " + std::to_string(value.column));
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }

        if (next.type == TokenType::BraceClose) {
            map.emplace(token.value, extractedValue);
            return {.value = object, .nextIndex = currentIndex, .success = true};
        }

        if (next.type != TokenType::Comma) {
            errors.push_back("Expected Comma or BraceClose after value at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }

        map.emplace(token.value, extractedValue);

        if (currentIndex >= tokens.size()) {
            errors.push_back("Expected value after comma at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }

        if (tokens[currentIndex].type == TokenType::BraceClose) {
            errors.push_back("Trailing comma at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = object, .nextIndex = currentIndex, .success = false};
        }
    }

    errors.push_back("Expected BraceClose after finishing object at line " + std::to_string(tokens[index].line) + " column " + std::to_string(tokens[index].column));
    return {.value = object, .nextIndex = currentIndex, .success = false};
}

ParseResult JsonParser::parseArray(const std::vector<JsonToken> &tokens, size_t index, std::vector<std::string> &errors) {
    JsonValue array(std::vector<JsonValue>{});

    size_t currentIndex = index;
    auto consume = [&] {
        if (currentIndex >= tokens.size()) {
            errors.emplace_back("Unexpected end of file");
            return tokens.at(0);
        }

        return tokens.at(currentIndex++);
    };

    if (JsonToken first = consume(); first.type != TokenType::BracketOpen) {
        errors.push_back("Expected BracketOpen at line " + std::to_string(first.line) + " column " + std::to_string(first.column) + " got: " + first.value);
        return {.value = array, .nextIndex = currentIndex, .success = false};
    }

    while (currentIndex < tokens.size()) {
        JsonToken token = consume();

        if (token.type == TokenType::BracketClose) {
            return {.value = array, .nextIndex = currentIndex, .success = true};
        }

        ParseResult result = extractValue(token, currentIndex, tokens, errors);
        if (!result.success)
            return {.value = array, .nextIndex = currentIndex, .success = false};

        JsonValue extractedValue = result.value;
        currentIndex = result.nextIndex;

        JsonToken next = consume();
        auto &vector = std::get<std::vector<JsonValue>>(array.value);

        if (next.type == TokenType::BracketClose) {
            vector.push_back(extractedValue);
            return {.value = array, .nextIndex = currentIndex, .success = true};
        }

        if (next.type != TokenType::Comma) {
            errors.push_back("Expected Comma or BracketClose after value at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = array, .nextIndex = currentIndex, .success = false};
        }

        vector.push_back(extractedValue);

        if (currentIndex >= tokens.size()) {
            errors.push_back("Expected value after comma at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = array, .nextIndex = currentIndex, .success = false};
        }

        if (tokens[currentIndex].type == TokenType::BracketClose) {
            errors.push_back("Trailing comma at line " + std::to_string(next.line) + " column " + std::to_string(next.column));
            return {.value = array, .nextIndex = currentIndex, .success = false};
        }
    }

    errors.push_back("Expected BracketClose after finishing object at line " + std::to_string(tokens[index].line) + " column " + std::to_string(tokens[index].column));
    return {.value = array, .nextIndex = currentIndex, .success = false};
}