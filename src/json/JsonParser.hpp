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

#pragma once

#include "../JsonTypes.hpp"

#include "filesystem"

class JsonParser {
  public:
    static JsonValue load(const std::filesystem::path &filePath);
    static JsonValue load(const std::string &json);

  private:
    static std::string readFile(const std::filesystem::path &filePath, std::vector<std::string> &errors);
    static JsonValue parse(const std::vector<JsonToken> &tokens, std::vector<std::string> &errors);

    static ParseResult extractValue(const JsonToken &token, size_t currentIndex, const std::vector<JsonToken> &tokens, std::vector<std::string> &errors);
    static ParseResult parseObject(const std::vector<JsonToken> &tokens, size_t index, std::vector<std::string> &errors);
    static ParseResult parseArray(const std::vector<JsonToken> &tokens, size_t index, std::vector<std::string> &errors);
};

class JsonLexer {
  public:
    JsonLexer(const std::string &text, std::vector<std::string> &errors);
    std::vector<JsonToken> lex();

  private:
    JsonToken token{};
    size_t charsBeforeLine = 0;
    size_t line = 1;
    size_t column = 1;

    std::vector<JsonToken> tokens;

    const std::string &text;
    std::vector<std::string> &errors;

  private:
    bool lexString(size_t &startIndex);
    bool processEscapeSequences(std::string &string) const;
    bool processUnicode(const std::string &string, std::string &UTF8, size_t &deleteLength, size_t currentIndex) const;
    uint16_t unicodeToHex(const std::string &string, size_t index) const;

    bool lexNumber(const std::string &number) const;
    static size_t validateDigit(const std::string &number, size_t &index);
    bool validateExponent(const std::string &number, size_t &index) const;
    bool validateFullNumber(const std::string &number, size_t index) const;
};