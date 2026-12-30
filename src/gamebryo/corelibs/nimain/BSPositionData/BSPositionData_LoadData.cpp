#include "f4_common.h"
#include "NiExtraData.h"
#include "shared/NiBinaryStream.h"
#include "types/NiStream.h"

// src: PC_PDB_2019 0x141baaa40

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(unsigned __int64 uiSize, unsigned int uiAlignment, bool bZero);

protected:
    static void UpdateInitState(char* pStorage, unsigned int* puiState);
};

inline void* operator new[](size_t uiSize)
{
    return MemoryManager::GetInstance()->Allocate(uiSize, 0, false);
}



class BSPositionData : public NiExtraData
{
protected:
    void LoadData(NiStream& arStream, unsigned int auiSize);

private:
    unsigned short* pData;                      // 0x18
    unsigned short* pSkinningData;              // 0x20
    unsigned int uiSize;                        // 0x28
    unsigned int uiSkinningDataSize;            // 0x2C
    unsigned int uiUsers;                       // 0x30
};

void BSPositionData::LoadData(NiStream& arStream, unsigned int auiSize)
{
    uiSize = auiSize;
    if (auiSize == 0)
        return;

    pData = new unsigned short[auiSize];

    arStream.m_pkIstr->Read(pData, sizeof(unsigned short) * auiSize);
}
