// Functions of Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4560  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierUtils.cpp:14
// src: PC_PDB_2019 0x141fd4560




extern hkVector4f xmm_000000003f8000003f8000003f800000; // (1,1,1,1)


class hkbTransformVectorModifier
{
public:
    char pad[0x60];
    hkQuaternionf m_rotation;
    hkVector4f m_translation;
    hkVector4f m_vectorIn;
    hkVector4f m_vectorOut;
    hkBool m_rotateOnly;
    hkBool m_inverse;
    hkBool m_computeOnActivate;
    hkBool m_computeOnModify;
};

class hkbTransformVectorModifierUtils
{
public:
    static void modifyInternal(hkbTransformVectorModifier& mod);
};

void hkbTransformVectorModifierUtils::modifyInternal(hkbTransformVectorModifier& mod)
{
    if (mod.m_rotateOnly)
    {
        if (mod.m_inverse)
            mod.m_vectorOut.setRotatedInverseDir(mod.m_rotation, mod.m_vectorIn);
        else
            mod.m_vectorOut.setRotatedDir(mod.m_rotation, mod.m_vectorIn);
    }
    else
    {
        hkQsTransformf qst;
        qst.m_translation = mod.m_translation;
        qst.m_rotation = mod.m_rotation;
        qst.m_scale = xmm_000000003f8000003f8000003f800000;
        if (mod.m_inverse)
            mod.m_vectorOut.setTransformedInversePos(qst, mod.m_vectorIn);
        else
            mod.m_vectorOut.setTransformedPos(qst, mod.m_vectorIn);
    }
}
