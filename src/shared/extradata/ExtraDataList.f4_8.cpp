// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "BSHandleRefObject.h"

// @f4 0x140097c70  shared/extradata/ExtraDataList.cpp:16017
namespace ns_ExtraDataList_SetUniqueID {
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
    kExtraData_UniqueID = 0x9F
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

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraUniqueID : public BSExtraData {
public:
    ExtraUniqueID() : BSExtraData(kExtraData_UniqueID), usID(0), uiOwnerFormID(0) {}
    virtual ~ExtraUniqueID();

    uint16_t usID;           // 18
    uint32_t uiOwnerFormID;  // 1C
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetUniqueID(uint16_t ausID, uint32_t auiOwnerFormID);
};

// src: PC_PDB_2019 0x140097c70
void ExtraDataList::SetUniqueID(uint16_t ausUniqueID, uint32_t auiBaseID)
{
    ScopedMemoryContext context(94);
    if (ausUniqueID == 0 && auiBaseID == 0) {
        RemoveExtra(kExtraData_UniqueID);
    } else {
        ExtraUniqueID* pExtra = static_cast<ExtraUniqueID*>(ExtraDataList_GetExtraData(this, kExtraData_UniqueID));
        if (!pExtra) {
            pExtra = new ExtraUniqueID();
            AddExtra(pExtra);
        }
        pExtra->usID = ausUniqueID;
        pExtra->uiOwnerFormID = auiBaseID;
    }
}
}   // namespace ns_ExtraDataList_SetUniqueID

// @f4 0x140097d80  shared/extradata/ExtraDataList.cpp:15850
namespace ns_ExtraDataList_SetHorse {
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
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Horse = 0x7b
};



// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }

    uint32_t uiHandle;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraHorse : public BSExtraData {
public:
    explicit ExtraHorse(ObjectRefHandle ahRef) : BSExtraData(kExtraData_Horse), hHorse(ahRef) {}
    virtual ~ExtraHorse();

    void SetHorseRef(ObjectRefHandle ahRef) { hHorse.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hHorse;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetHorse(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097d80
void ExtraDataList::SetHorse(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == BSUntypedPointerHandle_21_5_hNull) {
        RemoveExtra(kExtraData_Horse);
    } else {
        ExtraHorse* pExtra =
            static_cast<ExtraHorse*>(ExtraDataList_GetExtraData(this, kExtraData_Horse));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraHorse(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetHorseRef(ahRef);
        }
    }
}
}   // namespace ns_ExtraDataList_SetHorse

// @f4 0x140097ec0  shared/extradata/ExtraDataList.cpp:15881
namespace ns_ExtraDataList_SetForcedLandingMarker {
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
    kExtraData_HeadingTarget = 0x45,
    kExtraData_ForcedLandingMarker = 0xa4
};



// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }

    uint32_t uiHandle;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraForcedLandingMarker : public BSExtraData {
public:
    explicit ExtraForcedLandingMarker(ObjectRefHandle ahRef) : BSExtraData(kExtraData_ForcedLandingMarker), hMarker(ahRef) {}
    virtual ~ExtraForcedLandingMarker();

    void SetMarker(ObjectRefHandle ahRef) { hMarker.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hMarker;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetForcedLandingMarker(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097ec0
void ExtraDataList::SetForcedLandingMarker(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == BSUntypedPointerHandle_21_5_hNull) {
        RemoveExtra(kExtraData_ForcedLandingMarker);
    } else {
        ExtraForcedLandingMarker* pExtra =
            static_cast<ExtraForcedLandingMarker*>(ExtraDataList_GetExtraData(this, kExtraData_ForcedLandingMarker));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraForcedLandingMarker(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetMarker(ahRef);
        }
    }
}
}   // namespace ns_ExtraDataList_SetForcedLandingMarker
