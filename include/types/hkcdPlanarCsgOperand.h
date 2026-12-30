// hkcdPlanarCsgOperand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBitField;
class hkcdConvexCellsTree3D;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarSolid;

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarCsgOperand();
    hkcdConvexCellsTree3D *getOrCreateConvexCellTree(bool, bool);
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection *, const int *);
    void simplifyFromBoundaries();
    void buildGeometryFromGeomSources(bool, bool);
    void buildGeometryFrom2GeomSources(void *, void *, hkcdPlanarSolid *, int);
    void buildDanglingGeometry(bool, bool, hkcdPlanarSolid *);
    void removeUnusedPlanes();
    void copyData(const hkcdPlanarCsgOperand &, hkcdPlanarGeometryPlanesCollection *, void *, void *, bool, bool, bool);
    void copyData(const hkcdPlanarCsgOperand &, bool, bool, bool, bool);
    void collectUsedPlaneIds(hkBitField &) const;
    const hkcdPlanarGeometry *getGeometry() const;
    void setGeometry(hkcdPlanarGeometry *);
    void setDanglingGeometry(hkcdPlanarGeometry *);
    const hkcdPlanarSolid *getSolid() const;
    hkcdPlanarSolid *accessSolid();
    void setSolid(hkcdPlanarSolid *);
    const hkcdConvexCellsTree3D *getRegions() const;
    hkcdConvexCellsTree3D *accessRegions();
    void setRegions(hkcdConvexCellsTree3D *);
    void removeGeometrySources();

    __declspec(align(8)) uint8_t m_geometry[0x8];   // hkRefPtr<hkcdPlanarGeometry>, 0x10
    __declspec(align(8)) uint8_t m_danglingGeometry[0x8];   // hkRefPtr<hkcdPlanarGeometry>, 0x18
    __declspec(align(8)) uint8_t m_solid[0x8];   // hkRefPtr<hkcdPlanarSolid>, 0x20
    __declspec(align(8)) uint8_t m_geomSources[0x10];   // hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_regions[0x8];   // hkRefPtr<hkcdConvexCellsTree3D>, 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void shiftPlaneIds(int);
};   // 0x40
