#include <iostream>
using namespace std;
class box
{
private:
    int *x;

public:
    box(int val) : x(new int(val))
    {
    }
    void set(int val)
    {
        *x = val;
    }
    box& operator =(const box &rhs){
        if (this == &rhs)
        {
             
            *x= *rhs.x;
            return *this;
        }
        
    }
};

int main()
{

    return 0;
}