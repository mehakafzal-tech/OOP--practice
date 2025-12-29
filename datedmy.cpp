#include <iostream>
using namespace std;
class Date
{
public:
    int day, month, year;
    string montharr[12] = {"January", "Feburary", "March", "April", "May", "June", "July", "August", "September",
                           "Octubar", "November", "December"};
    void setDay(int day1)
    {
        day = day1;
    }
    void setMonth(int mon)
    {
        month = mon;
    }
    void setYear(int year1)
    {
        year = year1;
    }
    int getDay()
    {
        return day;
    }
    int getMonth()
    {
        return month;
    }
    int getYear()
    {
        return year;
    }
    void display()
    {
        cout << day << "/" << month << "/" << year << endl;
        cout << montharr[month - 1] << " " << day << "," << year << endl;
        cout << day << " " << montharr[month - 1] << " " << year<<endl;
    }
};

int main()
{
    int day2, month1, year2;
    cout << "Enter day " << endl;
    cin >> day2;
    while (!(day2 >= 0 && day2 <= 31))
    {
        cout << "Invalid day" << endl;
        cout << "Enter day " << endl;
        cin >> day2;
    }
    cout << "Enter month " << endl;
    cin >> month1;
    while (!(month1 >= 0 && month1 <= 12))
    {
        cout << "Invalid month" << endl;
        cout << "Enter month " << endl;
        cin >> month1;
    }

    cout << "Enter year" << endl;
    cin >> year2;
    Date d;
    d.setDay(day2);
    d.setMonth(month1);
    d.setYear(year2);
    d.display();

    return 0;
}