// tasks.h — класс FileTasks со статическими методами для лабораторной работы
// №5.
#ifndef LAB5_TASKS_H_
#define LAB5_TASKS_H_

#include <string>
#include <vector>

class FileTasks {
 public:
  static void RunTask113();
  static void RunTask213();
  static void RunTask313();
  static void RunTask413();
  static void RunTask513();
  static void RunTask613();

 private:
  struct Toy {
    char name[50];
    double price;
    int min_age;
    int max_age;
  };

  // Задание 1.13.
  static void GenerateBinaryNumbers(const std::string& filename, int count,
                                    int min_value, int max_value);
  static void SolveTask113(const std::string& input_filename,
                           const std::string& output_filename);

  // Задание 2.13.
  static std::vector<int> ReadBinaryInts(const std::string& filename);
  static void SolveTask213(const std::string& filename, int n);

  // Задание 3.13.
  static void FillToyFileManually(const std::string& filename, int count);
  static void GenerateRandomToyFile(const std::string& filename, int count);
  static void PrintToyFile(const std::string& filename);
  static void SolveTask313(const std::string& filename);

  // Задание 4.13.
  static void GenerateTextIntsOnePerLine(const std::string& filename, int count,
                                         int min_value, int max_value);
  static void SolveTask413(const std::string& filename, int digit);

  // Задание 5.13.
  static void GenerateTextIntsSeveralPerLine(const std::string& filename,
                                             int lines, int min_value,
                                             int max_value);
  static void SolveTask513(const std::string& filename);

  // Задание 6.13.
  static bool PrepareTextFile613(std::string* filename);
  static void GenerateRandomTextFile(const std::string& filename,
                                     int line_count);
  static bool HasPunctuation(const std::string& line);
  static void SolveTask613(const std::string& input_filename,
                           const std::string& output_filename);
};

#endif  // LAB5_TASKS_H_