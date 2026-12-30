#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"
class hkMemoryMeshShape {public:struct Section {
 hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
 hkRefPtr<hkMeshMaterial> m_material;
 hkArray<unsigned char,hkContainerHeapAllocator> m_indices;
 unsigned field20,m_numPrimitives;unsigned __int64 field28;unsigned field30,field34;
 Section():m_numPrimitives(0),field34(0){}
 ~Section();
};};
// src: PC_PDB_2019 0x141f5cd20
template void hkArray<hkMemoryMeshShape::Section,hkContainerHeapAllocator>::setSize(int);
