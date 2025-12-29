#include <iostream>
using namespace std;
class Number
{
private:
    int num;

public:
    Number() {}
    Number(int num1)
    {
        num = num1;
    }
    Number(Number &n)//here because we dont have any ppinter so all copy construtor is working like a shallow copy
    {
        cout<<"Copy constuctor called !"<<endl;
        num=n.num;
    }
    // Deep copy constructor
    // Number(const Number &n) {
    //     cout << "Deep Copy constructor called!" << endl;
    //     num = new int;        // create new memory
    //     *num = *(n.num);      // copy the value, not address
    // }
    void display()
    {
        cout << "Number is " << num << endl;
    }
};
int main()
{
    Number n(23),n2;
    n.display();
    Number n1(n); // this is what a copy constructr is use for to store one obj's data in another
    n1.display(); // if we donot define a copy constructor than compiler generate itself a copy constructor
    n2=n;//this is called obj to obj assignmnet here no copy costuctor will be called 
    n2.display();
    Number n3=n;//here copy constructr will be called bsically duting the creaton of obj the copy constructor is called not after it
    n3.display();
    return 0;
}