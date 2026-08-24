#include <bits/stdc++.h>

template <typename T>
class StackImpl {
   public:
    StackImpl(size_t size = 0);
    ~StackImpl();
    void Swap(StackImpl& other) noexcept;
    T* v_;
    size_t vsize_;
    size_t vused_;
    // private:
    StackImpl(const StackImpl&) = delete;
    StackImpl& operator=(const StackImpl&) = delete;
};

template <typename T>
StackImpl<T>::StackImpl(size_t size)
    : v_(static_cast<T*>(size == 0 ? 0 : operator new(sizeof(T) * size))),
      vsize_(size),
      vused_(0) {}

template <typename T>
StackImpl<T>::~StackImpl() {
    destroy(v_, v_ + vused_);
    operator delete(v_);
}

template <typename T>
void StackImpl<T>::Swap(StackImpl& other) noexcept {
    using std::swap;
    swap(v_, other.v_);
    swap(vsize_, other.vsize_);
    swap(vused_, other.vused_);
}

template <class T>
class Stack {
   public:
    explicit Stack(size_t size = 0);
    Stack(const Stack&);
    Stack& operator=(const Stack&);
    size_t Count() const;
    void Push(const T&);
    T& Top();    // if empty throw exception
    void Pop();  // if empty throw exception

   private:
    StackImpl<T> impl_;
};

template <typename T>
Stack<T>::Stack(size_t size) : impl_(size) {}

template <typename T>
Stack<T>::Stack(const Stack& other) : impl_(other.impl_.vsize_) {
    while (impl_.vused_ < other.impl_.vused_) {
        std::construct_at(impl_.v_ + impl_.vused_,
                          other.impl_.v_[impl_.vused_]);
        ++impl_.vused_;
    }
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    return *this;
}

template <typename T>
size_t Stack<T>::Count() const {}

template <typename T>
void Stack<T>::Push(const T& val) {}

template <typename T>
T& Stack<T>::Top() {}

template <typename T>
void Stack<T>::Pop() {}

int main() {
    // Stack<std::string> mystack(2);
    // assert(mystack.Count() == 0);
    // mystack.Push("Chelsea");
    // assert(mystack.Count() == 1);
    // assert(mystack.Top() == "Chelsea");

    // mystack.Push("Arsenal");
    // mystack.Push("Fullham");
    // mystack.Push("Bournemouth");

    // assert(mystack.Count() == 4);
    // assert(mystack.Top() == "Bournemouth");
    // mystack.Pop();
    // assert(mystack.Top() == "Fullham");
    // assert(mystack.Count() == 3);

    // Stack<std::string> anotherstack;
    // anotherstack = mystack;

    // assert(anotherstack.Top() == "Fullham");
    // assert(anotherstack.Count() == 3);

    return 0;
}