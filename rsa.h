#pragma once
#include <cstdint>
#include <string>

using namespace std;

// Наш единственный алгоритм Евклида
uint64_t ext_euclid(uint64_t a, uint64_t b, uint64_t &u);

// Возведение в степень
uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod);

// Функции для работы с текстом
string encrypt_text(string text, uint64_t e, uint64_t n);
string decrypt_text(string cipher, uint64_t d, uint64_t n);

// Функции для работы с файлами через обычные ifstream/ofstream
void encrypt_file(string input_path, string output_path, uint64_t e, uint64_t n);
void decrypt_file(string input_path, string output_path, uint64_t d, uint64_t n);

// Проверка на простоту
bool is_prime_rsa(uint64_t num);