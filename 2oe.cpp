#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <algorithm>

int main(){
    // Открываем файл "number.txt" для чтения
    std::ifstream file("number.txt");
    
    // Проверяем, удалось ли открыть файл; если нет — выходим с кодом ошибки 1
    if (!file.is_open()) return 1;
    
    // Вектор для хранения чисел, прочитанных из файла
    std::vector<double> numbers;
    double num; // Временная переменная для чтения очередного числа

    // Читаем числа из файла, пока это возможно, и добавляем их в вектор
    while( file>>num){
        numbers.push_back(num);
    }
    
    // Если файл пуст или не содержит чисел — выходим с ошибкой
    if (numbers.empty()) return 1;
    
    // Вычисляем сумму всех элементов вектора (начальное значение 0.0)
    double sum = std::accumulate(numbers.begin(),numbers.end(),0.0);
    
    // Вычисляем среднее арифметическое: сумма, делённая на количество элементов
    double avg = sum/numbers.size();
    
    // Находим максимальный элемент в векторе
    double maxVal = *std::max_element(numbers.begin(),numbers.end());
    
    // Выводим результаты на экран
    std::cout << "Сумма:" << sum << "\n";     // Сумма всех чисел
    std::cout << "Среднее:" << avg << "\n";   // Среднее арифметическое
    std::cout << "Максимум:" << maxVal << "\n"; // Максимальное значение

    return 0; // Успешное завершение программы
}
