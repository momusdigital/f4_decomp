// hkcdVertexGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkcdPlanarEntity.h"

class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    virtual ~hkcdVertexGeometry();
    static hkcdVertexGeometry *createFromPlanarGeometry(const hkcdPlanarGeometry *);
    void weldIdenticalVertices();
    void weldVertices();
    void weldIdenticalLines();
    void weldLines();
    void weldIdenticalEdges();
    void repairTJunctions();
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;

    __declspec(align(8)) uint8_t m_planes[0x8];   // hkRefPtr<hkcdPlanarGeometryPlanesCollection>, 0x18
    __declspec(align(8)) uint8_t m_vertices[0x10];   // hkArray<hkcdVertexGeometry::Vertex,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_lines[0x10];   // hkArray<hkcdVertexGeometry::Line,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_edges[0x10];   // hkArray<hkcdVertexGeometry::Edge,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_polys[0xd90];   // hkcdVertexGeometry::VPolygonCollection, 0x50
};   // 0xde0
