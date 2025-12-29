#include <iostream>
using namespace std;
class Demo
{
private:
    int num;
    string name;

public:
    Demo() {}
    Demo(int num, string name)
    {
        this->name = name;
        this->num = num;
    }
    int getNum()
    {
        return num;
    }
    string getName()
    {
        return name;
    }
    void display()
    {
        cout << "My name is : " << name << endl;
        cout << "My numbers are : " << num << endl;
    }
};

int main()
{
    Demo obj(12, "Mehak");
    Demo *ptr=&obj;
    (*ptr).display();
   cout<<"The number is : "<<ptr->getNum();
   


        return 0;
}