#include "../../src/json/JsonParser.hpp"
#include <iostream>

#include <gtest/gtest.h>

class NumberTest : public ::testing::TestWithParam<std::pair<std::string, double>> {};

TEST_P(NumberTest, ParsesCorrectly) {
    const auto &[input, expected] = GetParam();

    auto result = JsonParser::load(input).get<double>();
    EXPECT_EQ(result, expected);
}

INSTANTIATE_TEST_SUITE_P(
    NumberTests,
    NumberTest,
    ::testing::Values(
        std::pair{"0", 0.0},
        std::pair{"-0", -0.0},
        std::pair{"1", 1.0},
        std::pair{"-1", -1.0},
        std::pair{"1234567890", 1234567890.0},
        std::pair{"-1234567890", -1234567890.0},
        std::pair{"123456789", 123456789.0},
        std::pair{"0.1", 0.1},
        std::pair{"-0.1", -0.1},
        std::pair{"0.1234567890", 0.1234567890},
        std::pair{"-0.1234567890", -0.1234567890},
        std::pair{"1.1", 1.1},
        std::pair{"-1.1", -1.1},
        std::pair{"123456789.1", 123456789.1},
        std::pair{"-123456789.1", -123456789.1},
        std::pair{"0e10", 0e10},
        std::pair{"0e-10", 0e-10},
        std::pair{"0e+10", 0e+10},
        std::pair{"1e10", 1e10},
        std::pair{"1e+10", 1e+10},
        std::pair{"1e-10", 1e-10},
        std::pair{"0.2e10", 0.2e10},
        std::pair{"1.12390e+9", 1.12390e+9}
    )
);

class InvalidNumberTest : public ::testing::TestWithParam<std::string> {};

TEST_P(InvalidNumberTest, ParsesCorrectly) {
    const auto &input = GetParam();

    auto result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidNumberTests,
    InvalidNumberTest,
    testing::Values(
        "00",
        "01",
        "-00",
        "-01",
        "+1",
        "+0",
        "+123",
        ".",
        ".1",
        "-.1",
        "+ .1",
        "1.",
        "-1.",
        "+1.",
        "1.e1",
        "1.E1",
        "1.e+1",
        "1.e-1",
        "1e",
        "1E",
        "1e+",
        "1e-",
        "1E+",
        "1E-",
        "1..0",
        "1.2.3",
        "1e2e3",
        "--1",
        "++1",
        "+-1",
        "-+1",
        "-01.2",
        "01.2",
        "00.1",
        "1_000",
        "1,000",
        "NaN",
        "Infinity",
        "-Infinity",
        "+Infinity",
        "INF",
        "-Inf",
        "inf",
        "0x10",
        "0X10",
        "0b101",
        "0B101",
        "0o10",
        "0O10",
        "1f",
        "1d",
        "1L"
        "123abc",
        "1e2abc",
        "1.2abc",
        "01",
        "+1",
        "NaN",
        "Infinity"
    )
);

class StringTest : public ::testing::TestWithParam<std::pair<std::string, std::string>> {};

TEST_P(StringTest, ParsesCorrectly) {
    const auto &[input, expected] = GetParam();

    auto result = JsonParser::load(input).get<std::string>();
    EXPECT_EQ(result, expected);
}

INSTANTIATE_TEST_SUITE_P(
    StringTests,
    StringTest,
    testing::Values(
        std::pair{"\"\"", ""},
        std::pair{"\"a\"", "a"},
        std::pair{"\"A\"", "A"},
        std::pair{"\"hello\"", "hello"},
        std::pair{"\"Hello, World!\"", "Hello, World!"},
        std::pair{"\"THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG\"", "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG"},

        // Spaces
        std::pair{"\" \"", " "},
        std::pair{"\"  \"", "  "},
        std::pair{"\"hello world\"", "hello world"},
        std::pair{"\" hello \"", " hello "},
        std::pair{"\"hello  world\"", "hello  world"},

        // Numbers as strings
        std::pair{"\"0\"", "0"},
        std::pair{"\"00\"", "00"},
        std::pair{"\"01\"", "01"},
        std::pair{"\"123\"", "123"},
        std::pair{"\"-123\"", "-123"},
        std::pair{"\"+123\"", "+123"},
        std::pair{"\"1.23\"", "1.23"},
        std::pair{"\"1e10\"", "1e10"},
        std::pair{"\"1E+10\"", "1E+10"},
        std::pair{"\"0x10\"", "0x10"},

        // Words that can look like JSON literals
        std::pair{"\"true\"", "true"},
        std::pair{"\"false\"", "false"},
        std::pair{"\"null\"", "null"},
        std::pair{"\"NaN\"", "NaN"},
        std::pair{"\"Infinity\"", "Infinity"},
        std::pair{"\"undefined\"", "undefined"},

        // Punctuation
        std::pair{"\"!\"", "!"},
        std::pair{"\"@\"", "@"},
        std::pair{"\"#\"", "#"},
        std::pair{"\"$\"", "$"},
        std::pair{"\"%\"", "%"},
        std::pair{"\"^\"", "^"},
        std::pair{"\"&\"", "&"},
        std::pair{"\"*\"", "*"},
        std::pair{"\"(\"", "("},
        std::pair{"\")\"", ")"},
        std::pair{"\"[\"", "["},
        std::pair{"\"]\"", "]"},
        std::pair{"\"{\"", "{"},
        std::pair{"\"}\"", "}"},
        std::pair{"\"<\"", "<"},
        std::pair{"\">\"", ">"},
        std::pair{"\"=\"", "="},
        std::pair{"\"+\"", "+"},
        std::pair{"\"-\"", "-"},
        std::pair{"\"/\"", "/"},

        // JSON punctuation inside strings
        std::pair{"\"{}\"", "{}"},
        std::pair{"\"[]\"", "[]"},
        std::pair{"\"[1,2,3]\"", "[1,2,3]"},
        std::pair{"\"{\\\"key\\\":\\\"value\\\"}\"", "{\"key\":\"value\"}"},
        std::pair{"\"true false null\"", "true false null"},

        // Escaped quote
        std::pair{"\"\\\"\"", "\""},
        std::pair{"\"hello \\\"world\\\"\"", "hello \"world\""},
        std::pair{"\"\\\"hello\\\"\"", "\"hello\""},
        std::pair{"\"She said: \\\"Hello!\\\"\"", "She said: \"Hello!\""},

        // Escaped backslash
        std::pair{"\"\\\\\"", "\\"},
        std::pair{"\"hello\\\\world\"", "hello\\world"},
        std::pair{"\"C:\\\\Users\\\\Test\"", "C:\\Users\\Test"},
        std::pair{"\"\\\\\\\\\"", "\\\\"},

        // Escaped slash
        std::pair{"\"\\/\"", "/"},
        std::pair{"\"hello\\/world\"", "hello/world"},
        std::pair{"\"\\/usr\\/local\\/bin\"", "/usr/local/bin"},

        // Backspace
        std::pair{"\"\\b\"", "\b"},
        std::pair{"\"hello\\bworld\"", "hello\bworld"},

        // Form feed
        std::pair{"\"\\f\"", "\f"},
        std::pair{"\"hello\\fworld\"", "hello\fworld"},

        // Newline
        std::pair{"\"\\n\"", "\n"},
        std::pair{"\"hello\\nworld\"", "hello\nworld"},
        std::pair{"\"line1\\nline2\\nline3\"", "line1\nline2\nline3"},

        // Carriage return
        std::pair{"\"\\r\"", "\r"},
        std::pair{"\"hello\\rworld\"", "hello\rworld"},

        // Tab
        std::pair{"\"\\t\"", "\t"},
        std::pair{"\"hello\\tworld\"", "hello\tworld"},
        std::pair{"\"one\\ttwo\\tthree\"", "one\ttwo\tthree"},

        // Combined escapes
        std::pair{"\"\\\"\\\\\\/\\b\\f\\n\\r\\t\"", "\"\\/\b\f\n\r\t"},
        std::pair{"\"hello\\nworld\\ttest\"", "hello\nworld\ttest"},
        std::pair{"\"\\\"hello\\\"\\nnext line\"", "\"hello\"\nnext line"},

        // Unicode escapes
        std::pair{"\"\\u0000\"", std::string(1, '\0')},
        std::pair{"\"\\u0001\"", "\x01"},
        std::pair{"\"\\u0009\"", "\t"},
        std::pair{"\"\\u000A\"", "\n"},
        std::pair{"\"\\u000D\"", "\r"},
        std::pair{"\"\\u0020\"", " "},
        std::pair{"\"\\u0021\"", "!"},
        std::pair{"\"\\u0022\"", "\""},
        std::pair{"\"\\u002F\"", "/"},
        std::pair{"\"\\u0030\"", "0"},
        std::pair{"\"\\u0041\"", "A"},
        std::pair{"\"\\u005A\"", "Z"},
        std::pair{"\"\\u0061\"", "a"},
        std::pair{"\"\\u007A\"", "z"},

        // Unicode letters
        std::pair{"\"\\u00E9\"", "é"},
        std::pair{"\"\\u00E8\"", "è"},
        std::pair{"\"\\u00F1\"", "ñ"},
        std::pair{"\"\\u00FC\"", "ü"},
        std::pair{"\"\\u00DF\"", "ß"},
        std::pair{"\"\\u00E6\"", "æ"},
        std::pair{"\"\\u00F8\"", "ø"},

        // Greek
        std::pair{"\"\\u0391\"", "Α"},
        std::pair{"\"\\u0392\"", "Β"},
        std::pair{"\"\\u03A9\"", "Ω"},
        std::pair{"\"\\u03B1\"", "α"},
        std::pair{"\"\\u03C9\"", "ω"},

        // Cyrillic
        std::pair{"\"\\u0410\"", "А"},
        std::pair{"\"\\u0411\"", "Б"},
        std::pair{"\"\\u041F\"", "П"},
        std::pair{"\"\\u042F\"", "Я"},
        std::pair{"\"\\u0430\"", "а"},
        std::pair{"\"\\u044F\"", "я"},

        // CJK
        std::pair{"\"\\u4E2D\"", "中"},
        std::pair{"\"\\u6587\"", "文"},
        std::pair{"\"\\u65E5\"", "日"},
        std::pair{"\"\\u672C\"", "本"},
        std::pair{"\"\\u8A9E\"", "語"},

        // Symbols
        std::pair{"\"\\u2600\"", "☀"},
        std::pair{"\"\\u2601\"", "☁"},
        std::pair{"\"\\u2602\"", "☂"},
        std::pair{"\"\\u2603\"", "☃"},
        std::pair{"\"\\u2665\"", "♥"},
        std::pair{"\"\\u2666\"", "♦"},
        std::pair{"\"\\u2663\"", "♣"},
        std::pair{"\"\\u2660\"", "♠"},

        // Mixed Unicode
        std::pair{"\"caf\\u00E9\"", "café"},
        std::pair{"\"\\u00FCber\"", "über"},
        std::pair{"\"\\u4E2D\\u6587\"", "中文"},
        std::pair{"\"Hello \\u4E16\\u754C\"", "Hello 世界"},

        // Emoji using surrogate pairs
        std::pair{"\"\\uD83D\\uDE00\"", "😀"},
        std::pair{"\"\\uD83D\\uDE01\"", "😁"},
        std::pair{"\"\\uD83D\\uDE02\"", "😂"},
        std::pair{"\"\\uD83D\\uDE03\"", "😃"},
        std::pair{"\"\\uD83D\\uDE04\"", "😄"},
        std::pair{"\"\\uD83D\\uDC4D\"", "👍"},
        std::pair{"\"\\uD83C\\uDF0D\"", "🌍"},
        std::pair{"\"\\u2764\\uFE0F\"", "❤️"},

        // URLs
        std::pair{"\"https://example.com\"", "https://example.com"},
        std::pair{"\"https://example.com/path?q=test\"", "https://example.com/path?q=test"},
        std::pair{"\"http://localhost:8080\"", "http://localhost:8080"},
        std::pair{"\"mailto:test@example.com\"", "mailto:test@example.com"},

        // File paths
        std::pair{"\"/usr/local/bin\"", "/usr/local/bin"},
        std::pair{"\"/home/user/file.txt\"", "/home/user/file.txt"},
        std::pair{"\"C:\\\\Windows\\\\System32\"", "C:\\Windows\\System32"},
        std::pair{"\"C:\\\\Users\\\\Alice\\\\Documents\\\\file.txt\"", "C:\\Users\\Alice\\Documents\\file.txt"},

        // Programming/code-like strings
        std::pair{"\"int main() { return 0; }\"", "int main() { return 0; }"},
        std::pair{"\"std::string\"", "std::string"},
        std::pair{"\"hello == world\"", "hello == world"},
        std::pair{"\"if (x > 10)\"", "if (x > 10)"},
        std::pair{"\"a && b || c\"", "a && b || c"},

        // Empty and repeated content
        std::pair{"\"aaaaaa\"", "aaaaaa"},
        std::pair{"\"111111\"", "111111"},
        std::pair{"\"!!!!!!\"", "!!!!!!"},
        std::pair{"\"........\"", "........"},
        std::pair{"\"abababab\"", "abababab"},

        // Long-ish strings
        std::pair{"\"The quick brown fox jumps over the lazy dog.\"", "The quick brown fox jumps over the lazy dog."},
        std::pair{"\"ABCDEFGHIJKLMNOPQRSTUVWXYZ\"", "ABCDEFGHIJKLMNOPQRSTUVWXYZ"},
        std::pair{"\"abcdefghijklmnopqrstuvwxyz\"", "abcdefghijklmnopqrstuvwxyz"},
        std::pair{"\"0123456789\"", "0123456789"},
        std::pair{"\"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789\"", "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"},

        // Mixed everything
        std::pair{"\"Hello, \\\"World\\\"!\\nHow\\tare you?\"", "Hello, \"World\"!\nHow\tare you?"},
        std::pair{"\"C:\\\\Users\\\\Alice\\\\file.txt\"", "C:\\Users\\Alice\\file.txt"},
        std::pair{"\"Price: $10.50 (50% off!)\"", "Price: $10.50 (50% off!)"},
        std::pair{"\"JSON: {\\\"name\\\":\\\"Alice\\\",\\\"age\\\":30}\"", "JSON: {\"name\":\"Alice\",\"age\":30}"},
        std::pair{"\"Unicode: \\u00E9 \\u4E2D \\u03A9 \\uD83D\\uDE00\"", "Unicode: é 中 Ω 😀"}
    )
);

class InvalidStringTest : public ::testing::TestWithParam<std::string> {};
TEST_P(InvalidStringTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidStringTests,
    InvalidStringTest,
    testing::Values(
        "\\\"",
        "\\\"Hello",
        "Hello\\\"",
        "\\\"Hello\\\"world\\\"",
        "\\\"Hello\\\" \\\"World\\\"",
        "\\\"Hello\\\"World",
        "\\\"Hello\\\\",
        "\\\"Hello\\\\q\\\"",
        "\\\"Hello\\\\a\\\"",
        "\\\"Hello\\\\v\\\"",
        "\\\"Hello\\\\0\\\"",
        "\\\"Hello\\\\x20\\\"",
        "\\\"Hello\\\\e\\\"",
        "\\\"Hello\\\\c\\\"",
        "\\\"Hello\\\\z\\\"",
        "\\\"Hello\\\\m\\\"",
        "\\\"Hello\\\\k\\\"",
        "\\\"Hello\\\\1\\\"",
        "\\\"Hello\\\\2\\\"",
        "\\\"Hello\\\\3\\\"",
        "\\\"Hello\\\\4\\\"",
        "\\\"Hello\\\\5\\\"",
        "\\\"Hello\\\\6\\\"",
        "\\\"Hello\\\\7\\\"",
        "\\\"Hello\\\\8\\\"",
        "\\\"Hello\\\\9\\\"",
        "\\\"Hello\\\\ \\\"",
        "\\\"Hello\\\\:\\\"",
        "\\\"Hello\\\\;\\\"",
        "\\\"Hello\\\\,\\\"",
        "\\\"Hello\\\\.\\\"",
        "\\\"Hello\\\\!\\\"",
        "\\\"Hello\\\\@\\\"",
        "\\\"Hello\\\\#\\\"",
        "\\\"Hello\\\\$\\\"",
        "\\\"Hello\\\\%\\\"",
        "\\\"Hello\\\\^\\\"",
        "\\\"Hello\\\\&\\\"",
        "\\\"Hello\\\\*\\\"",
        "\\\"Hello\\\\(\\\"",
        "\\\"Hello\\\\)\\\"",
        "\\\"Hello\\\\[\\\"",
        "\\\"Hello\\\\]\\\"",
        "\\\"Hello\\\\{\\\"",
        "\\\"Hello\\\\}\\\"",
        "\\\"Hello\\\\=\\\"",
        "\\\"Hello\\\\+\\\"",
        "\\\"Hello\\\\-\\\"",
        "\\\"Hello\\\\_\\\"",
        "\\\"Hello\\\\~\\\"",
        "\\\"Hello\\\\`\\\"",
        "\\\"Hello\\\\'\\\"",
        "\\\"Hello\\\\?\\\"",
        "\\\"Hello\\\\|\\\"",
        "\\\"Hello\\\\<\\\"",
        "\\\"Hello\\\\>\\\"",
        "\\\"Hello\\\\/\\\"",
        "\\\"Hello\\\\nWorld\\\"",
        "\\\"Hello\\\\rWorld\\\"",
        "\\\"Hello\\\\tWorld\\\"",
        "\\\"Hello\\\\bWorld\\\"",
        "\\\"Hello\\\\fWorld\\\"",
        "\\\"Hello\\\\u\\\"",
        "\\\"Hello\\\\u0\\\"",
        "\\\"Hello\\\\u00\\\"",
        "\\\"Hello\\\\u000\\\"",
        "\\\"Hello\\\\u00000\\\"",
        "\\\"Hello\\\\u123\\\"",
        "\\\"Hello\\\\u12345\\\"",
        "\\\"Hello\\\\u123G\\\"",
        "\\\"Hello\\\\u12G4\\\"",
        "\\\"Hello\\\\u1G34\\\"",
        "\\\"Hello\\\\uG234\\\"",
        "\\\"Hello\\\\uZZZZ\\\"",
        "\\\"Hello\\\\uGGGG\\\"",
        "\\\"Hello\\\\x00\\\"",
        "\\\"Hello\\\\x20\\\"",
        "\\\"Hello\\\\xFF\\\"",
        "\\\"Hello\\\\U0001F600\\\"",
        "\\\"Hello\\\\N{A}\\\"",
        "\\\"Hello\\\\u{20}\\\"",
        "\\\"Hello\\\\u{1F600}\\\"",
        "\\\"Hello\\\\u{}\\\"",
        "\\\"Hello\\\\u{ZZZZ}\\\"",
        "\\\"Hello\\\\u12{34}\\\"",
        "\\\"Hello\\\\u12 34\\\"",
        "\\\"Hello\\\\u12\\\\34\\\"",
        "\\\"Hello\\\\u1234\\\\u\\\"",
        "\\\"Hello\\\\u1234\\\\u1\\\"",
        "\\\"Hello\\\\u1234\\\\u12\\\"",
        "\\\"Hello\\\\u1234\\\\u123\\\"",
        "\\\"Hello\\\\u1234\\\\u12345\\\"",
        "\\\"Hello\\\\u1234\\\\uZZZZ\\\"",
        "\\\"Hello\\\\uD800\\\"",
        "\\\"Hello\\\\uD801\\\"",
        "\\\"Hello\\\\uDFFF\\\"",
        "\\\"Hello\\\\uDE00\\\"",
        "\\\"Hello\\\\uDEAD\\\"",
        "\\\"Hello\\\\uD800\\\\uD800\\\"",
        "\\\"Hello\\\\uDFFF\\\\uDFFF\\\"",
        "\\\"Hello\\\\uDE00\\\\uDE00\\\"",
        "\\\"Hello\\\\uDC00\\\\uD800\\\"",
        "\\\"Hello\\\\uDC00\\\\uDC00\\\"",
        "\\\"Hello\\\\uD800x\\\"",
        "\\\"Hello\\\\uD800\\\\u1234\\\"",
        "\\\"Hello\\\\u1234\\\\uD800\\\"",
        "\\\"Hello\\\\uD800\\\\uDFFF\\\"",
        "\\\"Hello\\\\uDFFF\\\\uD800\\\"",
        "\\\"Hello\\\\uD800\\\\uDE00x\\\"",
        "\\\"Hello\\\\world\\\"",
        "\\\"Hello\\\\test\\\"",
        "\\\"Hello\\\\path\\\"",
        "\\\"Hello\\\\user\\\"",
        "\\\"Hello\\\\name\\\"",
        "\\\"Hello\\\\value\\\"",
        "\\\"Hello\\\\qwerty\\\"",
        "\\\"Hello\\\\xyz\\\"",
        "\\\"C:\\\\Users\\\\Test\\\"",
        "\\\"C:\\\\Windows\\\\System32\\\"",
        "\\\"C:\\\\new\\\\test\\\"",
        "\\\"C:\\\\temp\\\\file.txt\\\"",
        "\\\"/home\\\\user\\\"",
        "\\\"foo\\\\bar\\\"",
        "\\\"foo\\\\baz\\\"",
        "\\\"foo\\\\qux\\\"",
        "\\\"foo\\\\test\\\"",
        "\\\"foo\\\\value\\\"",
        "\\\"foo\\\\123\\\"",
        "\\\"foo\\\\x20\\\"",
        "\\\"foo\\\\u12\\\"",
        "\\\"foo\\\\u123\\\"",
        "\\\"foo\\\\u12345\\\"",
        "\\\"foo\\\\uZZZZ\\\"",
        "\\\"foo\\\\U0001F600\\\"",
        "\\\"foo\\\\N{A}\\\"",
        "\\\"foo\\\\0\\\"",
        "\\\"foo\\\\a\\\"",
        "\\\"foo\\\\v\\\"",
        "\\\"foo\\\\e\\\"",
        "\\\"foo\\\\c\\\"",
        "\\\"foo\\\\q\\\"",
        "\\\"foo\\\\z\\\"",
        "\\\"foo\\\\k\\\"",
        "\\\"foo\\\\:\\\"",
        "\\\"foo\\\\;\\\"",
        "\\\"foo\\\\,\\\"",
        "\\\"foo\\\\.\\\"",
        "\\\"foo\\\\!\\\"",
        "\\\"foo\\\\@\\\"",
        "\\\"foo\\\\#\\\"",
        "\\\"foo\\\\$\\\"",
        "\\\"foo\\\\%\\\"",
        "\\\"foo\\\\^\\\"",
        "\\\"foo\\\\&\\\"",
        "\\\"foo\\\\*\\\"",
        "\\\"foo\\\\(\\\"",
        "\\\"foo\\\\)\\\"",
        "\\\"foo\\\\[\\\"",
        "\\\"foo\\\\]\\\"",
        "\\\"foo\\\\{\\\"",
        "\\\"foo\\\\}\\\"",
        "\\\"foo\\\\=\\\"",
        "\\\"foo\\\\+\\\"",
        "\\\"foo\\\\-\\\"",
        "\\\"foo\\\\_\\\"",
        "\\\"foo\\\\~\\\"",
        "\\\"foo\\\\`\\\"",
        "\\\"foo\\\\'\\\"",
        "\\\"foo\\\\?\\\"",
        "\\\"foo\\\\|\\\"",
        "\\\"foo\\\\<\\\"",
        "\\\"foo\\\\>\\\"",
        "\\\"foo\\\\\\\\\\\\\\\"",
        "\\\"foo\\\\\\\"bar\\\"",
        "\\\"foo\\\"bar\\\"",
        "\\\"foo\\\"bar",
        "\\\"foo\\\" \\\"bar\\\"",
        "\\\"foo\\\"\\\"bar\\\"",
        "\\\"foo\\\\\\\"bar\\\"baz\\\"",
        "\\\"foo\\\\\\\"",
        "\\\"\\\\\\\"foo\\\"",
        "\\\"foo\\\\\\\"bar",
        "\\\"foo\\\\\\\"bar\\\"baz",
        "\\\"foo\\\\\\\"bar\\\"baz\\\"",
        "\\\"foo\\\\nbar\\\"",
        "\\\"foo\\\\rbar\\\"",
        "\\\"foo\\\\tbar\\\"",
        "\\\"foo\\\\bbar\\\"",
        "\\\"foo\\\\fbar\\\"",
        "\\\"foo\\\\u\\\"",
        "\\\"foo\\\\x\\\"",
        "\\\"foo\\\\U\\\"",
        "\\\"foo\\\\N\\\"",
        "\\\"foo\\\\u1\\\"",
        "\\\"foo\\\\u12\\\"",
        "\\\"foo\\\\u123\\\"",
        "\\\"foo\\\\u12345\\\"",
        "\\\"foo\\\\u123G\\\"",
        "\\\"foo\\\\u12G4\\\"",
        "\\\"foo\\\\uG234\\\"",
        "\\\"foo\\\\uZZZZ\\\"",
        "\\\"foo\\\\x1\\\"",
        "\\\"foo\\\\x12\\\"",
        "\\\"foo\\\\x123\\\"",
        "\\\"foo\\\\x1234\\\"",
        "\\\"foo\\\\U1\\\"",
        "\\\"foo\\\\U12\\\"",
        "\\\"foo\\\\U123\\\"",
        "\\\"foo\\\\U1234\\\"",
        "\\\"foo\\\\U12345\\\"",
        "\\\"foo\\\\U123456\\\"",
        "\\\"foo\\\\U1234567\\\"",
        "\\\"foo\\\\U123456789\\\"",
        "\\\"foo\\\\u{1}\\\"",
        "\\\"foo\\\\u{12}\\\"",
        "\\\"foo\\\\u{123}\\\"",
        "\\\"foo\\\\u{1234}\\\"",
        "\\\"foo\\\\u{ZZZZ}\\\"",
        "\\\"foo\\\\u{}\\\"",
        "\\\"foo\\\\u{1F600}\\\"",
        "\\\"foo\\\\u12{34}\\\"",
        "\\\"foo\\\\u12 34\\\"",
        "\\\"foo\\\\u12\\\\34\\\"",
        "\\\"foo\\\\\\\\nbar\\\"",
        "\\\"foo\\\\\\\\rbar\\\"",
        "\\\"foo\\\\\\\\tbar\\\"",
        "\\\"foo\\\\\\\\bbar\\\"",
        "\\\"foo\\\\\\\\fbar\\\"",
        "\\\"foo\\\\\\\\u1234\\\""
    )
);

class BoolTest : public ::testing::TestWithParam<std::string> {};
TEST_P(BoolTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Boolean;
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    BoolTests,
    BoolTest,
    ::testing::Values(
        "true",
        "false"
    )
);

class InvalidBoolTest : public ::testing::TestWithParam<std::string> {};
TEST_P(InvalidBoolTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidBoolTests,
    InvalidBoolTest,
    ::testing::Values(
        "truet",
        "falsee",
        "truetrue",
        "true true",
        "false false",
        "tru",
        "fal"
    )
);

class ArrayTest : public ::testing::TestWithParam<std::string> {};
TEST_P(ArrayTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Array;
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    ArrayTests,
    ArrayTest,
    ::testing::Values(
        "[]",

        "[null]",
        "[true]",
        "[false]",
        "[123]",
        "[0]",
        "[-1]",
        "[1.5]",
        "[1e10]",
        "[\"Hello\"]",

        "[1, 2, 3]",
        "[0, 1, 2, 3, 4, 5]",
        "[-1, -2, -3]",
        "[1.5, 2.5, 3.5]",
        "[1e1, 2e2, 3e3]",

        "[true, false]",
        "[true, false, true]",
        "[null, null]",
        "[\"Hello\", \"World\"]",

        "[\"\", \"a\", \"abc\"]",
        "[\"Hello\\nWorld\"]",
        "[\"Hello\\tWorld\"]",
        "[\"Hello\\\"World\"]",
        "[\"Hello\\\\World\"]",
        "[\"café\", \"日本語\", \"😀\"]",

        "[1, \"Hello\"]",
        "[\"Hello\", 123]",
        "[true, \"Hello\", 123]",
        "[null, true, false, 123, \"Hello\"]",

        "[[], []]",
        "[[1, 2, 3]]",
        "[[1], [2], [3]]",
        "[[1, 2], [3, 4]]",
        "[[\"Hello\", \"World\"]]",

        "[[[]]]",
        "[[[1]]]",
        "[[[1, 2], [3, 4]]]",

        "[1, [2, 3], 4]",
        "[[1], 2, [3, 4]]",
        "[true, [false, null], \"Hello\"]",

        "[ {\"a\": 1} ]",
        "[{\"name\": \"John\"}]",
        "[{\"name\": \"John\", \"age\": 30}]",
        "[{\"a\": 1}, {\"b\": 2}]",
        "[1, {\"a\": 2}, [3, 4], true, null]",

        "[ 1 ]",
        "[  1  ]",
        "[\n1\n]",
        "[\t1\t]",
        "[ \n\t 1 , \n\t 2 \n ]",

        "[ 1, 2, 3 ]",
        "[  \"Hello\",  123,  true,  null  ]",
        "[\n  \"Hello\",\n  123,\n  true,\n  null\n]",

        "[0.0]",
        "[-0]",
        "[-0.0]",
        "[10.0]",
        "[0.123]",
        "[123.456789]",
        "[1e0]",
        "[1E0]",
        "[1e+10]",
        "[1e-10]",
        "[-1e10]",
        "[-1.5e-10]",

        "[1000000000]",
        "[0.000000001]",
        "[1.234567890123456789]",

        "[\"true\", \"false\", \"null\"]",
        "[\"123\", \"1.5\", \"1e10\"]",
        "[\"[1,2,3]\"]",
        "[\"{\\\"key\\\":\\\"value\\\"}\"]",

        "[\"\\\"\", \"\\\\\", \"\\/\", \"\\b\", \"\\f\", \"\\n\", \"\\r\", \"\\t\"]",

        "[\"\\u0000\"]",
        "[\"\\u0020\"]",
        "[\"\\u0041\"]",
        "[\"\\u00E9\"]",
        "[\"\\u03A9\"]",
        "[\"\\u4E2D\"]",
        "[\"\\uD83D\\uDE00\"]",

        "[{}, []]",
        "[{}, {}, {}]",
        "[{\"a\": []}]",
        "[{\"a\": [1, 2, 3]}]",
        "[{\"a\": {\"b\": {\"c\": 123}}}]",

        "[{\"name\": \"Alice\", \"age\": 30, \"active\": true}]",
        "[{\"id\": 1, \"tags\": [\"a\", \"b\", \"c\"], \"value\": null}]",

        "[[[[[1]]]]]",
        "[[[[[\"deep\"]]]]]",

        "[1, [2, [3, [4, [5]]]]]",
        "[{\"a\": [{\"b\": [{\"c\": [1, 2, 3]}]}]}]"
    )
);

class InvalidArrayTest : public ::testing::TestWithParam<std::string> {};
TEST_P(InvalidArrayTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidArrayTests,
    InvalidArrayTest,
    ::testing::Values(
        "[",
        "]",
        "[1",
        "1]",
        "[1,",
        ",1]",
        "[,1]",
        "[1,,2]",
        "[1,2,]",
        "[,]",
        "[,1,2]",
        "[1,2,3,]",
        "[1 2]",
        "[1 2,3]",
        "[1,2 3]",
        "[1;2]",
        "[1:2]",
        "[1|2]",
        "[1&2]",
        "[1+2]",
        "[1-2]",
        "[1*2]",
        "[1/2]",

        "[null true]",
        "[true false]",
        "[null null]",
        "[true true]",
        "[false false]",
        "[1 2]",
        "[1 2 3]",
        "[\"a\" \"b\"]",
        "[true false null]",
        "[true, false null]",
        "[null, true false]",
        "[1, \"a\" true]",
        "[\"a\", 1 true]",
        "[true, false, null 1]",
        "[1, 2 \"a\"]",

        "[,1]",
        "[1,]",
        "[1,,2]",
        "[1,,,2]",
        "[,1,]",
        "[,,1]",
        "[1,,]",
        "[,,]",
        "[, ,]",
        "[1, ,2]",
        "[1, ,]",
        "[, ,1]",
        "[1, ,2,]",
        "[1,2,,3]",

        "[01]",
        "[00]",
        "[000]",
        "[-01]",
        "[-00]",
        "[+1]",
        "[+0]",
        "[++1]",
        "[--1]",
        "[+-1]",
        "[-+1]",
        "[-]",
        "[+]",
        "[.1]",
        "[-.1]",
        "[+.1]",
        "[1.]",
        "[-1.]",
        "[1..2]",
        "[1.2.3]",
        "[1e]",
        "[1E]",
        "[1e+]",
        "[1e-]",
        "[1E+]",
        "[1E-]",
        "[1e2e3]",
        "[1E2E3]",
        "[1.e1]",
        "[1.E1]",
        "[0x10]",
        "[0X10]",
        "[0b10]",
        "[0B10]",
        "[0o10]",
        "[0O10]",
        "[1_000]",
        "[1,000]",

        "[NaN]",
        "[-NaN]",
        "[+NaN]",
        "[Infinity]",
        "[-Infinity]",
        "[+Infinity]",
        "[undefined]",
        "[UNDEFINED]",
        "[True]",
        "[False]",
        "[NULL]",
        "[Inf]",
        "[-Inf]",

        "[\"hello\" \"world\"]",
        "[\"hello\"world\"]",
        "[\"hello\"\"world\"]",
        "[\"hello\" \"world\" \"test\"]",
        "[\"hello\", \"world\",]",
        "[\"hello\",, \"world\"]",
        "[\"hello\", , \"world\"]",
        "[,\"hello\"]",
        "[\"hello\",]",
        "[\"hello\",,\"world\"]",

        "[\"hello]",
        "[hello\"]",
        "[\"hello",
        "[\"hello\\",
        "[\"hello\\q\"]",
        "[\"hello\\a\"]",
        "[\"hello\\v\"]",
        "[\"hello\\0\"]",
        "[\"hello\\x20\"]",
        "[\"hello\\x00\"]",
        "[\"hello\\e\"]",
        "[\"hello\\c\"]",
        "[\"hello\\z\"]",
        "[\"hello\\m\"]",
        "[\"hello\\k\"]",
        "[\"hello\\1\"]",
        "[\"hello\\2\"]",
        "[\"hello\\8\"]",
        "[\"hello\\9\"]",
        "[\"hello\\ \"]",
        "[\"hello\\:\"]",
        "[\"hello\\;\"]",
        "[\"hello\\,\"]",
        "[\"hello\\.\"]",
        "[\"hello\\!\"]",
        "[\"hello\\@\ً\"]",
        "[\"hello\\#\"]",
        "[\"hello\\$\"]",
        "[\"hello\\%\"]",
        "[\"hello\\^\"]",
        "[\"hello\\&\"]",
        "[\"hello\\*\"]",
        "[\"hello\\(\"]",
        "[\"hello\\)\"]",
        "[\"hello\\[\"]",
        "[\"hello\\]\"]",
        "[\"hello\\{\"]",
        "[\"hello\\}\"]",
        "[\"hello\\=\"]",
        "[\"hello\\+\"]",
        "[\"hello\\-\"]",
        "[\"hello\\_\"]",
        "[\"hello\\~\"]",
        "[\"hello\\`\"]",
        "[\"hello\\'\"]",
        "[\"hello\\?\"]",
        "[\"hello\\|\"]",
        "[\"hello\\<\"]",
        "[\"hello\\>\"]",

        "[\"hello\\u\"]",
        "[\"hello\\u0\"]",
        "[\"hello\\u00\"]",
        "[\"hello\\u000\"]",
        "[\"hello\\u123\"]",
        "[\"hello\\u123G\"]",
        "[\"hello\\u12G4\"]",
        "[\"hello\\u1G34\"]",
        "[\"hello\\uG234\"]",
        "[\"hello\\uZZZZ\"]",
        "[\"hello\\uGGGG\"]",
        "[\"hello\\U0001F600\"]",
        "[\"hello\\x00\"]",
        "[\"hello\\x20\"]",
        "[\"hello\\xFF\"]",
        "[\"hello\\N{A}\"]",
        "[\"hello\\u{20}\"]",
        "[\"hello\\u{1F600}\"]",
        "[\"hello\\u{}\"]",
        "[\"hello\\u{ZZZZ}\"]",
        "[\"hello\\u12{34}\"]",

        "[\"hello\u0000world\"]",
        "[\"hello\u0001world\"]",
        "[\"hello\u0002world\"]",
        "[\"hello\u0003world\"]",
        "[\"hello\u0004world\"]",
        "[\"hello\u0005world\"]",
        "[\"hello\u0006world\"]",
        "[\"hello\u0007world\"]",
        "[\"hello\u000Bworld\"]",
        "[\"hello\u000Cworld\"]",
        "[\"hello\u000Eworld\"]",
        "[\"hello\u000Fworld\"]",

        "[[]",
        "[[]]]",
        "[[1,2]",
        "[[1,2]]]",
        "[[[1]]",
        "[[[1]]]]",
        "[[[[1]]]",
        "[[[[1]]]]]",
        "[[,]]",
        "[[1,]]",
        "[[,1]]",
        "[[1,,2]]",
        "[[1 2]]",
        "[[1],[2] [3]]",
        "[[1],[2],]",
        "[[1,2] [3,4]]",
        "[[1,2], [3,4],]",
        "[1,[2,3] [4,5]]",
        "[1 [2,3]]",
        "[[1,2],, [3,4]]",
        "[[],]",
        "[[],,[]]",
        "[[,],[]]",
        "[[],[]",
        "[[],[]]]",
        "[1, [2, [3, [4]]]",

        "[{]",
        "[}]",
        "[{,}]",
        "[{},]",
        "[{},{}",
        "[{},{}]]",
        "[{},,{}]",
        "[{\"a\":1},]",
        "[{\"a\":1},,{}]",
        "[{\"a\":1} {\"b\":2}]",
        "[{\"a\":1}, {\"b\":2} {\"c\":3}]",
        "[{\"a\":}]",
        "[{\"a\",1}]",
        "[{\"a\":1,}]",
        "[{\"a\":1}, {\"b\":}]",
        "[{\"a\":1}, {\"b\":2,}]",
        "[{\"a\":1}, }]",
        "[{,\"a\":1}]",
        "[{\"a\":1,,\"b\":2}]",
        "[{\"a\":1 \"b\":2}]",
        "[{\"a\":1;\"b\":2}]",
        "[{\"a\":1:\"b\":2}]",

        "[1,{\"a\":1} {\"b\":2}]",
        "[1,{\"a\":1},]",
        "[true,{\"a\":1},]",
        "[null,{\"a\":1},]",
        "[{},[]",
        "[{\"a\":[]},]",
        "[{\"a\":{}} ,]",
        "[{\"a\":[1,2,]},]",
        "[{\"a\":[,1]}]",
        "[{\"a\":[1,]}]",
        "[{\"a\":[1,,2]}]",

        "[\n,\n]",
        "[\t,\t]",
        "[\r,\r]",
        "[1\n2]",
        "[1\t2]",
        "[1\r2]",
        "[1,\n,2]",
        "[1,\t,2]",
        "[1,\r,2]",
        "[1,\n]",
        "[\n1,\n]",
        "[\t1,\t]",
        "[\r1,\r]",
        "[ 1 2 ]",
        "[ 1 , , 2 ]",
        "[ 1 , 2 , ]",
        "[ 1 ; 2 ]",

        "[\"a\" + \"b\"]",
        "[\"a\" - \"b\"]",
        "[\"a\" * \"b\"]",
        "[\"a\" / \"b\"]",
        "[1 == 1]",
        "[true == false]",
        "[true && false]",
        "[true || false]",
        "[null == null]",

        "[1,2,3",
        "[1,2,3]]",
        "[[1,2,3]",
        "[[1,2,3]]]",
        "[[[1,2,3]]]]",
        "[[]]]",
        "[[[]]]]",
        "[[[[1]]]]]",
        "[[[[1]]]",
        "[1,2,3,",
        "[1,2,3,,]",
        "[1,2,3,,,]",
        "[1,,2,3]",
        "[1,,,2,3]",
        "[,,1,2,3]",
        "[1,2,3, ]",
        "[1,2,3,\n]",
        "[1,2,3,\t]",
        "[1,2,3,\r]"
    )
);

class ObjectTest : public ::testing::TestWithParam<std::string> {};
TEST_P(ObjectTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Object;
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    ObjectTests,
    ObjectTest,
    ::testing::Values(
        "{}",
        "{\"a\":1}",
        "{\"a\":0}",
        "{\"a\":-1}",
        "{\"a\":1.5}",
        "{\"a\":true}",
        "{\"a\":false}",
        "{\"a\":null}",
        "{\"a\":\"Hello\"}",
        "{\"a\":[]}",
        "{\"a\":{}}",

        "{\"name\":\"John\"}",
        "{\"age\":30}",
        "{\"active\":true}",
        "{\"value\":null}",
        "{\"message\":\"Hello, World!\"}",

        "{\"a\":1,\"b\":2}",
        "{\"a\":1,\"b\":2,\"c\":3}",
        "{\"a\":\"hello\",\"b\":\"world\"}",
        "{\"a\":true,\"b\":false}",
        "{\"a\":null,\"b\":null}",
        "{\"a\":1,\"b\":\"two\",\"c\":true,\"d\":null}",

        "{\"string\":\"Hello\",\"number\":123,\"boolean\":true,\"null\":null,\"array\":[],\"object\":{}}",

        "{\"first name\":\"John\"}",
        "{\"first-name\":\"John\"}",
        "{\"first_name\":\"John\"}",
        "{\"first.name\":\"John\"}",
        "{\"123\":\"value\"}",
        "{\"0\":\"zero\"}",
        "{\"true\":\"value\"}",
        "{\"false\":\"value\"}",
        "{\"null\":\"value\"}",
        "{\"\":\"empty key\"}",
        "{\" \":\"space key\"}",

        "{\"a b\":\"value\"}",
        "{\"a/b\":\"value\"}",
        "{\"a\\\\b\":\"value\"}",
        "{\"a\\\"b\":\"value\"}",
        "{\"a\\nb\":\"value\"}",
        "{\"a\\tb\":\"value\"}",

        "{\"nested\":{\"a\":1}}",
        "{\"nested\":{\"a\":1,\"b\":2}}",
        "{\"nested\":{\"inner\":{\"value\":true}}}",
        "{\"a\":{\"b\":{\"c\":{\"d\":1}}}}",

        "{\"array\":[1,2,3]}",
        "{\"array\":[]}",
        "{\"array\":[true,false,null]}",
        "{\"array\":[\"a\",\"b\",\"c\"]}",
        "{\"array\":[1,\"two\",true,null,[],{}]}",
        "{\"array\":[[1,2],[3,4]]}",
        "{\"array\":[{\"a\":1},{\"b\":2}]}",

        "{\"a\":[],\"b\":{}}",
        "{\"a\":{},\"b\":[]}",
        "{\"a\":[1,2,3],\"b\":{\"x\":true}}",

        "{\"a\":0,\"b\":-0,\"c\":0.0,\"d\":-0.0}",
        "{\"a\":123456789}",
        "{\"a\":-123456789}",
        "{\"a\":123.456}",
        "{\"a\":-123.456}",
        "{\"a\":0.123}",
        "{\"a\":123.0}",
        "{\"a\":1e0}",
        "{\"a\":1E0}",
        "{\"a\":1e10}",
        "{\"a\":1E10}",
        "{\"a\":1e+10}",
        "{\"a\":1E+10}",
        "{\"a\":1e-10}",
        "{\"a\":1E-10}",
        "{\"a\":-1e10}",
        "{\"a\":-1.5e-10}",

        "{\"zero\":0,\"negative\":-1,\"decimal\":3.14,\"exponent\":1e10}",

        "{\"quote\":\"\\\"\"}",
        "{\"backslash\":\"\\\\\"}",
        "{\"slash\":\"\\/\"}",
        "{\"backspace\":\"\\b\"}",
        "{\"formfeed\":\"\\f\"}",
        "{\"newline\":\"\\n\"}",
        "{\"carriage\":\"\\r\"}",
        "{\"tab\":\"\\t\"}",

        "{\"escaped\":\"\\\"Hello\\\"\"}",
        "{\"path\":\"C:\\\\Users\\\\Test\"}",
        "{\"multiline\":\"Hello\\nWorld\"}",
        "{\"tabs\":\"Hello\\tWorld\"}",

        "{\"unicode\":\"café\"}",
        "{\"unicode\":\"über\"}",
        "{\"unicode\":\"日本語\"}",
        "{\"unicode\":\"中文\"}",
        "{\"unicode\":\"한국어\"}",
        "{\"unicode\":\"Привет\"}",
        "{\"unicode\":\"مرحبا\"}",
        "{\"unicode\":\"😀\"}",

        "{\"unicode\":\"\\u0041\"}",
        "{\"unicode\":\"\\u00E9\"}",
        "{\"unicode\":\"\\u03A9\"}",
        "{\"unicode\":\"\\u4E2D\"}",
        "{\"unicode\":\"\\u6587\"}",
        "{\"unicode\":\"\\uD83D\\uDE00\"}",

        "{\"empty\":\"\",\"space\":\" \",\"spaces\":\"   \"}",

        "{\"true\":\"true\",\"false\":\"false\",\"null\":\"null\"}",
        "{\"number\":\"123\",\"decimal\":\"1.5\",\"exponent\":\"1e10\"}",

        "{\"json\":\"{\\\"key\\\":\\\"value\\\"}\"}",
        "{\"json\":\"[1,2,3]\"}",

        "{\"emptyObject\":{},\"emptyArray\":[]}",
        "{\"objects\":[{},{}]}",
        "{\"arrays\":[[],[]]}",
        "{\"mixed\":[{},[],null,true,false]}",

        "{\"users\":[{\"id\":1,\"name\":\"Alice\"},{\"id\":2,\"name\":\"Bob\"}]}",
        "{\"items\":[{\"name\":\"Apple\",\"price\":1.99},{\"name\":\"Orange\",\"price\":2.49}]}",

        "{\"person\":{\"name\":\"Alice\",\"age\":30,\"active\":true}}",
        "{\"person\":{\"name\":\"Alice\",\"address\":{\"city\":\"Berlin\",\"country\":\"Germany\"}}}",

        "{\"config\":{\"enabled\":true,\"options\":{\"timeout\":30,\"retries\":3}}}",

        "{\"data\":[1,{\"a\":2},[3,4],true,false,null,\"text\"]}",

        "{\"a\":{\"b\":[{\"c\":{\"d\":[1,2,3]}}]}}",

        "{\"a\":1,\"b\":2,\"c\":3,\"d\":4,\"e\":5,\"f\":6,\"g\":7,\"h\":8,\"i\":9,\"j\":10}",

        "{\"a\":\"AAAAAAAAAA\",\"b\":\"BBBBBBBBBB\",\"c\":\"CCCCCCCCCC\"}",

        "{\"https\":\"https://example.com\"}",
        "{\"email\":\"test@example.com\"}",
        "{\"path\":\"/usr/local/bin\"}",
        "{\"version\":\"1.2.3\"}",

        "{\"special\":\"!@#$%^&*()_+-=[]{};':,.<>/?\"}",

        "{\"key with spaces\":\"value with spaces\"}",
        "{\"key\\nwith\\nnewlines\":\"value\"}",
        "{\"key\\twith\\ttabs\":\"value\"}",

        "{\"a\":{\"b\":{\"c\":{\"d\":{\"e\":{\"f\":null}}}}}}",

        "{\"a\":[{\"b\":[{\"c\":[{\"d\":1}]}]}]}",

        "{\"level1\":{\"level2\":{\"level3\":{\"level4\":{\"level5\":{\"value\":\"deep\"}}}}}}",

        "{\"array\":[[[]]]}",
        "{\"object\":{\"array\":[[[]]]}}",

        "{\"all\":null,\"types\":[null,true,false,0,-1,1.5,\"text\",[],{}]}",

        "{\"name\":\"Alice\",\"age\":30,\"height\":1.75,\"active\":true,\"address\":{\"city\":\"Berlin\"},\"tags\":[\"one\",\"two\"],\"metadata\":null}",

        "{\n  \"name\": \"Alice\",\n  \"age\": 30\n}",

        "{\t\"name\"\t:\t\"Alice\"\t}",

        "{ \n\t\"a\" : 1,\n\t\"b\" : [true, false],\n\t\"c\" : {\"nested\": null}\n }"
    )
);

class InvalidObjectTest : public ::testing::TestWithParam<std::string> {};
TEST_P(InvalidObjectTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidObjectTests,
    InvalidObjectTest,
    ::testing::Values(
        "{",
        "}",
        "{\"a\":1",
        "\"a\":1}",
        "{\"a\"}",
        "{1:1}",
        "{true:1}",
        "{null:1}",
        "{[]:1}",
        "{{}:1}",
        "{:1}",
        "{\"a\":}",
        "{\"a\":1,}",
        "{\"a\":1,,\"b\":2}",
        "{,\"a\":1}",
        "{\"a\":1,}",
        "{\"a\":1 \"b\":2}",
        "{\"a\":1;\"b\":2}",
        "{\"a\":1:\"b\":2}",
        "{\"a\" \"b\"}",
        "{\"a\",1}",
        "{\"a\", \"b\"}",
        "{\"a\"=1}",
        "{\"a\"=>1}",
        "{\"a\"->1}",
        "{\"a\"+1}",
        "{\"a\"-1}",
        "{\"a\"*1}",
        "{\"a\"/1}",
        "{\"a\"&&true}",
        "{\"a\"||false}",
        "{\"a\"==1}",
        "{\"a\"!=1}",

        "{a:1}",
        "{a:\"value\"}",
        "{a:1}",
        "{hello:\"world\"}",
        "{name:\"John\"}",
        "{first-name:\"John\"}",
        "{123:\"value\"}",
        "{true:\"value\"}",
        "{false:\"value\"}",
        "{null:\"value\"}",

        "{\"a\":1,\"b\":2",
        "{\"a\":1,\"b\":2}}",
        "{{\"a\":1}}",
        "{{\"a\":1}",
        "{\"a\":1}}",

        "{\"a\":1,\"b\":}",
        "{\"a\":1,\"b\":}",
        "{\"a\":1,\"b\"}",
        "{\"a\":1,\"b\" \"c\":2}",
        "{\"a\":1,,}",
        "{,\"a\":1,}",
        "{,,}",
        "{,,\"a\":1}",
        "{\"a\":1,,}",
        "{\"a\":1,,,\"b\":2}",

        "{\"a\":01}",
        "{\"a\":00}",
        "{\"a\":-01}",
        "{\"a\":-00}",
        "{\"a\":+1}",
        "{\"a\":+0}",
        "{\"a\":.1}",
        "{\"a\":-.1}",
        "{\"a\":+.1}",
        "{\"a\":1.}",
        "{\"a\":-1.}",
        "{\"a\":1..2}",
        "{\"a\":1.2.3}",
        "{\"a\":1e}",
        "{\"a\":1E}",
        "{\"a\":1e+}",
        "{\"a\":1e-}",
        "{\"a\":1E+}",
        "{\"a\":1E-}",
        "{\"a\":1e2e3}",
        "{\"a\":1E2E3}",
        "{\"a\":1.e1}",
        "{\"a\":1.E1}",
        "{\"a\":0x10}",
        "{\"a\":0X10}",
        "{\"a\":0b10}",
        "{\"a\":0B10}",
        "{\"a\":0o10}",
        "{\"a\":0O10}",
        "{\"a\":1_000}",
        "{\"a\":1,000}",
        "{\"a\":NaN}",
        "{\"a\":Infinity}",
        "{\"a\":-Infinity}",
        "{\"a\":+Infinity}",
        "{\"a\":undefined}",
        "{\"a\":True}",
        "{\"a\":False}",
        "{\"a\":NULL}",

        "{\"a\" 1}",
        "{\"a\": 1 \"b\": 2}",
        "{\"a\":1 \"b\":2}",
        "{\"a\":1\n\"b\":2}",
        "{\"a\":1\t\"b\":2}",
        "{\"a\":1\r\"b\":2}",

        "{\"a\":\"hello}",
        "{\"a\":hello\"}",
        "{\"a\":\"hello}",
        "{\"a\":\"hello\"",
        "{\"a\":\"hello\"\"}",
        "{\"a\":\"hello\"world\"}",
        "{\"a\":\"hello\" \"world\"}",
        "{\"a\":\"hello\"world}",
        "{\"a\":\"hello\\\"}",
        "{\"a\":\"hello\\q\"}",
        "{\"a\":\"hello\\a\"}",
        "{\"a\":\"hello\\v\"}",
        "{\"a\":\"hello\\0\"}",
        "{\"a\":\"hello\\x20\"}",
        "{\"a\":\"hello\\x00\"}",
        "{\"a\":\"hello\\e\"}",
        "{\"a\":\"hello\\c\"}",
        "{\"a\":\"hello\\z\"}",
        "{\"a\":\"hello\\m\"}",
        "{\"a\":\"hello\\k\"}",
        "{\"a\":\"hello\\1\"}",
        "{\"a\":\"hello\\8\"}",
        "{\"a\":\"hello\\9\"}",

        "{\"a\":\"hello\\u\"}",
        "{\"a\":\"hello\\u0\"}",
        "{\"a\":\"hello\\u00\"}",
        "{\"a\":\"hello\\u000\"}",
        "{\"a\":\"hello\\u123\"}",
        "{\"a\":\"hello\\u123G\"}",
        "{\"a\":\"hello\\u12G4\"}",
        "{\"a\":\"hello\\u1G34\"}",
        "{\"a\":\"hello\\uG234\"}",
        "{\"a\":\"hello\\uZZZZ\"}",
        "{\"a\":\"hello\\xFF\"}",
        "{\"a\":\"hello\\U0001F600\"}",
        "{\"a\":\"hello\\N{A}\"}",
        "{\"a\":\"hello\\u{20}\"}",
        "{\"a\":\"hello\\u{1F600}\"}",
        "{\"a\":\"hello\\u{}\"}",
        "{\"a\":\"hello\\u{ZZZZ}\"}",
        "{\"a\":\"hello\\u12{34}\"}",

        "{\"a\":\"hello\nworld\"}",
        "{\"a\":\"hello\rworld\"}",
        "{\"a\":\"hello\tworld\"}",
        "{\"a\":\"hello\bworld\"}",
        "{\"a\":\"hello\fworld\"}",

        "{\"a\":01,\"b\":2}",
        "{\"a\":1,\"b\":02}",
        "{\"a\":-01,\"b\":2}",
        "{\"a\":1,\"b\":.5}",
        "{\"a\":1,\"b\":2.}",
        "{\"a\":1,\"b\":1e}",
        "{\"a\":1,\"b\":NaN}",

        "{\"a\":[]",
        "{\"a\":[1,2}",
        "{\"a\":[1,2]]}",
        "{\"a\":[1,2,]}",
        "{\"a\":[,1]}",
        "{\"a\":[1,]}",
        "{\"a\":[1,,2]}",
        "{\"a\":[1 2]}",
        "{\"a\":[1;2]}",
        "{\"a\":[1:2]}",
        "{\"a\":[01]}",
        "{\"a\":[+1]}",
        "{\"a\":[NaN]}",
        "{\"a\":[Infinity]}",

        "{\"a\":{",
        "{\"a\":}",
        "{\"a\":{}}}",
        "{\"a\":{\"b\":1}",
        "{\"a\":{\"b\":1}}}",
        "{\"a\":{\"b\":}}",
        "{\"a\":{\"b\":1,}}",
        "{\"a\":{\"b\":1,,\"c\":2}}",
        "{\"a\":{\"b\":1 \"c\":2}}",
        "{\"a\":{b:1}}",
        "{\"a\":{1:2}}",

        "{\"a\":[{\"b\":1},]}",
        "{\"a\":[{\"b\":1} {\"c\":2}]}",
        "{\"a\":[{\"b\":}]}",
        "{\"a\":[{\"b\":1,}]}",
        "{\"a\":[{\"b\":1,,}]}",
        "{\"a\":[,{}]}",
        "{\"a\":[{},,{}]}",

        "{\"a\":true false}",
        "{\"a\":null true}",
        "{\"a\":1 2}",
        "{\"a\":\"x\" \"y\"}",
        "{\"a\":true, false}",
        "{\"a\":null, true}",
        "{\"a\":1, 2}",
        "{\"a\":\"x\", \"y\"}",

        "{\"a\":1,\"a\":2}",
        "{\"a\":\"first\",\"a\":\"second\"}",
        "{\"a\":true,\"a\":false}",
        "{\"a\":null,\"a\":null}",
        "{\"a\":[],\"a\":{}}",

        "{\n\"a\":1,\n}",
        "{\n\"a\":1,\n,\"b\":2\n}",
        "{\n,\"a\":1\n}",
        "{\t\"a\":1,\t}",
        "{\r\"a\":1,\r}",
        "{ \"a\" : 1 , }",

        "{\"a\":1,\"b\":2,\"c\":}",
        "{\"a\":1,\"b\":2,\"c\"}",
        "{\"a\":1,\"b\"}",
        "{\"a\"}",
        "{\"a\":}",
        "{:}",
        "{::}",
        "{:::}",
        "{,,,}",
        "{,,,\"a\":1}",
        "{\"a\":1,,,}",
        "{\"a\":1,,,\"b\":2}",

        "{\"a\":1,\"b\":[1,2,3,]}",
        "{\"a\":1,\"b\":{\"c\":2,}}",
        "{\"a\":[[1,2,],3]}",
        "{\"a\":{\"b\":[,1,2]}}",
        "{\"a\":[{\"b\":{\"c\":}}]}",
        "{\"a\":{\"b\":{\"c\":1,}}}",

        "{\"a\":1} {\"b\":2}",
        "{\"a\":1}{\"b\":2}",
        "{\"a\":1}\n{\"b\":2}",
        "{\"a\":1],\"b\":2}",
        "{\"a\":[1,2},\"b\":3}",
        "{\"a\":{[1,2]},\"b\":3}",
        "{\"a\":(1),\"b\":2}",
        "{\"a\":<1>,\"b\":2}",

        "{\"a\":true && \"b\":false}",
        "{\"a\":1 + \"b\":2}",
        "{\"a\":1 - \"b\":2}",
        "{\"a\":1 / \"b\":2}",
        "{\"a\":1 * \"b\":2}",
        "{\"a\":1 == \"b\":2}",
        "{\"a\":null == \"b\":null}"
    )
);

class NullTest : public ::testing::TestWithParam<std::string> {};
TEST_P(NullTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Null;
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    NullTests,
    NullTest,
    ::testing::Values(
        "null"
    )
);

class InvalidNullTest : public ::testing::TestWithParam<std::string> {};
TEST_P(InvalidNullTest, ParsesCorrectly) {
    const auto& input = GetParam();

    JsonValue result = JsonParser::load(input);
    bool expected = result.type == JsonValue::JsonType::Error && !result.get<JsonError>().error.empty();
    EXPECT_EQ(expected, true);
}

INSTANTIATE_TEST_SUITE_P(
    InvalidNullTests,
    InvalidNullTest,
    ::testing::Values(
        "null null",
        "nul",
        "nuol",
        "null, null"

    )
);