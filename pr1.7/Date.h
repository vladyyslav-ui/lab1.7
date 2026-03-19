#pragma once
#pragma once
#include <string>
#include <iostream>

class Date {
private:
    unsigned int year;
    unsigned int month;
    unsigned int day;

    bool isValid(unsigned int y, unsigned int m, unsigned int d) const;
    unsigned int daysInMonth(unsigned int y, unsigned int m) const;
    int toAbsoluteDays() const; 

public:
    bool Init(unsigned int y, unsigned int m, unsigned int d);
    bool Init(const std::string& dateStr); 
    bool Init(const Date& other);

    unsigned int GetYear() const { return year; }
    unsigned int GetMonth() const { return month; }
    unsigned int GetDay() const { return day; }

    void AddDays(int days);
    void SubtractDays(int days);
    bool IsLeapYear() const;

    bool IsEqual(const Date& other) const;
    bool IsBefore(const Date& other) const;
    bool IsAfter(const Date& other) const;

    int DaysBetween(const Date& other) const;

    void Read();
    void Display() const;
    std::string toString() const;
};