#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <utility>

namespace {

TEST(ForwardListObservers, AllocatorAndMaxSizeAreAvailable) {
    cppdsa::forward_list<int> list;

    EXPECT_EQ(list.get_allocator(), std::allocator<int>{});
    EXPECT_GT(list.max_size(), 0U);
}

TEST(ForwardListInterface, LvalueSpliceAfterIsNoexcept) {
    using List = cppdsa::forward_list<int>;

    EXPECT_TRUE(noexcept(std::declval<List&>().splice_after(std::declval<List::const_iterator>(),
                                                            std::declval<List&>())));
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

} // namespace
