// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include "types/NavMesh.h"

// @f4 0x140095540  shared/extradata/ExtraDataList.cpp:7691
namespace ns_ExtraDataList_SetSkyRegion {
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
    kExtraData_CellSkyRegion = 0x08
};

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

class TESRegion;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraCellSkyRegion : public BSExtraData {
public:
    explicit ExtraCellSkyRegion(TESRegion* apRegion);
    virtual ~ExtraCellSkyRegion();

    TESRegion* pSkyRegion;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetSkyRegion(TESRegion* apRegion);
};

// src: PC_PDB_2019 0x140095540
void ExtraDataList::SetSkyRegion(TESRegion* apRegion)
{
    ScopedMemoryContext context(94);
    if (apRegion) {
        ExtraCellSkyRegion* pExtra = static_cast<ExtraCellSkyRegion*>(ExtraDataList_GetExtraData(this, kExtraData_CellSkyRegion));
        if (pExtra) {
            pExtra->pSkyRegion = apRegion;
        } else {
            AddExtra(new ExtraCellSkyRegion(apRegion));
        }
    } else {
        RemoveExtra(kExtraData_CellSkyRegion);
    }
}
}   // namespace ns_ExtraDataList_SetSkyRegion

// @f4 0x1400959c0  shared/extradata/ExtraDataList.cpp:14465
namespace ns_ExtraDataList_SetNavMeshPortal {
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
    kExtraData_NavMeshPortal = 0x57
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


// Reasoned layout.
struct NAVMESH_PORTAL {
    NAVMESH_PORTAL(const NAVMESH_PORTAL& arData) : pNavMesh(arData.pNavMesh), usTriangle(arData.usTriangle) {}

    NavMesh* pNavMesh;    // 00
    uint16_t usTriangle;  // 08
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraNavMeshPortal : public BSExtraData {
public:
    explicit ExtraNavMeshPortal(NAVMESH_PORTAL aData) : BSExtraData(kExtraData_NavMeshPortal), kData(aData) {}
    virtual ~ExtraNavMeshPortal();

    NAVMESH_PORTAL kData;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetNavMeshPortal(ExtraNavMeshPortal* apPortal);
};

// src: PC_PDB_2019 0x1400959c0
void ExtraDataList::SetNavMeshPortal(ExtraNavMeshPortal* apPortal)
{
    ScopedMemoryContext context(94);
    if (!ExtraDataList_GetExtraData(this, kExtraData_NavMeshPortal)) {
        ExtraNavMeshPortal* pExtra = new ExtraNavMeshPortal(apPortal->kData);
        AddExtra(pExtra);
    }
}
}   // namespace ns_ExtraDataList_SetNavMeshPortal
