#include <iostream>   // для std::cout, std::cerr
#include <fstream>    // для std::ifstream (чтение файла)
#include <sstream>    // для std::stringstream (разбор строки)
#include <string>     // для std::string
#include <vector>     // для std::vector (хранение списков)
#include <numeric>    // для std::accumulate (сумма элементов)

// Функция читает файл, извлекает ФИО и оценку из каждой строки,
// вычисляет средний балл и выводит список отличников.
void filterocen(const std::string& filename) {
    // Открываем файл для чтения
    std::ifstream file(filename);

    // Проверяем, удалось ли открыть файл
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть " << filename << "\n";
        return; // выходим, если файл недоступен
    }

    std::vector<double> grades;        // сюда складываем оценки
    std::vector<std::string> names;    // сюда складываем ФИО (параллельно оценкам)

    std::string line;

    // Читаем файл построчно
    while (std::getline(file, line)) {
        std::stringstream ss(line);    // поток для разбора строки по словам
        std::string word;
        std::string fullName;          // накопленное ФИО (все слова, кроме последнего)
        std::string lastWord;          // последнее слово в строке (предположительно оценка)

        // Разбиваем строку на слова
        while (ss >> word) {
            // Все предыдущие слова добавляем в ФИО
            if (!lastWord.empty()) {
                fullName += lastWord + " ";
            }
            lastWord = word;           // текущее слово станет "предыдущим" на следующей итерации
        }

        // Пустая строка — пропускаем
        if (lastWord.empty()) continue;

        try {
            // Пытаемся преобразовать последнее слово в число (оценку)
            double grade = std::stod(lastWord);

            // Проверяем, что оценка в допустимом диапазоне 1..5
            if (grade >= 1 && grade <= 5) {
                grades.push_back(grade);   // сохраняем оценку
                names.push_back(fullName); // сохраняем соответствующее ФИО
            }
        } catch (...) {
            // Если последнее слово не число — просто пропускаем строку
        }
    }

    // Если корректных оценок не найдено — сообщаем и выходим
    if (grades.empty()) {
        std::cout << "Нет корректных оценок\n";
        return;
    }

    // Считаем сумму всех оценок и выводим средний балл
    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    std::cout << "Средний балл: " << sum / grades.size() << "\n";

    // Выводим имена студентов, у которых оценка равна 5 (отличники)
    std::cout << "Отличники: ";
    for (size_t i = 0; i < grades.size(); ++i) {
        if (grades[i] == 5) {
            std::cout << names[i] << " ";
        }
    }
    std::cout << "\n";
}

int main() {
    // Запускаем обработку файла elg.txt
    filterocen("elg.txt");
    return 0;
}
