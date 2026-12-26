// src/f4staging/f4blk_140030000_0_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1400301e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400301e0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BGSKeyword;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// Write-lock policy for the engine's scoped lock guard.  src: symbol map (BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT {
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// The block of a small array: bit 31 of the capacity is set while the items sit in the object itself.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetData())[auiIndex]; }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

// The game's own copy of this accessor (0x140011fe0) returns the block pointer.

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
struct BSTDefaultScatterTable;

// The race-to-index map; its layout is not used here.
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class RaceSubGraphData;

class BGSAnimationSubGraphDataSingleton
    : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    enum Role {
    };

    bool AddSubGraphData(unsigned int aOwningRaceFormIDC, unsigned int aAddingRaceFormIDC, const Role& areRole,
                         const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                         const BSScrapArray<const BGSKeyword*>& arTargetKeywordA, bool abFirst,
                         const BSFixedString& arGraphName,
                         const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int aRaceFormID, bool abCreate);

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;
    BSReadWriteLock DataLock;
};

struct SubGraphData;

// One list of sub-graphs (48 bytes); only its size matters here.
class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator> {
public:
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

// One race's sub-graph data (512 bytes).
class RaceSubGraphData {
public:
    bool AddData(uint32_t aAddingRaceFormIDC, const BGSAnimationSubGraphDataSingleton::Role& areRole,
                 const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                 const BSScrapArray<const BGSKeyword*>& arTargetKeywordA, bool abFirst,
                 const BSFixedString& arGraphName,
                 const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA);

    SubGraphDataArray SubGraphDataArrayA[10];   // one list per role, and per first / not first
    BSTSmallArray<uint32_t, 2> OwnedRaceA;
    uint8_t ucUseCount;
};

// src: PC_PDB_2019 0x1400301e0
bool BGSAnimationSubGraphDataSingleton::AddSubGraphData(unsigned int aOwningRaceFormIDC, unsigned int aAddingRaceFormIDC,
                                                        const Role& areRole,
                                                        const BSScrapArray<const BGSKeyword*>& arActorKeywordA,
                                                        const BSScrapArray<const BGSKeyword*>& arTargetKeywordA,
                                                        bool abFirst, const BSFixedString& arGraphName,
                                                        const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(115), false, 0, 0);
    bool bAdded = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DataLock);

    uint32_t uiIndex = GetOrCreateSubGraphIndex(aOwningRaceFormIDC, true);
    if (uiIndex < RaceSubGraphDataA.size) {
        uint32_t uiOwningRace = RaceSubGraphDataA[uiIndex].OwnedRaceA.size != 0 ? RaceSubGraphDataA[uiIndex].OwnedRaceA[0] : 0xffffffff;
        if (aOwningRaceFormIDC == uiOwningRace)
            bAdded = RaceSubGraphDataA[uiIndex].AddData(aAddingRaceFormIDC, areRole, arActorKeywordA, arTargetKeywordA, abFirst, arGraphName,
                                   arAnimationPathA);
    }
    return bAdded;
}
}   // namespace f4m_1400301e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
