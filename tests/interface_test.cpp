#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <forward_list>
#include <memory>
#include <utility>

namespace {

TEST(ForwardListObservers, AllocatorAndMaxSizeAreAvailable) {
    cppdsa::forward_list<int> list;

    EXPECT_EQ(list.get_allocator(), std::allocator<int>{});
    EXPECT_GT(list.max_size(), 0U);
}

TEST(ForwardListInterface, LvalueSpliceAfterMatchesStandardNoexceptContract) {
    using CustomList = cppdsa::forward_list<int>;
    using StandardList = std::forward_list<int>;

    constexpr bool custom_is_noexcept = noexcept(
        std::declval<CustomList&>().splice_after(
            std::declval<CustomList::const_iterator>(),
            std::declval<CustomList&>()));
    constexpr bool standard_is_noexcept = noexcept(
        std::declval<StandardList&>().splice_after(
            std::declval<StandardList::const_iterator>(),
            std::declval<StandardList&>()));

    EXPECT_EQ(custom_is_noexcept, standard_is_noexcept);
}

TEST(ForwardListComparison, RelationalOperatorsUseLexicographicalOrdering) {
    const cppdsa::forward_list<int> one{1, 2};
    const cppdsa::forward_list<int> same{1, 2};
    const cppdsa::forward_list<int> greater{1, 3};
    const cppdsa::forward_list<int> longer{1, 2, 0};

    EXPECT_TRUE(one == same);
    EXPECT_FALSE(one != same);
    EXPECT_TRUE(one < greater);
    EXPECT_TRUE(greater > one);
    EXPECT_TRUE(one <= same);
    EXPECT_TRUE(one >= same);
    EXPECT_TRUE(one < longer);
    EXPECT_FALSE(longer < one);
}

}  // namespace
