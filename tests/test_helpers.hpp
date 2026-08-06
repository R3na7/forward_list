#pragma once

#include <cppdsa/forward_list.hpp>

#include <stdexcept>
#include <utility>
#include <vector>

namespace test_support {

template <typename T, typename Allocator>
std::vector<T> ToVector(const cppdsa::forward_list<T, Allocator>& list) {
    return {list.begin(), list.end()};
}

struct Tracked {
    inline static int alive = 0;

    int value = 0;

    Tracked() {
        ++alive;
    }
    explicit Tracked(int value) : value(value) {
        ++alive;
    }
    Tracked(const Tracked& other) : value(other.value) {
        ++alive;
    }
    Tracked(Tracked&& other) noexcept : value(other.value) {
        ++alive;
    }
    Tracked& operator=(const Tracked&) = default;
    Tracked& operator=(Tracked&&) = default;
    ~Tracked() {
        --alive;
    }

    friend bool operator==(const Tracked& lhs, const Tracked& rhs) {
        return lhs.value == rhs.value;
    }
};

struct ThrowOnCopy {
    inline static int copies_before_throw = -1;

    int value = 0;

    ThrowOnCopy() = default;
    explicit ThrowOnCopy(int value) : value(value) {}

    ThrowOnCopy(const ThrowOnCopy& other) : value(other.value) {
        if (copies_before_throw == 0) {
            throw std::runtime_error("copy failed");
        }
        if (copies_before_throw > 0) {
            --copies_before_throw;
        }
    }

    ThrowOnCopy(ThrowOnCopy&&) noexcept = default;
    ThrowOnCopy& operator=(const ThrowOnCopy&) = default;
    ThrowOnCopy& operator=(ThrowOnCopy&&) noexcept = default;
};

struct StableValue {
    int key;
    int original_position;

    friend bool operator==(const StableValue& lhs, const StableValue& rhs) {
        return lhs.key == rhs.key && lhs.original_position == rhs.original_position;
    }
};

} // namespace test_support
