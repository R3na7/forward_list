#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <iterator>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

using test_support::ToVector;

TEST(ForwardListConstruction, DefaultAndZeroCountListsAreEmpty) {
    cppdsa::forward_list<int> default_list;
    cppdsa::forward_list<int> zero_count_list(0);

    EXPECT_TRUE(default_list.empty());
    EXPECT_EQ(default_list.begin(), default_list.end());
    EXPECT_TRUE(zero_count_list.empty());
}

TEST(ForwardListConstruction, CountConstructorValueInitializesElements) {
    cppdsa::forward_list<int> list(4);

    EXPECT_EQ(ToVector(list), (std::vector<int>{0, 0, 0, 0}));
}

TEST(ForwardListConstruction, CountAndValueConstructorCopiesValue) {
    cppdsa::forward_list<std::string> list(3, "value");

    EXPECT_EQ(ToVector(list),
              (std::vector<std::string>{"value", "value", "value"}));
}

TEST(ForwardListConstruction, InitializerListPreservesOrder) {
    cppdsa::forward_list<int> list{1, 2, 3, 4};

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 4}));
}

TEST(ForwardListConstruction, RangeConstructorSupportsInputIterators) {
    std::istringstream input("4 3 2 1");
    std::istream_iterator<int> first(input);
    std::istream_iterator<int> last;

    cppdsa::forward_list<int> list(first, last);

    EXPECT_EQ(ToVector(list), (std::vector<int>{4, 3, 2, 1}));
}

TEST(ForwardListConstruction, RangeDeductionGuideDeducesValueType) {
    const int values[] = {7, 8, 9};
    cppdsa::forward_list list(std::begin(values), std::end(values));

    static_assert(std::is_same_v<decltype(list), cppdsa::forward_list<int>>);
    EXPECT_EQ(ToVector(list), (std::vector<int>{7, 8, 9}));
}

TEST(ForwardListConstruction, CopyIsDeepAndMoveTransfersNodes) {
    cppdsa::forward_list<int> source{1, 2, 3};
    cppdsa::forward_list<int> copy(source);

    source.front() = 10;
    EXPECT_EQ(ToVector(copy), (std::vector<int>{1, 2, 3}));

    const int* old_front = std::addressof(source.front());
    cppdsa::forward_list<int> moved(std::move(source));

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(ToVector(moved), (std::vector<int>{10, 2, 3}));
    EXPECT_EQ(std::addressof(moved.front()), old_front);
}

}  // namespace
