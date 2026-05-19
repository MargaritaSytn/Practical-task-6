#include <iostream>
#include <windows.h>
#include <climits>
#include "D:\Work\OS_pz_and_lb\pz_6\Practical task#6\Dll Task 2\SafeMath.h" //Підключаємо файл заголовків

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    long long result;

    cout << "--- Перевірка dll бібліотеки ---\n" << endl;

    long long n1 = 250, n2 = 5;
    cout << "Тест 1. Звичайні обчислення з числами " << n1 << " та " << n2 << ":" << endl;

    if (safeAdd(n1, n2, &result)) cout << "  " << n1 << " + " << n2 << " = " << result << endl;
    if (safeSub(n1, n2, &result)) cout << "  " << n1 << " - " << n2 << " = " << result << endl;
    if (safeMul(n1, n2, &result)) cout << "  " << n1 << " * " << n2 << " = " << result << endl;
    if (safeDiv(n1, n2, &result)) cout << "  " << n1 << " / " << n2 << " = " << result << endl;

    long long max_val = LLONG_MAX;
    long long add_val = 1;
    cout << "\nТест 2. Спроба викликати переповнення (" << max_val << " + " << add_val << "):" << endl;

    if (safeAdd(max_val, add_val, &result)) {
        cout << "Результат: " << result << " Переповнення не виявлено!" << endl;
    }
    else {
        cout << "Було виявлено переповнення!" << endl;
    }

    long long div_zero = 0;
    cout << "\nТест 3. Спроба ділення на нуль (" << n1 << " / " << div_zero << "):" << endl;

    if (safeDiv(n1, div_zero, &result)) {
        cout << "  Результат: " << result << " Ділення на нуль!" << endl;
    }
    else {
        cout << "Було виявлено ділення на нуль!" << endl;
    }

    return 0;
}
