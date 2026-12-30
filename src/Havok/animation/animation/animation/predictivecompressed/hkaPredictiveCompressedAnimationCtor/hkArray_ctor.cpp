extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkaPredictiveCompressedAnimation
{
enum StorageClass
{
	STORAGE_CLASS_UNKNOWN = 0
};
}

// src: PC_PDB_2019 0x141fa6180
template hkArray<hkEnum<hkaPredictiveCompressedAnimation::StorageClass,int>,hkContainerHeapAllocator>::hkArray(int, hkEnum<hkaPredictiveCompressedAnimation::StorageClass,int> const&);
