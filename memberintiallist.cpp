#include <iostream>
using namespace std;
class Student
{
    const int id;
    string name;

public:
    // Student() {}
    Student(int id, string name) : id(id), name(name)
    {

        cout << "Constructor called" << endl;
    }
    
    void display ()const
    {
        cout << id << endl;
        cout << name << endl;
    }
};

int main()
{
    const Student s1(14, "mehak");
    s1.display();
//const obj can only call const functions
//intialization is allowed but the afer that no more things obv its a const

    return 0;
}