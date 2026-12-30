#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <vector>
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}

namespace bnet { namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;
typedef bnet::_impl::StdAllocator<NameString> NameAlloc;
namespace std {
template<> void vector<NameString,NameAlloc>::push_back(NameString&& value);
}
namespace bnet { namespace _impl {
template<class T, size_t N, bool Expand, class Alloc>
class FixedVector : public std::vector<T,Alloc> {
    typedef std::vector<T,Alloc> Base;
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
    void CopyStaticToDynamic(size_t required);
public:
    void push_back(T&& val);
};
template<class T> void ConstructAt(T* dest,T&& val) { new (dest) T(std::move(val)); }
// src: PC_PDB_2019 0x14259a530
template<class T, size_t N, bool Expand, class Alloc>
void FixedVector<T,N,Expand,Alloc>::push_back(T&& val)
{
    if (!Base::empty()) {
        Base::push_back(std::move(val));
        m_size = Base::size();
    } else {
        size_t required = m_size + 1;
        if (required > N) {
            CopyStaticToDynamic(required);
            Base::push_back(std::move(val));
            m_size = Base::size();
        } else {
            ConstructAt(reinterpret_cast<T*>(m_buffer) + (required - 1),std::move(val));
            ++m_size;
        }
    }
}
template void FixedVector<NameString,40,true,NameAlloc>::push_back(NameString&&);
}}
