#include <bits/stdc++.h>
using namespace std;

// Item 31. Name Lookup and the Interface Principle—Part 1

namespace A {
    struct X {};
    struct Y {};
    void f(int);
    void g(X) {}
}  // namespace A

namespace B {
    void f(int i) {
        f(i);
    }

    void g(A::X x) {
        // g(x); //ambigous between A::g and B::g
    }

    void h(A::Y y) {
        h(y);
    }
}  // namespace B

int main(int, char**) {
    std::cout << "Hello, from exeptional_cpp!\n";
}
