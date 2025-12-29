#include <iostream>
using namespace std;
class Shape
{
private:
    float length, width;

public:
    virtual void display() {}
};
class Rectangel : public Shape
{
private:
    float rec_Area=0;

public:
    Rectangel() {}
    Rectangel(float length, float width)
    {
        rec_Area = length * width;
    }
    float getRec_Area()
    {
        return rec_Area;
    }
    void display()
    {
        cout << "The area of rectangle is " << rec_Area << endl;
    }
};
class triangle : public Rectangel
{
private:
    float tri_Area=0;

public:
    triangle(float length, float width) : Rectangel(length, width)
    {
        tri_Area = 0.5 * length * width;
    }
    void display()
    {
        cout << "The area of triangle is " << tri_Area << endl;
    }
};

int main()
{
    float lenght, width;
    cout << "Enter lenght" << endl;
    while (!(cin >> lenght))
    {
        cout << "Invalid input" << endl;
        cin.clear();             // Clear the error flag set by invalid input
        cin.ignore(10000, '\n'); // Ignore the remaining characters in the input buffer (up to 10000 characters or until newline)
        cout << "Enter lenght" << endl;
     
    }
    cout << "Enter width" << endl;
    while (!(cin >> width))
    {
        cout << "Invalid input" << endl;
        cin.clear();             // Clear the error flag set by invalid input
        cin.ignore(10000, '\n'); // Ignore the remaining characters in the input buffer (up to 10000 characters or until newline)
        cout << "Enter width" << endl;
        
    }

    Rectangel obj(lenght, width);
    triangle obj1(lenght, width);
    Shape *arr[2];
    arr[0] = &obj;
    arr[1] = &obj1;
    arr[0]->display();
    arr[1]->display();

    return 0;
}