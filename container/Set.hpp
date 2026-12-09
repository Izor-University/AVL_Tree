#ifndef SET_HPP
#define SET_HPP

#include "AVLTree.hpp"

template <class T, class Compare = Less<T>>
class Set : public ICollection<T>, public IEnumerable<T> {
private:
    AVLTree<T, Compare> tree;

public:
    explicit Set(Compare compare = Compare()) : tree(compare) {}

    // --- Интерфейсы LAB2 ---
    const T& Get(int index) const override {
        return tree.Get(index);
    }
    int GetLength() const override {
        return tree.GetLength();
    }
    Set<T, Compare>* CreateEmpty() const override {
        return new Set<T, Compare>(tree.GetComparator());
    }
    Set<T, Compare>* Clone() const override {
        return new Set<T, Compare>(*this);
    }
    IEnumerator<T>* GetEnumerator() const override {
        return tree.GetEnumerator();
    }

    // --- Основные операции ---
    void Add(const T& value) {
        tree.Insert(value);
    }
    bool Remove(const T& value) {
        return tree.Erase(value);
    }
    bool Contains(const T& value) const {
        return tree.Contains(value);
    }
    void Clear() {
        tree.Clear();
    }
    std::size_t Size() const {
        return tree.Size();
    }
    bool IsEmpty() const {
        return tree.Size() == 0;
    }
    DynamicArray<T> Values() const {
        return tree.Values();
    }
    int GetHeight() const {
        return tree.GetHeight();
    }
    bool IsBalanced() const {
        return tree.IsBalanced();
    }

    // --- Операции над множествами ---
    Set Union(const Set& other) const {
        Set result(*this);
        for (const T& value : other.Values()) {
            result.Add(value);
        }
        return result;
    }
    Set Intersection(const Set& other) const {
        Set result(tree.GetComparator());
        for (const T& value : Values()) {
            if (other.Contains(value)) {
                result.Add(value);
            }
        }
        return result;
    }
    Set Difference(const Set& other) const {
        Set result(tree.GetComparator());
        for (const T& value : Values()) {
            if (!other.Contains(value)) {
                result.Add(value);
            }
        }
        return result;
    }
    bool IsSubsetOf(const Set& other) const {
        if (Size() > other.Size()) {
            return false;
        }
        for (const T& value : Values()) {
            if (!other.Contains(value)) {
                return false;
            }
        }
        return true;
    }

    // --- Функциональные операции и сохранение ---
    template <class F>
    Set Map(F function) const {
        Set result(tree.GetComparator());
        for (const T& value : Values()) {
            result.Add(function(value));
        }
        return result;
    }
    template <class P>
    Set Where(P predicate) const {
        Set result(tree.GetComparator());
        for (const T& value : Values()) {
            if (predicate(value)) {
                result.Add(value);
            }
        }
        return result;
    }
    template <class U, class F>
    U Reduce(U initial, F function) const {
        return tree.Reduce(initial, function);
    }
    std::string Serialize() const {
        return tree.Serialize();
    }
    static Set Deserialize(const std::string& text, Compare compare = Compare()) {
        Set result(compare);
        result.tree = AVLTree<T, Compare>::Deserialize(text, compare);
        return result;
    }

    // --- Операторы ---
    bool operator==(const Set& other) const {
        return Size() == other.Size() && IsSubsetOf(other);
    }
    bool operator!=(const Set& other) const {
        return !(*this == other);
    }
    Set operator+(const Set& other) const {
        return Union(other);
    }
    Set operator-(const Set& other) const {
        return Difference(other);
    }
    Set operator*(const Set& other) const {
        return Intersection(other);
    }
    const T& operator[](int index) const {
        return Get(index);
    }
    friend std::ostream& operator<<(std::ostream& out, const Set& set) {
        out << "{ ";
        for (const T& value : set.Values()) {
            out << value << ' ';
        }
        return out << '}';
    }
};

#endif // SET_HPP
