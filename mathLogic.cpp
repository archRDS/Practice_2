#include "mathLogic.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// Криптостойкое умножение по модулю (защита от переполнения при a * b)
static uint64_t safe_mul_mod(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)((unsigned __int128)a * b % m);
}

bool is_prime(uint64_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

uint64_t mod_exp_fermat(uint64_t a, uint64_t x, uint64_t p) {
    if (!is_prime(p)) {
        throw invalid_argument("Модуль p должен быть простым числом.");
    }
    
    uint64_t a_mod = a % p;
    if (a_mod == 0) {
        throw invalid_argument("Основание a не должно быть кратно p.");
    }

    uint64_t reduced_x = x % (p - 1);
    
    cout << "\tАлгоритм с теоремой Ферма\n";
    cout << "Проверка: p=" << p << " (простое), a mod p = " << a_mod << " != 0.\n";
    cout << "Снижение степени: x mod (p-1) = " << x << " mod " << (p - 1) << " = " << reduced_x << ".\n";
    cout << "Вычисление " << a_mod << "^" << reduced_x << " mod " << p << ":\n";

    uint64_t res = 1;
    uint64_t base = a_mod;
    uint64_t exp = reduced_x;
    int step = 1;

    while (exp > 0) {
        cout << "  Шаг " << step << ": exp=" << exp << ", base=" << base << ", res=" << res;
        if (exp % 2 == 1) {
            uint64_t old_res = res;
            res = safe_mul_mod(res, base, p);
            cout << " -> exp нечетный: res = (" << old_res << "*" << base << ") mod " << p << " = " << res;
        }
        cout << "\n";
        
        uint64_t old_base = base;
        base = safe_mul_mod(base, base, p);
        exp /= 2;
        cout << "           -> base = (" << old_base << "^2) mod " << p << " = " << base << ", exp = " << exp << "\n";
        step++;
    }
    cout << "Результат: " << res << "\n\n";
    return res;
}

uint64_t mod_exp_binary(uint64_t a, uint64_t x, uint64_t p) {
    cout << "\tБинарное возведение в степень\n";
    cout << "Начало: a=" << a << ", x=" << x << ", p=" << p << "\n";
    
    uint64_t resBinary = 1;
    uint64_t base = a % p;
    uint64_t exp = x;
    int step = 1;

    cout << "Инициализация: res=1, base=" << base << ", exp=" << exp << "\n";

    while (exp > 0) {
        cout << "  Шаг " << step << ": exp=" << exp << ", base=" << base << ", res=" << resBinary;
        if (exp % 2 == 1) {
            uint64_t old_res = resBinary;
            resBinary = safe_mul_mod(resBinary, base, p);
            cout << " => exp нечетный: res = (" << old_res << "*" << base << ") mod " << p << " = " << resBinary;
        } else {
            cout << " => exp четный: res без изменений";
        }
        cout << "\n";
        
        uint64_t old_base = base;
        base = safe_mul_mod(base, base, p);
        exp /= 2;
        cout << "           => base = (" << old_base << "^2) mod " << p << " = " << base << ", exp = " << exp << "\n";
        step++;
    }
    cout << "Результат: " << resBinary << "\n\n";
    return resBinary;
}
