#include <bits/stdc++.h>

class B {
   public:
    virtual ~B() {};
    void operator delete(void*, size_t) noexcept {};
    void operator delete[](void*, size_t) noexcept {};
    void f(void*, size_t) noexcept {};
};

class D : public B {
   public:
    void operator delete(void*) noexcept {};
    void operator delete[](void*) noexcept {};
};

typedef void (B::*PMF)(void*, size_t);
PMF p1 = &B::f;
// PMF p2 = &(
//     B::
//     operator delete);  //compile error because operator delete is static function not member function

class X {
   public:
    void* operator new(size_t s, int)  {
        return ::operator new(s);
    }

    // allocate memory -> construct X -> place X into allocated memory
    // but if exception happen when constructing X 
    // compiler try to find corresponding operator delete but can not find so leak occurs
    // because X does not defined operator delete(void*, int) 
};



class SharedMemory {
   public:
    static void* Allocate(size_t s) { 
        // return OsSpecificSharedMemAllocation(s); 
    }
    static void Deallocate(void* p, int i = 0) {
        // OsSpecificSharedMemDeallocation(p, i);
    }
};

class Y {
   public:
    void* operator new(size_t s, SharedMemory& m)  {
        return m.Allocate(s);
    }
    // again same problem as X
    // exception occurs at Y::Y then no corresponding operator delete so leak occurs
    // operator new(size_t s, SharedMemory& m) is not defined
    // operator delete(void* p, SharedMemory& m, int i) -> this is useless

    void operator delete(void* p, SharedMemory& m, int i) throw() {
        m.Deallocate(p, i);
    }
};



void operator delete(void* p) throw() {
    SharedMemory::Deallocate(p);
}
// this help with the case delete pY (pY is a pointer to Y)
// but dangerous error because it will call event for pointer allocated by default operator new
// which is allocated on heap -> crash 

void operator delete(void* p, std::nothrow_t&) throw() {
    SharedMemory::Deallocate(p);
}
// same but for pointer create via new (nothrow) Y


int main() {

    D* pd1 = new D;
    delete pd1;

    B* pb1 = new D;
    delete pb1;

    D* pd2 = new D[10];
    delete[] pd2;

    B* pb2 = new D[10];
    delete[] pb2;

    return 0;
}