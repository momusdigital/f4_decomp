// Functions of Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ffc8a0  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:144
// hkFindUniquePositionsUtil::setBuffer
// src: PDB 1.10.155 0x141ffc8a0

void hkMapBase_ctor_uint64(void* self, void* buffer, int sizeInBytes);

// Binds the map constructor at hkMapBase_ctor_uint64 by address: the real
// hkMapBase constructor has no bound name in the shared symbol map.
class hkMapInit
{
public:
    hkMapInit(void* buffer, int sizeInBytes)
    {
        hkMapBase_ctor_uint64(this, buffer, sizeInBytes);
    }
};

class hkFindUniquePositionsUtil
{
public:
    void setBuffer(void* buffer, int numVertices);

private:
    hkArray<hkVector4> m_positions;    // 0x00
    hkMap<hkUint64, hkUint64> m_map;   // 0x10
    hkArray<hkUint64> m_hashes;        // 0x20
};

void hkFindUniquePositionsUtil::setBuffer(void* _buffer, int numPoints)
{
    char* base = static_cast<char*>(_buffer);
    int positionBytes = numPoints * 16;

    m_positions.setDataUserFree(reinterpret_cast<hkVector4*>(base), 0, numPoints);

    hkUint64* hashes = reinterpret_cast<hkUint64*>(base + positionBytes);
    m_hashes.setDataUserFree(hashes, 0, numPoints);

    int mapOffset = positionBytes + ((numPoints * 8 + 15) & ~15);

    hkMap<hkUint64, hkUint64>* map = &m_map;
    if (map)
    {
        new (map) hkMapInit(base + mapOffset,
                            hkMap<hkUint64, hkUint64>::getSizeInBytesFor(numPoints));
    }
}
