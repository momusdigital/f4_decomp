#include "f4_common.h"
#include <vector>
#include <iterator>

namespace bnet { namespace _impl {
template <class T> class StdAllocator : public std::allocator<T>
{
public:
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
};
}}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;
typedef std::move_iterator<std::vector<char>::iterator> MoveIter;

template CharVector::iterator CharVector::insert<std::move_iterator<CharVector::iterator> >(CharVector::const_iterator, std::move_iterator<CharVector::iterator>, std::move_iterator<CharVector::iterator>);
