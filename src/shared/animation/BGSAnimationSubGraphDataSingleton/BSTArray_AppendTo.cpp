#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSFixedString.h"

// src: PC_PDB_2019 class layout BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> > (allocator at 0x0, BSTArrayBase at 0x10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);   // src: map 0x14002e3f0 (parameter name src: reasoned)
    template <class T2, class Allocator2>
    bool AppendTo(BSTArray<T2, Allocator2>& arDestArray) const;

    // Q14: the small allocator's size word (bit 31 = local buffer in use) and its buffer, read through the shared header's ExtendedBuffer bytes
    uint32_t QAllocSize() const { return *reinterpret_cast<const uint32_t*>(&ExtendedBuffer[0]) & 0x7fffffff; }   // src: reasoned (allocator accessor)
    const T* QBuffer() const   // src: reasoned (allocator accessor)
    {
        if (*reinterpret_cast<const uint32_t*>(&ExtendedBuffer[0]) & 0x80000000)   // Q14: as above
            return reinterpret_cast<const T*>(&ExtendedBuffer[8]);
        return *reinterpret_cast<T* const*>(&ExtendedBuffer[8]);
    }
    bool Reserve(uint32_t auiSize)   // src: reasoned (grow the buffer to hold auiSize items)
    {
        uint32_t uiCapacity = QAllocSize();   // src: reasoned
        if (uiCapacity < auiSize) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);   // src: reasoned
            return SetAllocSize(functor, uiCapacity, auiSize, sizeof(T));
        }
        return true;
    }
    const T* begin() const { return !size ? 0 : QBuffer(); }          // src: reasoned (iterator start)
    const T* end() const { return !size ? 0 : QBuffer() + size; }     // src: reasoned (iterator end)
};

// src: PC_PDB_2019 0x1400331d0
template <>
template <>
bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSTSmallArrayHeapAllocator<8> >(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    if (!arDestArray.Reserve(size + arDestArray.size))
        return false;
    const BSFixedString* pIter = begin();   // src: reasoned
    const BSFixedString* pEnd = end();   // src: reasoned
    if (pIter != pEnd) {
        do {
            arDestArray.Add(*pIter);
        } while (++pIter != pEnd);
        return true;   // Q14: a return inside the non-empty branch gives the game's restore order (rbx before rdi) after the loop
    }
    return true;
}
