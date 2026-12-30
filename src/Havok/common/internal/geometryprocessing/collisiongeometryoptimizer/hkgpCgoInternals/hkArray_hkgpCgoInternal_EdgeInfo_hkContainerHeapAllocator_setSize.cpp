extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkgpCgoInternal
{
struct EdgeInfo
{
	unsigned __int64 m0;
	unsigned __int64 m1;
	unsigned __int64 m2;
	unsigned __int64 m3;
	unsigned int m4;
	unsigned int m_flags;
	unsigned __int64 m5;
	EdgeInfo()
	{
		m_flags &= 0xfffffffc;
	}
};
}

// src: PC_PDB_2019 0x1419f6ed0
void (hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>::*g_target)(int) = &hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>::setSize;
