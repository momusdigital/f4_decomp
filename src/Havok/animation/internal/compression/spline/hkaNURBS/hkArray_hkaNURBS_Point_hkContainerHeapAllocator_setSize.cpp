extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct LocalType
{
	LocalType(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// src: PC_PDB_2019 0x141fc8610
template void hkArray<LocalType,hkContainerHeapAllocator>::setSize(int);
