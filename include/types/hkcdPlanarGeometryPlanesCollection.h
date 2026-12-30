// hkcdPlanarGeometryPlanesCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"

class hkBitField;
class hkClass;
class hkCriticalSection;
class hkIntVector;
struct hkQTransform;
class hkSimdFloat32;
class hkVector4f;

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();
    static const hkClass &staticClass();
    void applyTransform(const hkQTransform &, int, bool, int, int);
    void computeMaxNumUsedBits(int &, int &) const;
    void append(const hkcdPlanarGeometryPlanesCollection &, void *);
    void weldPlanes(void *);
    void removePlanes(const hkBitField &, void *);
    static hkcdPlanarGeometryPlanesCollection *createMergedCollection(const hkcdPlanarGeometryPlanesCollection *, const hkcdPlanarGeometryPlanesCollection *, void *);
    int getNumPlanes() const;
    void clear();
    void *getOrientationCache() const;
    void clearCaches();
    void lock() const;
    void unlock() const;
    const hkVector4f &getPositionOffset() const;
    void setPositionOffset(const hkVector4f &);
    const hkSimdFloat32 getPositionScale() const;
    void setPositionScale(const hkSimdFloat32 &);
    void convertWorldPosition(const hkVector4f &, hkIntVector &) const;
    void convertFixedPosition(const hkIntVector &, hkVector4f &) const;
    void convertWorldDirection(const hkVector4f &, hkIntVector &) const;
    void createBoundaryPlanes();

    hkVector4f m_offsetAndScale;   // 0x10
    __declspec(align(8)) uint8_t m_planes[0x10];   // hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator>, 0x20
    void *m_cache;   // hkcdPlanarGeometryPredicates::OrientationCacheBase<12> *, 0x30
    hkCriticalSection *m_criticalAccess;   // 0x38
};   // 0x40
