#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

namespace {

using test_support::ToVector;
using test_support::Tracked;

TEST(ForwardListModifiers, PushEmplaceAndPopFrontWork) {
    cppdsa::forward_list<std::string> list;

    list.push_front("second");
    std::string first = "first";
    list.push_front(first);
    auto& inserted = list.emplace_front(std::string{"zero"});

    EXPECT_EQ(std::addressof(inserted), std::addressof(list.front()));
    EXPECT_EQ(ToVector(list),
              (std::vector<std::string>{"zero", "first", "second"}));

    list.pop_front();
    EXPECT_EQ(ToVector(list), (std::vector<std::string>{"first", "second"}));
}

TEST(ForwardListModifiers, InsertAfterOverloadsPreserveOrderAndReturnLastInserted) {
    cppdsa::forward_list<int> list{1, 6};
    auto position = list.begin();

    auto two = list.insert_after(position, 2);
    EXPECT_EQ(*two, 2);

    auto last_four = list.insert_after(two, 2, 4);
    EXPECT_EQ(*last_four, 4);

    const std::vector<int> tail{7, 8};
    auto eight = list.insert_after(last_four, tail.begin(), tail.end());
    EXPECT_EQ(*eight, 8);

    auto ten = list.insert_after(eight, {9, 10});
    EXPECT_EQ(*ten, 10);
    EXPECT_EQ(ToVector(list),
              (std::vector<int>{1, 2, 4, 4, 7, 8, 9, 10, 6}));
}

TEST(ForwardListModifiers, EmptyInsertReturnsPositionAndDoesNotChangeList) {
    cppdsa::forward_list<int> list{1, 2};
    auto position = list.begin();
    const std::vector<int> empty;

    EXPECT_EQ(list.insert_after(position, 0, 3), position);
    EXPECT_EQ(list.insert_after(position, empty.begin(), empty.end()), position);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2}));
}

TEST(ForwardListModifiers, EraseAfterSupportsSingleElementAndRange) {
    cppdsa::forward_list<int> list{1, 2, 3, 4, 5};

    auto returned = list.erase_after(list.begin());
    ASSERT_NE(returned, list.end());
    EXPECT_EQ(*returned, 3);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 3, 4, 5}));

    auto last = list.begin();
    std::advance(last, 3);
    returned = list.erase_after(list.begin(), last);

    EXPECT_EQ(returned, last);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 5}));
}

TEST(ForwardListModifiers, ClearDestroysAllElementsAndListCanBeReused) {
    EXPECT_EQ(Tracked::alive, 0);
    {
        cppdsa::forward_list<Tracked> list;
        list.push_front(Tracked{1});
        list.push_front(Tracked{2});
        EXPECT_EQ(Tracked::alive, 2);

        list.clear();
        EXPECT_TRUE(list.empty());
        EXPECT_EQ(Tracked::alive, 0);

        list.push_front(Tracked{3});
        EXPECT_EQ(Tracked::alive, 1);
    }
    EXPECT_EQ(Tracked::alive, 0);
}

TEST(ForwardListModifiers, ResizeShrinksAndGrowsWithExpectedValues) {
    cppdsa::forward_list<int> list{1, 2, 3};

    list.resize(2);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2}));

    list.resize(5, 9);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 9, 9, 9}));

    list.resize(7);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 9, 9, 9, 0, 0}));

    list.resize(0);
    EXPECT_TRUE(list.empty());
}

TEST(ForwardListModifiers, MemberAndNonMemberSwapExchangeContents) {
    cppdsa::forward_list<int> left{1, 2};
    cppdsa::forward_list<int> right{3, 4, 5};

    left.swap(right);
    EXPECT_EQ(ToVector(left), (std::vector<int>{3, 4, 5}));
    EXPECT_EQ(ToVector(right), (std::vector<int>{1, 2}));

    swap(left, right);
    EXPECT_EQ(ToVector(left), (std::vector<int>{1, 2}));
    EXPECT_EQ(ToVector(right), (std::vector<int>{3, 4, 5}));
}

}  // namespace
