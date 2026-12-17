#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX_N = 50;
const int CAPACITY = MAX_N + MAX_N / 2;

// Оголошення функцій
int in_int(const char *msg, int lo, int hi);
double in_double();
void input_array(double a[], int n);
void output_array(const double a[], int n);
int max_pair(const double a[], int n);
void duplicate_even(double a[], int &n);
void task1();
void task2();

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int menu;
    do {
        cout << "\nМеню: 1 - Array41, 2 - Array106, -1 - вихід\n";
        menu = in_int("Номер завдання: ", -1, 2);
        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case -1: cout << "Вихід...\n"; break;
            default: cout << "Немає такого завдання!\n";
        }
    } while (menu != -1);

    return 0;
}

int in_int(const char *msg, int lo, int hi) {
    string token;
    while (true) {
        cout << msg;
        if (!(cin >> token)) exit(0);
        istringstream input(token);
        int value;
        if (input >> value && input.eof() && value >= lo && value <= hi) return value;
        cout << "Некоректні дані, повторіть!\n";
    }
}

double in_double() {
    string token;
    while (cin >> token) {
        istringstream input(token);
        double value;
        if (input >> value && input.eof() && isfinite(value)) return value;
        cout << "Введіть коректне дійсне число: ";
    }
    exit(0);
}

void input_array(double a[], int n) {
    cout << "Введіть " << n << " елементів: ";
    for (int i = 0; i < n; i++) a[i] = in_double();
}

void output_array(const double a[], int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
}

// Повертає індекс першого елемента пари з максимальною сумою.
int max_pair(const double a[], int n) {
    int best = 0;
    long double best_sum = static_cast<long double>(a[0]) + a[1];
    for (int i = 1; i < n - 1; i++) {
        long double sum = static_cast<long double>(a[i]) + a[i + 1];
        if (sum > best_sum) {
            best_sum = sum;
            best = i;
        }
    }
    return best;
}

// Запис іде з кінця, щоб не затерти ще не оброблені елементи.
void duplicate_even(double a[], int &n) {
    int new_n = n + n / 2;
    int j = new_n - 1;
    int i = n - 1;

    // Якщо N непарне, останній елемент копіюємо один раз до циклу.
    if (n % 2 != 0) {
        a[j--] = a[i];
        i--;
    }

    // Номер i + 1 парний, а номер i непарний.
    for (; i >= 1; i -= 2) {
        double even = a[i];
        a[j--] = even;
        a[j--] = even;
        a[j--] = a[i - 1];
    }
    n = new_n;
}

void task1() {
    double a[MAX_N];
    int n = in_int("Розмір масиву (2..50): ", 2, MAX_N);
    input_array(a, n);
    cout << "Початковий масив: ";
    output_array(a, n);

    int i = max_pair(a, n);
    cout << "Елементи з максимальною сумою: " << a[i] << ' ' << a[i + 1] << '\n';
}

void task2() {
    double a[CAPACITY];
    int n = in_int("Розмір масиву (2..50): ", 2, MAX_N);
    input_array(a, n);
    cout << "Початковий масив: ";
    output_array(a, n);

    duplicate_even(a, n);
    cout << "Змінений масив: ";
    output_array(a, n);
}
