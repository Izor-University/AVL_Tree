#include "AVLTree.hpp"
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>

double Milliseconds(std::chrono::steady_clock::time_point start, std::chrono::steady_clock::time_point end) {
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main(int argc, char** argv) {
    try {
        if (argc != 4 || (std::strcmp(argv[1], "--random") != 0 && std::strcmp(argv[1], "--sorted") != 0)) {
            throw std::invalid_argument("Usage: BenchmarkApp --random|--sorted N results.csv");
        }
        char* end = nullptr;
        long count = std::strtol(argv[2], &end, 10);
        if (!*argv[2] || *end != '\0' || count < 1 || count > 100000000) {
            throw std::invalid_argument("N must be between 1 and 100000000");
        }
        DynamicArray<int> values(static_cast<int>(count));
        for (int i = 0; i < count; ++i) {
            values[static_cast<std::size_t>(i)] = i;
        }
        if (std::strcmp(argv[1], "--random") == 0) {
            unsigned int state = 42;
            for (int i = static_cast<int>(count) - 1; i > 0; --i) {
                state = state * 1664525u + 1013904223u;
                int index = static_cast<int>(state % static_cast<unsigned int>(i + 1));
                int temporary = values[static_cast<std::size_t>(i)];
                values[static_cast<std::size_t>(i)] = values[static_cast<std::size_t>(index)];
                values[static_cast<std::size_t>(index)] = temporary;
            }
        }
        AVLTree<int> tree;
        auto start = std::chrono::steady_clock::now();
        for (int value : values) {
            tree.Insert(value);
        }
        auto inserted = std::chrono::steady_clock::now();
        int height = tree.GetHeight();
        std::size_t found = 0;
        for (int value : values) {
            if (tree.Contains(value)) {
                ++found;
            }
        }
        auto searched = std::chrono::steady_clock::now();
        std::size_t removed = 0;
        for (int value : values) {
            if (tree.Erase(value)) {
                ++removed;
            }
        }
        auto erased = std::chrono::steady_clock::now();
        std::ofstream out(argv[3], std::ios::app);
        if (!out) {
            throw std::runtime_error("Cannot open CSV file");
        }
        out << count << ',' << Milliseconds(start, inserted) << ',' << Milliseconds(inserted, searched) << ','
            << Milliseconds(searched, erased) << ',' << height << ',' << found << ',' << removed << '\n';
        if (!out) {
            throw std::runtime_error("Cannot write CSV file");
        }
        std::cout << "N=" << count << " height=" << height << " found=" << found << " removed=" << removed
                  << '\n';
    } catch (const Exception& error) {
        std::cerr << "Error: " << error.GetMessage() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
