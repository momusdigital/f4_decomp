#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// Havok 2014.1 hknpTypes.h


struct hknpBodyIdPair
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};

// Havok 2014.1 hkArray.inl
// src: PC_PDB_2019 0x141759cd0
template void hkArrayBase<hknpBodyIdPair>::_append(hkMemoryAllocator& alloc, const hknpBodyIdPair* a, int numtoinsert);
