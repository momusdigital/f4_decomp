#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Allocates (size + 3) / 4 aligned vectors and copies the values in.
// src: PC_PDB_2019 0x1419b93d0
hkVectorNf::hkVectorNf(const hkFloat32* v, int size)
    : m_size(size), m_flags(0)
{
    if (size > 0)
    {
        const int numVecs = getNumVectors();
        m_elements = hkAlignedAllocate<hkVector4f>(16, numVecs, HK_MEMORY_CLASS_MATH);
        _setValues(m_elements, v, size);
        m_flags = IS_ALLOCATED;
    }
}
