#include "ConsoleApp.hpp"

int main() {
    std::cout << "Type: 1 integer, 2 real, 3 complex, 4 text, 5 function, 6 student, 7 teacher, 0 exit\n> ";
    int type;
    if (!(std::cin >> type)) {
        return 1;
    }
    switch (type) {
    case 0:
        return 0;
    case 1:
        RunMenu<int>();
        break;
    case 2:
        RunMenu<double, DoubleCompare>();
        break;
    case 3:
        RunMenu<Complex>();
        break;
    case 4:
        RunMenu<std::string>();
        break;
    case 5:
        RunMenu<FunctionValue>();
        break;
    case 6:
        RunMenu<Student>();
        break;
    case 7:
        RunMenu<Teacher>();
        break;
    default:
        std::cerr << "Unknown type\n";
        return 1;
    }
}
