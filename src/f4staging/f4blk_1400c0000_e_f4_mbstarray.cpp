// src/f4staging/f4blk_1400c0000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1400ce7f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400ce7f0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSMagicShaderParticles;

class BGSMaterialType
{
public:
    const BSFixedString& GetModelForBreakableFX() const;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore (capacity with the local-buffer flag in the top bit)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

// the captureless lambda handed to the particle array's ForEach
struct ReleaseParticlesFunctor
{
};

// src: PC_PDB_2019 BSTSmallArray<BSMagicShaderParticles*,5> (BSTArray over a 40-byte small-array allocator)
class MagicShaderParticlesArray : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase
{
public:
    ~MagicShaderParticlesArray()
    {
        if (QBuffer()) {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    // BSTArray<BSMagicShaderParticles*,BSTSmallArrayHeapAllocator<40>>::ForEach<lambda> (lambda names cannot be bound)
    void FUN_1400ce340(ReleaseParticlesFunctor& arFunctor);
};

struct MaterialParticlesEntry
{
    const BGSMaterialType* pKey;
    MagicShaderParticlesArray* pValue;
    MaterialParticlesEntry* pNext;
};


// the captureless lambda this ForEachImpl instance calls (inlined)
struct CleanupMaterialParticlesFunctor
{
    void operator()(MaterialParticlesEntry& arEntry) const
    {
        const BGSMaterialType* pMaterial = arEntry.pKey;
        MagicShaderParticlesArray* pParticles = arEntry.pValue;
        if (pMaterial && pParticles && pMaterial->GetModelForBreakableFX().QLength()) {
            ReleaseParticlesFunctor release;
            pParticles->FUN_1400ce340(release);
            delete pParticles;
        }
    }
};

// an empty slot below the end of the entries
inline bool IsEmptySlot(const MaterialParticlesEntry* apEntry, const MaterialParticlesEntry* apEnd)
{
    return apEntry < apEnd && !apEntry->pNext;
}

// src: reasoned layout of BSTScatterTableBase<...BGSMaterialType const*, BSTSmallArray<BSMagicShaderParticles*,5>*...>
class MaterialParticlesTable
{
public:
    MaterialParticlesEntry* end() const
    {
        if (pEntries)
            return pEntries + uiCapacity;
        return 0;
    }

    void FUN_1400ce7f0(CleanupMaterialParticlesFunctor& aFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiLastFree;   // 0x0c
    MaterialParticlesEntry* pSentinel;   // 0x10
    void* pAllocatorPad;                 // 0x18
    MaterialParticlesEntry* pEntries;    // 0x20
};

// src: PC_PDB_2019 0x1400ce7f0 BSTScatterTableBase<...>::ForEachImpl<lambda> (lambda type cannot be named)
void MaterialParticlesTable::FUN_1400ce7f0(CleanupMaterialParticlesFunctor& aFunctor)
{
    MaterialParticlesEntry* pEntry = 0;
    MaterialParticlesEntry* pLimit = 0;
    if (pEntries) {
        pEntry = pEntries;
        pLimit = pEntries + uiCapacity;
        while (IsEmptySlot(pEntry, pLimit))
            ++pEntry;
    }
    MaterialParticlesEntry* pEnd = end();
    if (pEntry == pEnd)
        return;
    do {
        aFunctor(*pEntry);
        do
            ++pEntry;
        while (IsEmptySlot(pEntry, pLimit));
    } while (pEntry != pEnd);
}
}   // namespace f4m_1400ce7f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
