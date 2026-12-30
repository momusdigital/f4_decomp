#include "f4_common.h"

// src: PC_PDB_2019 0x140d57280
// Game/misc/SeenData.cpp

class BGSLoadFormBuffer;

struct SEEN_DATA
{
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
};

class SeenData
{
public:
    SeenData() : Data() {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;

    SEEN_DATA Data; // +0x08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY)
        : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0) {}

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    char cSectionX;            // +0x28
    char cSectionY;            // +0x29
    IntSeenData* pNextSection; // +0x30
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElemSize);
    unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadFormBuffer* apBuffer);
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline void* operator new(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

void IntSeenData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    IntSeenData* pData = this;

    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->cSectionX, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->cSectionY, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->Data, 0x20, 4);

        if (uiIndex < uiCount - 1)
            pData->pNextSection = new IntSeenData(0, 0);

        pData = pData->pNextSection;
    }
}
