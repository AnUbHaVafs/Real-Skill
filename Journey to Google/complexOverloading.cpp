#include <iostream>
using namespace std;

class Complex
{
public:
    int r;
    int i;
    Complex(int x, int y)
    {
        r = x;
        i = y;
    }
    void operator+(Complex &obj)
    {
        r = r + obj.r;
        i = i + obj.i;
    }
};

int main()
{
    Complex obj1(1, 2), obj2(3, 4);
    obj1 + obj2;
    cout << obj1.r << endl;
    cout << obj1.i << endl;
    return 0;
}