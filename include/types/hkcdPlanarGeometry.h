// hkcdPlanarGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkcdPlanarEntity.h"

class hkBitField;
class hkClass;
struct hkGeometry;
struct hkQTransform;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarGeometry();
    static const hkClass &staticClass();
    virtual void extractGeometry(hkGeometry &) const;
    void weldPlanes(void *);
    void weldPolygonVertices();
    void collectUsedPlaneIds(hkBitField &) const;
    void collectUsedMaterialIds(hkBitField &) const;
    bool containsPolygonsWithInvalidMaterial() const;
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *, const int *);
    void shiftPlaneIds(int);
    bool checkPlanesConsistency() const;
    void recomputeVerticesCache(int);
    void transformVerticesCache(const hkQTransform &, bool);
    void copyVerticesCacheFrom(const hkcdPlanarGeometry &);
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
    const hkcdPlanarGeometryPolygonCollection &getPolygons() const;
    hkcdPlanarGeometryPolygonCollection &accessPolygons();
    void setPolygons(hkcdPlanarGeometryPolygonCollection *);

    __declspec(align(8)) uint8_t m_planes[0x8];   // hkRefPtr<hkcdPlanarGeometryPlanesCollection>, 0x18
    __declspec(align(8)) uint8_t m_polys[0x8];   // hkRefPtr<hkcdPlanarGeometryPolygonCollection>, 0x20
    __declspec(align(8)) uint8_t m_vertices[0x8];   // hkRefPtr<hkcdPlanarGeometry::VertexStorage>, 0x28
};   // 0x30
