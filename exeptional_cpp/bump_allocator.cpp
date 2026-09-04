#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

using std::vector;

template <size_t size>
class BumpAllocator {
   public:
    template <typename T>
    T* allocate(size_t n) {
        void* ptr = buffer.data() + offset_;
        size_t space = size - offset_;
        if (std::align(alignof(T), n * sizeof(T), ptr, space) == nullptr) {
            throw std::bad_alloc();
        }
        offset_ = ((uint8_t*)ptr - buffer.data()) + n * sizeof(T);
        return (T*)ptr;
    }

    template <typename T, typename... Args>
    T* make(Args&&... args) {
        T* ptr = allocate<T>(1);

        if constexpr (!std::is_trivially_destructible_v<T>) {
            auto dtor_call = [](void* ptr) {
                static_cast<T*>(ptr)->~T();
            };
            DestructNode* dnodePtr = allocate<DestructNode>(1);
            DestructNode* dnode =
                new (dnodePtr) DestructNode{dtor_call, tail_, ptr};
            tail_ = dnode;
        }

        return new (ptr) T(std::forward<Args>(args)...);
    }

    void reset() {
        offset_ = 0;
        destructor();
        tail_ = nullptr;
    }

   private:
    struct DestructNode {
        void (*dtor)(void*);
        DestructNode* prev;
        void* obj;
    };

    void destructor() {
        DestructNode* dnode = tail_;
        while (dnode) {
            dnode->dtor(dnode->obj);
            dnode = dnode->prev;
        }
    }

    std::array<uint8_t, size> buffer;
    size_t offset_{0};
    DestructNode* tail_{nullptr};
};

template <typename T, size_t N>
struct BAllocator {
    typedef T value_type;

    template <typename U>
    struct rebind {
        using other = BAllocator<U, N>;
    };

    T* allocate(size_t n) { return (T*)allocator_.template allocate<T>(n); }

    void deallocate(T* p, size_t n) noexcept {}

    BumpAllocator<N> allocator_;
};

int main() {
    BumpAllocator<64> allocator;
    using std::string;
    auto pChar = allocator.make<char>('c');
    auto pInt = allocator.make<int>(10);
    auto sizeofstr = sizeof(string);
    auto alignofstr = alignof(string);
    auto pString =
        allocator.make<string>("helloasdasdasdadsadadasdadasdasdadasd");

    allocator.reset();

    pChar = allocator.make<char>('c');
    pInt = allocator.make<int>(10);
    sizeofstr = sizeof(string);
    alignofstr = alignof(string);
    pString = allocator.make<string>("hello");

    // try to use my allocator for with std::vector

    vector<int, BAllocator<int, 64>> myvec;
    // myvec.reserve(8);
    auto sizeofvec = sizeof(decltype(myvec));
    myvec.push_back(10);
    myvec.push_back(10);
    myvec.push_back(10);
    myvec.push_back(10);

    myvec.push_back(10);
    myvec.push_back(10);
    myvec.push_back(10);
    myvec.push_back(10);

    auto myvec_size = myvec.size();

    vector<string, BAllocator<string, 128>> vecstring;
    vecstring.push_back("asdasdasdasdsadasdadadasdas");
    vecstring.push_back("asdasdasdasdsadasdadadasdas");

    auto vecstring_size = vecstring.size();

    return 0;
}