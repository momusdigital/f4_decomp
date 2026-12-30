// src: PC_PDB_2019 0x140089f80 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/BSAutoLockWriteLockPolicy.h"

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_CELL_TRANSCOUNT = 0x7f
};



// src: PDB 1.10.155 (members, the constructor from a type, the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (member, the default constructor, as the game's own copy shows it (0x1400aa290); the size, 0x20)
class ExtraTransitionCellCount : public BSExtraData
{
public:
    ExtraTransitionCellCount() : BSExtraData(EXTRA_CELL_TRANSCOUNT), uiCount(0) {}

    unsigned int uiCount;
};

// src: PDB 1.10.155 (members, HasExtra, GetExtraData, AddExtra and their parameters; the size, 0x18). HasExtra and
// GetExtraData as the game's own copies show them (0x140080710, 0x140080680): the type's bit in the flag bytes, then
// the first extra data of that type in the list.
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                return (pFlags[uiIndex] & (1 << (acType & 7))) != 0;
        }
        return false;
    }

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSExtraData* pFound = 0;
        if (HasExtra(acType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->cEtype == acType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, IncTransCellCount; the size,
// 0x28)
class ExtraDataList
{
public:
    unsigned int IncTransCellCount();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Counts one more transition cell for the reference (with the list locked for writing), making and adding the count
// data first if the list has none; returns the count before this one.
unsigned int ExtraDataList::IncTransCellCount()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    ExtraTransitionCellCount* pCount =
        static_cast<ExtraTransitionCellCount*>(ExtraData.GetExtraData(EXTRA_CELL_TRANSCOUNT));
    if (!pCount)
    {
        pCount = new ExtraTransitionCellCount;
        ExtraData.AddExtra(pCount);
    }
    return pCount->uiCount++;
}
