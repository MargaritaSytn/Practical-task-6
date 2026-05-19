#include <iostream>
#include <climits>
#include <windows.h>

using namespace std;

bool safeAdd(long long a, long long b, long long& result) {
    if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b)) {
        return false;
    }
    result = a + b;
    return true;
}

bool safeSub(long long a, long long b, long long& result) {
    if ((b > 0 && a < LLONG_MIN + b) || (b < 0 && a > LLONG_MAX + b)) {
        return false;
    }
    result = a - b;
    return true;
}

bool safeMul(long long a, long long b, long long& result) {
    if (a == 0 || b == 0) {
        result = 0;
        return true;
    }
    if (a > 0 && b > 0 && a > LLONG_MAX / b) return false;
    if (a > 0 && b < 0 && b < LLONG_MIN / a) return false;
    if (a < 0 && b > 0 && a < LLONG_MIN / b) return false;
    if (a < 0 && b < 0 && a < LLONG_MAX / b) return false;

    result = a * b;
    return true;
}

bool safeDiv(long long a, long long b, long long& result) {
    if (b == 0) {
        return false;
    }
    if (a == LLONG_MIN && b == -1) {
        return false;
    }
    result = a / b;
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    long long num1, num2, result;

    cout << "Введіть перше 64-бітне число: ";
    cin >> num1;
    cout << "Введіть друге 64-бітне число: ";
    cin >> num2;

    cout << "\nРезультати перевірки:" << endl;

    if (safeAdd(num1, num2, result)) {
        cout << num1 << " + " << num2 << " = " << result << endl;
    }
    else {
        cout << "Помилка: Переповнення при додаванні!" << endl;
    }

    if (safeSub(num1, num2, result)) {
        cout << num1 << " - " << num2 << " = " << result << endl;
    }
    else {
        cout << "Помилка: Переповнення при відніманні!" << endl;
    }

    if (safeMul(num1, num2, result)) {
        cout << num1 << " * " << num2 << " = " << result << endl;
    }
    else {
        cout << "Помилка: Переповнення при множенні!" << endl;
    }

    if (safeDiv(num1, num2, result)) {
        cout << num1 << " / " << num2 << " = " << result << endl;
    }
    else {
        if (num2 == 0) {
            cout << "Помилка: Ділення на нуль!" << endl;
        }
        else {
            cout << "Помилка: Переповнення при діленні!" << endl;
        }
    }

    return 0;
}