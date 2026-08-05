#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <iterator>
#include <memory>
#include <vector>

namespace {

using test_support::ThrowOnCopy;

TEST(ForwardListExceptionSafety, FailedRangeInsertLeavesDestinationUnchanged) {
    cppdsa::forward_list<ThrowOnCopy> list;
    list.push_front(ThrowOnCopy{9});
    const std::vector<ThrowOnCopy> source{
        ThrowOnCopy{1}, ThrowOnCopy{2}, ThrowOnCopy{3}};

    ThrowOnCopy::copies_before_throw = 1;
    EXPECT_THROW(
        list.insert_after(list.before_begin(), source.begin(), source.end()),
        std::runtime_error);
    ThrowOnCopy::copies_before_throw = -1;

    ASSERT_FALSE(list.empty());
    EXPECT_EQ(list.front().value, 9);
    EXPECT_EQ(std::next(list.begin()), list.end());
}

TEST(ForwardListValueTypes, SupportsMoveOnlyValues) {
    cppdsa::forward_list<std::unique_ptr<int>> list;
    list.push_front(std::make_unique<int>(1));

    auto value = std::make_unique<int>(2);
    list.insert_after(list.begin(), std::move(value));

    EXPECT_EQ(value, nullptr);
    ASSERT_NE(list.begin(), list.end());
    EXPECT_EQ(**list.begin(), 1);
    EXPECT_EQ(**std::next(list.begin()), 2);

    cppdsa::forward_list<std::unique_ptr<int>> moved(std::move(list));
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(**moved.begin(), 1);
}

}  // namespace
