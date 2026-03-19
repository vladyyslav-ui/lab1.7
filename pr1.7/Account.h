#pragma once
#pragma once
#include <string>
#include "Date.h"

class Account {
private:
    std::string ownerSurname;
    std::string accountNumber;
    Date openDate;           
    double interestRate;   
    double balanceUAH;      

public:
    bool Init(std::string surname, std::string accNum, Date date, double rate, double balance);

    void ChangeOwner(const std::string& newSurname);
    bool Withdraw(double amount);
    void Deposit(double amount);
    void AccrueInterest();
    double ToDollars(double exchangeRate) const;
    double ToEuros(double exchangeRate) const;

    std::string AmountToWords() const;

    int UpdateRateBasedOnDaysPassed(const Date& currentDate);

    void Read();
    void Display() const;
};