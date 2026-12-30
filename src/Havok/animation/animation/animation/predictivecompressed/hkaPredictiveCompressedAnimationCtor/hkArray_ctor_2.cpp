extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkaPredictiveCompressedAnimationUtil
{
struct Range
{
	hkSimdFloat32 m_min;
	hkSimdFloat32 m_max;
	hkSimdFloat32 m_tolerance;
};
}

// src: PC_PDB_2019 0x141fa6230
template hkArray<hkaPredictiveCompressedAnimationUtil::Range,hkContainerHeapAllocator>::hkArray(int, hkaPredictiveCompressedAnimationUtil::Range const&);
