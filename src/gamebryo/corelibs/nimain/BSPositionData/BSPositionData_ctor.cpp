#include "f4_common.h"

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern char BSPositionData_TagS;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class PositionDataBase_NiExtraData_ctor_BSFixedString
{
public:
    PositionDataBase_NiExtraData_ctor_BSFixedString(void* arg) throw();
    virtual void v0();
    char pad[0x10];
};

// src: RTTI (class name)
class BSPositionData : public PositionDataBase_NiExtraData_ctor_BSFixedString
{
public:
    BSPositionData(uint32_t countA, uint32_t countB);
    virtual void v0();

    uint16_t* dataA;        // 0x18
    uint16_t* dataB;        // 0x20
    uint32_t countA;        // 0x28
    uint32_t countB;        // 0x2c
    uint32_t flags;         // 0x30
};

BSPositionData::BSPositionData(uint32_t auiSize, uint32_t auiSkinningDataSize)
    : PositionDataBase_NiExtraData_ctor_BSFixedString(&BSPositionData_TagS)
{
    countA = auiSize;
    countB = auiSkinningDataSize;
    flags = 1;
    dataA = auiSize ? new uint16_t[auiSize] : 0;
    dataB = auiSkinningDataSize ? new uint16_t[auiSkinningDataSize] : 0;
}
