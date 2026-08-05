#include <benchmark/benchmark.h>

#include "benchmark_helpers.hpp"
#include "cppdsa/forward_list.hpp"

#include <cstddef>
#include <forward_list>
#include <vector>

namespace {

using CppdsaIntList = cppdsa::forward_list<int>;
using StdIntList = std::forward_list<int>;

template <typename List>
void BM_PushFront(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    List list;

    for (auto _ : state) {
        for (std::size_t i = 0; i < count; ++i) {
            list.push_front(static_cast<int>(i));
        }

        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.clear();
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_PopFront(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List list(values.begin(), values.end());

    for (auto _ : state) {
        for (std::size_t i = 0; i < count; ++i) {
            list.pop_front();
        }
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.assign(values.begin(), values.end());
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_InsertAfterRange(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List list;

    for (auto _ : state) {
        auto last = list.insert_after(
            list.before_begin(),
            values.begin(),
            values.end()
        );
        benchmark::DoNotOptimize(last);
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.clear();
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_Clear(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List list(values.begin(), values.end());

    for (auto _ : state) {
        list.clear();
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.assign(values.begin(), values.end());
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_ResizeGrow(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    List list(count, 1);

    for (auto _ : state) {
        list.resize(count * 2, 7);
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.assign(count, 1);
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_ResizeShrink(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    List list(count * 2, 1);

    for (auto _ : state) {
        list.resize(count);
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();

        state.PauseTiming();
        list.assign(count * 2, 1);
        state.ResumeTiming();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

BENCHMARK_TEMPLATE(BM_PushFront, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_PushFront, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_PopFront, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_PopFront, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_InsertAfterRange, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_InsertAfterRange, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_Clear, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_Clear, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_ResizeGrow, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_ResizeGrow, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

BENCHMARK_TEMPLATE(BM_ResizeShrink, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);
BENCHMARK_TEMPLATE(BM_ResizeShrink, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oN);

} // namespace
