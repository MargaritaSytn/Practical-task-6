#include <iostream>
#include <windows.h>
#include <climits>

using namespace std;

// Визначення типу вказівника 
typedef bool (*TSAFEOP)(long long, long long, long long*);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "--- Перевірка динамічного завантаження SafeMath.dll ---\n" << endl;

    HMODULE hLib = LoadLibrary(TEXT("SafeMath.dll"));

    if (hLib != NULL) {
        cout << "Бібліотеку SafeMath.dll успішно завантажено." << endl;

        TSAFEOP pSafeAdd = (TSAFEOP)GetProcAddress(hLib, "safeAdd");
        TSAFEOP pSafeSub = (TSAFEOP)GetProcAddress(hLib, "safeSub");
        TSAFEOP pSafeMul = (TSAFEOP)GetProcAddress(hLib, "safeMul");
        TSAFEOP pSafeDiv = (TSAFEOP)GetProcAddress(hLib, "safeDiv");

        if (pSafeAdd && pSafeSub && pSafeMul && pSafeDiv) {
            cout << "Адреси всіх функцій знайдено\n" << endl;

            long long result;
            long long n1 = 250, n2 = 5;

            cout << "--- 1. Звичайні операції ---" << endl;
            if (pSafeAdd(n1, n2, &result)) cout << n1 << " + " << n2 << " = " << result << endl;
            if (pSafeSub(n1, n2, &result)) cout << n1 << " - " << n2 << " = " << result << endl;
            if (pSafeMul(n1, n2, &result)) cout << n1 << " * " << n2 << " = " << result << endl;
            if (pSafeDiv(n1, n2, &result)) cout << n1 << " / " << n2 << " = " << result << endl;

            cout << "\n--- 2. Перевірка критичних ситуацій ---" << endl;
            long long max_val = LLONG_MAX;
            long long add_val = 1;

            if (!pSafeAdd(max_val, add_val, &result)) {
                cout << "Переповнення при додаванні " << max_val << " + " << add_val << " успішно заблоковано." << endl;
            }

            if (!pSafeDiv(n1, 0, &result)) {
                cout << "Ділення на нуль (" << n1 << " / 0) успішно заблоковано." << endl;
            }
        }
        else {
            cout << "Не вдалося знайти адреси експортованих функцій!" << endl;
        }

        FreeLibrary(hLib);
        cout << "\n Бібліотеку вивантажено з пам'яті." << endl;
    }
    else {
        cout << "Не вдалося завантажити SafeMath.dll! Чи файл знаходиться поруч з .exe?" << endl;
    }

    return 0;
}