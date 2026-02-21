#include <iostream>
#include <string>
#include "Bankomat.h"

using namespace std;

// створює готовий об'єкт банкомату з уже заданими параметрами
Bankomat makeBankomat(string id, double min, double max) {
    Bankomat temp;
    // Ініціалізуємо банкомат стандартним набором купюр (по 20 штук кожної)
    temp.Init(id, min, max, 20, 20, 20, 20, 20, 20);
    return temp;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    cout << "===========================================" << endl;
    cout << "   ВІТАЄМО У СИСТЕМІ КЕРУВАННЯ БАНКОМАТОМ  " << endl;
    cout << "===========================================" << endl;

    // КРОК 1: Створення об'єкта через ручне введення (Метод Read)
    Bankomat myATM;
    cout << "\nКРОК 1: Налаштування вашого банкомату" << endl;
    myATM.Read();

    // КРОК 2: Виведення стану (Метод Display)
    cout << "\nКРОК 2: Перевірка стану системи" << endl;
    myATM.Display();

    // КРОК 3: Тестування зняття грошей (Метод withdraw)
    cout << "\nКРОК 3: Тестування операції зняття" << endl;
    double amount;
    cout << "Яку суму ви бажаєте зняти? ";
    cin >> amount;

    myATM.withdraw(amount);

    // КРОК 4: Використання методу toString (вимога методички)
    cout << "\nКРОК 4: Формування текстового звіту (toString)" << endl;
    cout << "Отримано рядок: " << myATM.toString() << endl;

    // КРОК 5: Демонстрація роботи другого об'єкта (через makeBankomat)
    cout << "\nКРОК 5: Автоматичне створення другого банкомату" << endl;
    Bankomat secondATM = makeBankomat("Резерв-002", 50, 10000);
    secondATM.Display();

    cout << "\nРоботу програми завершено. Гарного дня!" << endl;
    cout << "===========================================" << endl;

    return 0;
}