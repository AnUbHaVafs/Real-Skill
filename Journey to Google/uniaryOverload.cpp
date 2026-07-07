#include <iostream>
using namespace std;

class Count
{
public:
    static int value;
    void operator++()
    {
        ++value;
    }

    void operator++(int)
    {
        value++;
    }
};

int Count::value = 1;

int main()
{
    Count c;
    ++c;
    cout << c.value << endl;
    c++;
    cout << c.value << endl;
    return 0;
}