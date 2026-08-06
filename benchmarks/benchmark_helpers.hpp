#pragma once

#include <benchmark/benchmark.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

namespace forward_list_bench {

inline constexpr std::int64_t min_size = 64;
inline constexpr std::int64_t max_size = 32 * 1024;
inline constexpr int range_multiplier = 8;

inline std::size_t problem_size(const benchmark::State& state) {
    return static_cast<std::size_t>(state.range(0));
}

inline std::vector<int> make_sequence(std::size_t count) {
    std::vector<int> values(count);
    std::iota(values.begin(), values.end(), 0);
    return values;
}

inline std::vector<int> make_shuffled_sequence(std::size_t count) {
    std::vector<int> values = make_sequence(count);
    std::mt19937 engine(0xC0FFEEu);
    std::shuffle(values.begin(), values.end(), engine);
    return values;
}

inline std::vector<int> make_adjacent_pairs(std::size_t count) {
    std::vector<int> values(count);
    for (std::size_t i = 0; i < count; ++i) {
        values[i] = static_cast<int>(i / 2);
    }
    return values;
}

inline void finish_linear_benchmark(benchmark::State& state, std::size_t count,
                                    std::int64_t passes = 1) {
    const auto iterations = static_cast<std::int64_t>(state.iterations());
    const auto items = static_cast<std::int64_t>(count);
    state.SetItemsProcessed(iterations * items * passes);
    state.SetComplexityN(static_cast<std::int64_t>(count));
}

} // namespace forward_list_bench
