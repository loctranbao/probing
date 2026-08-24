#include <complex>
#include <iostream>
using namespace std;

class Base {
   public:
    virtual void f(int);
    virtual void f(double);
    virtual void g(int i = 10);
};

void Base::f(int) {
    cout << "Base::f(int)\n";
}

void Base::f(double) {
    cout << "Base::f(double)\n";
}

void Base::g(int i) {
    cout << i << "\n";
}

class Derived : public Base {
   public:
    void f(complex<double>);
    void g(int i = 20);
};

void Derived::f(complex<double>) {
    cout << "Derived::f(complex)\n";
}

void Derived::g(int i) {
    cout << "Derived::g() " << i << "\n";
}

int main() {
    Base b;
    Derived d;
    Base* pb = new Derived;

    b.f(1.0);    // => Base::f(double)
    d.f(1.0);    // => "Derived::f(complex) because of implicit conversion
    pb->f(1.0);  // => Base::f(double)

    b.g();    // => i = 10
    d.g();    // => Derived::g() 20
    pb->g();  // => Derived::g() 10 , because default paramater is taken from
              // static
    delete pb;
}