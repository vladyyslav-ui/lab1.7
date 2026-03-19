#include <iostream>
#include "Account.h"
#include <windows.h>
using namespace std;

int main() {

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Date d1;
    d1.Init("2023.05.15");

    Account acc;

    acc.Init("Шевченко", "UA1234567890", d1, 5.0, 1992.28);
    acc.Display();

    cout << "\n--- Операції ---" << endl;

    cout << "Додаємо 500 грн..." << endl;
    acc.Deposit(500);

    cout << "Знімаємо 200 грн..." << endl;
    acc.Withdraw(200);
    acc.Display();

    cout << "\nБаланс у доларах (курс 39.5): $" << acc.ToDollars(39.5) << endl;
    cout << "Баланс у євро (курс 42.0): €" << acc.ToEuros(42.0) << endl;

    cout << "\n--- Оновлення відсотків за дні ---" << endl;
    Date currentDate;
    currentDate.Init(2023, 5, 25); 
    int daysPassed = acc.UpdateRateBasedOnDaysPassed(currentDate);

    cout << "Пройшло днів з моменту відкриття: " << daysPassed << endl;
    cout << "Нараховуємо відсотки за новим тарифом..." << endl;
    acc.AccrueInterest();
    acc.Display();

    system("pause"); 
    return 0;
}