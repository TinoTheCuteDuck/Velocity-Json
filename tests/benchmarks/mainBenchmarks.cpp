#include "json/jsonParser.hpp"
#include <benchmark/benchmark.h>

using namespace Velocity::Json;

static void BM_100KB(benchmark::State& state) {
    for (auto _ : state) {
        JsonValue value = JsonParser::load(std::filesystem::path("/home/Tino/Documents/Coding Projects/Velocity-Json/tests/benchmarks/100KB-Data.json"));
    }
}

static void BM_1MB(benchmark::State& state) {
    for (auto _ : state) {
        JsonValue value = JsonParser::load(std::filesystem::path("/home/Tino/Documents/Coding Projects/Velocity-Json/tests/benchmarks/1MB-Data.json"));
    }
}

static void BM_5MB(benchmark::State& state) {
    for (auto _ : state) {
        JsonValue value = JsonParser::load(std::filesystem::path("/home/Tino/Documents/Coding Projects/Velocity-Json/tests/benchmarks/5MB-Data.json"));
    }
}

static void BM_50MB(benchmark::State& state) {
    for (auto _ : state) {
        JsonValue value = JsonParser::load(std::filesystem::path("/home/Tino/Documents/Coding Projects/Velocity-Json/tests/benchmarks/50MB-Data.json"));
    }
}

static void BM_500MB(benchmark::State& state) {
    for (auto _ : state) {
        JsonValue value = JsonParser::load(std::filesystem::path("/home/Tino/Documents/Coding Projects/Velocity-Json/tests/benchmarks/500MB-Data.json"));
    }
}

BENCHMARK(BM_100KB);
BENCHMARK(BM_1MB);
BENCHMARK(BM_5MB);
BENCHMARK(BM_50MB);
BENCHMARK(BM_500MB);

BENCHMARK_MAIN();