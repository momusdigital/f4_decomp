#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSScript_IVirtualMachine.h"
#include <new>
#include "shared/BSIntToType.h"

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulData, unsigned int auiCRC);
}


namespace BSCRC32
{
    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

namespace BSScript
{
    // The Papyrus VM's handle policy (bsscript, abstract). The shared headers declare the struct only; slots 6 and 8 are
    // the ones this unit calls, the others place them in the table (GameScript::HandlePolicy's, 0x142d924a8).
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 auiCObjHandle) const = 0;   // slot 1
        virtual bool GetHandleType(unsigned __int64 auiCObjHandle, unsigned int& auiTypeID) const = 0;   // slot 2
        virtual bool IsHandleLoaded(unsigned __int64 auiCObjHandle) const = 0;   // slot 3
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiCObjHandle) const = 0;   // slot 4
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiCObjHandle) const = 0;   // slot 5
        virtual unsigned __int64 EmptyHandle() const = 0;   // slot 6: 0xffff00000000, the handle of form id 0
        virtual unsigned __int64 GetHandleForObject(unsigned int auiTypeID, const void* apObject) const = 0;   // slot 7
        virtual bool IsReferenceHandle(unsigned __int64 auiCObjHandle) const = 0;   // slot 8: HandleIsType(0x40, the TESObjectREFR type)
    };

    // The base of every bind policy (bsscript, abstract): the private virtuals the game's policy implements, three of
    // them here, in the order of the game's table (0x142d923c8).
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();

    protected:
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle) = 0;   // slot 1
        virtual void ObjectNoLongerNeeded(unsigned __int64 auiCObjHandle) = 0;   // slot 2
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle) = 0;       // slot 3

        BSScript::IVirtualMachine* pVM;   // +0x08
        uint8_t unk10[0x40];              // +0x10: the base's own data (the class is 0x50 bytes)
    };
}

// The engine's set of unsigned __int64 on a scatter table (BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy>
// in the game, not in the shared headers yet). An entry is the key, then the next entry of its chain; the last entry of
// a chain points at the sentinel, one past the end of the table. Only what this unit reads is named.
struct ScatterEntry
{
    // A set keeps the key only: the value that goes with it is dropped
    ScatterEntry(ScatterEntry* apNext, const unsigned __int64& arKey, const unsigned __int64&) : key(arKey), next(apNext) {}

    unsigned __int64 key;
    ScatterEntry* next;
};

// The kernel's SetAt hands the value an entry held back to this functor; a set has none to hand back
struct ScatterTableNoOpPreviousValueFunctor
{
    void operator()(const unsigned __int64&) {}
};

struct ScatterTableBase
{
    static void ConstructEntry(ScatterEntry* apEntry, ScatterEntry* apNext, const unsigned __int64& arKey,
        const unsigned __int64& arValue)
    {
        new (apEntry) ScatterEntry(apNext, arKey, arValue);
    }

    // The first entry of the table's circular free list, or null when the table is full
    static ScatterEntry* GetNewEntry(ScatterEntry* apEntries, unsigned int& aruiFreeCount,
        unsigned int& aruiFreeCursor, unsigned int auiCapacity)
    {
        ScatterEntry* pFree = 0;
        if (aruiFreeCount)
        {
            do
            {
                aruiFreeCursor = (aruiFreeCursor - 1) & (auiCapacity - 1);
                ScatterEntry* pCandidate = &apEntries[aruiFreeCursor];
                if (!pCandidate->next)
                    pFree = pCandidate;
            } while (!pFree);
            --aruiFreeCount;
        }
        return pFree;
    }

    // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>: stores the value under the key in the chain that starts at
    // entries[hash & (uiCapacity - 1)], taking an entry from the free list when the chain holds another key; false when
    // the table is full (the caller rehashes and tries again). The body is the game's, written out: its caller relies on
    // seeing that the key is only read.
    bool BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterEntry* apEntries, unsigned int auiHash, const unsigned __int64& arKey,
        const unsigned __int64& arValue, ScatterTableNoOpPreviousValueFunctor& aPreviousValueFunctor)
    {
        if (!apEntries)
            return false;

        ScatterEntry* pBucket = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pBucket->next)
        {
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
            --uiFreeCount;
            return true;
        }

        ScatterEntry* pEntry = pBucket;
        do
        {
            if (pEntry->key == arKey)
            {
                // a set stores no value: the previous one is handed back and dropped
                aPreviousValueFunctor(pEntry->key);
                return true;
            }
            pEntry = pEntry->next;
        } while (pEntry != pSentinel);

        ScatterEntry* pFree = GetNewEntry(apEntries, uiFreeCount, uiFreeCursor, uiCapacity);
        if (!pFree)
            return false;

        const unsigned int uiHomeHash = BSCRC32::CRC(pBucket->key);
        ScatterEntry* pHome = &apEntries[uiHomeHash & (uiCapacity - 1)];
        if (pBucket == pHome)
        {
            ConstructEntry(pFree, pBucket->next, arKey, arValue);
            pBucket->next = pFree;
        }
        else
        {
            ScatterEntry* pPrevious = pHome;
            while (pPrevious->next != pBucket)
                pPrevious = pPrevious->next;
            memcpy(pFree, pBucket, sizeof(ScatterEntry));
            pPrevious->next = pFree;
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
        }
        return true;
    }

    // BSTScatterTableBase::Rehash: doubles the table and moves the entries into it
    void BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy();

    // The game inlines this where it is called. Q14: the keyword keeps the compiler from leaving the call
    __forceinline void Insert(const unsigned __int64& arKey)
    {
        ScatterTableNoOpPreviousValueFunctor previousValueFunctor;
        const unsigned int uiHash = BSCRC32::CRC(arKey);
        while (!BSTScatterTableKernel_SetAt_uint64_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(pEntries, uiHash, arKey, arKey, previousValueFunctor))
            BSTScatterTableBase_Rehash_uint64_BSTSetKeyValuePolicy();
    }

    unsigned int unk00;                   // +0x00
    unsigned int uiCapacity;              // +0x04: entries in the table, a power of two (0: no table yet)
    unsigned int uiFreeCount;             // +0x08
    unsigned int uiFreeCursor;            // +0x0C
    ScatterEntry* pSentinel;    // +0x10
    unsigned __int64 unk18;               // +0x18
    ScatterEntry* pEntries;     // +0x20
};

// BSTSetBase: its empty hash and key/value policies, then the table. GetIsElement's body is the game's, written out.
struct ScatterSet
{
    bool BSTSetBase_GetIsElement_uint64(const unsigned __int64& arKey) const
    {
        const unsigned int uiHash = BSCRC32::CRC(arKey);
        const ScatterEntry* pFound = 0;
        ScatterEntry* pEntry = table.pEntries;
        if (pEntry)
        {
            pEntry = &pEntry[uiHash & (table.uiCapacity - 1)];
            while (pEntry->next)
            {
                if (pEntry->key == arKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
                if (!pEntry || pEntry == table.pSentinel)
                    break;
            }
        }
        return pFound != 0;
    }

    unsigned __int64 unk00;                        // +0x00
    ScatterTableBase table;              // +0x08
};

namespace GameScript
{
    // src: PC_PDB_2019 (class layout and members)
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void InitScripts(unsigned __int64 auiCObjHandle);   // 0x14131bee0

    protected:
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);

    private:
        BSSpinLock kQueueLock;         // +0x50
        bool bResolveCalled;           // +0x58
        bool bIgnoringClear;           // +0x59
        bool bInitialLoadDone;         // +0x5A
        uint8_t unk5B[5];              // +0x5B
        uint8_t kQueuedObjects[0x30];  // +0x60: BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTDefaultScatterTable>
        uint8_t kQueuedAliases[0x18];  // +0x90: BSTArray<unsigned __int64, BSTArrayHeapAllocator>
        ScatterSet kInitiallyLoadedObjects;   // +0xA8
    };
}

// Files the allocations made inside a scope under the unit's memory context, then restores the thread's own
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t auiContext) : previousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = previousContext; }
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x14131ca40
void GameScript::ObjectBindPolicy::AddBoundInfoImpl(unsigned __int64 auiCObjHandle)
{
    BSScript::IObjectHandlePolicy& handlePolicy = pVM->GetObjectHandlePolicy();
    if (auiCObjHandle == handlePolicy.EmptyHandle() || handlePolicy.IsReferenceHandle(auiCObjHandle))
    {
        BSAutoLock<BSSpinLock> lock(kQueueLock);
        if (!bInitialLoadDone && !kInitiallyLoadedObjects.BSTSetBase_GetIsElement_uint64(auiCObjHandle))
        {
            // The table may allocate: the allocation is filed under the unit's memory context
            ScopedMemoryContext memoryContext(22);
            kInitiallyLoadedObjects.table.Insert(auiCObjHandle);
        }
    }
    else
    {
        InitScripts(auiCObjHandle);
    }
}
