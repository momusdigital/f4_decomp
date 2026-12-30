// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f24590  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:138
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:20-165 and .inl:60-70
// (getNumPlanes/getPositionOffset/getPositionScale/setPositionOffset/setPositionScale); body shape from the PDB line map.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkCriticalSection;
class hkcdPlanarGeometryWeldUtil
{
public:
    static void weldPlanes(hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> const & planesIn, hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> & weldedPlanesOut, hkArray<int,hkContainerHeapAllocator> & remapTableOut);
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    enum Bounds { NUM_BOUNDS = 6 };
    hkcdPlanarGeometryPlanesCollection();
    virtual ~hkcdPlanarGeometryPlanesCollection();
    static hkcdPlanarGeometryPlanesCollection* createMergedCollection(const hkcdPlanarGeometryPlanesCollection* planesColA, const hkcdPlanarGeometryPlanesCollection* planesColB, hkArray<int,hkContainerHeapAllocator>* planesRemapTableOut);

    __forceinline int getNumPlanes() const { return m_planes.getSize(); }
    __forceinline const hkVector4f& getPositionOffset() const { return m_offsetAndScale; }
    __forceinline const hkSimdFloat32 getPositionScale() const { return m_offsetAndScale.getComponent<3>(); }
    __forceinline void setPositionScale(hkSimdFloat32Parameter scale) { m_offsetAndScale.setComponent<3>(scale); }
    __forceinline void setPositionOffset(hkVector4fParameter v) { const hkSimdFloat32 s = getPositionScale(); m_offsetAndScale = v; setPositionScale(s); }

    hkVector4f m_offsetAndScale;
    hkArray<Plane,hkContainerHeapAllocator> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

hkcdPlanarGeometryPlanesCollection* hkcdPlanarGeometryPlanesCollection::createMergedCollection(const hkcdPlanarGeometryPlanesCollection* planesColA, const hkcdPlanarGeometryPlanesCollection* planesColB, hkArray<int,hkContainerHeapAllocator>* planesRemapTableOut)
{
    hkcdPlanarGeometryPlanesCollection* planesColAB = new hkcdPlanarGeometryPlanesCollection();
    {
        const hkVector4f vOffset = planesColA->getPositionOffset();
        const hkSimdFloat32 vScale = planesColA->getPositionScale();
        planesColAB->setPositionOffset(vOffset);
        planesColAB->setPositionScale(vScale);
    }

    hkArray<int,hkContainerHeapAllocator> planesRemapTable;
    if (!planesRemapTableOut)
    {
        planesRemapTableOut = &planesRemapTable;
    }

    const int numPlanesA = planesColA->getNumPlanes();
    const int numPlanesB = planesColB->getNumPlanes();
    const hkArray<Plane,hkContainerHeapAllocator>& planesA = planesColA->m_planes;
    const hkArray<Plane,hkContainerHeapAllocator>& planesB = planesColB->m_planes;
    hkArray<Plane,hkContainerHeapAllocator>& planesAB = planesColAB->m_planes;

    planesAB.reserve(numPlanesA + numPlanesB - NUM_BOUNDS);
    planesAB.setSize(0);
    planesAB.append(planesA);
    if (numPlanesB - NUM_BOUNDS)
    {
        planesAB.append(&planesB[NUM_BOUNDS], numPlanesB - NUM_BOUNDS);
    }

    hkArray<Plane,hkContainerHeapAllocator> weldedPlanesAB;
    if (planesRemapTableOut)
    {
        planesRemapTableOut->reserve(numPlanesA + numPlanesB);
    }
    hkcdPlanarGeometryWeldUtil::weldPlanes(planesAB, weldedPlanesAB, *planesRemapTableOut);

    if (planesRemapTableOut)
    {
        planesRemapTableOut->expandAt(numPlanesA, NUM_BOUNDS);
        for (int k = 0; k < NUM_BOUNDS; k++)
        {
            (*planesRemapTableOut)[numPlanesA + k] = k;
        }
    }

    planesAB.swap(weldedPlanesAB);
    return planesColAB;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
