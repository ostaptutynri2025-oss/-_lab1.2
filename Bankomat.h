#pragma once
#include <iostream>
#include <string>

using namespace std; 

class Bankomat {
private:
    // 1. Поля класу 
    string id;               
    double minWithdraw;      
    double maxWithdraw;     

    // Кількість купюр різних номіналів
    int n500, n200, n100, n50, n20, n10;

public:
    void setId(string value);
    string getId() const;

    bool setMinWithdraw(double value);
    double getMinWithdraw() const;

    bool setMaxWithdraw(double value);
    double getMaxWithdraw() const;

    // Ініціалізація (заповнення всіх даних одразу)
    bool Init(string id, double min, double max, int c500, int c200, int c100, int c50, int c20, int c10);

    // Введення даних з клавіатури 
    void Read();

    // Виведення даних на екран
    void Display() const;

    // Перетворення інформації у рядок 
    string toString() const;

    // Спеціальні методи для роботи з грошима
    void loadNotes(int c500, int c200, int c100, int c50, int c20, int c10); 
    bool withdraw(double amount);                                          
    double calculateTotal() const;                                        
};