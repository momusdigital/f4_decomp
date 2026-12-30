#include "f4_common.h"
#include <memory>

namespace bnet {
template <class Char>
class BasicSubString {
public:
    BasicSubString(const BasicSubString& other)
        : data(other.data), length(other.length) {}

private:
    // Field names inferred from the length-limited character comparison.
    const Char* data;
    size_t length;
};

template <class Name, class Value>
class HttpHeader {
    Name name;
    Value value;
};
}

typedef bnet::BasicSubString<char> HeaderString;
typedef bnet::HttpHeader<HeaderString, HeaderString> Header;

namespace bnet { namespace _impl {
template <class T>
class StdAllocator {
public:
    typedef T value_type;
};
}}

typedef bnet::_impl::StdAllocator<Header> HeaderAllocator;

// src: reasoned from the range, allocator and iterator tag passed by callers
namespace std {
template Header* _Uninit_move(Header*, Header*, Header*, _Wrap_alloc<HeaderAllocator>&,
                              Header*, _Nonscalar_ptr_iterator_tag);
}
