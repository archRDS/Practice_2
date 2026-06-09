#include "gcdreverse.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>

uint64_t gcd_reverse(uint64_t c, uint64_t m) {
    cout << c << " * d mod " << m << " = 1\n";
    
    cout << "r - остаток от деления;\n";
    cout << "t - коэффициент (на каждом шаге);\n";
    cout << "q - целая часть от деления\n\n";

    // Проверка входных данных
    if (c <= 0 || c >= m) {
        cout << "Ошибка: 'c' должно быть в диапазоне 0 < c < m\n";
        throw invalid_argument("Некорректные входные данные");
    }

    // Инициализация переменных
    int64_t t = 0, newt = 1;
    uint64_t r = m, newr = c;

    // Заголовок таблицы - используем t и newt (как в алгоритме)
    cout << left << setw(12) << "r" 
         << setw(12) << "newr" 
         << setw(12) << "t"      // ИСПРАВЛЕНО: было "d"
         << setw(12) << "newt"   // ИСПРАВЛЕНО: было "newd"
         << setw(12) << "q" << "\n";
    cout << string(60, '-') << "\n";
    
    // Вывод начальных значений
    cout << left << setw(12) << r 
         << setw(12) << newr 
         << setw(12) << t 
         << setw(12) << newt << "\n";

    while (newr != 0) {
        uint64_t q = r / newr;
        
        // Вычисления
        int64_t tmp_t = t;
        t = newt;
        newt = tmp_t - static_cast<int64_t>(q) * newt;
        
        uint64_t tmp_r = r;
        r = newr;
        newr = tmp_r - q * newr;
        
        // Вывод текущего шага
        cout << left << setw(12) << r 
             << setw(12) << newr 
             << setw(12) << t 
             << setw(12) << newt 
             << q << "\n";
    }

    cout << "\n";
    
    if (r != 1) {
        cout << "Ошибка: НОД(c, m) = " << r << " != 1\n";
        cout << "Числа не взаимно просты, обратный элемент не существует.\n";
        throw invalid_argument("Обратный элемент не существует (НОД != 1)");
    }

    // t содержит обратный элемент (может быть отрицательным)
    int64_t d_signed = t;
    if (d_signed < 0) {
        d_signed += static_cast<int64_t>(m);
    }
    uint64_t d = static_cast<uint64_t>(d_signed);

    cout << "t = " << t << "\n";  // Показываем значение t до корректировки
    if (t < 0) {
        cout << "t < 0, поэтому d = t + m = " << d << "\n";
    } else {
        cout << "d = t = " << d << "\n";
    }
    
    // Проверка
    uint64_t check = (uint64_t)(((unsigned __int128)c * d) % m);
    cout << "Проверка: " << c << " * " << d << " mod " << m << " = " << check << "\n";
    
    if (check != 1) {
        throw runtime_error("Критическая ошибка: проверка не прошла");
    }

    cout << "Результат подтвержден.\n\n";
    return d;
}