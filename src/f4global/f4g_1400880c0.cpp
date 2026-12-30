#include "f4_common.h"
#include "BSExtraData.h"

// src: PC_PDB_2019 0x1400880c0

class TrespassPackage;

class TESPackage
{
public:
    virtual ~TESPackage();
};

class TrespassPackage : public TESPackage
{
};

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

extern MemoryManager DAT_1438cc980;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cc980.uiinitFence != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980.cbuffer, &DAT_1438cc980.uiinitFence);
    return DAT_1438cc980;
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
        : m_uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevContext;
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
