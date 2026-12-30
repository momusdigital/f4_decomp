// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "types/BSShaderMaterial.h"

// @f4 0x142889ef0  bsshader/shaders/BSWaterShaderMaterial.cpp:72
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture
{
public:
    virtual ~NiTexture();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    void Reset()
    {
        T* old = m_pObject;
        if (old)
        {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    ~NiPointer()
    {
        T* old = m_pObject;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
    }
};


// src: PC_PDB_2019 0x142889ef0
class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    virtual ~BSWaterShaderMaterial();
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
};

BSWaterShaderMaterial::~BSWaterShaderMaterial()
{
    spStaticReflectionMap.Reset();
    spNormalMap01.Reset();
    spNormalMap02.Reset();
    spNormalMap03.Reset();
}
