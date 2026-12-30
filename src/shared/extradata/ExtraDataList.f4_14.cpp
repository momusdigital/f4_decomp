// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "types/CellGrassData.h"

// @f4 0x1400992c0  shared/extradata/ExtraDataList.cpp:16201
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExtraDataList_ClearGrassHandleArray {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1400992c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0); the
// game's code inlines it.// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_CELL_GRASS_DATA = 0xa7
};



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: Clear and its parameter); Clear with its body as
// the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};


class CellGrassData;
class AddCellGrassTask;


// src: PDB 1.10.155 (members; the size, 0x38)
class ExtraCellGrassData : public BSExtraData
{
public:
    BSTArray<CellGrassData*, BSTArrayHeapAllocator> GrassHandleA;
    NiPointer<AddCellGrassTask> spAddGrassTask;
};

// src: PDB 1.10.155 (members, RemoveExtra, UnlinkExtra and their parameters; the size, 0x18). RemoveExtra as the game's
// own copy shows it (0x140080480): the data's type is unlinked from the list, and the unlinked data deleted on request.
class BaseExtraList
{
public:
    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        if (apExtra)
        {
            BSExtraData* pRemoved = UnlinkExtra(apExtra->cEtype);
            if (pRemoved && abDelete)
                delete pRemoved;
        }
    }

    BSExtraData* UnlinkExtra(unsigned char aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods and their parameters; the
// size, 0x28). RemoveExtra as the game's own copy shows it (0x140046150): the list's lock held for writing around the
// base list's removal.
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
        ExtraData.RemoveExtra(apExtra, abDelete);
    }

    void ClearGrassHandleArray();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Empties the cell's grass handle array and frees its block; the grass data itself is removed from the list (and
// deleted) unless a grass task is still queued on it.
void ExtraDataList::ClearGrassHandleArray()
{
    ExtraCellGrassData* pGrassData = static_cast<ExtraCellGrassData*>(GetExtraData(EXTRA_CELL_GRASS_DATA));
    if (pGrassData)
    {
        pGrassData->GrassHandleA.Clear(true);
        if (!pGrassData->spAddGrassTask)
            RemoveExtra(pGrassData, true);
    }
}
}   // namespace ns_ExtraDataList_ClearGrassHandleArray
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140099510  shared/extradata/ExtraDataList.cpp:16236
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExtraDataList_RemoveAddGrassTask {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x140099510 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0); the
// game's code inlines it.// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_CELL_GRASS_DATA = 0xa7
};




// src: PDB 1.10.155 (members, the destructor, IncRefCount, DecRefCount and its local; the size, 0x40): the decremented
// count is kept in its own local, as the game's DecRefCount has it
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        const int ires1 = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (ires1 == 0)
            delete this;
    }

private:
    uint8_t unknown008[0x28];
    int iRefCount;
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (the base chain; the sizes, 0x60 and 0x78)
class QueuedFile : public IOTask
{
    uint8_t unknown040[0x20];
};

class AddCellGrassTask : public QueuedFile
{
    uint8_t unknown060[0x18];
};




// src: PDB 1.10.155 (members; the size, 0x38)
class ExtraCellGrassData : public BSExtraData
{
public:
    BSTArray<CellGrassData*, BSTArrayHeapAllocator> GrassHandleA;
    NiPointer<AddCellGrassTask> spAddGrassTask;
};

// src: PDB 1.10.155 (members, RemoveExtra, UnlinkExtra and their parameters; the size, 0x18). RemoveExtra as the game's
// own copy shows it (0x140080480): the data's type is unlinked from the list, and the unlinked data deleted on request.
class BaseExtraList
{
public:
    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        if (apExtra)
        {
            BSExtraData* pRemoved = UnlinkExtra(apExtra->cEtype);
            if (pRemoved && abDelete)
                delete pRemoved;
        }
    }

    BSExtraData* UnlinkExtra(unsigned char aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods and their parameters; the
// size, 0x28). RemoveExtra as the game's own copy shows it (0x140046150): the list's lock held for writing around the
// base list's removal.
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
        ExtraData.RemoveExtra(apExtra, abDelete);
    }

    void RemoveAddGrassTask();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Lets go of the cell's queued grass task; the grass data itself is removed from the list (and deleted) once its
// handle array is empty.
void ExtraDataList::RemoveAddGrassTask()
{
    ExtraCellGrassData* pGrassData = static_cast<ExtraCellGrassData*>(GetExtraData(EXTRA_CELL_GRASS_DATA));
    if (pGrassData)
    {
        pGrassData->spAddGrassTask = 0;
        if (!pGrassData->GrassHandleA.size)
            RemoveExtra(pGrassData, true);
    }
}
}   // namespace ns_ExtraDataList_RemoveAddGrassTask
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
