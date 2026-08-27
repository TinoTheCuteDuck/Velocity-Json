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

#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

enum class TokenType {
    BraceOpen,
    BraceClose,
    BracketOpen,
    BracketClose,
    Colon,
    Comma,
    String,
    Number,
    True,
    False,
    Null
};

struct JsonError {
    std::string error;
};

class JsonValue {
  public:
    enum class JsonType {
        Null,
        Boolean,
        Number,
        String,
        Array,
        Object,
        Error
    };

    explicit JsonValue() {
        type = JsonType::Null;
        value = nullptr;
    }

    explicit JsonValue(const JsonError &error) {
        type = JsonType::Error;
        value = error;
    }

    explicit JsonValue(const bool boolValue) {
        type = JsonType::Boolean;
        value = boolValue;
    }

    explicit JsonValue(const double numberValue) {
        type = JsonType::Number;
        value = numberValue;
    }

    explicit JsonValue(const std::string &stringValue) {
        type = JsonType::String;
        value = stringValue;
    }

    explicit JsonValue(const char *stringValue) {
        type = JsonType::String;
        value = std::string(stringValue);
    }

    explicit JsonValue(const std::vector<JsonValue> &vectorValue) {
        type = JsonType::Array;
        value = vectorValue;
    }

    explicit JsonValue(const std::unordered_map<std::string, JsonValue> &objectValue) {
        type = JsonType::Object;
        value = objectValue;
    }

    template <typename T>
    T get() const {
        if constexpr (std::is_arithmetic_v<T>) {
            if (type == JsonType::Number) {
                return static_cast<T>(std::get<double>(value));
            }
        } else {
            return std::get<T>(value);
        }
        
        return std::get<T>(value);
    }

    template <typename T>
    T get(std::vector<std::string> errors) const {
        if constexpr (std::is_arithmetic_v<T>) {
            if (type == JsonType::Number) {
                return static_cast<T>(std::get<double>(value));
            }
        }

        try {
            return std::get<T>(value);
        } catch (std::exception &e) {
            errors.emplace_back("Invalid type to access JsonValue");
            return T{};
        }
    }

    template <typename T>
    std::vector<T> getVector() const {
        if (type != JsonType::Array) {
            throw std::runtime_error("Attempted to access array but value was not an array");
        }
        std::vector<T> vector;
        const auto &array = std::get<std::vector<JsonValue>>(value);

        vector.reserve(array.size());

        for (const auto &item : array) {
            vector.push_back(item.get<T>());
        }
        return vector;
    }

    template <typename T>
    std::vector<T> getVector(std::vector<std::string> &errors) const {
        if (type != JsonType::Array) {
            errors.emplace_back("Attempted to access array but value was not an array");
            return std::vector<T>();
        }
        std::vector<T> vector;
        const auto &array = std::get<std::vector<JsonValue>>(value);

        vector.reserve(array.size());

        for (const auto &item : array) {
            vector.push_back(item.get<T>());
        }
        return vector;
    }

    template <typename T>
    std::unordered_map<std::string, T> getMap() const {
        if (type != JsonType::Object) {
            throw std::runtime_error("Attempted to access object but value was not an object");
        }
        std::unordered_map<std::string, T> map;
        const auto &object = std::get<std::unordered_map<std::string, JsonValue>>(value);

        map.reserve(object.size());

        for (const auto &[key, itemValue] : std::get<std::unordered_map<std::string, JsonValue>>(value)) {
            map.emplace(key, itemValue.get<T>());
        }
        return map;
    }

    template <typename T>
    std::unordered_map<std::string, T> getMap(std::vector<std::string> &errors) const {
        if (type != JsonType::Object) {
            errors.emplace_back("Attempted to access object but value was not an object");
            return std::unordered_map<std::string, T>();
        }
        std::unordered_map<std::string, T> map;
        const auto &object = std::get<std::unordered_map<std::string, JsonValue>>(value);

        map.reserve(object.size());

        for (const auto &[key, itemValue] : std::get<std::unordered_map<std::string, JsonValue>>(value)) {
            map.emplace(key, itemValue.get<T>());
        }
        return map;
    }

    JsonValue operator[](const std::string &key) const {
        if (type != JsonType::Object) {
            throw std::runtime_error("Attempted object access with key '" + key + " but value is not an object");
        }

        auto &map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            throw std::runtime_error("JSON key not found: " + key);
        }

        return it->second;
    }

    JsonValue operator[](const std::string &key, std::vector<std::string> &errors) const {
        if (type != JsonType::Object) {
            errors.push_back("Attempted to access object with key '" + key + " but value is not an object");
            return JsonValue(std::unordered_map<std::string, JsonValue>());
        }
        auto &map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            errors.push_back("JSON key not found: " + key);
            return JsonValue(std::unordered_map<std::string, JsonValue>());
        }

        return it->second;
    }

    JsonValue operator[](const std::string &key, const JsonValue &defaultValue) const {
        if (type != JsonType::Object) {
            throw std::runtime_error("Attempted object access with key '" + key + " but value is not an object");
        }

        auto &map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            return defaultValue;
        }

        return it->second;
    }

    JsonValue operator[](const std::string &key, const JsonValue &defaultValue, std::vector<std::string> &errors) const {
        if (type != JsonType::Object) {
            errors.push_back("Attempted object access with key '" + key + " but value is not an object");
            return JsonValue(std::unordered_map<std::string, JsonValue>());
        }

        auto &map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            return defaultValue;
        }

        return it->second;
    }

    JsonValue operator[](const size_t index) const {
        if (type != JsonType::Array) {
            throw std::runtime_error("Attempted array access with index: " + std::to_string(index) + " but value is not an array");
        }

        auto &vector = std::get<std::vector<JsonValue>>(value);

        try {
            return vector.at(index);
        } catch (const std::out_of_range &) {
            throw std::runtime_error("Array index out of bounds: " + std::to_string(index));
        }
    }

    JsonValue operator[](const size_t index, std::vector<std::string> &errors) const {
        if (type != JsonType::Array) {
            errors.push_back("Attempted array access with index: " + std::to_string(index) + " but value is not an array");
            return JsonValue(std::vector<JsonValue>());
        }

        auto &vector = std::get<std::vector<JsonValue>>(value);

        try {
            return vector.at(index);
        } catch (const std::out_of_range &) {
            errors.push_back("Array index out of bounds: " + std::to_string(index));
            return JsonValue(std::vector<JsonValue>());
        }
    }

    JsonType type;
    std::variant<
        std::nullptr_t,
        bool,
        double,
        std::string,
        std::vector<JsonValue>,
        std::unordered_map<std::string, JsonValue>,
        JsonError>
        value;
};

struct JsonToken {
    TokenType type;
    std::string value;
    size_t line;
    size_t column;
};

struct ParseResult {
    JsonValue value;
    size_t nextIndex{};
    bool success{};
};