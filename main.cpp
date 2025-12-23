#include <iostream>
#include <Windows.h>
#include "header.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::setlocale(LC_ALL, "Russian");

    StartLab();

    return 0;
}