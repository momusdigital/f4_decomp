// src/f4staging/f4blk_1403e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1403e5290
namespace f4m_1403e5290 {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern const BSFixedString DAT_1459d6e30;   // the extra data's name

class NiObject
{
public:
    virtual ~NiObject();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    // NiExtraData::SetName
    void FUN_141b966c0(const BSFixedString& arName);
    void* m_kName;
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSChildLockExtra() { FUN_141b966c0(DAT_1459d6e30); }
    virtual ~BSChildLockExtra();
    InitializedSpinLock kLock;      // +0x18
};
}

// src: PC_PDB_2019 0x1403e5290 (creates the extra data that carries a child lock)
NiExtraData* FUN_1403e5290()
{
    return new BSChildLockExtra;
}
}   // namespace f4m_1403e5290

// @f4 0x1403e5ac0
namespace f4m_1403e5ac0 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct SortedEntryList
{
    void** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;
};

int FUN_141b969f0(SortedEntryList* list, void* key);
void FUN_1401cd450(SortedEntryList* list, void* entry);
void FUN_141b96e80(SortedEntryList* list);
void* FUN_1403e5290(void* data);

void* FUN_1403e5ac0(SortedEntryList* list, void* key, void* data)
{
    BSAutoWriteLock guard(&list->lock);
    void* entry;
    int index = FUN_141b969f0(list, key);
    if (index >= 0)
    {
        entry = list->entries[(uint32_t)index];
    }
    else
    {
        entry = FUN_1403e5290(data);
        if (entry)
        {
            FUN_1401cd450(list, entry);
            FUN_141b96e80(list);
        }
    }
    return entry;
}
}   // namespace f4m_1403e5ac0
