#include "AVLTree.hpp"
#include "Set.hpp"
#include "ValueProfile.hpp"
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>

template <class T>
void ShowValues(const DynamicArray<T>& values) {
    if (values.Empty()) {
        std::cout << "(empty)\n";
    }
    for (const T& value : values) {
        ShowValue(value);
        std::cout << '\n';
    }
}

inline TraversalOrder ReadTraversalOrder() {
    int value;
    std::cout << "Order: 1 KLP, 2 KPL, 3 LKP, 4 LPK, 5 PKL, 6 PLK: ";
    if (!(std::cin >> value) || value < 1 || value > 6) {
        throw std::invalid_argument("Invalid traversal order");
    }
    return static_cast<TraversalOrder>(value);
}

template <class T, class Compare = Less<T>>
void RunMenu() {
    AVLTree<T, Compare> firstTree, secondTree;
    Set<T, Compare> firstSet, secondSet;
    bool useSecondTree = false;
    bool useSecondSet = false;
    while (true) {
        AVLTree<T, Compare>& tree = useSecondTree ? secondTree : firstTree;
        AVLTree<T, Compare>& otherTree = useSecondTree ? firstTree : secondTree;
        Set<T, Compare>& set = useSecondSet ? secondSet : firstSet;
        Set<T, Compare>& otherSet = useSecondSet ? firstSet : secondSet;
        std::cout << "\nActive tree: " << (useSecondTree ? 2 : 1) << ", set: " << (useSecondSet ? 2 : 1)
                  << '\n';
        std::cout << "TREE: 1 insert  2 erase  3 find  4 print  5 traversal  6 subtree\n"
                     "7 contains subtree  8 map  9 where  10 reduce count  11 save  12 load\n"
                     "13 save traversal  14 load traversal  15 switch  16 enumerate  17 height\n"
                     "18 merge trees  19 clear tree\n"
                     "SET: 20 add  21 remove  22 find  23 print  24 switch  25 union\n"
                     "26 intersection  27 difference  28 subset  29 equal  30 map  31 where\n"
                     "32 reduce count  33 save  34 load  35 generate  36 call function\n"
                     "37 clear set  38 show all collections  0 exit\n> ";
        int command;
        if (!(std::cin >> command)) {
            if (std::cin.eof()) {
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Expected menu number\n";
            continue;
        }
        try {
            if (command == 0) {
                return;
            } else if (command == 1) {
                tree.Insert(ValueProfile<T>::Read());
            } else if (command == 2) {
                std::cout << "Deleted: " << tree.Erase(ValueProfile<T>::Read()) << '\n';
            } else if (command == 3) {
                std::cout << "Found: " << tree.Contains(ValueProfile<T>::Read()) << '\n';
            } else if (command == 4) {
                ShowValues(tree.Values());
            } else if (command == 5) {
                ShowValues(tree.Values(ReadTraversalOrder()));
            } else if (command == 6) {
                ShowValues(tree.Subtree(ValueProfile<T>::Read()).Values());
            } else if (command == 7) {
                std::cout << "Other tree is a subtree: " << tree.ContainsSubtree(otherTree) << '\n';
            } else if (command == 8) {
                ShowValues(tree.Map(ValueProfile<T>::Map).Values());
            } else if (command == 9) {
                ShowValues(tree.Where(ValueProfile<T>::Where).Values());
            } else if (command == 10) {
                std::cout << "Count: " << tree.Reduce(std::size_t(0), [](const T&, std::size_t sum) {
                    return sum + 1;
                }) << '\n';
            } else if (command == 11) {
                std::cout << tree.Serialize() << '\n';
            } else if (command == 12) {
                std::string text = ReadLine(std::cin >> std::ws);
                tree = AVLTree<T, Compare>::Deserialize(text);
            } else if (command == 13) {
                std::cout << tree.SerializeTraversal(ReadTraversalOrder()) << '\n';
            } else if (command == 14) {
                TraversalOrder order = ReadTraversalOrder();
                std::string text = ReadLine(std::cin >> std::ws);
                tree = AVLTree<T, Compare>::DeserializeTraversal(text, order);
            } else if (command == 15) {
                useSecondTree = !useSecondTree;
            } else if (command == 16) {
                std::unique_ptr<IEnumerator<T>> enumerator(tree.GetEnumerator());
                while (enumerator->MoveNext()) {
                    ShowValue(enumerator->GetCurrent());
                    std::cout << '\n';
                }
            } else if (command == 17) {
                std::cout << "Height: " << tree.GetHeight() << "; AVL: " << tree.IsBalanced() << '\n';
            } else if (command == 18) {
                ShowValues(tree.Merged(otherTree).Values());
            } else if (command == 19) {
                tree.Clear();
            } else if (command == 20) {
                set.Add(ValueProfile<T>::Read());
            } else if (command == 21) {
                std::cout << "Deleted: " << set.Remove(ValueProfile<T>::Read()) << '\n';
            } else if (command == 22) {
                std::cout << "Found: " << set.Contains(ValueProfile<T>::Read()) << '\n';
            } else if (command == 23) {
                ShowValues(set.Values());
            } else if (command == 24) {
                useSecondSet = !useSecondSet;
            } else if (command == 25) {
                ShowValues(set.Union(otherSet).Values());
            } else if (command == 26) {
                ShowValues(set.Intersection(otherSet).Values());
            } else if (command == 27) {
                ShowValues(set.Difference(otherSet).Values());
            } else if (command == 28) {
                std::cout << "Active set is subset: " << set.IsSubsetOf(otherSet) << '\n';
            } else if (command == 29) {
                std::cout << "Sets equal: " << (set == otherSet) << '\n';
            } else if (command == 30) {
                ShowValues(set.Map(ValueProfile<T>::Map).Values());
            } else if (command == 31) {
                ShowValues(set.Where(ValueProfile<T>::Where).Values());
            } else if (command == 32) {
                std::cout << "Count: " << set.Reduce(std::size_t(0), [](const T&, std::size_t sum) {
                    return sum + 1;
                }) << '\n';
            } else if (command == 33) {
                std::cout << set.Serialize() << '\n';
            } else if (command == 34) {
                std::string text = ReadLine(std::cin >> std::ws);
                set = Set<T, Compare>::Deserialize(text);
            } else if (command == 35) {
                int target, count, minimum, maximum;
                unsigned int seed;
                std::cout << "Target (1 tree, 2 set), count (0..100000), min, max, seed: ";
                if (!(std::cin >> target >> count >> minimum >> maximum >> seed) ||
                    (target != 1 && target != 2) || count < 0 || count > 100000 || minimum < 0 ||
                    maximum > 1000000 || minimum > maximum) {
                    throw std::invalid_argument("Invalid generator parameters");
                }
                unsigned int range = static_cast<unsigned int>(maximum - minimum + 1);
                for (int i = 0; i < count; ++i) {
                    seed = seed * 1664525u + 1013904223u;
                    T value = ValueProfile<T>::Generate(minimum + static_cast<int>(seed % range));
                    if (target == 1) {
                        tree.Insert(value);
                    } else {
                        set.Add(value);
                    }
                }
                std::cout << "Generated: " << count << "; size: " << (target == 1 ? tree.Size() : set.Size())
                          << '\n';
            } else if (command == 36) {
                ValueProfile<T>::CallFunction();
            } else if (command == 37) {
                set.Clear();
            } else if (command == 38) {
                std::cout << "Tree 1:\n";
                ShowValues(firstTree.Values());
                std::cout << "Tree 2:\n";
                ShowValues(secondTree.Values());
                std::cout << "Set 1:\n";
                ShowValues(firstSet.Values());
                std::cout << "Set 2:\n";
                ShowValues(secondSet.Values());
            } else {
                std::cout << "Unknown command\n";
            }
        } catch (const Exception& error) {
            std::cerr << "Error: " << error.GetMessage() << '\n';
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << '\n';
            if (!std::cin) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
}
