#include "f4_common.h"

// src: PC_PDB_2019 0x140e788b0

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class HitData;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)&MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiFlags, bool abAligned);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
}

class HitData {
public:
    HitData(HitData const& arOther);

private:
    void Copy(HitData const& arOther);
    friend class AIProcess;

    char m_data[224];
};

class MiddleHighProcessData {
public:
    char m_pad0[0x228];
    HitData* pLastHitData;
};

class AIProcess {
public:
    void SetLastHitData(HitData const& arData);

private:
    char m_pad0[8];
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::SetLastHitData(HitData const& arData)
{
    if (!pMiddleHigh)
        return;

    if (!pMiddleHigh->pLastHitData)
    {
        pMiddleHigh->pLastHitData = new HitData(arData);
    }
    else
    {
        pMiddleHigh->pLastHitData->Copy(arData);
    }
}


