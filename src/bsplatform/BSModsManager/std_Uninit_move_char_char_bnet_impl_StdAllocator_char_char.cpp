#include "f4_common.h"
#include <memory>

// src: PC_PDB_2019 0x14258a790
// std::_Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>: moves [first, last) into raw storage at
// dest through the bnet allocator (destroying what was built if a construction throws) and returns the end.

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

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    T* allocate(size_t n);
    void deallocate(T* p, size_t n);
};
}
}

namespace std
{
template <>
char* _Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>(
    char* _First, char* _Last, char* _Dest, _Wrap_alloc<bnet::_impl::StdAllocator<char> >& _Al, char*,
    _Nonscalar_ptr_iterator_tag)
{
    char* _Next = _Dest;
    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, (char&&)*_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}
