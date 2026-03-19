    #include "Date.h"
    #include <sstream>
    #include <cmath>
    #include <iomanip>

    using namespace std;

    bool Date::IsLeapYear() const {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    unsigned int Date::daysInMonth(unsigned int y, unsigned int m) const {
        if (m == 2) return ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 29 : 28;
        if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
        return 31;
    }

    bool Date::isValid(unsigned int y, unsigned int m, unsigned int d) const {
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > daysInMonth(y, m)) return false;
        return true;
    }

    bool Date::Init(unsigned int y, unsigned int m, unsigned int d) {
        if (isValid(y, m, d)) {
            year = y; month = m; day = d;
            return true;
        }
        return false;
    }

    bool Date::Init(const string& dateStr) {
        unsigned int y, m, d;
        char dot1, dot2;
        stringstream ss(dateStr);
        ss >> y >> dot1 >> m >> dot2 >> d;
        if (dot1 == '.' && dot2 == '.' && isValid(y, m, d)) {
            year = y; month = m; day = d;
            return true;
        }
        return false;
    }

    bool Date::Init(const Date& other) {
        year = other.year;
        month = other.month;
        day = other.day;
        return true;
    }

    int Date::toAbsoluteDays() const {
        int days = day;
        for (unsigned int y = 1; y < year; ++y) {
            days += ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 366 : 365;
        }
        for (unsigned int m = 1; m < month; ++m) {
            days += daysInMonth(year, m);
        }
        return days;
    }

    void Date::AddDays(int days) {
        int currentDays = toAbsoluteDays() + days;
        year = 1; month = 1; day = 1;
        while (currentDays > (((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 366 : 365)) {
            currentDays -= ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 366 : 365;
            year++;
        }
        while (currentDays > daysInMonth(year, month)) {
            currentDays -= daysInMonth(year, month);
            month++;
        }
        day = currentDays;
    }

    void Date::SubtractDays(int days) {
        AddDays(-days);
    }

    bool Date::IsEqual(const Date& other) const {
        return year == other.year && month == other.month && day == other.day;
    }

    bool Date::IsBefore(const Date& other) const {
        return toAbsoluteDays() < other.toAbsoluteDays();
    }

    bool Date::IsAfter(const Date& other) const {
        return toAbsoluteDays() > other.toAbsoluteDays();
    }

    int Date::DaysBetween(const Date& other) const {
        return abs(toAbsoluteDays() - other.toAbsoluteDays());
    }

    void Date::Read() {
        unsigned int y, m, d;
        do {
            cout << "Введіть дату (рік місяць день через пробіл): ";
            cin >> y >> m >> d;
        } while (!Init(y, m, d));
    }

    void Date::Display() const {
        cout << toString() << endl;
    }

    string Date::toString() const {
        stringstream ss;
        ss << year << "." << setfill('0') << setw(2) << month << "." << setfill('0') << setw(2) << day;
        return ss.str();
    }