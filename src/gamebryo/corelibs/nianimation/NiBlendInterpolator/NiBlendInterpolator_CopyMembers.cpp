#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiObject.h"

// src: PC_PDB_2019 0x141c298c0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiCloningProcess;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}




// src: PDB 1.10.155 (base, CopyMembers and its parameters)
class NiInterpolator : public NiObject
{
public:
    void CopyMembers(NiInterpolator* pkDest, NiCloningProcess& kCloning);

protected:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem with its constructor and ClearValues, GetBit,
// GetManagerControlled, CopyMembers and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        InterpArrayItem() { ClearValues(); }

        // no interpolator, no weight or priority, no update time yet
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_fWeight = 0.0f;
            m_fNormalizedWeight = 0.0f;
            m_cPriority = 0;
            m_fEaseSpinner = 0.0f;
            m_fUpdateTime = -FLT_MAX;
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetBit(unsigned char ucMask) const { return m_uFlags.GetBit(ucMask); }

    // the manager-controlled flag, bit 0 (the PDB names no masks)
    bool GetManagerControlled() const { return GetBit(0x01); }

    void CopyMembers(NiBlendInterpolator* pkDest, NiCloningProcess& kCloning);

private:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    uint8_t unknown028[0x8];
    float m_fWeightThreshold;
    float m_fSingleTime;
};

// Copies this blend interpolator's members into pkDest: a new item array of the same size (none for size 0) and,
// unless a controller manager drives the blend, each item with its own copy of the interpolator and the blend state.
void NiBlendInterpolator::CopyMembers(NiBlendInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_ucArraySize = m_ucArraySize;
    pkDest->m_pkInterpArray = m_ucArraySize ? new InterpArrayItem[m_ucArraySize] : 0;
    pkDest->m_fWeightThreshold = m_fWeightThreshold;

    if (!GetManagerControlled())
    {
        for (unsigned char index = 0; index < m_ucArraySize; index++)
        {
            InterpArrayItem& source = m_pkInterpArray[index];
            InterpArrayItem& destination = pkDest->m_pkInterpArray[index];
            if (source.m_spInterpolator)
            {
                destination.m_spInterpolator = static_cast<NiInterpolator*>(source.m_spInterpolator->CreateClone(kCloning));
            }
            destination.m_fWeight = source.m_fWeight;
            destination.m_fNormalizedWeight = source.m_fNormalizedWeight;
            destination.m_cPriority = source.m_cPriority;
            destination.m_fEaseSpinner = source.m_fEaseSpinner;
            destination.m_fUpdateTime = source.m_fUpdateTime;
        }

        pkDest->m_ucInterpCount = m_ucInterpCount;
        pkDest->m_ucSingleIdx = m_ucSingleIdx;
        pkDest->m_fSingleTime = m_fSingleTime;

        pkDest->m_cHighPriority = m_cHighPriority;
        pkDest->m_cNextHighPriority = m_cNextHighPriority;
    }
}
