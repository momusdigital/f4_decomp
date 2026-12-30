// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1400886f0  shared/extradata/ExtraDataList.cpp:8242
namespace ns_ExtraDataList_SetRagDollData {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RagDollData = 0x14
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class RagDollData {
public:
    RagDollData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    bool UpdateDataFromReference(TESObjectREFR* apRef);

    char pad00[0x20];
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraRagDollData : public BSExtraData {
public:
    ExtraRagDollData();
    virtual ~ExtraRagDollData();

    RagDollData* pData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRagDollData(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1400886f0
void ExtraDataList::SetRagDollData(TESObjectREFR* apRef)
{
    ScopedMemoryContext context(94);
    if (apRef) {
        ExtraRagDollData* pExtra = static_cast<ExtraRagDollData*>(ExtraDataList_GetExtraData(this, kExtraData_RagDollData));
        if (!pExtra) {
            pExtra = new ExtraRagDollData();
            pExtra->pData = new RagDollData();
            AddExtra(pExtra);
        }
        pExtra->pData->UpdateDataFromReference(apRef);
    } else {
        RemoveExtra(kExtraData_RagDollData);
    }
}
}   // namespace ns_ExtraDataList_SetRagDollData

// @f4 0x140088c80  shared/extradata/ExtraDataList.cpp:11685
namespace ns_ExtraDataList_SetLastFinishedSequence {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_LastFinishedSequence = 0x40
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraLastFinishedSequence : public BSExtraData {
public:
    explicit ExtraLastFinishedSequence(const char* apSequenceName);
    virtual ~ExtraLastFinishedSequence();

    void ReplaceSequenceName(const char* apSequenceName);

    char* pSequenceName;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetLastFinishedSequence(const char* apSequenceName);
};

// src: PC_PDB_2019 0x140088c80
void ExtraDataList::SetLastFinishedSequence(const char* apSequenceName)
{
    ScopedMemoryContext context(94);
    if (apSequenceName) {
        ExtraLastFinishedSequence* pExtra =
            static_cast<ExtraLastFinishedSequence*>(ExtraDataList_GetExtraData(this, kExtraData_LastFinishedSequence));
        if (!pExtra) {
            AddExtra(new ExtraLastFinishedSequence(apSequenceName));
        } else {
            pExtra->ReplaceSequenceName(apSequenceName);
        }
    } else {
        RemoveExtra(kExtraData_LastFinishedSequence);
    }
}
}   // namespace ns_ExtraDataList_SetLastFinishedSequence

// @f4 0x140088fe0  shared/extradata/ExtraDataList.cpp:11517
namespace ns_ExtraDataList_AddFollowersUnchecked {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Follower = 0x1d
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 (class name).  Its constructors are not in BSTArray.h yet.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }

    Allocator alloc;    // 00
    BSTArrayBase base;  // 10
};

// src: PC_PDB_2019 (class name)
class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo;

    ExtraFollower() : BSExtraData(kExtraData_Follower) {}
    virtual ~ExtraFollower();

    BSTArray<FollowerInfo, BSTArrayHeapAllocator> kFollowers;  // 18
};

typedef BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator> FollowerArray;

// BSTArray<ExtraFollower::FollowerInfo>::CopyTo / AppendTo
bool BSTArray_CopyTo_ExtraFollower(const FollowerArray* apSource, FollowerArray& arDest);
bool BSTArray_AppendTo_ExtraFollower(const FollowerArray* apSource, FollowerArray& arDest);

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddFollowersUnchecked(ExtraFollower* apFollowerExtra);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140088fe0
void ExtraDataList::AddFollowersUnchecked(ExtraFollower* apFollowerExtra)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    const FollowerArray& kSource = apFollowerExtra->kFollowers;
    ExtraFollower* pExtra = static_cast<ExtraFollower*>(ExtraDataList_GetExtraData(this, kExtraData_Follower));
    if (!pExtra) {
        pExtra = new ExtraFollower();
        AddExtra(pExtra);
        BSTArray_CopyTo_ExtraFollower(&kSource, pExtra->kFollowers);
    } else {
        BSTArray_AppendTo_ExtraFollower(&kSource, pExtra->kFollowers);
    }
}
}   // namespace ns_ExtraDataList_AddFollowersUnchecked
