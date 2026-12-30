extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct BSLookAtModifierBoneData
{
	BSLookAtModifierBoneData(BSLookAtModifierBoneData const&);
	BSLookAtModifierBoneData& operator=(BSLookAtModifierBoneData const&);
	double m_data[66];
};

// src: PC_PDB_2019 0x141f6e9f0
template hkArray<BSLookAtModifierBoneData,hkContainerHeapAllocator>& hkArray<BSLookAtModifierBoneData,hkContainerHeapAllocator>::operator=(hkArray<BSLookAtModifierBoneData,hkContainerHeapAllocator> const&);
