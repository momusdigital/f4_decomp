// Functions of bshavok/bhkCharRigidBodyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141dd40c0  bshavok/bhkCharRigidBodyManager.cpp:83
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    unsigned int capacity;
};

void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);

// The aligned allocator and BSTArrayBase with their out-of-line destructors.
struct BSTAlignedHeapArrayAllocatorOwner : BSTAlignedHeapArrayAllocatorBase
{
    ~BSTAlignedHeapArrayAllocatorOwner() { BSTAlignedHeapArrayAllocatorBase_dtor(this); }
};

struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSTAlignedArray
{
public:
    ~BSTAlignedArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTAlignedHeapArrayAllocatorOwner allocator;
    BSTArrayBaseOwner base;
};

class bhkCharRigidBodyController;
class bhkCharRigidBodyControllerIndexTable;
void BSTScatterTableBase_dtor_bhkCharRigidBodyController(bhkCharRigidBodyControllerIndexTable* table);

// The scatter table behind BSTHashMap<bhkCharRigidBodyController*, unsigned int>; destructor out of line.
class bhkCharRigidBodyControllerIndexTable
{
public:
    ~bhkCharRigidBodyControllerIndexTable() { BSTScatterTableBase_dtor_bhkCharRigidBodyController(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class bhkCharRigidBodyControllerIndexMap
{
public:
    unsigned __int64 uiPolicy;
    bhkCharRigidBodyControllerIndexTable table;
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener() {}

    void* pWorld;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        char deferredState[0x48];
    };

    virtual ~bhkCharRigidBodyManager();

    BSTArray<bhkCharRigidBodyController*> RigidBodyControllersA;
    bhkCharRigidBodyControllerIndexMap mRigidBodyControllerIndex;
    BSTAlignedArray<ThreadLocalCharRBDeferredCmds> DeferredCommandsA;
};

// src: PC_PDB_2019 0x141dd40c0
bhkCharRigidBodyManager::~bhkCharRigidBodyManager()
{
}

// @f4 0x141dd4ce0  bscore/BSTScatterTable.h:527
struct ScatterEntry {
    uint64_t key;
    uint32_t value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd4ce0
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharRigidBodyController(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
