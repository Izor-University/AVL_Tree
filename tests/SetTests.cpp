#include "Set.hpp"
#include "Person.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <stdexcept>

void ExpectValues(const DynamicArray<int>& values, const int* expected, int count) {
    ASSERT_EQ(values.GetSize(), count);
    for (int i = 0; i < count; ++i) {
        EXPECT_EQ(values[static_cast<std::size_t>(i)], expected[i]);
    }
}

TEST(SetTests, DuplicateAndBasicOperations) {
    Set<int> set;
    EXPECT_TRUE(set.IsEmpty());
    EXPECT_FALSE(set.Remove(9));
    set.Add(5);
    set.Add(1);
    set.Add(5);
    EXPECT_EQ(set.Size(), 2u);
    EXPECT_TRUE(set.Contains(5));
    EXPECT_EQ(set[0], 1);
    EXPECT_THROW(set[2], std::out_of_range);
    EXPECT_TRUE(set.Remove(5));
    EXPECT_FALSE(set.Contains(5));
    set.Clear();
    EXPECT_TRUE(set.IsEmpty());
}

TEST(SetTests, UnionIntersectionDifferenceAndSubset) {
    Set<int> first, second, empty;
    for (int value : {1, 2, 3}) {
        first.Add(value);
    }
    for (int value : {3, 4, 5}) {
        second.Add(value);
    }
    const int united[] = {1, 2, 3, 4, 5};
    const int common[] = {3};
    const int difference[] = {1, 2};
    ExpectValues((first + second).Values(), united, 5);
    ExpectValues((first * second).Values(), common, 1);
    ExpectValues((first - second).Values(), difference, 2);
    EXPECT_TRUE(empty.IsSubsetOf(first));
    EXPECT_FALSE(first.IsSubsetOf(second));
    EXPECT_TRUE((first * second).IsSubsetOf(first));
    EXPECT_EQ(first.Size(), 3u);
    EXPECT_EQ(second.Size(), 3u);
    Set<int> copy;
    copy.Add(3);
    copy.Add(1);
    copy.Add(2);
    EXPECT_TRUE(copy == first);
    EXPECT_FALSE(copy != first);
}

TEST(SetTests, FunctionalAndSerialization) {
    Set<int> set;
    for (int value : {1, 2, 3, 4}) {
        set.Add(value);
    }
    auto mapped = set.Map([](int value) { return value % 2; });
    EXPECT_EQ(mapped.Size(), 2u);
    auto filtered = set.Where([](int value) { return value % 2 == 0; });
    EXPECT_EQ(filtered.Size(), 2u);
    EXPECT_EQ(set.Reduce(0, [](int value, int sum) { return value + sum; }), 10);
    Set<int> restored = Set<int>::Deserialize(set.Serialize());
    EXPECT_TRUE(restored == set);
    EXPECT_TRUE(restored.IsBalanced());
    EXPECT_THROW(Set<int>::Deserialize("N 1 5 #"), std::invalid_argument);
    std::ostringstream out;
    out << set;
    EXPECT_EQ(out.str(), "{ 1 2 3 4 }");
}

TEST(SetTests, Lab2InterfacesAndIndependentCopy) {
    Set<int> set;
    set.Add(3);
    set.Add(1);
    set.Add(2);
    ICollection<int>& collection = set;
    EXPECT_EQ(collection.GetLength(), 3);
    std::unique_ptr<ICollection<int>> clone(collection.Clone());
    EXPECT_EQ(clone->Get(0), 1);
    const IEnumerable<int>& enumerable = set;
    std::unique_ptr<IEnumerator<int>> enumerator(enumerable.GetEnumerator());
    for (int value = 1; value <= 3; ++value) {
        ASSERT_TRUE(enumerator->MoveNext());
        EXPECT_EQ(enumerator->GetCurrent(), value);
    }
    EXPECT_FALSE(enumerator->MoveNext());
    Set<int> copy = set;
    copy.Add(4);
    EXPECT_FALSE(set.Contains(4));
}

TEST(SetTests, UnionKeepsFirstValueForEquivalentKeys) {
    Student first(7, "Ivan", "", "Ivanov", 20000101, "A");
    Student second(7, "Ivan", "", "Ivanov", 20000101, "B");
    Set<Student> left, right;
    left.Add(first);
    right.Add(second);
    Set<Student> result = left.Union(right);
    ASSERT_EQ(result.Size(), 1u);
    EXPECT_TRUE(result.Get(0).GetGroup() == std::string("A"));
}
