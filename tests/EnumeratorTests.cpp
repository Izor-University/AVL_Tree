#include "AVLTree.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

struct GreaterInt {
    bool operator()(int a, int b) const {
        return a > b;
    }
};

// --- Обход, границы и повторный запуск ---
TEST(EnumeratorTests, Enumeration) {
    AVLTree<int> tree;
    for (int value : {4, 2, 6, 1, 3, 5, 7}) {
        tree.Insert(value);
    }
    const IEnumerable<int>& enumerable = tree;
    std::unique_ptr<IEnumerator<int>> enumerator(enumerable.GetEnumerator());
    EXPECT_THROW(([&] { enumerator->GetCurrent(); })(), std::exception);
    for (int expected = 1; expected <= 7; ++expected) {
        ASSERT_TRUE(enumerator->MoveNext());
        ASSERT_TRUE(enumerator->GetCurrent() == expected);
        ASSERT_TRUE(enumerator->GetCurrent() == expected);
    }
    ASSERT_TRUE(!enumerator->MoveNext() && !enumerator->MoveNext());
    EXPECT_THROW(([&] { enumerator->GetCurrent(); })(), std::exception);
    enumerator->Reset();
    ASSERT_TRUE(enumerator->MoveNext() && enumerator->GetCurrent() == 1);

    AVLTree<int> empty;
    std::unique_ptr<IEnumerator<int>> emptyEnumerator(empty.GetEnumerator());
    ASSERT_TRUE(!emptyEnumerator->MoveNext());
    EXPECT_THROW(([&] { emptyEnumerator->GetCurrent(); })(), std::exception);
    emptyEnumerator->Reset();
    ASSERT_TRUE(!emptyEnumerator->MoveNext());

    AVLTree<int, GreaterInt> reverse;
    for (int value : {2, 1, 3}) {
        reverse.Insert(value);
    }
    std::unique_ptr<IEnumerator<int>> reverseEnumerator(reverse.GetEnumerator());
    for (int expected : {3, 2, 1}) {
        ASSERT_TRUE(reverseEnumerator->MoveNext() && reverseEnumerator->GetCurrent() == expected);
    }
    ASSERT_TRUE(!reverseEnumerator->MoveNext());
}

// --- Проверка изменения коллекции и времени её жизни ---
TEST(EnumeratorTests, Invalidation) {
    AVLTree<int> tree;
    tree.Insert(2);
    std::unique_ptr<IEnumerator<int>> unchanged(tree.GetEnumerator());
    tree.Insert(2);
    ASSERT_TRUE(!tree.Erase(99));
    ASSERT_TRUE(unchanged->MoveNext() && unchanged->GetCurrent() == 2);

    std::unique_ptr<IEnumerator<int>> inserted(tree.GetEnumerator());
    ASSERT_TRUE(inserted->MoveNext());
    tree.Insert(1);
    EXPECT_THROW(([&] { inserted->GetCurrent(); })(), std::exception);
    EXPECT_THROW(([&] { inserted->MoveNext(); })(), std::exception);
    EXPECT_THROW(([&] { inserted->Reset(); })(), std::exception);

    std::unique_ptr<IEnumerator<int>> erased(tree.GetEnumerator());
    tree.Erase(1);
    EXPECT_THROW(([&] { erased->MoveNext(); })(), std::exception);
    std::unique_ptr<IEnumerator<int>> balanced(tree.GetEnumerator());
    tree.Balance();
    EXPECT_THROW(([&] { balanced->MoveNext(); })(), std::exception);

    AVLTree<int> other;
    other.Insert(8);
    std::unique_ptr<IEnumerator<int>> first(tree.GetEnumerator());
    std::unique_ptr<IEnumerator<int>> second(other.GetEnumerator());
    tree.Swap(other);
    EXPECT_THROW(([&] { first->MoveNext(); })(), std::exception);
    EXPECT_THROW(([&] { second->MoveNext(); })(), std::exception);

    std::unique_ptr<IEnumerator<int>> source(tree.GetEnumerator());
    AVLTree<int> moved(std::move(tree));
    EXPECT_THROW(([&] { source->MoveNext(); })(), std::exception);
    ASSERT_TRUE(moved.Contains(8) && tree.Size() == 0);
    std::unique_ptr<IEnumerator<int>> target(other.GetEnumerator());
    other = moved;
    EXPECT_THROW(([&] { target->MoveNext(); })(), std::exception);

    std::unique_ptr<IEnumerator<int>> afterDestruction;
    {
        AVLTree<int> local;
        local.Insert(1);
        afterDestruction.reset(local.GetEnumerator());
        ASSERT_TRUE(afterDestruction->MoveNext());
    }
    EXPECT_THROW(([&] { afterDestruction->GetCurrent(); })(), std::exception);
    EXPECT_THROW(([&] { afterDestruction->MoveNext(); })(), std::exception);
}
