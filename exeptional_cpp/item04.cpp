#include <bits/stdc++.h>

#include <iostream>
using namespace std;

template <typename T, size_t size>
class fixed_vector {
   public:
    typedef T* iterator;
    typedef const T* const_iterator;
    iterator begin() { return v_; }
    iterator end() { return v_ + size; }
    const_iterator begin() const { return v_; };
    const_iterator end() const { return v_ + size; }

    template <typename O, size_t osize>
    fixed_vector<T, size>& operator=(const fixed_vector<O, osize>& other) {
        copy(other.begin(), other.begin() + min(size, osize), begin());
        return *this;
    }

    template <typename O, size_t osize>
    fixed_vector(const fixed_vector<O, osize>& other) {
        copy(other.begin(), other.begin() + min(size, osize), begin());
    }

    fixed_vector() {}

   private:
    T v_[size];
};

void foo(auto v_) {
    for (auto v : v_) {
        cout << v << "\t";
    }
    cout << "\n";

    auto anotherV(v_);
    for (auto v : anotherV) {
        cout << v << "\t";
    }
    cout << "\n";
}

int main() {
    fixed_vector<int, 10> arrayOf10Int;
    fixed_vector<int, 5> ao5;
    ao5 = arrayOf10Int;

    foo(arrayOf10Int);
    foo(ao5);
}