#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

struct FixedString128 {
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acInline; }

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acInline[128];
};

namespace bnet {

enum JsonError {
    kJsonErrorOk = 0,
    kJsonErrorDecodeFailed = 0x1d
};

enum JsonElementType {
    kJsonElementString = 3
};

struct JsonElement;

struct StringRef {
    StringRef() : pData(0), uiLength(0) {}
    FixedString128 bnet_BasicSubString_char_str() const;

    const char* pData;
    unsigned __int64 uiLength;
};

}  // namespace bnet

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(CharVector* apVector, unsigned __int64 auiCount);

namespace std {
// Q14: out-of-line vector::_Reallocate bound to std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate.
template <>
inline void vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(size_type auiCount) {
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(this, auiCount);
}
}  // namespace std

class FixedByteVector1000 : public CharVector {
public:
    unsigned __int64 capacity() const { return !empty() ? CharVector::capacity() : 1000; }
    void reserve(unsigned __int64 auiCount) {
        if (auiCount > capacity())
            CharVector::reserve(auiCount);
    }

    unsigned __int64 uiStaticCount;
    char acInline[1000];
};

bnet::JsonError GetJsonElementValue(
    const bnet::JsonElement* apNode,
    const char* apPath,
    bnet::StringRef& arValue,
    bnet::JsonElementType aeExpectedType);
bool LookupFoundSlot(void* apText, void* apLength, void* apOut);

// src: reasoned name 0x14269f660: sibling of ReadDoubleElement/ReadInt64Element; reads a base64 JSON string element and decodes it into bytes.
bnet::JsonError ReadBase64Element(
    const bnet::JsonElement* apNode,
    const char* apPath,
    FixedByteVector1000* apOut)
{
    bnet::StringRef kValue;
    bnet::JsonError aeResult[1];   // Q14: 1-element array SROA keeps result in ebx and apOut in rdi
    aeResult[0] = GetJsonElementValue(apNode, apPath, kValue, bnet::kJsonElementString);
    if (aeResult[0] == bnet::kJsonErrorOk) {
        unsigned __int64 auiBlocks[1] = { kValue.uiLength / 4 };   // Q14: 1-element array SROA keeps block count in rcx
        apOut->reserve(auiBlocks[0] * 3 + 1);
        if (!LookupFoundSlot(
                const_cast<char*>(kValue.bnet_BasicSubString_char_str().c_str()),
                reinterpret_cast<void*>(kValue.uiLength),
                apOut)) {
            aeResult[0] = bnet::kJsonErrorDecodeFailed;
        }
    }
    return aeResult[0];
}
