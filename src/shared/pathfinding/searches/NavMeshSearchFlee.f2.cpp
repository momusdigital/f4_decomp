// Functions of shared/pathfinding/searches/NavMeshSearchFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x1407894c0  shared/pathfinding/searches/NavMeshSearchFlee.cpp:115
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;





// src: PC_PDB_2019 (AStarNode<T, L>, 96 bytes; the members used here)
template <class T, class L>
struct AStarNode
{
    float fCost;      // 0x00
    float fHeuristic; // 0x04
    T NodeData;       // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSNavmesh, 520 bytes): Vertices at 0x10, Triangles at 0x28
class BSNavmesh
{
public:
    void* pVTable;                                          // 0x00
    unsigned int uiRefCount;                                // 0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// Clamps a value to a range.  src: reasoned name
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMax)
        return afMax;
    if (afValue < afMin)
        return afMin;
    return afValue;
}

// src: PC_PDB_2019 (NavMeshSearchFlee, 432 bytes): the members read here
class NavMeshSearchFlee
{
public:
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, BSNavmesh* apNavMesh, unsigned short aiTriangle) const;

    char pad000[0x190];
    NiPoint3 AvoidNodeCenter;      // 0x190
    float fDistanceUpperBound;     // 0x19c
};

// src: PC_PDB_2019 0x1407894c0
void NavMeshSearchFlee::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, BSNavmesh* apNavMesh, unsigned short aiTriangle) const
{
    apNode->NodeData.pNavmesh = apNavMesh;
    apNode->NodeData.usTriangle = aiTriangle;
    // the triangle's centroid (summed into a copy of the first vertex; BSNavmesh::GetCenter, kept copy 0x1400232b0,
    // adds the three in another order and is not what this function inlines)
    const BSNavmeshTriangle& kTriangle = apNavMesh->Triangles[aiTriangle];
    NiPoint3 kCenter = apNavMesh->Vertices[kTriangle.Vertices[0]].Location;
    kCenter += apNavMesh->Vertices[kTriangle.Vertices[1]].Location;
    kCenter += apNavMesh->Vertices[kTriangle.Vertices[2]].Location;
    kCenter *= 0.333333f;
    apNode->NodeData.Location = kCenter;
    const NiPoint3 kDelta = kCenter - AvoidNodeCenter;
    const float fDistance = sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
    apNode->fHeuristic = Clamp(fDistanceUpperBound - fDistance, 0.0f, fDistanceUpperBound);
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
