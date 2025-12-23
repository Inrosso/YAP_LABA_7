#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <Windows.h>
#include "header.h"

int inputInt() {
    int value;
    while (true) {
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Ошибка! Введите целое число: ";
        }
        else {
            return value;
        }
    }
}

int inputIntRange(int min, int max) {
    int value;
    while (true) {
        value = inputInt();
        if (value >= min && value <= max) {
            return value;
        }
        else {
            std::cout << "Ошибка! Число должно быть от " << min << " до " << max << ": ";
        }
    }
}

//Sort5
void Sort5() {
    std::cout << "\n========== ЗАДАНИЕ Sort5 ==========\n";
    std::cout << "СОРТИРОВКА МЕТОДОМ ПРОСТОГО ВЫБОРА\n";
    std::cout << "===================================\n\n";

    int n;
    std::cout << "Введите количество элементов (N): ";
    n = inputIntRange(1, 1000);

    int* arr = new int[n];

    std::cout << "Введите " << n << " целых чисел:\n";
    for (int i = 0; i < n; i++) {
        std::cout << "Элемент " << i + 1 << ": ";
        arr[i] = inputInt();
    }

    std::cout << "\nИсходный массив: ";
    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    std::ofstream file("protocol.txt");
    file << "Протокол сортировки методом простого выбора\n";
    file << "Исходный массив: ";
    for (int i = 0; i < n; i++) {
        file << arr[i] << " ";
    }
    file << "\n\n";

    for (int i = 0; i < n - 1; i++) {
        int maxIndex = 0;

        for (int j = 1; j < n - i; j++) {
            if (arr[j] > arr[maxIndex]) {
                maxIndex = j;
            }
        }

        int temp = arr[maxIndex];
        arr[maxIndex] = arr[n - i - 1];
        arr[n - i - 1] = temp;

        std::cout << "Итерация " << i + 1 << ": ";
        for (int k = 0; k < n; k++) {
            std::cout << arr[k] << " ";
            if (k == n - i - 2) {
                std::cout << "| ";
            }
        }
        std::cout << "\n";

        file << "Итерация " << i + 1 << ": ";
        for (int k = 0; k < n; k++) {
            file << arr[k] << " ";
            if (k == n - i - 2) {
                file << "| ";
            }
        }
        file << "\n";
    }

    std::cout << "\nОтсортированный массив: ";
    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    file << "\nОтсортированный массив: ";
    for (int i = 0; i < n; i++) {
        file << arr[i] << " ";
    }
    file << "\n";

    file.close();
    delete[] arr;

    std::cout << "Протокол сортировки сохранен в файл 'protocol.txt'\n";
    std::cout << "============================================\n\n";
}

//ExamTaskC13
void ExamTaskC13() {
    std::cout << "\n========== ЗАДАНИЕ ExamTaskC13 ==========\n";
    std::cout << "АНАЛИЗ ПОСЕЩАЕМОСТИ ФИТНЕС-ЦЕНТРА\n";
    std::cout << "========================================\n\n";

    int K;
    std::cout << "Введите код клиента K: ";
    K = inputIntRange(10, 99);

    int N;
    std::cout << "Введите количество записей N: ";
    N = inputIntRange(1, 1000);

    ClientRecord* records = new ClientRecord[N];

    std::cout << "\nВведите " << N << " записей:\n";
    for (int i = 0; i < N; i++) {
        std::cout << "\nЗапись " << i + 1 << ":\n";

        std::cout << "Продолжительность занятий (1-30 часов): ";
        records[i].hours = inputIntRange(1, 30);

        std::cout << "Год (2000-2010): ";
        records[i].year = inputIntRange(2000, 2010);

        std::cout << "Номер месяца (1-12): ";
        records[i].month = inputIntRange(1, 12);

        std::cout << "Код клиента (10-99): ";
        records[i].code = inputIntRange(10, 99);
    }

    int years[11];
    int yearCount = 0;

    for (int i = 0; i < N; i++) {
        if (records[i].code == K) {
            bool found = false;
            for (int j = 0; j < yearCount; j++) {
                if (years[j] == records[i].year) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                years[yearCount] = records[i].year;
                yearCount++;
            }
        }
    }

    std::cout << "\n========================================\n";
    std::cout << "РЕЗУЛЬТАТЫ ДЛЯ КЛИЕНТА С КОДОМ " << K << ":\n";
    std::cout << "========================================\n";

    if (yearCount == 0) {
        std::cout << "Нет данных\n";
    }
    else {
        for (int i = 0; i < yearCount - 1; i++) {
            for (int j = 0; j < yearCount - i - 1; j++) {
                if (years[j] < years[j + 1]) {
                    int temp = years[j];
                    years[j] = years[j + 1];
                    years[j + 1] = temp;
                }
            }
        }

        std::cout << "Год  Месяц  Часы\n";
        std::cout << "----------------\n";

        for (int y = 0; y < yearCount; y++) {
            int maxHours = -1;
            int bestMonth = 13;

            for (int i = 0; i < N; i++) {
                if (records[i].code == K && records[i].year == years[y]) {
                    if (records[i].hours > maxHours) {
                        maxHours = records[i].hours;
                        bestMonth = records[i].month;
                    }
                    else if (records[i].hours == maxHours && records[i].month < bestMonth) {
                        bestMonth = records[i].month;
                    }
                }
            }

            std::cout << std::setw(4) << years[y] << "  ";
            std::cout << std::setw(5) << bestMonth << "  ";
            std::cout << std::setw(5) << maxHours << "\n";
        }
    }

    delete[] records;
    std::cout << "========================================\n\n";
}

//Five15
void Five15() {
    std::cout << "\n========== ЗАДАНИЕ Five15 ==========\n";
    std::cout << "СОРТИРОВКА ДАННЫХ УЧЕНИКОВ\n";
    std::cout << "====================================\n\n";

    char inputFileName[100];
    char outputFileName[100];

    std::cin.ignore(1000, '\n');

    std::cout << "Введите имя входного файла (с данными учеников): ";
    std::cin.getline(inputFileName, 100);

    std::ifstream input(inputFileName);
    if (!input.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл '" << inputFileName << "'\n";
        std::cout << "Убедитесь, что файл существует в текущей директории.\n";
        return;
    }

    std::cout << "Введите имя выходного файла (для сохранения результатов): ";
    std::cin.getline(outputFileName, 100);

    std::ofstream output(outputFileName);
    if (!output.is_open()) {
        std::cout << "Ошибка: не удалось создать файл '" << outputFileName << "'\n";
        input.close();
        return;
    }

    Student students[100];
    int count = 0;

    std::cout << "\nЧтение данных из файла '" << inputFileName << "'...\n";
    while (input >> students[count].surname >> students[count].score) {
        count++;
        if (count >= 100) break;
    }
    input.close();

    if (count == 0) {
        std::cout << "Файл пуст или данные в неправильном формате.\n";
        output.close();
        return;
    }

    std::cout << "Прочитано " << count << " записей\n";

    std::cout << "Выполняется сортировка...\n";
    for (int i = 1; i < count; i++) {
        Student key = students[i];
        int left = 0;
        int right = i - 1;

        while (left <= right) {
            int mid = (left + right) / 2;

            if (students[mid].score < key.score) {
                left = mid + 1;
            }
            else if (students[mid].score == key.score) {
                if (strcmp(students[mid].surname, key.surname) > 0) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }
            else {
                right = mid - 1;
            }
        }

        for (int j = i - 1; j >= left; j--) {
            students[j + 1] = students[j];
        }

        students[left] = key;
    }

    output << "Фамилия          Балл\n";
    output << "=======================\n";

    for (int i = 0; i < count; i++) {
        output << std::left << std::setw(15) << students[i].surname;

        output << std::right << std::setw(3) << students[i].score << "\n";
    }

    output.close();

    std::cout << "\nРезультаты сортировки:\n";
    std::cout << "----------------------\n";
    for (int i = 0; i < count; i++) {
        std::cout << std::left << std::setw(15) << students[i].surname;
        std::cout << std::right << std::setw(3) << students[i].score << "\n";
    }

    std::cout << "\nОтсортированные данные сохранены в файл '" << outputFileName << "'\n";
    std::cout << "===============================================\n\n";
}

//StartLab
void StartLab() {
    std::cout << "**************************************************\n";
    std::cout << "*        ЛАБОРАТОРНАЯ РАБОТА №7                  *\n";
    std::cout << "**************************************************\n\n";

    int choice;

    do {
        std::cout << "ВЫБЕРИТЕ ЗАДАНИЕ ДЛЯ ВЫПОЛНЕНИЯ:\n";
        std::cout << "1. Sort5 - Сортировка методом простого выбора\n";
        std::cout << "2. ExamTaskC13 - Анализ посещаемости фитнес-центра\n";
        std::cout << "3. Five15 - Сортировка данных учеников\n";
        std::cout << "0. Выход\n";
        std::cout << "\nВаш выбор: ";

        choice = inputIntRange(0, 3);

        switch (choice) {
        case 1:
            Sort5();
            break;
        case 2:
            ExamTaskC13();
            break;
        case 3:
            Five15();
            break;
        case 0:
            std::cout << "\nВыход из программы...\n";
            break;
        }

        if (choice != 0) {
            std::cout << "\nНажмите Enter для возврата в меню...";
            std::cin.ignore(1000, '\n');
            std::cin.get();
            std::cout << "\n";
        }

    } while (choice != 0);

    std::cout << "**************************************************\n";
    std::cout << "*           РАБОТА ЗАВЕРШЕНА                    *\n";
    std::cout << "**************************************************\n";
}