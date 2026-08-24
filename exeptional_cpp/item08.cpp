#include <bits/stdc++.h>

#include <cstddef>

template <typename T>
T* NewCopy(T* src, size_t srcsize, size_t destsize) {
    assert(srcsize <= destsize);
    T* dest = new T[destsize];
    try {
        std::copy(src, src + srcsize, dest);
    } catch (...) {
        delete[] dest;
        throw;
    }
    return dest;
}

template <typename T>
class Stack {
   public:
    Stack();
    ~Stack() noexcept;
    Stack(const Stack&);
    Stack& operator=(const Stack&);
    size_t Count() const;
    void Push(const T&);
    void Pop();  // if empty throw exeption
    T& Top() const;
    bool Empty() const;

   private:
    T* v_;
    size_t vsize_;
    size_t vused_;
};

template <typename T>
Stack<T>::Stack() : v_(new T[16]), vsize_(16), vused_(0) {}

template <typename T>
Stack<T>::~Stack() noexcept {
    delete[] v_;
}

template <typename T>
Stack<T>::Stack(const Stack& other)
    : v_(NewCopy(other.v_, other.vsize_, other.vsize_)),
      vsize_(other.vsize_),
      vused_(other.vused_) {}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this != &other) {
        T* new_v = NewCopy(other.v_, other.vsize_, other.vsize_);
        delete v_;
        v_ = new_v;
        vsize_ = other.vsize_;
        vused_ = other.vused_;
    }
    return *this;
}

template <typename T>
size_t Stack<T>::Count() const {
    return vused_;
}

template <typename T>
void Stack<T>::Push(const T& val) {
    if (vused_ == vsize_) {
        size_t vsize_new = vsize_ * 2 + 1;
        T* v_new = NewCopy(v_, vsize_, vsize_new);
        delete[] v_;
        v_ = v_new;
        vsize_ = vsize_new;
    }
    v_[vused_] = val;
    ++vused_;
}

template <typename T>
void Stack<T>::Pop() {
    if (Count() == 0)
        throw "pop from empty stack";
    --vused_;
}

template <typename T>
bool Stack<T>::Empty() const {
    return vused_ == 0;
}

template <typename T>
T& Stack<T>::Top() const {
    if (vused_ == 0)
        throw "empty stack";
    return v_[vused_ - 1];
}

int main() {
    auto mystack = Stack<int>{};
    mystack.Push(10);
    assert(mystack.Count() == 1);
    auto anotherstack = mystack;
    mystack = anotherstack;
    assert(anotherstack.Count() == 1);
    assert(anotherstack.Top() == 10);
    assert(mystack.Top() == 10);
    mystack.Pop();
    assert(mystack.Count() == 0);
}