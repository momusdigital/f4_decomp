// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x14008d460  shared/extradata/ExtraDataList.cpp:8956
namespace ns_ExtraDataList_SetDecalGroup {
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
    kExtraData_DecalGroup = 0xa2
};

// src: PC_PDB_2019 (class name and destructor)
class BGSDecalGroup {
public:
    ~BGSDecalGroup();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraDecalGroup : public BSExtraData {
public:
    ExtraDecalGroup();
    virtual ~ExtraDecalGroup();

    BGSDecalGroup* pDecalGroup;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetDecalGroup(BGSDecalGroup* apGroup);
};

// src: PC_PDB_2019 0x14008d460
void ExtraDataList::SetDecalGroup(BGSDecalGroup* apGroup)
{
    ScopedMemoryContext context(94);
    if (apGroup) {
        ExtraDecalGroup* pExtra = static_cast<ExtraDecalGroup*>(ExtraDataList_GetExtraData(this, kExtraData_DecalGroup));
        if (pExtra) {
            if (pExtra->pDecalGroup) {
                delete pExtra->pDecalGroup;
            }
            pExtra->pDecalGroup = apGroup;
        } else {
            ExtraDecalGroup* pNew = new ExtraDecalGroup();
            pNew->pDecalGroup = apGroup;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(kExtraData_DecalGroup);
    }
}
}   // namespace ns_ExtraDataList_SetDecalGroup
