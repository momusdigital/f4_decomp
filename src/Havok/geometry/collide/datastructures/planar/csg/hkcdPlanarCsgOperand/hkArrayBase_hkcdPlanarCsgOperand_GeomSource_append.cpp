extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct PlaneGeom : hkReferencedObject
{
};

namespace hkcdPlanarCsgOperand
{
struct GeomSource
{
	hkRefPtr<PlaneGeom> m_geometry;
	int m_materialOffset;
	int m_numMaterialIds;
	unsigned int m_flipPolygons;
};
}

// src: PC_PDB_2019 0x141f02680
void (hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::*g_target)(hkMemoryAllocator&, hkcdPlanarCsgOperand::GeomSource const*, int) = &hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_append;
