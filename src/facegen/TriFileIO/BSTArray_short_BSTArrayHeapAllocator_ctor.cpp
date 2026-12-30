#include "f4_common.h"
#include "BSTArray.h"

void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x142935ae0
template class BSTArray<short, BSTArrayHeapAllocator>;
