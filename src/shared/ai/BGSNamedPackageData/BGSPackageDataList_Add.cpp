#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/IPackageData.h"

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The game's global array operators, inlined.  src: symbol map (??_U, ??_V)
inline void* operator new[](size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
inline void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }


// src: PC_PDB_2019
class BGSPackageDataList {
public:
    uint8_t Add(IPackageData* apData, uint8_t aiUID);

protected:
    uint8_t GetNextUID();

public:
    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7320
uint8_t BGSPackageDataList::Add(IPackageData* apData, uint8_t aiUID)
{
    uint8_t uiUID = aiUID;
    if (uiUID == 0xff) uiUID = GetNextUID();
    if (uiUID < 0xff) {
        IPackageData** pNewData = new IPackageData*[uiDataSize + 1];
        uint8_t* pNewUIDs = new uint8_t[uiDataSize + 1];
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            pNewData[i] = pDataA[i];
            pNewUIDs[i] = pUIDsA[i];
        }
        pNewData[uiDataSize] = apData;
        pNewUIDs[uiDataSize] = uiUID;
        ++uiDataSize;
        delete[] pDataA;
        delete[] pUIDsA;
        pDataA = pNewData;
        pUIDsA = pNewUIDs;
    }
    return uiUID;
}
