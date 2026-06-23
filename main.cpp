// main.cpp
#include <iostream>
#include "shell.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Welcome to SulemanShell - OS Project  " << std::endl;
    std::cout << "   Air University, Islamabad             " << std::endl;
    std::cout << "========================================" << std::endl;

    Shell shell;
    shell.run();

    return 0;
}
