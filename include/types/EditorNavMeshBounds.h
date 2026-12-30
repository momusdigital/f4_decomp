// EditorNavMeshBounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSNavmeshBounds;
struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

class EditorNavMeshBounds
{
public:
    void Clear();
    void Simplify();
    void FromNavMeshBounds(const BSNavmeshBounds *);
    void ToNavMeshBounds(BSNavmeshBounds *) const;
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex *, const EditorNavMeshBoundsVertex *) const;
    void VertCollapse(EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *);
    bool IsOutsideVert(const EditorNavMeshBoundsVertex *);
    void GetAdjacentVerts(const EditorNavMeshBoundsVertex *, void *);
    void GetConnectedVerts(const EditorNavMeshBoundsVertex *, void *);
    void RemoveTriangle(EditorNavMeshBoundsTriangle *);
    EditorNavMeshBoundsTriangle *AddNewTri(EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *);

    __declspec(align(8)) uint8_t Vertices[0x20];   // BSScrapArray<EditorNavMeshBoundsVertex *>, 0x0
    __declspec(align(8)) uint8_t Triangles[0x20];   // BSScrapArray<EditorNavMeshBoundsTriangle *>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckEdgeAgainstTriangle(const EditorNavMeshBoundsVertex *, const EditorNavMeshBoundsVertex *, const EditorNavMeshBoundsTriangle *) const;
    void RemoveVertex(EditorNavMeshBoundsVertex *);
};   // 0x40
