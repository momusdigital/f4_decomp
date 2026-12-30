#include "f4_common.h"

// BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Insert: 159 bytes.
// Real name (PC_PDB_2019): BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::Insert
// Declaration: bool BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, InventoryUserUIInterfaceEntry const& aValue)
// Decorated: ?Insert@?$BSTArray@VInventoryUserUIInterfaceEntry@@VBSTArrayHeapAllocator@@@@QEAA_NIAEBVInventoryUserUIInterfaceEntry@@@Z
// Original source file: Game/Interface/HUD/HUDQuickContainerDataModel.cpp
// Tag it: // src: PC_PDB_2019 0x140aa1fa0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140aa1fa0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#include "BSTArray.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 (BSTArrayBase::InsertUninitialized, not in BSTArray.h; bound by its decorated name)
struct BSTArrayBaseInsert : BSTArrayBase
{
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex,
        uint32_t auiItemSize);
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<8>: local buffer flagged in the top capacity bit)
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    void* pBuffer;
};

void BSTArrayBase_ctor(BSTArrayBase* apThis) throw();   // BSTArrayBase::BSTArrayBase()

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const throw();
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned short, 4>)
template <class T, uint32_t COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * COUNT> >
{
public:
    BSTSmallArray(const BSTSmallArray& arArray) { arArray.CopyTo(*this); }
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle(const Handle& arHandle);
        uint64_t uiID;
    };
}

void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryInterface::Handle* apThis, const InventoryInterface::Handle& arHandle) throw();

inline InventoryInterface::Handle::Handle(const Handle& arHandle)
{
    InventoryInterface_Handle_ctor_BGSInventoryInterface(this, arHandle);
}

class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle hInvHandle;              // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 08
};

template <>
class BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBaseInsert
{
public:
    bool Insert(uint32_t aiIndex, const InventoryUserUIInterfaceEntry& aValue);
};

// src: PC_PDB_2019 0x140aa1fa0
bool BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Insert(uint32_t aiIndex,
    const InventoryUserUIInterfaceEntry& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool bResult = BSTArrayBase_InsertUninitialized(functor, data, capacity, aiIndex, sizeof(InventoryUserUIInterfaceEntry));
    if (bResult)
        new (&((InventoryUserUIInterfaceEntry*)data)[aiIndex]) InventoryUserUIInterfaceEntry(aValue);
    return bResult;
}
