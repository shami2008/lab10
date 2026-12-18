#include <iostream>  // для std::cout, std::cerr
#include <fstream>   // для std::ifstream (чтение файла)
#include <string>    // для std::string

// Функция читает файл построчно и выводит строки, содержащие слово "ERROR",
// с указанием номера строки.
void filterErrors(const std::string& filename) {
    // Открываем файл для чтения
    std::ifstream file(filename);

    // Проверяем, удалось ли открыть файл
    if (!file.is_open()) {
        std::cerr << "Файл не найден: " << filename << "\n";
        return; // выходим, если файл недоступен
    }

    std::string line;
    int lineNum = 0; // счётчик номера строки

    // Читаем файл построчно
    while (std::getline(file, line)) {
        lineNum++; // увеличиваем номер строки перед проверкой

        // Ищем подстроку "ERROR" в текущей строке
        // std::string::npos — специальное значение "не найдено"
        if (line.find("ERROR") != std::string::npos) {
            // Если найдено — выводим номер строки и саму строку
            std::cout << "Строка " << lineNum << ": " << line << "\n";
        }
    }
}

int main() {
    // Запускаем фильтрацию лог-файла app.log
    filterErrors("app.log");
    return 0;
}
