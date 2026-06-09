
#include <iostream>
#include <stdexcept>
#include <limits>

// Подключаем заголовки всех модулей
#include "mathLogic.h"
#include "gcdLogic.h"
#include "gcdreverse.h"
#include "rsa.h"
#include "fraction.h"

using namespace std;

// Вспомогательные функции меню 

// Очистка буфера ввода после сбоя cin
static void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ждём Enter перед возвратом в меню
static void waitForEnter() {
    cout << "\nНажмите Enter для возврата в меню...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Задание 1: возведение в степень по модулю 

static void runModularExponentiation() {
    cout << "Задание 1: a^x mod p\n";


    uint64_t base, exponent, modulus;

    cout << "Введите основание a: ";
    cin >> base;
    cout << "Введите степень x: ";
    cin >> exponent;
    cout << "Введите модуль p (простое число): ";
    cin >> modulus;
    cout << "\n";

    uint64_t fermatResult = 0;
    uint64_t binaryResult = 0;
    bool fermatSuccess = false;

    try {
        fermatResult = mod_exp_fermat(base, exponent, modulus);
        fermatSuccess = true;
    } catch (const exception& err) {
        cerr << "Ошибка в алгоритме Ферма: " << err.what() << "\n\n";
    }

    binaryResult = mod_exp_binary(base, exponent, modulus);

    cout << "Сравниваем полученные значения:\n";
    if (fermatSuccess) {
        if (fermatResult == binaryResult) {
            cout << "Результаты совпадают: " << binaryResult << "\n";
        } else {
            cout << "Результаты различны! Ферма=" << fermatResult
                 << ", Бинарный=" << binaryResult << "\n";
        }
    } else {
        cout << "Алгоритм Ферма не выполнен (условия теоремы не соблюдены)\n";
        cout << "Результат бинарного возведения: " << binaryResult << "\n";
    }
}

// ─── Задание 2: обратный элемент (расширенный алгоритм Евклида, метод UV) ──

static void runInverseElementUV() {
    cout << "Задание 2: c * d mod m = 1 (метод U/V)\n";

    int64_t c, m;
    cout << "Введите основание c: ";
    cin >> c;
    cout << "Введите модуль m: ";
    cin >> m;
    cout << "\n";

    cout << c << " * d mod " << m << " = 1\nРешаем через u и v\n";
    cout << "\nr - остаток; d - коэффициент для " << c
         << "; v - коэффициент для " << m << "; q - целая часть\n";

    int64_t inverse = check(c, m);
    if (inverse != -1) {
        cout << "d = " << inverse << "\n";
        cout << "Проверка: " << c << " * " << inverse << " mod " << m
             << " = " << (c * inverse) % m << "\n";
    } else {
        cout << "НОД != 1, обратный элемент не существует.\n";
        cout << "Проверка: " << c << " * " << inverse << " mod " << m
             << " = " << (c * (inverse % m + m) % m) % m << "\n";
    }
}

// Задание 3: обратный элемент (метод на основе таблицы r/t)

static void runInverseElementRT() {
    cout << "Задание 3: c^(-1) mod m = d  (метод r/t)\n";

    uint64_t c, m;
    cout << "Введите число c: ";
    cin >> c;
    cout << "Введите модуль m: ";
    cin >> m;
    cout << "\n";

    cout << "Расширенный алгоритм Евклида для вычисления обратного числа\n";

    try {
        uint64_t inverse = gcd_reverse(c, m);
        cout << ">>> d = " << inverse << "\n";
    } catch (const exception& err) {
        cerr << "Ошибка: " << err.what() << "\n";
    }
}

// Задание 4: RSA 

static void runRsa() {
    cout << "Задание 4: RSA шифрование\n";

    try {
        uint64_t primeP, primeQ;
        cout << "Рекомендуется пара (17, 19) и выше для корректной работы с русской локалью\n";
        cout << "Введи p: ";
        cin >> primeP;
        cout << "Введи q: ";
        cin >> primeQ;

        if (!is_prime_rsa(primeP) || !is_prime_rsa(primeQ)) {
            throw invalid_argument("p и q должны быть простыми числами!");
        }

        uint64_t modulus  = static_cast<uint64_t>(static_cast<__uint128_t>(primeP) * primeQ);
        uint64_t eulerPhi = static_cast<uint64_t>(static_cast<__uint128_t>(primeP - 1) * (primeQ - 1));

        cout << "Шаг 1. Модуль n = " << modulus << "\n";
        cout << "Шаг 2. Функция Эйлера = " << eulerPhi << "\n";

        // Ищем открытую экспоненту e
        uint64_t publicExp = 3;
        uint64_t dummy = 0;
        while (true) {
            if (ext_euclid(publicExp, eulerPhi, dummy) == 1 && publicExp < eulerPhi) break;
            publicExp += 2;
        }
        cout << "Шаг 3. Открытая экспонента e = " << publicExp << "\n";

        // Ищем секретный ключ d
        uint64_t secretKey = 0;
        if (ext_euclid(publicExp, eulerPhi, secretKey) != 1) {
            throw runtime_error("НОД != 1, найти d невозможно!");
        }
        cout << "Шаг 4. Секретный ключ d = " << secretKey << "\n\n";

        cout << "Откуда вводим данные? (1 - консоль, 2 - файлы): ";
        int inputMode;
        cin >> inputMode;
        cin.ignore();

        if (inputMode == 1) {
            string plainText;
            cout << "Введи строку текста: ";
            getline(cin, plainText);

            string encryptedText = encrypt_text(plainText, publicExp, modulus);
            cout << "Зашифрованная строка: " << encryptedText << "\n";

            string decryptedText = decrypt_text(encryptedText, secretKey, modulus);
            cout << "Расшифрованная строка: " << decryptedText << "\n";

        } else if (inputMode == 2) {
            string sourceFile, encryptedFile, decryptedFile;
            cout << "Исходный файл: ";
            getline(cin, sourceFile);
            cout << "Зашифрованный файл: ";
            getline(cin, encryptedFile);
            cout << "Расшифрованный файл: ";
            getline(cin, decryptedFile);

            encrypt_file(sourceFile, encryptedFile, publicExp, modulus);
            decrypt_file(encryptedFile, decryptedFile, secretKey, modulus);

            cout << "Готово! Файлы обработаны.\n";
        } else {
            throw invalid_argument("Нет такого режима!");
        }

    } catch (const exception& err) {
        cerr << "Ошибка в RSA: " << err.what() << "\n";
    }
}

// Задание 5: диофантово уравнение через цепные дроби 

static void runDiophantineEquation() {
    cout << "Задание 5: Диофантово уравнение Ax + By = D\n";

    int64_t coeffA, coeffB, freeTermD;

    cout << "Введите A: ";
    cin >> coeffA;
    cout << "Введите B: ";
    cin >> coeffB;
    cout << "Введите D: ";
    cin >> freeTermD;
    cout << "\n";

    cout << "Уравнение: " << coeffA << "a + " << coeffB << "b = " << freeTermD << "\n\n";

    try {
        solve_diophantine(coeffA, coeffB, freeTermD);
    } catch (const exception& err) {
        cerr << "Ошибка: " << err.what() << "\n";
    }
}

// Вывод главного меню 
static void printMenu() {
    cout << "         МАТЕМАТИЧЕСКИЕ АЛГОРИТМЫ            \n";
    cout << "  1. Возведение в степень по модулю (a^x mod p)\n";
    cout << "  2. Расширенный алгоритм Евклида (через u и v)\n";
    cout << "  3. Обратный элемент — метод r/t            \n";
    cout << "  4. RSA шифрование                          \n";
    cout << "  5. Диофантово уравнение (цепные дроби)     \n";
    cout << "  0. Выход                                   \n";
    cout << "Выберите задание: ";
}


int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    enum class MenuItem {
        Exit                    = 0,
        ModularExponentiation   = 1,
        InverseElementUV        = 2,
        InverseElementRT        = 3,
        Rsa                     = 4,
        DiophantineEquation     = 5
    };

    int userInput = -1;

    while (true) {
        printMenu();

        if (!(cin >> userInput)) {
            // Введено не число — сбрасываем ввод и продолжаем
            clearInputBuffer();
            cout << "\nОшибка ввода. Введите число от 0 до 5.\n";
            continue;
        }

        MenuItem selected = static_cast<MenuItem>(userInput);

        switch (selected) {
            case MenuItem::Exit:
                cout << "\nВыход из программы. До свидания!\n";
                return 0;

            case MenuItem::ModularExponentiation:
                runModularExponentiation();
                waitForEnter();
                break;

            case MenuItem::InverseElementUV:
                runInverseElementUV();
                waitForEnter();
                break;

            case MenuItem::InverseElementRT:
                runInverseElementRT();
                waitForEnter();
                break;

            case MenuItem::Rsa:
                runRsa();
                waitForEnter();
                break;

            case MenuItem::DiophantineEquation:
                runDiophantineEquation();
                waitForEnter();
                break;

            default:
                cout << "\nНет такого пункта. Введите число от 0 до 5.\n";
                break;
        }
    }
}
