// hkgpCgoInternal: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkCriticalSection.h"
#include "types/hkgpCgo.h"
#include "types/hkgpJobQueue.h"

struct hkGeometry;

struct hkgpCgoInternal : public hkgpCgo
{
public:
    void reset();
    void bake();
    void load(hkGeometry *);
    bool update();
    void *getBestEdge();
    void updateEdge(void *);
    void updatePlane(void *);
    bool collapseEdge(void *);
    void flipEdge(void *);
    void invalidateEdgeInfo(void *);
    void removeEdgeInfoFromInvalidQueue(void *);
    bool checkIntegrity() const;

    __declspec(align(8)) uint8_t m_config[0x50];   // hkgpCgo::Config, 0x0
    void *m_cstMetric;   // hkgpCgoInternal::ICustomMetric *, 0x50
    hkGeometry *m_geometry;   // 0x58
    __declspec(align(8)) uint8_t m_topology[0x90];   // hkgpIndexedMesh, 0x60
    __declspec(align(8)) uint8_t m_vertices[0x10];   // hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>, 0xf0
    __declspec(align(8)) uint8_t m_triangles[0x10];   // hkArray<hkgpCgoInternal::TriangleInfo,hkContainerHeapAllocator>, 0x100
    __declspec(align(8)) uint8_t m_edgesStorage[0x10];   // hkArray<hkgpCgoInternal::EdgeInfo,hkContainerHeapAllocator>, 0x110
    __declspec(align(8)) uint8_t m_edgesTree[0x30];   // hkSortedTree<hkgpCgoInternal::EdgeInfo *,hkgpCgoInternal::EdgeInfo,int,16>, 0x120
    __declspec(align(8)) uint8_t m_invalidEdges[0x10];   // hkArray<hkgpCgoInternal::EdgeInfo *,hkContainerHeapAllocator>, 0x150
    __declspec(align(8)) uint8_t m_sets[0x10];   // hkArray<hkgpCgoInternal::Set,hkContainerHeapAllocator>, 0x160
    hkgpJobQueue m_jobQueue;   // 0x170
    hkCriticalSection m_lock;   // 0x218
};   // 0x240
