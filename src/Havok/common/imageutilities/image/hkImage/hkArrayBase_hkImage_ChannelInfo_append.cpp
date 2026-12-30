extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkImage
{
struct ChannelInfo
{
	unsigned int m_offset;
	unsigned int m_pitch;
	unsigned int m_elementStride;
};
}

// src: PC_PDB_2019 0x142038e60
template void hkArrayBase<hkImage::ChannelInfo>::_append(hkMemoryAllocator&, hkImage::ChannelInfo const*, int);
