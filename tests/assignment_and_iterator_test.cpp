#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <iterator>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

using test_support::ToVector;

TEST(ForwardListAssignment, CopyMoveAndInitializerListAssignmentWork) {
    cppdsa::forward_list<int> source{1, 2, 3};
    cppdsa::forward_list<int> destination{9};

    destination = source;
    source.front() = 7;
    EXPECT_EQ(ToVector(destination), (std::vector<int>{1, 2, 3}));

    destination = std::move(source);
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(ToVector(destination), (std::vector<int>{7, 2, 3}));

    destination = {4, 5};
    EXPECT_EQ(ToVector(destination), (std::vector<int>{4, 5}));
}

TEST(ForwardListAssignment, AssignSupportsCountRangeAndInitializerList) {
    cppdsa::forward_list<int> list{9, 9};

    list.assign(3, 4);
    EXPECT_EQ(ToVector(list), (std::vector<int>{4, 4, 4}));

    const std::vector<int> values{1, 2, 3, 4};
    list.assign(values.begin(), values.end());
    EXPECT_EQ(ToVector(list), values);

    list.assign({8, 7});
    EXPECT_EQ(ToVector(list), (std::vector<int>{8, 7}));
}

TEST(ForwardListIterators, SupportConstConversionAndForwardTraversal) {
    cppdsa::forward_list<int> list{1, 2, 3};
    cppdsa::forward_list<int>::iterator iterator = list.begin();
    cppdsa::forward_list<int>::const_iterator const_iterator = iterator;

    static_assert(std::is_same_v<
                  typename std::iterator_traits<decltype(iterator)>::iterator_category,
                  std::forward_iterator_tag>);

    EXPECT_EQ(*iterator, 1);
    EXPECT_EQ(*const_iterator, 1);
    EXPECT_EQ(*iterator++, 1);
    EXPECT_EQ(*iterator, 2);
    EXPECT_EQ(std::distance(list.cbegin(), list.cend()), 3);

    *iterator = 20;
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 20, 3}));
}

TEST(ForwardListElementAccess, FrontAndArrowReturnStoredObject) {
    cppdsa::forward_list<std::string> list{"first", "second"};

    EXPECT_EQ(list.front(), "first");
    EXPECT_EQ(list.begin()->size(), 5U);

    list.front() = "changed";
    const auto& const_list = list;
    EXPECT_EQ(const_list.front(), "changed");
}

}  // namespace
