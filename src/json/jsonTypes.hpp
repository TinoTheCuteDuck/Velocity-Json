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

#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#ifndef VELOCITY_JSON_ERROR
#define VELOCITY_JSON_ERROR(msg) throw std::runtime_error(msg);
#endif

namespace Velocity::Json {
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

class JsonValue {
  public:
    enum class JsonType {
        Null,
        Boolean,
        Number,
        String,
        Array,
        Object
    };

    explicit JsonValue() {
        type = JsonType::Null;
        value = nullptr;
    }
    explicit JsonValue(const bool boolValue) {
        type = JsonType::Boolean;
        value = boolValue;
    }
    explicit JsonValue(const double numberValue) {
        type = JsonType::Number;
        value = numberValue;
    }
    explicit JsonValue(const std::string& stringValue) {
        type = JsonType::String;
        value = stringValue;
    }
    explicit JsonValue(const char* stringValue) {
        type = JsonType::String;
        value = std::string(stringValue);
    }
    explicit JsonValue(const std::vector<JsonValue>& vectorValue) {
        type = JsonType::Array;
        value = vectorValue;
    }
    explicit JsonValue(const std::unordered_map<std::string, JsonValue>& objectValue) {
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

        if (std::holds_alternative<T>(value)) {
            return std::get<T>(value);
        }

        VELOCITY_JSON_ERROR("Incompatible Json type");

        return T{};
    }

    template <typename T>
    std::vector<T> getVector() const {
        if (type != JsonType::Array) {
            VELOCITY_JSON_ERROR("Attempted to access array but value was not an array");
            return std::vector<T>{};
        }

        std::vector<T> vector;
        const auto& array = std::get<std::vector<JsonValue>>(value);

        vector.reserve(array.size());

        for (const auto& item : array) {
            if constexpr (std::is_arithmetic_v<T>) {
                if (item.type == JsonType::Number) {
                    vector.push_back(static_cast<T>(item.get<double>()));
                }
            } else {
                vector.push_back(item.get<T>());
            }
        }

        return vector;
    }

    template <typename T>
    std::unordered_map<std::string, T> getMap() const {
        if (type != JsonType::Object) {
            VELOCITY_JSON_ERROR("Attempted to access object but value was not an object");
            return std::unordered_map<std::string, T>{};
        }

        std::unordered_map<std::string, T> map;
        const auto& object = std::get<std::unordered_map<std::string, JsonValue>>(value);

        map.reserve(object.size());

        for (const auto& [key, itemValue] : std::get<std::unordered_map<std::string, JsonValue>>(value)) {
            if constexpr (std::is_arithmetic_v<T>) {
                if (itemValue.type == JsonType::Number) {
                    map.emplace(key, static_cast<T>(itemValue.get<double>()));
                }
            } else {
                map.emplace(key, itemValue.get<T>());
            }
        }

        return map;
    }

    JsonValue operator[](const std::string& key) const {
        if (type != JsonType::Object) {
            VELOCITY_JSON_ERROR("Attempted object access with key '" + key + " but value is not an object");
            return JsonValue();
        }

        auto& map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            VELOCITY_JSON_ERROR("JSON key not found: " + key);
            return JsonValue();
        }

        return it->second;
    }

    JsonValue operator[](const std::string& key, const JsonValue& defaultValue) const {
        if (type != JsonType::Object) {
            VELOCITY_JSON_ERROR("Attempted object access with key '" + key + " but value is not an object");
            return JsonValue();
        }

        auto& map = std::get<std::unordered_map<std::string, JsonValue>>(value);

        const auto it = map.find(key);
        if (it == map.end()) {
            return defaultValue;
        }

        return it->second;
    }

    JsonValue operator[](const size_t index) const {
        if (type != JsonType::Array) {
            VELOCITY_JSON_ERROR("Attempted array access with index: " + std::to_string(index) + " but value is not an array");
            return JsonValue();
        }

        auto& vector = std::get<std::vector<JsonValue>>(value);

        try {
            return vector.at(index);
        } catch (const std::out_of_range&) {
            VELOCITY_JSON_ERROR("Array index out of bounds: " + std::to_string(index));
            return JsonValue();
        }
    }

    JsonType type;
    std::variant<std::nullptr_t, bool, double, std::string, std::vector<JsonValue>, std::unordered_map<std::string, JsonValue>> value;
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
}