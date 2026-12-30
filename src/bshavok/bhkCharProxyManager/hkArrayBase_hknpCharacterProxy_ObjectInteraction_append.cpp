extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hknpCharacterProxy
{
struct ObjectInteraction
{
	int m_bodyId;
	hkVector4f m_impulse;
	hkVector4f m_impulsePosition;
};
}

// src: PC_PDB_2019 0x141dd3dd0
void (hkArrayBase<hknpCharacterProxy::ObjectInteraction>::*g_target)(hkMemoryAllocator&, hknpCharacterProxy::ObjectInteraction const*, int) = &hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_append;
