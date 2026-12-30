// Functions of Havok/animation/animation/classes/reflections/hkaPredictiveCompressedAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e13970  Havok/animation/animation/classes/reflections/hkaPredictiveCompressedAnimationReflection.cpp:179
// src: PC_PDB_2019 0x141e13970

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkaPredictiveCompressedAnimation
{
public:
    hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkaPredictiveCompressedAnimation(void* p, bool finishing)
{
    if (p)
        new (p) hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag(finishing));
}
