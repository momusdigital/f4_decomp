// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "types/SeenData.h"

// @f4 0x140094630  shared/extradata/ExtraDataList.cpp:10938
namespace ns_ExtraDataList_SetSeenData {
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
    kExtraData_SeenData = 0x05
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
class ExtraSeenData : public BSExtraData {
public:
    ExtraSeenData();
    virtual ~ExtraSeenData();

    SeenData* pSeenData;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetSeenData(SeenData* apSeenData);
};

// src: PC_PDB_2019 0x140094630
void ExtraDataList::SetSeenData(SeenData* apData)
{
    ScopedMemoryContext context(94);
    if (apData) {
        ExtraSeenData* pExtra = static_cast<ExtraSeenData*>(ExtraDataList_GetExtraData(this, kExtraData_SeenData));
        if (pExtra) {
            delete pExtra->pSeenData;
            pExtra->pSeenData = apData;
        } else {
            pExtra = new ExtraSeenData();
            pExtra->pSeenData = apData;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_SeenData);
    }
}
}   // namespace ns_ExtraDataList_SetSeenData
