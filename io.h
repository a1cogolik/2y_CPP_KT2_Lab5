// io.h Ч безопасный консольный ввод/вывод и печать файлов.
#ifndef LAB5_IO_H_
#define LAB5_IO_H_

#include <string>
#include <vector>

namespace io {

int ReadInt(const std::string& prompt);
double ReadDouble(const std::string& prompt);
std::string ReadLine(const std::string& prompt);

void PrintBinaryIntFile(const std::string& filename);
void PrintTextFile(const std::string& filename);
void PrintMatrix(const std::vector<std::vector<int>>& matrix);

}  // namespace io

#endif  // LAB5_IO_H_