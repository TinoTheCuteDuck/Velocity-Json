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

// Copyright (c) 2026 TinoTheCuteDuck
// SPDX-License-Identifier: MIT

#pragma once

#include "jsonTypes.hpp"

#include <filesystem>

namespace Velocity::Json {
class JsonParser {
  public:
    static JsonValue load(const std::filesystem::path& filePath);
    static JsonValue load(const std::string& json);

  private:
    static std::string readFile(const std::filesystem::path& filePath);
    static JsonValue parse(const std::vector<JsonToken>& tokens);

    static ParseResult extractValue(const JsonToken& token, size_t currentIndex, const std::vector<JsonToken>& tokens);
    static ParseResult parseObject(const std::vector<JsonToken>& tokens, size_t index);
    static ParseResult parseArray(const std::vector<JsonToken>& tokens, size_t index);
};

class JsonLexer {
  public:
    JsonLexer(const std::string& text) : text(text) {}
    std::vector<JsonToken> lex();

  private:
    JsonToken token{};
    size_t charsBeforeLine = 0;
    size_t line = 1;
    size_t column = 1;

    std::vector<JsonToken> tokens;

    const std::string& text;

  private:
    bool lexString(size_t& startIndex);
    bool processEscapeSequences(std::string& string) const;
    bool processUnicode(const std::string& string, std::string& UTF8, size_t& deleteLength, size_t currentIndex) const;
    [[nodiscard]] uint16_t unicodeToHex(const std::string& string, size_t index) const;

    [[nodiscard]] bool lexNumber(const std::string& number) const;
    static size_t validateDigit(const std::string& number, size_t& index);
    bool validateExponent(const std::string& number, size_t& index) const;
    [[nodiscard]] bool validateFullNumber(const std::string& number, size_t index) const;
};
}