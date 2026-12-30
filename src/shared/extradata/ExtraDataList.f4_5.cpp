// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"

// @f4 0x1400863c0  shared/extradata/ExtraDataList.cpp:6611
namespace ns_ExtraDataList_SetTeleportPtr {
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
    kExtraData_Teleport = 0x2b
};

// src: PC_PDB_2019 (class name)
class DoorTeleportData {
public:
    ~DoorTeleportData();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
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
class ExtraTeleport : public BSExtraData {
public:
    explicit ExtraTeleport(DoorTeleportData* apTeleport);
    virtual ~ExtraTeleport();

    DoorTeleportData* pTeleportData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    ExtraTeleport* SetTeleportPtr(DoorTeleportData* apTeleport);
};

// src: PC_PDB_2019 0x1400863c0
ExtraTeleport* ExtraDataList::SetTeleportPtr(DoorTeleportData* apTeleport)
{
    ScopedMemoryContext context(94);
    ExtraTeleport* pExtra = nullptr;
    if (apTeleport) {
        pExtra = static_cast<ExtraTeleport*>(ExtraDataList_GetExtraData(this, kExtraData_Teleport));
        if (!pExtra) {
            pExtra = new ExtraTeleport(apTeleport);
            AddExtra(pExtra);
        } else if (pExtra->pTeleportData != apTeleport) {
            delete pExtra->pTeleportData;
            pExtra->pTeleportData = apTeleport;
        }
    } else {
        RemoveExtra(kExtraData_Teleport);
    }
    return pExtra;
}
}   // namespace ns_ExtraDataList_SetTeleportPtr

// @f4 0x140086500  shared/extradata/ExtraDataList.cpp:6637
namespace ns_ExtraDataList_SetMapMarkerPtr {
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
    kExtraData_MapMarker = 0x2c
};

// src: PC_PDB_2019 (class name)
class MapMarkerData {
public:
    ~MapMarkerData();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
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
class ExtraMapMarker : public BSExtraData {
public:
    explicit ExtraMapMarker(MapMarkerData* apMapData);
    virtual ~ExtraMapMarker();

    MapMarkerData* pMapData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    ExtraMapMarker* SetMapMarkerPtr(MapMarkerData* apMapData);
};

// src: PC_PDB_2019 0x140086500
ExtraMapMarker* ExtraDataList::SetMapMarkerPtr(MapMarkerData* apMapData)
{
    ScopedMemoryContext context(94);
    ExtraMapMarker* pExtra = nullptr;
    if (apMapData) {
        pExtra = static_cast<ExtraMapMarker*>(ExtraDataList_GetExtraData(this, kExtraData_MapMarker));
        if (pExtra) {
            if (apMapData != pExtra->pMapData) {
                delete pExtra->pMapData;
                pExtra->pMapData = apMapData;
            }
        } else {
            pExtra = new ExtraMapMarker(apMapData);
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_MapMarker);
    }
    return pExtra;
}
}   // namespace ns_ExtraDataList_SetMapMarkerPtr

// @f4 0x140086c90  shared/extradata/ExtraDataList.cpp:7038
namespace ns_ExtraDataList_SetGhost {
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
    kExtraData_Ghost = 0x1f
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
    operator bool() const { return uiHandle != 0; }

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
class ExtraGhost : public BSExtraData {
public:
    explicit ExtraGhost(bool abGhost);
    virtual ~ExtraGhost();

    bool bGhost;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetGhost(bool abGhost);
};

// src: PC_PDB_2019 0x140086c90
void ExtraDataList::SetGhost(bool abGhost)
{
    ScopedMemoryContext context(94);
    ExtraGhost* pExtra = static_cast<ExtraGhost*>(ExtraDataList_GetExtraData(this, kExtraData_Ghost));
    if (!pExtra) {
        AddExtra(new ExtraGhost(abGhost));
    } else {
        pExtra->bGhost = abGhost;
    }
}
}   // namespace ns_ExtraDataList_SetGhost
