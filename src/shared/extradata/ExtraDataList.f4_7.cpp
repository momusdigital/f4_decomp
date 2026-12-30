// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "types/BGSPrimitive.h"

// @f4 0x140093100  shared/extradata/ExtraDataList.cpp:9942
namespace ns_ExtraDataList_SetReflectsRef {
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
    kExtraData_ReflectedRefs = 0x61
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
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return data[auiIndex]; }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t Add(const T& arItem);
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

// src: PC_PDB_2019 (class name)
class ExtraReflectedRefs : public BSExtraData {
public:
    ExtraReflectedRefs();
    virtual ~ExtraReflectedRefs();

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> kRefs;  // 18
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetReflectsRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue);
};

// src: PC_PDB_2019 0x140093100
void ExtraDataList::SetReflectsRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue)
{
    ScopedMemoryContext context(94);
    ExtraReflectedRefs* pExtra = static_cast<ExtraReflectedRefs*>(ExtraDataList_GetExtraData(this, kExtraData_ReflectedRefs));
    if (!pExtra && !abValue)
        return;
    uint32_t uiIndex = pExtra ? pExtra->kRefs.Find(ahRef) : (uint32_t)-1;
    if (abValue) {
        if (!pExtra) {
            pExtra = new ExtraReflectedRefs();
            AddExtra(pExtra);
        }
        if (uiIndex == (uint32_t)-1)
            pExtra->kRefs.Add(ahRef);
    } else if (uiIndex != (uint32_t)-1) {
        pExtra->kRefs.Remove(uiIndex, 1);
    }
}
}   // namespace ns_ExtraDataList_SetReflectsRef

// @f4 0x1400938f0  shared/extradata/ExtraDataList.cpp:10069
namespace ns_ExtraDataList_SetPrimitive {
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
    kExtraData_Primitive = 0x67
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


// src: PC_PDB_2019 (class name)
class ExtraPrimitive : public BSExtraData {
public:
    explicit ExtraPrimitive(BGSPrimitive* apPrimitive) : BSExtraData(kExtraData_Primitive), pPrimitive(apPrimitive) {}
    virtual ~ExtraPrimitive();

    BGSPrimitive* pPrimitive;  // 18
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPrimitive(BGSPrimitive* apPrimitive);

    uint64_t uiRefCount;           // 00
    char ExtraData[0x18];          // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400938f0
void ExtraDataList::SetPrimitive(BGSPrimitive* apPrimitive)
{
    ScopedMemoryContext context(94);
    if (apPrimitive) {
        ExtraPrimitive* pExtra = static_cast<ExtraPrimitive*>(ExtraDataList_GetExtraData(this, kExtraData_Primitive));
        if (pExtra) {
            delete pExtra->pPrimitive;
            pExtra->pPrimitive = apPrimitive;
        } else {
            AddExtra(new ExtraPrimitive(apPrimitive));
        }
    } else {
        RemoveExtra(kExtraData_Primitive);
    }
}
}   // namespace ns_ExtraDataList_SetPrimitive

// @f4 0x140093a40  shared/extradata/ExtraDataList.cpp:10107
namespace ns_ExtraDataList_SetPatrolRefData {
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
    kExtraData_PatrolRefData = 0x6b
};

class PatrolRefData;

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

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraPatrolRefData : public BSExtraData {
public:
    ExtraPatrolRefData() : BSExtraData(kExtraData_PatrolRefData) {}
    virtual ~ExtraPatrolRefData();

    void Clear();

    PatrolRefData* pPatrolRefData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPatrolRefData(PatrolRefData* apPatrolRefData);
};

// src: PC_PDB_2019 0x140093a40
void ExtraDataList::SetPatrolRefData(PatrolRefData* apPatrolRefData)
{
    ScopedMemoryContext context(94);
    if (apPatrolRefData) {
        ExtraPatrolRefData* pExtra = static_cast<ExtraPatrolRefData*>(ExtraDataList_GetExtraData(this, kExtraData_PatrolRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraPatrolRefData();
            AddExtra(pExtra);
        }
        pExtra->pPatrolRefData = apPatrolRefData;
    } else {
        RemoveExtra(kExtraData_PatrolRefData);
    }
}
}   // namespace ns_ExtraDataList_SetPatrolRefData
