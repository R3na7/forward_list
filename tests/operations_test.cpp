#include "test_helpers.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {

using test_support::StableValue;
using test_support::ToVector;

TEST(ForwardListOperations, MergeCombinesSortedListsAndEmptiesSource) {
    cppdsa::forward_list<int> list{1, 3, 5, 7};
    cppdsa::forward_list<int> other{2, 4, 6};
    const int* moved_node = std::addressof(other.front());

    list.merge(other);

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 4, 5, 6, 7}));
    EXPECT_TRUE(other.empty());
    EXPECT_EQ(std::addressof(*std::next(list.begin())), moved_node);
}

TEST(ForwardListOperations, MergeSupportsCustomOrdering) {
    cppdsa::forward_list<int> list{9, 5, 1};
    cppdsa::forward_list<int> other{8, 6, 2};

    list.merge(other, std::greater<int>{});

    EXPECT_EQ(ToVector(list), (std::vector<int>{9, 8, 6, 5, 2, 1}));
    EXPECT_TRUE(other.empty());
}

TEST(ForwardListOperations, SpliceAfterMovesWholeListWithoutCopyingNodes) {
    cppdsa::forward_list<int> list{1, 4};
    cppdsa::forward_list<int> other{2, 3};
    const int* first_moved_node = std::addressof(other.front());

    list.splice_after(list.begin(), other);

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 4}));
    EXPECT_TRUE(other.empty());
    EXPECT_EQ(std::addressof(*std::next(list.begin())), first_moved_node);
}

TEST(ForwardListOperations, SpliceAfterMovesOneElement) {
    cppdsa::forward_list<int> list{1, 4};
    cppdsa::forward_list<int> other{2, 3, 5};
    auto before_three = other.begin();

    list.splice_after(list.begin(), other, before_three);

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 3, 4}));
    EXPECT_EQ(ToVector(other), (std::vector<int>{2, 5}));
}

TEST(ForwardListOperations, SpliceAfterMovesHalfOpenRange) {
    cppdsa::forward_list<int> list{1, 5};
    cppdsa::forward_list<int> other{0, 2, 3, 4, 6};
    auto before_first = other.begin();
    auto last = other.begin();
    std::advance(last, 4);

    list.splice_after(list.begin(), other, before_first, last);

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 4, 5}));
    EXPECT_EQ(ToVector(other), (std::vector<int>{0, 6}));
}

TEST(ForwardListOperations, RemoveAndRemoveIfEraseMatchingElements) {
    cppdsa::forward_list<int> list{1, 2, 3, 2, 4, 5, 2};

    list.remove(2);
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 3, 4, 5}));

    list.remove_if([](int value) { return value % 2 != 0; });
    EXPECT_EQ(ToVector(list), (std::vector<int>{4}));
}

TEST(ForwardListOperations, RemoveSupportsValueAliasingAnElement) {
    cppdsa::forward_list<int> list{2, 2, 3};
    const int& value = list.front();

    list.remove(value);

    EXPECT_EQ(ToVector(list), (std::vector<int>{3}));
}

TEST(ForwardListOperations, ReverseHandlesEmptySingleAndMultipleElements) {
    cppdsa::forward_list<int> empty;
    empty.reverse();
    EXPECT_TRUE(empty.empty());

    cppdsa::forward_list<int> single{1};
    single.reverse();
    EXPECT_EQ(ToVector(single), (std::vector<int>{1}));

    cppdsa::forward_list<int> list{1, 2, 3, 4};
    list.reverse();
    EXPECT_EQ(ToVector(list), (std::vector<int>{4, 3, 2, 1}));
}

TEST(ForwardListOperations, UniqueRemovesOnlyAdjacentEquivalentElements) {
    cppdsa::forward_list<int> list{1, 1, 2, 2, 2, 1, 3, 3};

    list.unique();
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 1, 3}));
}

TEST(ForwardListOperations, UniqueSupportsCustomPredicate) {
    cppdsa::forward_list<int> list{1, 3, 2, 4, 5, 7, 8};

    list.unique([](int lhs, int rhs) { return lhs % 2 == rhs % 2; });

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 5, 8}));
}

TEST(ForwardListOperations, SortUsesDefaultAndCustomComparators) {
    cppdsa::forward_list<int> list{4, 1, 3, 2, 3};

    list.sort();
    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 3, 4}));

    list.sort(std::greater<int>{});
    EXPECT_EQ(ToVector(list), (std::vector<int>{4, 3, 3, 2, 1}));
}

TEST(ForwardListOperations, SortIsStable) {
    cppdsa::forward_list<StableValue> list{
        {2, 0}, {1, 0}, {2, 1}, {1, 1}, {2, 2}};

    list.sort([](const StableValue& lhs, const StableValue& rhs) {
        return lhs.key < rhs.key;
    });

    EXPECT_EQ(ToVector(list),
              (std::vector<StableValue>{{1, 0}, {1, 1}, {2, 0}, {2, 1}, {2, 2}}));
}

TEST(ForwardListOperations, ThrowingSortComparatorDoesNotLoseElements) {
    cppdsa::forward_list<int> list{5, 1, 4, 2, 3};
    int comparisons = 0;

    EXPECT_THROW(
        list.sort([&comparisons](int lhs, int rhs) {
            if (++comparisons == 3) {
                throw std::runtime_error("comparison failed");
            }
            return lhs < rhs;
        }),
        std::runtime_error);

    auto values = ToVector(list);
    std::sort(values.begin(), values.end());
    EXPECT_EQ(values, (std::vector<int>{1, 2, 3, 4, 5}));
}

}  // namespace
