#include "fraction.h"
#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

void solve_diophantine(int64_t A, int64_t B, int64_t D) {
    int64_t orig_A = A;
    int64_t orig_B = B;

    // Алгоритм Евклида для поиска всех q
    vector<int64_t> q;
    cout << "Шаг 1. Алгоритм Евклида(поиск неполных частных q)" << endl;
    
    int64_t temp_A = A;
    int64_t temp_B = B;
    while (temp_B != 0) {
        int64_t quotient = temp_A / temp_B;
        int64_t remainder = temp_A % temp_B;
        
        cout << "  " << temp_A << " = " << quotient << " * " << temp_B << " + " << remainder << "  --> q = " << quotient << endl;
        
        q.push_back(quotient);
        temp_A = temp_B;
        temp_B = remainder;
    }

    uint64_t gcd = temp_A;
    cout << "НОД(" << orig_A << ", " << orig_B << ") = " << gcd << endl << endl;

    if (D % gcd != 0) {
        throw runtime_error("Решений нет: D не делится на НОД.");
    }

    //Вывод цепной дроби
    cout << "Шаг 2. Представление в виде цепной дроби" << endl;
    cout << "  " << orig_A << "/" << orig_B << " = [";
    for (size_t i = 0; i < q.size(); i++) {
        cout << q[i] << (i == 0 ? "; " : (i == q.size() - 1 ? "" : ", "));
    }
    cout << "]" << endl << endl;

    cout << "Шаг 3. Заполнение таблицы подходящих дробей" << endl;
    
    size_t n = q.size();
    vector<int64_t> P(n + 2);
    vector<int64_t> Q(n + 2);

    // Базовые начальные значения для алгоритма дробей
    P[0] = 0; P[1] = 1; 
    Q[0] = 1; Q[1] = 0; 

    // Считаем P и Q по формулам
    for (size_t i = 0; i < n; i++) {
        P[i + 2] = q[i] * P[i + 1] + P[i];
        Q[i + 2] = q[i] * Q[i + 1] + Q[i];
    }

    cout << "  k\t|\tq\t|\tP\t|\tQ" << endl;
    cout << "---------------------------------------------------------" << endl;
    cout << "  -2\t|\t-\t|\t" << P[0] << "\t|\t" << Q[0] << endl;
    cout << "  -1\t|\t-\t|\t" << P[1] << "\t|\t" << Q[1] << endl;
    
    for (size_t i = 0; i < n; i++) {
        cout << "  " << i << "\t|\t" << q[i] << "\t|\t" << P[i + 2] << "\t|\t" << Q[i + 2] << endl;
    }
    cout << endl;

    cout << "Шаг 4. Нахождение решения уравнения" << endl;
    
    int64_t P_prev = P[n];     
    int64_t Q_prev = Q[n];     
    
    cout << "  Последняя подходящая дробь: " << P[n+1] << "/" << Q[n+1] << " (это исходная дробь)" << endl;
    cout << "  Предпоследняя подходящая дробь: " << P_prev << "/" << Q_prev << endl;

    // Определяем знаки корней на основе длины цепной дроби (n)
    int64_t sign = (n % 2 == 0) ? -1 : 1;

    int64_t a = Q_prev * sign;
    int64_t b = -P_prev * sign;

    // Масштабируем под наше D
    int64_t scale = D / gcd;
    a *= scale;
    b *= scale;

    cout << "  Проверка: " << orig_A << "*(" << a << ") + " << orig_B << "*(" << b << ") = " 
         << (orig_A * a + orig_B * b) << endl << endl;

    cout << "  a = " << a << endl;
    cout << "  b = " << b << endl;
}
