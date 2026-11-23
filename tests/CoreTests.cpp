#include "DynamicArray.hpp"
#include "MyStack.hpp"
#include "MyString.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <utility>

TEST(CoreTests, DynamicArrayFromLab2SupportsCopyMoveAndBounds) {
    DynamicArray<int> values(2);
    values.Set(0, 10);
    values.Set(1, 20);
    EXPECT_EQ(values.GetSize(), 2);
    EXPECT_THROW(values.Get(-1), IndexOutOfRange);
    EXPECT_THROW(values.Set(2, 1), IndexOutOfRange);
    values.PushBack(values[0]);
    EXPECT_EQ(values.GetSize(), 3);
    EXPECT_EQ(values.Get(2), 10);
    DynamicArray<int> copy(values);
    copy.Set(0, 99);
    EXPECT_EQ(values.Get(0), 10);
    DynamicArray<int> moved(std::move(copy));
    EXPECT_EQ(moved.GetSize(), 3);
    EXPECT_EQ(copy.GetSize(), 0);
    moved.PopBack();
    EXPECT_EQ(moved.Back(), 20);
}

TEST(CoreTests, ArrayEnumeratorAndStack) {
    DynamicArray<int> values(2);
    values.Set(0, 4);
    values.Set(1, 7);
    std::unique_ptr<IEnumerator<int>> it(values.GetEnumerator());
    ASSERT_TRUE(it->MoveNext());
    EXPECT_EQ(it->GetCurrent(), 4);
    ASSERT_TRUE(it->MoveNext());
    EXPECT_EQ(it->GetCurrent(), 7);
    EXPECT_FALSE(it->MoveNext());
    it->Reset();
    ASSERT_TRUE(it->MoveNext());
    EXPECT_EQ(it->GetCurrent(), 4);
    MyStack<int> stack;
    EXPECT_THROW(stack.Pop(), EmptyCollectionError);
    stack.Push(5);
    stack.Push(6);
    EXPECT_EQ(stack.Top(), 6);
    stack.Pop();
    EXPECT_EQ(stack.Top(), 5);
}

TEST(CoreTests, StringCopiesMovesAndKeepsSpaces) {
    MyString first(" Hello world ");
    MyString copy = first;
    copy.Append('!');
    EXPECT_TRUE(first == MyString(" Hello world "));
    EXPECT_TRUE(copy == MyString(" Hello world !"));
    EXPECT_TRUE((first + MyString("x")) == MyString(" Hello world x"));
    MyString moved(std::move(copy));
    EXPECT_TRUE(moved == MyString(" Hello world !"));
    EXPECT_TRUE(copy.IsEmpty());
    copy.Append('a');
    EXPECT_TRUE(copy == MyString("a"));
}
