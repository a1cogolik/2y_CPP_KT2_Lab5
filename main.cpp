// main.cpp — точка входа, настройка локали и меню лабораторной работы №5.
#ifdef _WIN32
#include <windows.h>
#endif

#include <clocale>
#include <iostream>

#include "io.h"
#include "tasks.h"

int main() {
#ifdef _WIN32
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);
  if (std::setlocale(LC_ALL, "Russian") == nullptr) {
    std::setlocale(LC_ALL, "ru-RU");
  }
#else
  if (std::setlocale(LC_ALL, "ru_RU.UTF-8") == nullptr) {
    if (std::setlocale(LC_ALL, "ru_RU") == nullptr) {
      std::setlocale(LC_ALL, "");
    }
  }
#endif

  while (true) {
    std::cout << "\n=== Лабораторная работа №5, вариант 13 ===\n";
    std::cout << "1 — Задание 1.13 (бинарный файл: уникальные числа)\n";
    std::cout << "2 — Задание 2.13 (матрица n×n)\n";
    std::cout << "3 — Задание 3.13 (самая дорогая игрушка для 2-3 лет)\n";
    std::cout << "4 — Задание 4.13 (сумма чисел)\n";
    std::cout << "5 — Задание 5.13 (разность первого и минимального)\n";
    std::cout << "6 — Задание 6.13 (строки без знаков препинания)\n";
    std::cout << "0 — Выход\n";

    const int choice = io::ReadInt("Выберите пункт: ");
    switch (choice) {
      case 0:
        return 0;
      case 1:
        FileTasks::RunTask113();
        break;
      case 2:
        FileTasks::RunTask213();
        break;
      case 3:
        FileTasks::RunTask313();
        break;
      case 4:
        FileTasks::RunTask413();
        break;
      case 5:
        FileTasks::RunTask513();
        break;
      case 6:
        FileTasks::RunTask613();
        break;
      default:
        std::cout << "Нет такого пункта меню.\n";
        break;
    }
  }
}