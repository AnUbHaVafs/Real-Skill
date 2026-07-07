#include <iostream>
using namespace std;

class Base
{
public:
    int a;
    // Base(int x){a=x;}
    virtual int fun() = 0;
};

class D1 : public Base
{
public:
    int a;
    D1(int x) { a = x; }
    int fun() override
    {
        return a;
    }
};

class D2 : public Base
{
public:
    int a;
    D2(int x) { a = x; }
    int fun() override
    {
        return a;
    }
};

void print(Base *b)
{
    cout << b->fun() << endl;
}

int main()
{
    // Base *b1 = new Base(1);
    Base *b2 = new D1(2);
    Base *b3 = new D2(3);
    print(b2);
    print(b3);

    return 0;
}