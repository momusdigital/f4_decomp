#include "f4_common.h"
#include <utility>

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

namespace std {

// The parts of Visual C++ 2012's vector<char, StdAllocator<char> > this code uses; its move assignment is out of line.
template <class T, class A>
class vector {
public:
    ~vector() {
        if (pFirst)
            bnet_impl_detail_ToValue_ctor_helper(pFirst);
    }
    vector& operator=(vector&& arOther);
    unsigned __int64 capacity() const { return pEnd - pFirst; }

    T* pFirst;
    T* pLast;
    T* pEnd;
};

}  // namespace std

// The map's stand-in name for the key: characters in place after the heap vector and the length.
struct FixedString {
    FixedString(FixedString&& arOther);
    FixedString& operator=(FixedString&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.uiLength;
        } else {
            bnet_impl_detail_FixedString_Append_70_uint64(arOther.acBuffer, arOther.uiLength);
        }
        arOther.Clear();
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.pLast = kHeap.pFirst;
    }
    void bnet_impl_detail_FixedString_Append_70_uint64(const char* apText, unsigned __int64 auiLength);   // Append

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0x48];
};

struct ElementContainer;
void ClearElementResources(ElementContainer* apContainer);   // the map's name for the container's ClearStaticBuffer

// The heap part of the value container: three pointers, released out of line.
struct ValueVector {
    ValueVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~ValueVector() { std_vector_Tidy_MediaImageFile(); }
    void std_vector_Tidy_MediaImageFile();   // the vector's destructor body
    void std_vector_clear_MediaImageFile();   // the vector's clear

    void* pFirst;
    void* pLast;
    void* pEnd;
};

// The value: a FixedVector (the map's ElementContainer), built empty and then moved into.
struct LocalValue : ValueVector {
    LocalValue(LocalValue&& arOther) : uiSize(0) { bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(std::move(arOther)); }
    ~LocalValue() {
        if (pFirst == pLast)
            ClearElementResources(reinterpret_cast<ElementContainer*>(this));
        else
            std_vector_clear_MediaImageFile();
        uiSize = 0;
    }
    LocalValue& bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(LocalValue&& arOther);   // move from (used by the move constructor)
    LocalValue& bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(LocalValue&& arOther);   // move assignment

    unsigned __int64 uiSize;
    unsigned char acStatic[0x468];
};

// One entry (MediaImage per an earlier contributor): the key string and the value container.
struct LocalEntry {
    LocalEntry(LocalEntry&& arOther) : kKey(std::move(arOther.kKey)), kValue(std::move(arOther.kValue)) {}
    LocalEntry& operator=(LocalEntry&& arOther) {
        kKey = std::move(arOther.kKey);
        kValue.bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(std::move(arOther.kValue));
        return *this;
    }
    LocalEntry& bnet_MediaImage_operator_assign(LocalEntry&& arOther);   // the same move assignment, out of line

    FixedString kKey;   // 0x00
    LocalValue kValue;       // 0x68
};

// src: reasoned name 0x1426a8730: std::swap of two entries, as Visual C++ 2012's <utility> writes it.
void std_swap_bnet_MediaImage(LocalEntry& arLeft, LocalEntry& arRight) {
    LocalEntry kTmp = std::move(arLeft);
    arLeft.bnet_MediaImage_operator_assign(std::move(arRight));
    arRight = std::move(kTmp);
}
