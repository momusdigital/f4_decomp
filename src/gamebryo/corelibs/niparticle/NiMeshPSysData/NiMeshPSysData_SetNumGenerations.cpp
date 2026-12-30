#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"

class NiAVObject;
class NiNode;
class NiParticleInfo;
template<class T> class NiTNewInterface;
template<class T> class NiTMallocInterface;

template<class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);
    NiTArray()
    {
        m_usMaxSize = 0;
        m_usGrowBy = 1;
        m_usESize = 0;
        m_usSize = 0;
        m_pBase = 0;
    }

    T RemoveEnd()
    {
        if (!m_usSize)
            return 0;
        --m_usSize;
        T element = m_pBase[m_usSize];
        m_pBase[m_usSize] = 0;
        if (element)
            --m_usESize;
        return element;
    }
    void SetAt(unsigned int i, const T& element)
    {
        if (i >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(i + 1);
            if (element)
                ++m_usESize;
        }
        else if (element)
        {
            if (!m_pBase[i])
                ++m_usESize;
        }
        else if (m_pBase[i])
            --m_usESize;
        m_pBase[i] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};
template<class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class __declspec(align(16)) NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiParticlesData : public NiObject
{
    // Member names guessed from particle serialization; none are used here.
    unsigned char ucUnknown10; // meaning unknown
    unsigned short usVertices;
    unsigned short usActiveVertices;
    NiBound bound;
    NiQuaternion* rotations;
    NiPoint3* vertices;
    NiColorA* colors;
    float* uiUnknown48; // meaning unknown
    float* uiUnknown50; // meaning unknown
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiColorA* subTextureOffsets;
    unsigned char* textureIndices;
    unsigned int numSubTextureOffsets;
    float fUnknown7C; // meaning unknown
    float fUnknown80; // meaning unknown
    float fUnknown84; // meaning unknown
    float fUnknown88; // meaning unknown
    unsigned short usUnknown8C; // meaning unknown
};
class NiPSysData : public NiParticlesData
{
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

typedef NiTObjectArray<NiPointer<NiAVObject> > Pool;
class NiMeshPSysData : public NiPSysData
{
public:
    void SetNumGenerations(unsigned int uiNumGenerations);
    NiPointer<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned int m_uiDefaultPoolSize;
    NiTPrimitiveArray<Pool*> m_kPools;
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x141c66e40
void NiMeshPSysData::SetNumGenerations(unsigned int uiNumGenerations)
{
    unsigned int uiOldSize = m_kPools.m_usSize;
    if (uiNumGenerations < uiOldSize)
    {
        while (m_kPools.m_usSize > uiNumGenerations)
        {
            delete m_kPools.RemoveEnd();
        }
    }
    else if (uiNumGenerations > uiOldSize)
    {
        m_kPools.SetSize(uiNumGenerations);
        for (unsigned int i = uiOldSize; i < uiNumGenerations; ++i)
        {
            Pool* pkPool = new Pool;
            pkPool->SetSize(m_uiDefaultPoolSize);
            m_kPools.SetAt(i, pkPool);
        }
    }
}
