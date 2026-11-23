#include "ConsoleApp.hpp"
#include <gtest/gtest.h>
#include <sstream>
#include <string>

class ScopedConsole {
private:
    std::istringstream input;
    std::ostringstream output;
    std::streambuf* oldInput;
    std::streambuf* oldOutput;
    std::streambuf* oldError;

public:
    explicit ScopedConsole(const std::string& commands) : input(commands) {
        oldInput = std::cin.rdbuf(input.rdbuf());
        oldOutput = std::cout.rdbuf(output.rdbuf());
        oldError = std::cerr.rdbuf(output.rdbuf());
        std::cin.clear();
    }
    ~ScopedConsole() {
        std::cin.rdbuf(oldInput);
        std::cout.rdbuf(oldOutput);
        std::cerr.rdbuf(oldError);
        std::cin.clear();
    }
    std::string GetOutput() const {
        return output.str();
    }
};

TEST(ConsoleTests, AvlAndSetOperations) {
    ScopedConsole console("1\n3\n1\n2\n1\n1\n17\n4\n20\n1\n20\n2\n24\n20\n2\n20\n3\n24\n25\n26\n0\n");
    RunMenu<int>();
    std::string output = console.GetOutput();
    EXPECT_NE(output.find("Height: 2; AVL: 1"), std::string::npos);
    EXPECT_NE(output.find("> 1\n2\n3\n"), std::string::npos);
    EXPECT_NE(output.find("> 2\n"), std::string::npos);
}

TEST(ConsoleTests, InvalidInputDoesNotExitTheMenu) {
    ScopedConsole console("1\nwrong\n1\n7\n4\n0\n");
    RunMenu<int>();
    std::string output = console.GetOutput();
    EXPECT_NE(output.find("Error: Expected integer"), std::string::npos);
    EXPECT_NE(output.find("> 7\n"), std::string::npos);
}
