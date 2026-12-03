// tasks.cpp — реализация всех заданий варианта 13.
#include "tasks.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

#include "io.h"

namespace {

std::mt19937& Rng() {
  static std::mt19937 rng(std::random_device{}());
  return rng;
}

}  // namespace

void FileTasks::RunTask113() {
  int count = io::ReadInt(
      "Введите количество случайных чисел для task1_13_input.bin: ");
  while (count <= 0) {
    count = io::ReadInt("Количество должно быть положительным: ");
  }

  const std::string input_filename = "task1_13_input.bin";
  const std::string output_filename = "task1_13_output.bin";

  GenerateBinaryNumbers(input_filename, count, 1, 10);
  io::PrintBinaryIntFile(input_filename);

  SolveTask113(input_filename, output_filename);
  io::PrintBinaryIntFile(output_filename);
}

void FileTasks::GenerateBinaryNumbers(const std::string& filename, int count,
                                      int min_value, int max_value) {
  std::ofstream out(filename, std::ios::binary | std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(min_value, max_value);
  for (int i = 0; i < count; ++i) {
    int value = dist(Rng());
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
}

void FileTasks::SolveTask113(const std::string& input_filename,
                             const std::string& output_filename) {
  std::ifstream in(input_filename, std::ios::binary);
  if (!in) {
    std::cout << "Не удалось открыть файл " << input_filename << "\n";
    return;
  }

  std::ofstream out(output_filename, std::ios::binary | std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << output_filename << "\n";
    return;
  }

  std::unordered_set<int> seen;
  int value = 0;
  int written = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    if (seen.insert(value).second) {
      out.write(reinterpret_cast<const char*>(&value), sizeof(value));
      ++written;
    }
  }

  std::cout << "Записано уникальных чисел: " << written << "\n";
}

void FileTasks::RunTask213() {
  int n = io::ReadInt("Введите размер квадратной матрицы n: ");
  while (n <= 0) {
    n = io::ReadInt("Размер матрицы должен быть положительным: ");
  }

  int count = io::ReadInt("Введите количество случайных чисел в файле: ");
  while (count < 0) {
    count = io::ReadInt("Количество не может быть отрицательным: ");
  }

  const std::string filename = "task2_13_input.bin";
  GenerateBinaryNumbers(filename, count, -100, 100);
  io::PrintBinaryIntFile(filename);

  SolveTask213(filename, n);
}

std::vector<int> FileTasks::ReadBinaryInts(const std::string& filename) {
  std::vector<int> values;
  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return values;
  }

  int value = 0;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    values.push_back(value);
  }
  return values;
}

void FileTasks::SolveTask213(const std::string& filename, int n) {
  const std::vector<int> values = ReadBinaryInts(filename);

  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));
  const int total = n * n;
  const int fill_count = std::min(total, static_cast<int>(values.size()));
  for (int i = 0; i < fill_count; ++i) {
    matrix[i / n][i % n] = values[i];
  }

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      if (matrix[i][j] % 2 != 0) {
        int abs_value = std::abs(matrix[i][j]);
        while (abs_value >= 10) {
          abs_value /= 10;
        }
        matrix[i][j] = abs_value;
      }
    }
  }

  std::cout << "Матрица после замены нечетных элементов на их первую цифру:\n";
  io::PrintMatrix(matrix);
}

void FileTasks::RunTask313() {
  const std::string filename = "toys_default.bin";
  int count = io::ReadInt("Введите количество случайных записей: ");
  while (count <= 0) {
    count = io::ReadInt("Количество должно быть положительным: ");
  }
  GenerateRandomToyFile(filename, count);

  PrintToyFile(filename);
  SolveTask313(filename);
}

void FileTasks::FillToyFileManually(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary | std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  for (int i = 0; i < count; ++i) {
    Toy toy{};
    std::cout << "Запись " << (i + 1) << ":\n";

    const std::string name = io::ReadLine("  Название игрушки: ");
    strncpy_s(toy.name, sizeof(toy.name), name.c_str(), _TRUNCATE);

    toy.price = io::ReadDouble("  Цена: ");
    toy.min_age = io::ReadInt("  Минимальный возраст: ");
    toy.max_age = io::ReadInt("  Максимальный возраст: ");

    while (toy.max_age < toy.min_age) {
      std::cout << "Максимальный возраст не должен быть меньше минимального.\n";
      toy.max_age = io::ReadInt("  Максимальный возраст: ");
    }

    out.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
}

void FileTasks::GenerateRandomToyFile(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary | std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> letter_dist(0xE0, 0xFF);  // 'а'..'я'
  std::uniform_int_distribution<int> price_index_dist(
      0, 19);  // 500..10000 step 500
  std::uniform_int_distribution<int> lower_age_dist(0, 18);

  for (int i = 0; i < count; ++i) {
    Toy toy{};

    // Название строго из 5 строчных русских букв.
    for (int j = 0; j < 5; ++j) {
      toy.name[j] = static_cast<char>(letter_dist(Rng()));
    }
    toy.name[5] = '\0';

    // Цена: 500, 1000, ..., 10000.
    toy.price = 500.0 + 500.0 * price_index_dist(Rng());

    toy.min_age = lower_age_dist(Rng());
    if (toy.min_age == 18) {
      toy.max_age = 100;
    } else {
      std::uniform_int_distribution<int> upper_age_dist(toy.min_age + 1, 18);
      toy.max_age = upper_age_dist(Rng());
    }

    out.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
}

void FileTasks::PrintToyFile(const std::string& filename) {
  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  std::cout << "Содержимое " << filename << ":\n";
  Toy toy{};
  int index = 1;
  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    std::cout << index << ": " << toy.name << " | цена " << toy.price
              << " | возраст " << toy.min_age << "-" << toy.max_age << "\n";
    ++index;
  }

  if (index == 1) {
    std::cout << "(пусто)\n";
  }
}

void FileTasks::SolveTask313(const std::string& filename) {
  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  Toy toy{};
  double max_price = 0.0;
  bool found = false;
  std::vector<std::string> names;

  while (in.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    const bool suitable = toy.min_age <= 2 && toy.max_age >= 3;
    if (!suitable) {
      continue;
    }

    if (!found || toy.price > max_price + 1e-9) {
      found = true;
      max_price = toy.price;
      names.clear();
      names.push_back(toy.name);
    } else if (std::fabs(toy.price - max_price) <= 1e-9) {
      names.push_back(toy.name);
    }
  }

  if (!found) {
    std::cout << "Нет игрушек, подходящих детям двух-трех лет.\n";
    return;
  }

  std::cout << "Самая дорогая игрушка для детей 2-3 лет: ";
  for (size_t i = 0; i < names.size(); ++i) {
    if (i != 0) {
      std::cout << ", ";
    }
    std::cout << names[i];
  }
  std::cout << " (цена " << max_price << ")\n";
}

void FileTasks::RunTask413() {
  std::string filename = io::ReadLine(
      "Введите имя файла для задания 4 (Enter — task4_13_input.txt): ");
  if (filename.empty()) {
    filename = "task4_13_input.txt";
  }

  int count = io::ReadInt("Введите количество случайных чисел: ");
  while (count <= 0) {
    count = io::ReadInt("Количество должно быть положительным: ");
  }

  GenerateTextIntsOnePerLine(filename, count, -100, 100);
  io::PrintTextFile(filename);

  int digit = io::ReadInt("Введите цифру (0-9): ");
  while (digit < 0 || digit > 9) {
    digit = io::ReadInt("Цифра должна быть от 0 до 9: ");
  }

  SolveTask413(filename, digit);
}

void FileTasks::GenerateTextIntsOnePerLine(const std::string& filename,
                                           int count, int min_value,
                                           int max_value) {
  std::ofstream out(filename, std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(min_value, max_value);
  for (int i = 0; i < count; ++i) {
    out << dist(Rng()) << "\n";
  }
}

void FileTasks::SolveTask413(const std::string& filename, int digit) {
  std::ifstream in(filename);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  long long sum = 0;
  int found_count = 0;
  int total_count = 0;
  int value = 0;

  while (in >> value) {
    ++total_count;
    if (std::abs(value) % 10 == digit) {
      sum += value;
      ++found_count;
    }
  }

  if (total_count == 0) {
    std::cout << "Файл пуст.\n";
    return;
  }

  std::cout << "Сумма элементов, оканчивающихся на " << digit << ": " << sum
            << " (найдено " << found_count << ")\n";
}

void FileTasks::RunTask513() {
  std::string filename = io::ReadLine(
      "Введите имя файла для задания 5 (Enter — task5_13_input.txt): ");
  if (filename.empty()) {
    filename = "task5_13_input.txt";
  }

  int lines = io::ReadInt("Введите количество строк: ");
  while (lines <= 0) {
    lines = io::ReadInt("Количество строк должно быть положительным: ");
  }

  GenerateTextIntsSeveralPerLine(filename, lines, -50, 50);
  io::PrintTextFile(filename);

  SolveTask513(filename);
}

void FileTasks::GenerateTextIntsSeveralPerLine(const std::string& filename,
                                               int lines, int min_value,
                                               int max_value) {
  std::ofstream out(filename, std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(min_value, max_value);
  std::uniform_int_distribution<int> per_line_dist(1, 5);

  for (int i = 0; i < lines; ++i) {
    const int per_line = per_line_dist(Rng());
    for (int j = 0; j < per_line; ++j) {
      out << dist(Rng());
      if (j + 1 < per_line) {
        out << ' ';
      }
    }
    out << '\n';
  }
}

void FileTasks::SolveTask513(const std::string& filename) {
  std::ifstream in(filename);
  if (!in) {
    std::cout << "Не удалось открыть файл " << filename << "\n";
    return;
  }

  int value = 0;
  int first = 0;
  int min_value = 0;
  bool has_first = false;

  while (in >> value) {
    if (!has_first) {
      first = value;
      min_value = value;
      has_first = true;
    } else if (value < min_value) {
      min_value = value;
    }
  }

  if (!has_first) {
    std::cout << "Файл пуст.\n";
    return;
  }

  std::cout << "Первый элемент: " << first << ", минимальный: " << min_value
            << ", разность первого и минимального: " << (first - min_value)
            << "\n";
}

void FileTasks::RunTask613() {
  std::string input_filename;
  if (!PrepareTextFile613(&input_filename)) {
    return;
  }

  io::PrintTextFile(input_filename);

  const std::string output_filename = "text_no_punctuation_13.txt";
  SolveTask613(input_filename, output_filename);
  io::PrintTextFile(output_filename);
}

bool FileTasks::PrepareTextFile613(std::string* filename) {
  const std::string user_filename = io::ReadLine(
      "Введите имя исходного текстового файла "
      "(Enter — text_default.txt): ");

  if (!user_filename.empty()) {
    std::ifstream check(user_filename);
    if (!check) {
      std::cout << "Не удалось открыть файл " << user_filename << "\n";
      return false;
    }

    int line_count_in_file = 0;
    std::string line;
    while (std::getline(check, line)) {
      ++line_count_in_file;
    }

    if (line_count_in_file == 0) {
      std::cout << "Файл пуст.\n";
      return false;
    }

    *filename = user_filename;
    return true;
  }

  *filename = "text_default.txt";
  int line_count = io::ReadInt("Введите количество случайных строк: ");
  while (line_count <= 0) {
    line_count = io::ReadInt("Количество строк должно быть положительным: ");
  }

  GenerateRandomTextFile(*filename, line_count);
  return true;
}

void FileTasks::GenerateRandomTextFile(const std::string& filename,
                                       int line_count) {
  std::ofstream out(filename, std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << filename << "\n";
    return;
  }

  const std::string punctuation = ".,;:!?";
  const int fixed_length = 20;  // все строки длиной 20
  std::uniform_int_distribution<int> letter_dist(0xE0, 0xFF);  // 'а'..'я'
  std::uniform_int_distribution<int> type_dist(0, 9);
  std::uniform_int_distribution<int> punct_dist(
      0, static_cast<int>(punctuation.size()) - 1);

  for (int i = 0; i < line_count; ++i) {
    for (int j = 0; j < fixed_length; ++j) {
      const int type = type_dist(Rng());
      if (type <= 6) {
        out << static_cast<char>(letter_dist(Rng()));
      } else if (type <= 8) {
        out << ' ';
      } else {
        out << punctuation[punct_dist(Rng())];
      }
    }
    out << '\n';
  }
}

bool FileTasks::HasPunctuation(const std::string& line) {
  const std::string punctuation = ".,;:!?-()[]{}\"'/\\";
  for (char ch : line) {
    if (punctuation.find(ch) != std::string::npos) {
      return true;
    }
  }
  return false;
}

void FileTasks::SolveTask613(const std::string& input_filename,
                             const std::string& output_filename) {
  std::ifstream in(input_filename);
  if (!in) {
    std::cout << "Не удалось открыть файл " << input_filename << "\n";
    return;
  }

  std::ofstream out(output_filename, std::ios::trunc);
  if (!out) {
    std::cout << "Не удалось создать файл " << output_filename << "\n";
    return;
  }

  int copied = 0;
  std::string line;

  while (std::getline(in, line)) {
    if (!HasPunctuation(line)) {
      out << line << "\n";
      ++copied;
    }
  }

  std::cout << "Записано строк без знаков препинания: " << copied << "\n";
}