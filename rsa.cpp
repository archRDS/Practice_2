#include "rsa.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

// Расширенный алгоритм Евклида
uint64_t ext_euclid(uint64_t a, uint64_t b, uint64_t &u) {
    __int128_t x0 = 1, x1 = 0;
    __int128_t initial_b = b;
    __int128_t aa = a, bb = b;

    while (bb != 0) {
        __int128_t q = aa / bb;
        __int128_t temp = bb; 
        bb = aa % bb; 
        aa = temp;

        __int128_t next_x = x0 - q * x1;
        x0 = x1; 
        x1 = next_x;
    }

    // обрабатываем отрицательный результат по модулю b
    if (x0 < 0) {
        x0 = (x0 % initial_b + initial_b) % initial_b;
    }
    
    u = static_cast<uint64_t>(x0);
    return static_cast<uint64_t>(aa);
}

// Быстрое возведение в степень
uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (static_cast<__uint128_t>(res) * base) % mod;
        base = (static_cast<__uint128_t>(base) * base) % mod;
        exp >>= 1;
    }
    return res;
}

// Шифруем текст
string encrypt_text(string text, uint64_t e, uint64_t n) {
    string result = "";
    for (size_t i = 0; i < text.length(); i++) {
        // ВАЖНО: кастуем сначала к unsigned char, чтобы число было строго от 0 до 255
        uint64_t m = static_cast<unsigned char>(text[i]);
        uint64_t c = mod_pow(m, e, n);
        result += to_string(c) + " ";
    }
    return result;
}

// Расшифровываем текст
string decrypt_text(string cipher, uint64_t d, uint64_t n) {
    string result = "";
    stringstream ss(cipher);
    uint64_t c;
    while (ss >> c) {
        uint64_t m = mod_pow(c, d, n);
        // Возвращаем обратно в обычный char
        result += static_cast<char>(static_cast<unsigned char>(m));
    }
    return result;
}

// Шифруем файл
void encrypt_file(string input_path, string output_path, uint64_t e, uint64_t n) {
    // Открываем обязательно в ios::binary, чтобы Linux не портил переносы строк
    ifstream in(input_path, ios::binary);
    ofstream out(output_path);
    if (!in.is_open() || !out.is_open()) {
        throw runtime_error("Не могу открыть файлы!");
    }

    char ch;
    while (in.get(ch)) {
        // Защита от отрицательных кодов русских букв
        uint64_t m = static_cast<unsigned char>(ch);
        uint64_t c = mod_pow(m, e, n);
        out << c << " ";
    }
}

// Расшифровываем файл
void decrypt_file(string input_path, string output_path, uint64_t d, uint64_t n) {
    ifstream in(input_path);
    ofstream out(output_path, ios::binary); // Запись тоже в binary
    if (!in.is_open() || !out.is_open()) {
        throw runtime_error("Не могу открыть файлы!");
    }

    uint64_t c;
    while (in >> c) {
        uint64_t m = mod_pow(c, d, n);
        out.put(static_cast<char>(static_cast<unsigned char>(m)));
    }
}

bool is_prime_rsa(uint64_t num) {
    if (num < 2) return false;
    for (uint64_t i = 2; i * i <= num; ++i) {
        if (num % i == 0) return false;
    }
    return true;
}
