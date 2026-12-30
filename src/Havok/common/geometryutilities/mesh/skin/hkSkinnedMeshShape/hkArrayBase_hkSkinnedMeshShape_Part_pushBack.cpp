extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkSkinnedMeshShape
{
struct Part
{
	hkVector4f m_a;
	hkVector4f m_b;
	hkVector4f m_c;
};
}

// src: PC_PDB_2019 0x141f592e0
template void hkArrayBase<hkSkinnedMeshShape::Part>::_pushBack(hkMemoryAllocator&, hkSkinnedMeshShape::Part const&);
