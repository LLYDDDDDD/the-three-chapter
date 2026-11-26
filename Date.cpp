#include <iostream>
#include <iomanip>
#include <cassert>
using namespace std;

class Date {
    int year, month, day;
    static bool valid(int y, int m, int d) {
        if (y < 1 || y > 9999 || m < 1 || m > 12) return false;
        int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
        if (leap) days[2] = 29;
        return d >= 1 && d <= days[m];
    }
public:
    Date(int y = 1900, int m = 1, int d = 1)
        : year(y), month(m), day(d) {
        if (!valid(y,m,d)) Init(y,m,d);
    }
    void Init(int y, int m, int d) {
        if (!valid(y,m,d)) {
            cout << "Error: invalid date; reset to 1900-01-01\n";
            y = 1900; m = d = 1;
        }
        this->year = y; this->month = m; this->day = d;
    }
    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    void setYear(int y) {
        if (valid(y,month,day)) this->year = y;
        else cout << "Error: year rejected; date unchanged\n";
    }
    void setMonth(int m) {
        if (valid(year,m,day)) this->month = m;
        else cout << "Error: month rejected; date unchanged\n";
    }
    void setDay(int d) {
        if (valid(year,month,d)) this->day = d;
        else cout << "Error: day rejected; date unchanged\n";
    }
    void display() const {
        cout << setfill('0') << setw(4) << year << '-'
             << setw(2) << month << '-' << setw(2) << day
             << setfill(' ');
    }
    int calWeekday() const {
        int y = year, m = month;
        if (m <= 2) { --y; m += 12; }
        return (day + 2*m + 3*(m+1)/5 + y + y/4
                - y/100 + y/400 + 1) % 7;
    }
};

int main() {
    const char* week[] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    Date a(2026,11,24), b(2026,1,1), c(2024,2,29);
    for (const Date& v : {a,b,c}) {
        cout << "Date: "; v.display();
        cout << "  Weekday: " << week[v.calWeekday()] << '\n';
    }
    assert(a.calWeekday()==2 && b.calWeekday()==4);
    assert(c.calWeekday()==4 && Date().calWeekday()==1);
    Date bad(1900,2,29), leap(2000,2,29);
    assert(bad.getYear()==1900 && bad.getMonth()==1);
    assert(leap.getDay()==29);
    c.setYear(2025); assert(c.getYear()==2024);
    a.setMonth(2); a.setDay(29); assert(a.getDay()==24);
    a.setDay(28); assert(a.getDay()==28);
    a.Init(2026,13,1); assert(a.getMonth()==1);
    cout << "Date boundary and setter checks: PASS\n";
}
