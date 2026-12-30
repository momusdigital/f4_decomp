#include "hkPlanarPrelude.h"

template <>
void hkArray<hkcdPlanarGeometryPrimitives::Plane>::swap(hkArray<hkcdPlanarGeometryPrimitives::Plane>& other);

template <>
__forceinline void hkArrayUtil::constructWithCopy(
    hkcdPlanarGeometryPrimitives::Plane* planes, int count,
    const hkcdPlanarGeometryPrimitives::Plane& plane, hkTrait::TypeIsClass)
{
    for (int i = 0; i < count; ++i) {
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        if (Plane* dest = ::new (reinterpret_cast<hkPlacementNewArg*>(planes + i)) Plane) {
            dest->m_iEqn.m_quad = plane.m_iEqn.m_quad;
            dest->m_dEqn = plane.m_dEqn;
        }
    }
}

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline hkUint32 get(int index) const
    {
        return (m_words[index >> 5] >> (index & 31)) & 1;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    void removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemap);

private:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

    hkVector4 m_offset;
    hkArray<Plane> m_planes;
    mutable OrientationCache* m_orientationCache;
    hkCriticalSection* m_cacheLock;
};

// src: PC_PDB_2019 0x141f242b0
void hkcdPlanarGeometryPlanesCollection::removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemapOut)
{
    const int numPlanes = m_planes.getSize();
    hkArray<int> localPlaneRemap;
    hkArray<int>& remap = planeRemapOut ? *planeRemapOut : localPlaneRemap;
    hkArray<Plane> newPlanes;
    newPlanes.reserve(numPlanes);
    remap.reserve(numPlanes);
    int* newEntries = remap.end();
    const int numNewEntries = numPlanes - remap.getSize();
    for (int i = 0; i < numNewEntries; ++i) {
        newEntries[i] = -1;
    }
    remap.setSizeUnchecked(numPlanes);

    for (int i = 0; i < planesToRemove.getSize(); ++i) {
        if (!planesToRemove.get(i)) {
            remap[i] = newPlanes.getSize();
            newPlanes.pushBack(m_planes[i]);
        }
    }

    newPlanes.optimizeCapacity(0, true);
    m_planes.swap(newPlanes);
    if (m_orientationCache) {
        delete m_orientationCache;
        m_orientationCache = 0;
    }
}
