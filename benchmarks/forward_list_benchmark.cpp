#include <benchmark/benchmark.h>

#include "benchmark_helpers.hpp"
#include "cppdsa/forward_list.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <forward_list>
#include <vector>

namespace {

using CppdsaIntList = cppdsa::forward_list<int>;
using StdIntList = std::forward_list<int>;

template <typename List> void BM_RangeConstruct(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);

    for (auto _ : state) {
        {
            List list(values.begin(), values.end());
            benchmark::DoNotOptimize(list.begin());
            benchmark::ClobberMemory();
            state.PauseTiming();
        }
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List> void BM_AssignRangeSameSize(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    const std::vector<int> initial_values(count, -1);
    List list(initial_values.begin(), initial_values.end());

    for (auto _ : state) {
        list.assign(values.begin(), values.end());
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List> void BM_Traverse(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    const List list(values.begin(), values.end());

    for (auto _ : state) {
        std::int64_t sum = 0;
        for (const int value : list) {
            sum += value;
        }
        benchmark::DoNotOptimize(sum);
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List> void BM_FindLast(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    const List list(values.begin(), values.end());
    const int target = values.back();

    for (auto _ : state) {
        auto found = std::find(list.begin(), list.end(), target);
        benchmark::DoNotOptimize(found);
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

BENCHMARK_TEMPLATE(BM_RangeConstruct, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_RangeConstruct, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_AssignRangeSameSize, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_AssignRangeSameSize, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_Traverse, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_Traverse, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_FindLast, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_FindLast, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

} // namespace
