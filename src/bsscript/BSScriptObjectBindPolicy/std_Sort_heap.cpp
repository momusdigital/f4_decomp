#include "f4_common.h"
#include <algorithm>
#include <cstddef>
#include <utility>

namespace bnet {
template <class Char>
class BasicSubString {
public:
    BasicSubString(const BasicSubString& other)
        : data(other.data), length(other.length) {}

    BasicSubString& operator=(const BasicSubString& other)
    {
        data = other.data;
        length = other.length;
        return *this;
    }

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

// src: std::_Adjust_heap<Header *> of the same unit; it has no symbol-map name
void std_Adjust_heap_HttpHeader(Header* first, ptrdiff_t hole, ptrdiff_t bottom, Header&& val);

namespace std {
// src: the unit's own _Adjust_heap for headers, called by address (std::_Sort_heap below is the target)
template <>
inline void _Adjust_heap<Header*, ptrdiff_t, Header>(Header* first, ptrdiff_t hole, ptrdiff_t bottom, Header&& val)
{
    std_Adjust_heap_HttpHeader(first, hole, bottom, std::move(val));
}

// src: std::_Sort_heap<Header *> (no symbol-map name: reasoned from the heap helpers of this unit)
template void _Sort_heap<Header*>(Header*, Header*);
}
