    #include "Account.h"
    #include <iostream>
    #include <sstream>

    using namespace std;

    bool Account::Init(string surname, string accNum, Date date, double rate, double balance) {
        if (rate >= 0 && balance >= 0) {
            ownerSurname = surname;
            accountNumber = accNum;
            openDate.Init(date); 
            interestRate = rate;
            balanceUAH = balance;
            return true;
        }
        return false;
    }

    void Account::ChangeOwner(const string& newSurname) {
        ownerSurname = newSurname;
    }

    bool Account::Withdraw(double amount) {
        if (amount > 0 && balanceUAH >= amount) {
            balanceUAH -= amount;
            return true;
        }
        return false;
    }

    void Account::Deposit(double amount) {
        if (amount > 0) {
            balanceUAH += amount;
        }
    }

    void Account::AccrueInterest() {
        balanceUAH += balanceUAH * (interestRate / 100.0);
    }

    double Account::ToDollars(double exchangeRate) const {
        return balanceUAH / exchangeRate;
    }

    double Account::ToEuros(double exchangeRate) const {
        return balanceUAH / exchangeRate;
    }

    int Account::UpdateRateBasedOnDaysPassed(const Date& currentDate) {
        int daysPassed = currentDate.DaysBetween(openDate);
        if (currentDate.IsAfter(openDate)) {
            interestRate += daysPassed * 0.01;
        }
        return daysPassed;
    }

    string Account::AmountToWords() const {
        long uah = static_cast<long>(balanceUAH);
        int kop = static_cast<int>((balanceUAH - uah) * 100 + 0.5);

        const string units[] = { "", "одна", "дві", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять" };
        const string teens[] = { "десять", "одинадцять", "дванадцять", "тринадцять", "чотирнадцять", "п'ятнадцять", "шістнадцять", "сімнадцять", "вісімнадцять", "дев'ятнадцять" };
        const string tens[] = { "", "десять", "двадцять", "тридцять", "сорок", "п'ятдесят", "шістдесят", "сімдесят", "вісімдесят", "дев'яносто" };
        const string hundreds[] = { "", "сто", "двісті", "триста", "чотириста", "п'ятсот", "шістсот", "сімсот", "вісімсот", "дев'ятсот" };

        if (uah == 0) return "нуль грн. " + to_string(kop) + " коп.";

        string result = "";
        int thousands = (uah / 1000) % 10;
        int hunds = (uah / 100) % 10;
        int tns = (uah / 10) % 10;
        int uns = uah % 10;

        if (thousands > 0) {
            result += units[thousands] + " тисяч";
            if (thousands == 1) result += "я ";
            else if (thousands > 1 && thousands < 5) result += "і ";
            else result += " ";
        }
        if (hunds > 0) result += hundreds[hunds] + " ";

        if (tns == 1) {
            result += teens[uns] + " ";
        }
        else {
            if (tns > 1) result += tens[tns] + " ";
            if (uns > 0) result += units[uns] + " ";
        }

        result += "грн. " + to_string(kop) + " коп.";
        return result;
    }

    void Account::Read() {
        cout << "Введіть прізвище власника: ";
        cin >> ownerSurname;
        cout << "Введіть номер рахунку: ";
        cin >> accountNumber;
        cout << "Дата відкриття: " << endl;
        openDate.Read();
        cout << "Введіть відсоток нарахування: ";
        cin >> interestRate;
        cout << "Введіть суму в грн: ";
        cin >> balanceUAH;
    }

    void Account::Display() const {
        cout << "--- Дані рахунку ---" << endl;
        cout << "Власник: " << ownerSurname << endl;
        cout << "Номер рахунку: " << accountNumber << endl;
        cout << "Дата відкриття: " << openDate.toString() << endl;
        cout << "Відсоток: " << interestRate << "%" << endl;
        cout << "Баланс: " << balanceUAH << " грн." << endl;
        cout << "Прописом: " << AmountToWords() << endl;
    }