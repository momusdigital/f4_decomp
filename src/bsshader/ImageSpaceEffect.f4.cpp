// Functions of bsshader/ImageSpaceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ImageSpaceEffectParam.h"

// @f4 0x1428ce0b0  bsshader/ImageSpaceEffect.cpp:31
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
    virtual ~NiTArray();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
inline NiTArray<T, TAlloc>::NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy)
{
    m_usMaxSize = (unsigned short)uiMaxSize;
    m_usGrowBy = (unsigned short)uiGrowBy;
    m_usSize = 0;
    m_usESize = 0;

    if (m_usMaxSize > 0)
        m_pBase = TAlloc::Allocate(m_usMaxSize);
    else
        m_pBase = 0;
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}
    virtual ~NiTPrimitiveArray();
};

class ImageSpaceTexture;

class ImageSpaceEffect
{
public:
    class EffectInput;

    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    bool bIsActive;
    bool bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;
};

// src: PC_PDB_2019 0x1428ce0b0
ImageSpaceEffect::ImageSpaceEffect()
    : bIsActive(false), bParamsChanged(true), bIsComputeShader(false), iNbOutput(1), bUseDynamicResolution(true)
{
}
