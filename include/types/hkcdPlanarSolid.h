// hkcdPlanarSolid: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkcdPlanarEntity.h"

class hkBitField;
class hkClass;
class hkPseudoRandomGenerator;
class hkcdConvexCellsTree3D;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarSolid();
    static const hkClass &staticClass();
    void buildConvex(void *, int);
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection *, int *, bool);
    void shiftPlaneIds(int);
    unsigned int collapseIdenticalLabels();
    void optimizeStorage();
    unsigned int collapseUnknownLabels();
    void collectUsedPlaneIds(hkBitField &) const;
    void computeBoundary(hkcdConvexCellsTree3D *, hkcdPlanarGeometry &, hkcdPlanarEntityDebugger *);
    int computeMaxDepth() const;
    void clear();
    void replaceAllocatedNodesByDefaultNodes();
    int computeNumNodesWithLabel(unsigned int) const;
    int computeNumLeafNodes() const;
    void dbgPrint() const;
    void *getNodes() const;
    void *accessNodes();
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    bool isValid() const;
    bool isEmpty() const;
    int pickSplittingPlane(const hkcdPlanarGeometry &, hkPseudoRandomGenerator &, void *, int, void *, int);

    __declspec(align(8)) uint8_t m_nodes[0x8];   // hkRefPtr<hkcdPlanarSolid::NodeStorage>, 0x18
    __declspec(align(8)) uint8_t m_planes[0x8];   // hkRefPtr<hkcdPlanarGeometryPlanesCollection const >, 0x20
    __declspec(align(4)) uint8_t m_rootNodeId[0x4];   // hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant>, 0x28
};   // 0x30
