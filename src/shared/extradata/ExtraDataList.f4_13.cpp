// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include "BSReadWriteLock.h"

// @f4 0x140096430  shared/extradata/ExtraDataList.cpp:7369
namespace ns_ExtraDataList_SetActionFlag {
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
    kExtraData_Action = 0x0d
};

enum OBJECT_ACTION {
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_RESET = 1
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class ExtraAction : public BSExtraData {
public:
    explicit ExtraAction(uint8_t aeAction);
    virtual ~ExtraAction();

    uint8_t ucAction;              // 18
    TESObjectREFR* pActionRef;     // 20
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActionFlag(OBJECT_ACTION aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140096430
void ExtraDataList::SetActionFlag(OBJECT_ACTION aeType)
{
    ScopedMemoryContext context(94);
    ExtraAction* pExtra = static_cast<ExtraAction*>(ExtraDataList_GetExtraData(this, kExtraData_Action));
    if (pExtra) {
        if (aeType == OBJECT_ACTION_RESET && !pExtra->pActionRef) {
            BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        } else {
            pExtra->ucAction = static_cast<uint8_t>(aeType);
        }
    } else if (aeType != OBJECT_ACTION_RESET) {
        AddExtra(new ExtraAction(static_cast<uint8_t>(aeType)));
    }
}
}   // namespace ns_ExtraDataList_SetActionFlag

// @f4 0x1400968a0  shared/extradata/ExtraDataList.cpp:7448
namespace ns_ExtraDataList_SetActionRef {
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
    kExtraData_Action = 0x0d
};

enum OBJECT_ACTION {
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_RESET = 1
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class ExtraAction : public BSExtraData {
public:
    explicit ExtraAction(TESObjectREFR* apActionRef);
    virtual ~ExtraAction();

    uint8_t ucAction;              // 18
    TESObjectREFR* pActionRef;     // 20
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActionRef(TESObjectREFR* apRefIn);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400968a0
void ExtraDataList::SetActionRef(TESObjectREFR* apRefIn)
{
    ScopedMemoryContext context(94);
    ExtraAction* pExtra = static_cast<ExtraAction*>(ExtraDataList_GetExtraData(this, kExtraData_Action));
    if (pExtra) {
        if (pExtra->ucAction == OBJECT_ACTION_RESET && !apRefIn) {
            BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        } else {
            pExtra->pActionRef = apRefIn;
        }
    } else if (apRefIn) {
        AddExtra(new ExtraAction(apRefIn));
    }
}
}   // namespace ns_ExtraDataList_SetActionRef
