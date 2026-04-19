#include "Account.h"
#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    setlocale(LC_ALL, "ukr");

    try {
        cout << "\n>>> 1. Ініціалізація літерним рядком:" << endl;
        Account accStr("Шевченко UA55667788 15.0 3500.50");
        cout << accStr << endl;

        cout << "\n>>> 2. Створено рахунок (acc1):" << endl;
        Account acc1("Коваленко", "UA44001122", 10.0, 1992.28);
        cout << acc1 << endl;

        acc1.setSurname("Сидоренко");
        cout << ">>> 3. Прізвище власника змінено на: " << acc1.getSurname() << endl;

        acc1.deposit(507.72);
        cout << ">>> 4. Після поповнення (+507,72): " << (string)acc1 << endl;

        acc1.withdraw(500.00);
        cout << "   Після зняття (-500,00): " << (string)acc1 << endl;

        acc1.applyInterest();
        cout << ">>> 5. Після нарахування 10% річних: " << (string)acc1 << endl;

        cout << ">>> 6. Конвертація:\n";
        cout << "   Сума в USD (курс 41.2): " << acc1.convertToUSD(41.2) << " $" << endl;
        cout << "   Сума в EUR (курс 44.8): " << acc1.convertToEUR(44.8) << " €" << endl;
        cout << "   Сума прописом: " << acc1.getSumInWords() << endl;

        cout << "\n>>> 7. Тестування арифметики Money:" << endl;
        Money m1("150.50");
        Money m2(50.25);

        cout << "   m1 (" << m1 << ") + m2 (" << m2 << ") = " << (m1 + m2) << endl;
        cout << "   m1 - m2 = " << (m1 - m2) << endl;
        cout << "   m1 * 2.0 = " << (m1 * 2.0) << endl;
        cout << "   m1 / 2.0 = " << (m1 / 2.0) << endl;
        cout << "   m1 / m2 = " << (m1 / m2) << " разів" << endl;

        cout << "\n>>> 8. Тестування винятків (Exceptions):" << endl;
        try {
            cout << "   Спроба зняти 100 000 грн..." << endl;
            acc1.withdraw(100000.0);
        }
        catch (const exception& e) {
            cout << "   [ПЕРЕХОПЛЕНО ВИНЯТОК]: " << e.what() << endl;
        }

        try {
            cout << "   Спроба ділення на нуль (m1 / 0.0)..." << endl;
            Money m3 = m1 / 0.0;
        }
        catch (const exception& e) {
            cout << "   [ПЕРЕХОПЛЕНО ВИНЯТОК]: " << e.what() << endl;
        }

        try {
            cout << "   Спроба невірного рядка ініціалізації..." << endl;
            Account badAcc("ТількиПрізвищеТаОднеЧисло 100");
        }
        catch (const exception& e) {
            cout << "   [ПЕРЕХОПЛЕНО ВИНЯТОК]: " << e.what() << endl;
        }

    }
    catch (const exception& e) {
        cout << "\nКРИТИЧНА ПОМИЛКА: " << e.what() << endl;
    }

    return 0;
}