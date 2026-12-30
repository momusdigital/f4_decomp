// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"

// @f4 0x14008cb10  shared/extradata/ExtraDataList.cpp:8751
namespace ns_ExtraDataList_SetItemDropper {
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
    kExtraData_ItemDropper = 0x38
};


// One slot of the reference handle table: in-use flag (bit 26), age (bits 21-25), then the object.  Reasoned layout.
struct HandleEntry {
    uint32_t uiBits;
    uint32_t pad04;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // BSPointerHandleManager<TESObjectREFR>'s handle table

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    // Whether the handle still names a live object (BSPointerHandleManagerInterface::IsValid).
    bool IsValid() const
    {
        const uint32_t uiIndex = uiHandle & 0x1fffff;
        const HandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        bool bValid = false;
        if ((kEntry.uiBits & (1 << 26)) && ((kEntry.uiBits ^ uiHandle) & 0x3e00000) == 0) {
            bValid = (kEntry.pObject->m_uiRefCount >> 11) == uiIndex;
        }
        return bValid;
    }

    uint32_t uiHandle;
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
class ExtraItemDropper : public BSExtraData {
public:
    ExtraItemDropper();
    virtual ~ExtraItemDropper();

    uint32_t hDropper;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetItemDropper(ObjectRefHandle ahDropper);
};

// src: PC_PDB_2019 0x14008cb10
void ExtraDataList::SetItemDropper(ObjectRefHandle ahDropper)
{
    ScopedMemoryContext context(94);
    if (ahDropper.IsValid()) {
        ExtraItemDropper* pExtra = static_cast<ExtraItemDropper*>(ExtraDataList_GetExtraData(this, kExtraData_ItemDropper));
        if (!pExtra) {
            pExtra = new ExtraItemDropper();
            AddExtra(pExtra);
        }
        pExtra->hDropper = ahDropper.uiHandle;
    } else {
        RemoveExtra(kExtraData_ItemDropper);
    }
}
}   // namespace ns_ExtraDataList_SetItemDropper
