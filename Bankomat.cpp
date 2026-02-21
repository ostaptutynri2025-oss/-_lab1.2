#include "Bankomat.h"
#include <iostream>
#include <sstream> 

using namespace std;

// 1. Реалізація сеттерів з перевіркою
void Bankomat::setId(string value) {
    id = value;
}

string Bankomat::getId() const {
    return id;
}

bool Bankomat::setMinWithdraw(double value) {
    if (value >= 10) { // Найменша купюра — 10 грн
        minWithdraw = value;
        return true;
    }
    return false;
}

double Bankomat::getMinWithdraw() const {
    return minWithdraw;
}

bool Bankomat::setMaxWithdraw(double value) {
    if (value > minWithdraw) { // Максимум має бути більшим за мінімум
        maxWithdraw = value;
        return true;
    }
    return false;
}

double Bankomat::getMaxWithdraw() const {
    return maxWithdraw;
}

// 2. Розрахунок загальної суми в сейфі
double Bankomat::calculateTotal() const {
    return (n500 * 500) + (n200 * 200) + (n100 * 100) +
        (n50 * 50) + (n20 * 20) + (n10 * 10);
}

// 3. Завантаження купюр (перевіряємо, щоб не було від'ємних чисел)
void Bankomat::loadNotes(int c500, int c200, int c100, int c50, int c20, int c10) {
    n500 = (c500 >= 0) ? c500 : 0;
    n200 = (c200 >= 0) ? c200 : 0;
    n100 = (c100 >= 0) ? c100 : 0;
    n50 = (c50 >= 0) ? c50 : 0;
    n20 = (c20 >= 0) ? c20 : 0;
    n10 = (c10 >= 0) ? c10 : 0;
}

// 4. Ініціалізація об'єкта
bool Bankomat::Init(string id_val, double min_val, double max_val, int c500, int c200, int c100, int c50, int c20, int c10) {
    setId(id_val);
    loadNotes(c500, c200, c100, c50, c20, c10);
    // Викликаємо сеттери лімітів і повертаємо результат їх перевірки
    return setMinWithdraw(min_val) && setMaxWithdraw(max_val);
}

// 5. Введення даних з клавіатури (Метод Read)
void Bankomat::Read() {
    string t_id;
    double t_min, t_max;
    int c500, c200, c100, c50, c20, c10;

    cout << "\n--- Налаштування банкомату ---" << endl;
    cout << "Введіть ID банкомату: "; cin >> t_id;

    // Цикл перевірки лімітів
    do {
        cout << "Введіть мінімальну суму зняття (від 10 грн): "; cin >> t_min;
        cout << "Введіть максимальну суму зняття (більше ніж " << t_min << "): "; cin >> t_max;

        if (t_min < 10 || t_max <= t_min) {
            cout << "[Помилка] Некоректні ліміти! Спробуйте ще раз." << endl;
        }
    } while (t_min < 10 || t_max <= t_min);

    cout << "Введіть кількість купюр через пробіл (500 200 100 50 20 10): ";
    cin >> c500 >> c200 >> c100 >> c50 >> c20 >> c10;

    Init(t_id, t_min, t_max, c500, c200, c100, c50, c20, c10);
}

// 6. Виведення даних (Метод Display)
void Bankomat::Display() const {
    cout << "\n===============================" << endl;
    cout << "СТАН БАНКОМАТУ #" << id << endl;
    cout << "Ліміти зняття: від " << minWithdraw << " до " << maxWithdraw << " грн." << endl;
    cout << "Загальна сума в наявності: " << calculateTotal() << " грн." << endl;
    cout << "===============================" << endl;
}

// 7. Текстовий звіт (Метод toString)
string Bankomat::toString() const {
    stringstream ss;
    ss << "Банкомат ID: " << id << ", Залишок: " << calculateTotal() << " грн.";
    return ss.str();
}

// 8. Логіка зняття грошей (Метод withdraw)
bool Bankomat::withdraw(double amount) {
    cout << "\nЗапит на зняття: " << amount << " грн." << endl;

    if (amount < minWithdraw || amount > maxWithdraw) {
        cout << "[ВІДМОВА] Сума не входить у ліміти (" << minWithdraw << " - " << maxWithdraw << ")" << endl;
        return false;
    }

    if (amount > calculateTotal()) {
        cout << "[ВІДМОВА] У банкоматі недостатньо грошей!" << endl;
        return false;
    }

    // Для спрощення у лабі 1.2 ми не вираховуємо купюри фізично, а лише підтверджуємо можливість
    cout << "[УСПІХ] Будь ласка, заберіть ваші гроші." << endl;
    return true;
}