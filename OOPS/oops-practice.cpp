#include<bits/stdc++.h>

struct A{
    static void a() { std::cout << "A::a" << std::endl; }
    virtual void b() { std::cout << "A::b" << std::endl; }
};

struct B : A{
    static void a() { std::cout << "B::a" << std::endl; }
    void b() override { std::cout << "B::b" << std::endl; }
};

int main(){
    B* p = new B();
    p->a();
    p->b();
}