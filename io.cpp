// io.cpp — реализация безопасного ввода/вывода.
#include "io.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace io {

int ReadInt(const std::string& prompt) {
  while (true) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::cin.clear();
      continue;
    }

    std::istringstream iss(line);
    int value = 0;
    char extra = '\0';
    if (iss >> value && !(iss >> extra)) {
      return value;
    }

    std::cout << "Ошибка ввода. Повторите.\n";
  }
}

double ReadDouble(const std::string& prompt) {
  while (true) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
      std::cin.clear();
      continue;
    }

    std::istringstream iss(line);
    double value = 0.0;
    char extra = '\0';
    if (iss >> value && !(iss >> extra)) {
      return value;
    }

    std::cout << "Ошибка ввода. Повторите.\n";
  }
}

std::string ReadLine(const std::string& prompt) {
  std::cout << prompt;
  std::string line;
  std::getline(std::cin, line);
  return line;
}

void PrintBinaryIntFile(const std::string& filename) {
  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  std::cout << "Содержимое " << filename << ": ";
  int value = 0;
  bool first = true;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << value;
    first = false;
  }

  if (first) {
    std::cout << "(пусто)";
  }
  std::cout << "\n";
}

void PrintTextFile(const std::string& filename) {
  std::ifstream in(filename);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  std::cout << "Содержимое " << filename << ":\n";
  std::string line;
  int index = 1;
  while (std::getline(in, line)) {
    std::cout << index << ": " << line << "\n";
    ++index;
  }

  if (index == 1) {
    std::cout << "(пусто)\n";
  }
}

void PrintMatrix(const std::vector<std::vector<int>>& matrix) {
  for (const auto& row : matrix) {
    for (int value : row) {
      std::cout << std::setw(5) << value;
    }
    std::cout << "\n";
  }
}

}  // namespace io