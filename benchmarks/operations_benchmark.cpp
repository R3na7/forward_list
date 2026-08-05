#include <benchmark/benchmark.h>

#include "benchmark_helpers.hpp"
#include "cppdsa/forward_list.hpp"

#include <cstddef>
#include <cstdint>
#include <forward_list>
#include <vector>

namespace {

using CppdsaIntList = cppdsa::forward_list<int>;
using StdIntList = std::forward_list<int>;

enum class RemovePattern {
    none,
    half,
    all
};

template <RemovePattern Pattern>
bool should_remove(int value) {
    if constexpr (Pattern == RemovePattern::none) {
        return value < 0;
    } else if constexpr (Pattern == RemovePattern::half) {
        return (value & 1) == 0;
    } else {
        return value >= 0;
    }
}

template <typename List, RemovePattern Pattern>
void run_remove_if(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List list;

    for (auto _ : state) {
        state.PauseTiming();
        list.assign(values.begin(), values.end());
        state.ResumeTiming();

        list.remove_if(should_remove<Pattern>);
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_RemoveIfNone(benchmark::State& state) {
    run_remove_if<List, RemovePattern::none>(state);
}

template <typename List>
void BM_RemoveIfHalf(benchmark::State& state) {
    run_remove_if<List, RemovePattern::half>(state);
}

template <typename List>
void BM_RemoveIfAll(benchmark::State& state) {
    run_remove_if<List, RemovePattern::all>(state);
}

template <typename List>
void BM_UniquePairs(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_adjacent_pairs(count);
    List list;

    for (auto _ : state) {
        state.PauseTiming();
        list.assign(values.begin(), values.end());
        state.ResumeTiming();

        list.unique();
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_Reverse(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List list(values.begin(), values.end());

    for (auto _ : state) {
        list.reverse();
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List, bool Shuffled>
void run_sort(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = Shuffled
        ? forward_list_bench::make_shuffled_sequence(count)
        : forward_list_bench::make_sequence(count);
    List list;

    for (auto _ : state) {
        state.PauseTiming();
        list.assign(values.begin(), values.end());
        state.ResumeTiming();

        list.sort();
        benchmark::DoNotOptimize(list.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_SortRandom(benchmark::State& state) {
    run_sort<List, true>(state);
}

template <typename List>
void BM_SortSorted(benchmark::State& state) {
    run_sort<List, false>(state);
}

template <typename List>
void BM_MergeInterleaved(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    std::vector<int> even_values;
    std::vector<int> odd_values;
    even_values.reserve((count + 1) / 2);
    odd_values.reserve(count / 2);

    for (std::size_t i = 0; i < count; ++i) {
        if ((i & 1u) == 0) {
            even_values.push_back(static_cast<int>(i));
        } else {
            odd_values.push_back(static_cast<int>(i));
        }
    }

    List left;
    List right;

    for (auto _ : state) {
        state.PauseTiming();
        left.assign(even_values.begin(), even_values.end());
        right.assign(odd_values.begin(), odd_values.end());
        state.ResumeTiming();

        left.merge(right);
        benchmark::DoNotOptimize(left.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_SpliceWholeIntoNonEmpty(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List source;
    List destination;

    for (auto _ : state) {
        state.PauseTiming();
        source.assign(values.begin(), values.end());
        destination.assign(1, -1);
        state.ResumeTiming();

        destination.splice_after(destination.before_begin(), source);
        benchmark::DoNotOptimize(destination.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_SpliceRangeIntoNonEmpty(benchmark::State& state) {
    const std::size_t count = forward_list_bench::problem_size(state);
    const std::vector<int> values = forward_list_bench::make_sequence(count);
    List source;
    List destination;

    for (auto _ : state) {
        state.PauseTiming();
        source.assign(values.begin(), values.end());
        destination.assign(1, -1);
        state.ResumeTiming();

        destination.splice_after(
            destination.before_begin(),
            source,
            source.before_begin(),
            source.end()
        );
        benchmark::DoNotOptimize(destination.begin());
        benchmark::ClobberMemory();
    }

    forward_list_bench::finish_linear_benchmark(state, count);
}

template <typename List>
void BM_SpliceOneRoundTrip(benchmark::State& state) {
    constexpr std::int64_t batch_size = 512;
    List left(1, 42);
    List right;

    for (auto _ : state) {
        for (std::int64_t i = 0; i < batch_size; ++i) {
            right.splice_after(
                right.before_begin(),
                left,
                left.before_begin()
            );
            benchmark::DoNotOptimize(right.begin());
            benchmark::ClobberMemory();

            left.splice_after(
                left.before_begin(),
                right,
                right.before_begin()
            );
        }
        benchmark::DoNotOptimize(left.begin());
        benchmark::ClobberMemory();
    }

    const auto iterations = static_cast<std::int64_t>(state.iterations());
    state.SetItemsProcessed(iterations * batch_size * 2);
}

#define REGISTER_LINEAR_BENCHMARK(function_name, list_type)                  \
    BENCHMARK_TEMPLATE(function_name, list_type)                            \
        ->RangeMultiplier(forward_list_bench::range_multiplier)             \
        ->Range(forward_list_bench::min_size, forward_list_bench::max_size) \
        ->ArgName("N")                                                      \
        ->Complexity(benchmark::oN)

REGISTER_LINEAR_BENCHMARK(BM_RemoveIfNone, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_RemoveIfNone, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_RemoveIfHalf, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_RemoveIfHalf, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_RemoveIfAll, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_RemoveIfAll, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_UniquePairs, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_UniquePairs, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_Reverse, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_Reverse, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_MergeInterleaved, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_MergeInterleaved, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_SpliceWholeIntoNonEmpty, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_SpliceWholeIntoNonEmpty, StdIntList);
REGISTER_LINEAR_BENCHMARK(BM_SpliceRangeIntoNonEmpty, CppdsaIntList);
REGISTER_LINEAR_BENCHMARK(BM_SpliceRangeIntoNonEmpty, StdIntList);

BENCHMARK_TEMPLATE(BM_SortRandom, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oNLogN);
BENCHMARK_TEMPLATE(BM_SortRandom, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oNLogN);

BENCHMARK_TEMPLATE(BM_SortSorted, CppdsaIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oNLogN);
BENCHMARK_TEMPLATE(BM_SortSorted, StdIntList)
    ->RangeMultiplier(forward_list_bench::range_multiplier)
    ->Range(forward_list_bench::min_size, forward_list_bench::max_size)
    ->ArgName("N")
    ->Complexity(benchmark::oNLogN);

BENCHMARK_TEMPLATE(BM_SpliceOneRoundTrip, CppdsaIntList);
BENCHMARK_TEMPLATE(BM_SpliceOneRoundTrip, StdIntList);

#undef REGISTER_LINEAR_BENCHMARK

} // namespace
