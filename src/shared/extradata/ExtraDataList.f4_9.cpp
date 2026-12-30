// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"

// @f4 0x140087bd0  shared/extradata/ExtraDataList.cpp:7820
namespace ns_ExtraDataList_SetReferenceHandles {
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
    kExtraData_ReferenceHandle = 0x1C
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// Handle validity test (unnamed in the shared symbol map)
bool CheckOKtoStoreHandle(ObjectRefHandle ahHandle);

void* AllocateDefaultAlignedBytes(size_t stSize);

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

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraReferenceHandles : public BSExtraData {
public:
    ExtraReferenceHandles() : BSExtraData(kExtraData_ReferenceHandle) {}
    virtual ~ExtraReferenceHandles();

    static void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }

    ObjectRefHandle hOriginalRef;   // 18
    ObjectRefHandle hContainerRef;  // 1C
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetReferenceHandles(ObjectRefHandle ahOriginalRef, ObjectRefHandle ahContainerRef);
};

// src: PC_PDB_2019 0x140087bd0
void ExtraDataList::SetReferenceHandles(ObjectRefHandle ahOrigRef, ObjectRefHandle ahContRef)
{
    if (CheckOKtoStoreHandle(ahOrigRef) && CheckOKtoStoreHandle(ahContRef)) {
        ScopedMemoryContext context(94);
        ExtraReferenceHandles* pExtra =
            static_cast<ExtraReferenceHandles*>(ExtraDataList_GetExtraData(this, kExtraData_ReferenceHandle));
        if (!pExtra && (!ahOrigRef.IsNull() || !ahContRef.IsNull())) {
            pExtra = new ExtraReferenceHandles();
            AddExtra(pExtra);
        }
        if (pExtra) {
            pExtra->hOriginalRef = ahOrigRef;
            pExtra->hContainerRef = ahContRef;
        }
    }
}
}   // namespace ns_ExtraDataList_SetReferenceHandles

// @f4 0x140087ed0  shared/extradata/ExtraDataList.cpp:7911
namespace ns_ExtraDataList_SetPackageExtra {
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
    kExtraData_Package = 0x19
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static __forceinline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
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
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name).  Reasoned: the package's target, as the ref handle it was set with.
class PackageTag {
public:
    explicit PackageTag(const ObjectRefHandle& ahRef) : hRef(ahRef) {}

    ObjectRefHandle hRef;  // 00
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct PACKAGE_DATA {
    uint32_t iPackFlags;     // 00
    uint8_t cPackageType;    // 04
};

// src: PC_PDB_2019 (class and member names)
class TESPackage {
public:
    bool GetIsCreated();
    bool IsNeverToRun();

    char pad00[0x20];
    PACKAGE_DATA PackData;  // 20
};

// src: PC_PDB_2019 (class name).  Reasoned fields.
class ExtraPackage : public BSExtraData {
public:
    ExtraPackage(TESPackage* apPack, int aiIndex, const PackageTag* apTag, bool abComplete, bool abActivated, bool abDoneOnce);
    virtual ~ExtraPackage();

    TESPackage* pPackage;      // 18
    int iIndex;                // 20
    ObjectRefHandle hTarget;   // 24
    bool bComplete;            // 28
    bool bActivated;           // 29
    bool bDoneOnce;            // 2A
};

// ExtraDataList::GetByType
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPackageExtra(TESPackage* apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                         bool abcomplete, bool abactivated, bool abDoneOnce);
};

// src: PC_PDB_2019 0x140087ed0
void ExtraDataList::SetPackageExtra(TESPackage* apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                                    bool abcomplete, bool abactivated, bool abDoneOnce)
{
    ScopedMemoryContext context(94);
    if (apPack) {
        if ((!apPack->GetIsCreated() || apPack->PackData.cPackageType == 1) && !apPack->IsNeverToRun() &&
            (uint8_t)(apPack->PackData.cPackageType - 0x17) > 1) {
            ExtraPackage* pExtra = static_cast<ExtraPackage*>(ExtraDataList_GetExtraData(this, kExtraData_Package));
            if (pExtra) {
                pExtra->pPackage = apPack;
                pExtra->iIndex = aiIndex;
                pExtra->hTarget = ahRef;
                pExtra->bComplete = abcomplete;
                pExtra->bActivated = abactivated;
                pExtra->bDoneOnce = abDoneOnce;
            } else {
                AddExtra(new ExtraPackage(apPack, aiIndex, &PackageTag(ahRef), abcomplete, abactivated, abDoneOnce));
            }
        }
    } else {
        RemoveExtra(kExtraData_Package);
    }
}
}   // namespace ns_ExtraDataList_SetPackageExtra
