extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#define clearAndDeallocate hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator_dtor
#include "hkPlanarPrelude.h"

namespace hknpShapeScalingUtil
{
struct ShapePair
{
	~ShapePair();
	unsigned __int64 m_a;
	unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141d87ca0
template hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::~hkArray();
