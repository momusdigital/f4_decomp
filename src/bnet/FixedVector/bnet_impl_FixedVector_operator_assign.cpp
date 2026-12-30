#include "f4_common.h"

#include <vector>
#include <new>
#include <utility>

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
namespace _impl
{
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;
        template <class U> struct rebind { typedef StdAllocator<U> other; };

        StdAllocator() {}
        template <class U> StdAllocator(const StdAllocator<U>&) {}

        pointer address(reference x) const { return &x; }
        pointer allocate(size_type n) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(n * sizeof(T))); }
        void deallocate(pointer p, size_type) { bnet_impl_detail_ToValue_ctor_helper(p); }
        size_type max_size() const { return size_t(-1) / sizeof(T); }
        template <class U, class A> void construct(U* p, A&& a) { ::new (p) U(std::forward<A>(a)); }
        template <class U> void destroy(U* p) { p->~U(); }
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    namespace _detail
    {
        template <class Char, unsigned N, bool Overflow, bool Terminate, class Allocator>
        class FixedString
        {
        public:
            FixedString(FixedString&& kOther);

        private:
            void Append(const Char* pText, size_t uiCount);

            std::vector<Char, Allocator> kHeap;
            size_t uiSize;
            Char aStorage[N];
        };
    }

    template <unsigned N, bool Overflow, bool Terminate, class Allocator>
    class FixedString : public _detail::FixedString<char, N, Overflow, Terminate, Allocator>
    {
    public:
        FixedString(FixedString&& kOther)
            : _detail::FixedString<char, N, Overflow, Terminate, Allocator>(std::move(kOther))
        {
        }
    };

    template <class T, size_t N, bool Overflow, class Allocator>
    class FixedVector : public std::vector<T, Allocator>
    {
    public:
        FixedVector& bnet_impl_FixedVector_operator_assign_FixedString_16(FixedVector&& kOther);

        void clear()
        {
            if (this->empty())
                ClearStaticBuffer();
            else
                std::vector<T, Allocator>::clear();
            uiSize = 0;
        }

        T* StaticData() { return reinterpret_cast<T*>(&kStorage); }

    private:
        void ClearStaticBuffer()
        {
            for (size_t i = 0; i < uiSize; ++i)
                StaticData()[i].~T();
        }

        size_t uiSize;
        union Storage
        {
            char cRaw[N * sizeof(T)];
            void* pAlign;
        } kStorage;
    };
}
}

typedef bnet::_impl::FixedString<10, true, true, bnet::_impl::StdAllocator<char> > FixedString10;
typedef std::vector<FixedString10, bnet::_impl::StdAllocator<FixedString10> > HeapStrings;
extern "C" void std_vector_Tidy_FixedString_10(HeapStrings* strings);

template <> inline void HeapStrings::_Tidy()
{
    std_vector_Tidy_FixedString_10(this);
}
template <class T, size_t N, bool Overflow, class Allocator>
bnet::_impl::FixedVector<T, N, Overflow, Allocator>& bnet::_impl::FixedVector<T, N, Overflow, Allocator>::bnet_impl_FixedVector_operator_assign_FixedString_16(FixedVector&& kOther)
{
    clear();
    if (kOther.empty())
    {
        for (size_t i = 0; i < kOther.uiSize; ++i)
            ::new (StaticData() + i) T(std::move(kOther.StaticData()[i]));
        uiSize = kOther.uiSize;
        FixedVector& source = kOther;
        source.clear();
    }
    else
    {
        std::vector<T, Allocator>::operator=(std::move(kOther));
        uiSize = kOther.uiSize;
        kOther.uiSize = 0;
    }
    return *this;
}

typedef bnet::_impl::FixedVector<FixedString10, 16, true, bnet::_impl::StdAllocator<FixedString10> > FixedString10Vector;

template FixedString10Vector& FixedString10Vector::bnet_impl_FixedVector_operator_assign_FixedString_16(FixedString10Vector&&);
