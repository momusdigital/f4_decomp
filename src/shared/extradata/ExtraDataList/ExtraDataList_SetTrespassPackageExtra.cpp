#include "f4_common.h"
#include "BSExtraData.h"
#include "types/TrespassPackage.h"
#include "types/TESPackage.h"

// src: PC_PDB_2019 0x1400880c0





class ExtraTresPassPackage : public BSExtraData
{
public:
    ExtraTresPassPackage(TrespassPackage* apPackage);

    TrespassPackage* pPackage;    // +0x18
};

// The memory manager: its initialisation buffer and the fence that guards its initialisation come first.
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abClear);
    static MemoryManager& Instance();

    char            cbuffer[0x480];   // +0x000
    unsigned int    uiinitFence;      // +0x480
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern __declspec(thread) uint32_t etMemContextS;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_cbuffer.uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer.cbuffer, &MemoryManager_Instance_cbuffer.uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

// The thread's memory context: allocations made in the scope are filed under the new context, and the previous one
// is put back when the scope ends.
class MemoryContext
{
public:
    explicit MemoryContext(uint32_t auiContext)
        : m_uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext()
    {
        etMemContextS = m_uiPrevContext;
    }

private:
    uint32_t m_uiPrevContext;
};

class ExtraDataList
{
public:
    void SetTrespassPackageExtra(TrespassPackage* apPack);
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
};

void ExtraDataList::SetTrespassPackageExtra(TrespassPackage* apPack)
{
    MemoryContext context(0x5e);

    ExtraTresPassPackage* pExtra = (ExtraTresPassPackage*)GetExtraData(0x1a);
    if (pExtra)
    {
        delete pExtra->pPackage;
        pExtra->pPackage = apPack;
    }
    else
    {
        AddExtra(new ExtraTresPassPackage(apPack));
    }
}
