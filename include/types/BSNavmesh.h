// BSNavmesh: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "types/BSNavmeshGrid.h"

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;
struct BSNavmeshEdge;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshEdgeHandle;
struct BSNavmeshEdgeVertices;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
struct BSNavmeshTriHandle;
struct BSNavmeshTriangle;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshVertex;
struct BSNavmeshWaypoint;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;
class NiPoint2;
class NiPoint3;

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const;
    BSNavmeshInfo *QNavmeshInfo() const;
    void DoClearNavMesh();
    unsigned int GetTriangleCount() const;
    unsigned int GetDoorPortalCount() const;
    const BSNavmeshVertex *GetVertex(unsigned short) const;
    BSNavmeshVertex *GetVertex(unsigned short);
    static BSNavmeshTriangle *GetTriangle(const BSNavmeshTriHandle &);
    static const BSNavmeshTriangle *GetTriangle(const BSFastNavmeshTriHandle &);
    static BSNavmeshTriangle *GetTriangle(BSFastNavmeshTriHandle &);
    const BSNavmeshTriangle *GetTriangle(unsigned short) const;
    BSNavmeshTriangle *GetTriangle(unsigned short);
    const BSNavmeshTriangle *GetTriangle_Safe(unsigned short) const;
    BSNavmeshTriangle *GetTriangle_Safe(unsigned short);
    const BSNavmeshEdgeExtraInfo *GetExtraEdgeInfo(unsigned short) const;
    BSNavmeshEdgeExtraInfo *GetExtraEdgeInfo(unsigned short);
    const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short, int) const;
    BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short, int);
    NiPoint3 GetCenter(const BSNavmeshTriangle &) const;
    NiPoint3 GetCenter(unsigned short) const;
    static NiPoint3 GetCenter(const BSFastNavmeshTriHandle &);
    static unsigned int GetKey(const BSFastNavmeshTriHandle &);
    void DeleteVertex(unsigned short);
    void DeleteExtraEdgeInfo(unsigned short);
    void CreatePortal(const unsigned short, const unsigned int, BSNavmesh *, const unsigned short, const unsigned int);
    unsigned short AddVertex(const BSNavmeshVertex &);
    unsigned short AddTriangle(const BSNavmeshTriangle &);
    unsigned short AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo &);
    unsigned int AddDoorPortal(const BSNavmeshTriangleDoorPortal &);
    unsigned short GetOrCreateVertexAt(const NiPoint3 &, const float);
    int BreakTriangleOnEdge(const unsigned short, const int, const unsigned short);
    void CollapseTriangle(const unsigned short);
    void ClearDisabledTriangleLinks();
    void LinkAdjacentTriangleEdges();
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge &);
    void AddCoverToEdge(unsigned short, int, unsigned short);
    void RemoveCoverFromEdge(unsigned short, int);
    void RemoveCoverFromTriangle(unsigned short);
    unsigned short GetCoverIndexForEdge(unsigned short, int) const;
    unsigned short GetCoverIndexForVertex(unsigned short) const;
    bool GetEdgeForCoverEdge(unsigned short, unsigned short &, int &) const;
    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge &QCoverEdge(unsigned short) const;
    bool GetEdgeVertices(unsigned short, int, NiPoint3 *, NiPoint3 *);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int);
    bool GetEdgeVertices(unsigned short, int, unsigned short &, unsigned short &) const;
    BSNavmeshEdge GetEdge(unsigned short, int);
    void GetTriangleVertices(unsigned short, BSNavmeshVertex *&, BSNavmeshVertex *&, BSNavmeshVertex *&);
    void GetTriangleVertices(unsigned short, const BSNavmeshVertex *&, const BSNavmeshVertex *&, const BSNavmeshVertex *&) const;
    static bool GetMatchingTri(const BSFastNavmeshEdgeHandle &, BSFastNavmeshTriHandle &);
    bool GetMatchingTri(const BSNavmeshEdgeHandle &, BSNavmeshTriHandle &);
    bool GetMatchingTri(unsigned short, int, BSNavmeshInfo *&, unsigned short &);
    bool GetMatchingTri(unsigned short, int, BSNavmesh *&, unsigned short &);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &, BSFastNavmeshEdgeHandle &);
    static bool GetMatchingEdge(const BSNavmeshEdgeHandle &, BSNavmeshEdgeHandle &);
    bool GetMatchingEdge(unsigned short, int, BSNavmesh *&, unsigned short &, int &);
    static int GetEdgeType(const BSFastNavmeshEdgeHandle &);
    const BSNavmeshTriangleDoorPortal *GetDoorPortalFromArray(unsigned short) const;
    BSNavmeshTriangleDoorPortal *GetDoorPortalFromArray(unsigned short);
    int GetDoorPortalArrayIndex(unsigned short) const;
    void Write(BSPathingStreamWrite &);
    void Read(BSPathingStreamRead &);
    bool HasPortalTriangles(const BSNavmeshInfo &);
    void FlipTriangle(unsigned short);
    void CloneTriangleSettings(const unsigned short, const unsigned short);
    bool ComputeLogicalBounds(NiPoint3 &, NiPoint3 &);
    bool ComputeGeometricBounds(NiPoint3 &, NiPoint3 &);
    void CreateGrid();
    bool AddTrianglesToGrid(unsigned short, unsigned short);
    bool RemoveTrianglesFromGrid(unsigned short, unsigned short);
    bool GetBounds(NiPoint3 &, NiPoint3 &) const;
    NiPoint3 GetNormal(unsigned short) const;
    char GetNeighborCount(unsigned short) const;
    NiPoint3 GetCircumCenter(unsigned short) const;
    void GetCircumCenter2D(unsigned short, NiPoint3 &) const;
    NiPoint3 GetClosestVertex(unsigned short, unsigned short) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &) const;
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> &) const;
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> *) const;
    bool FindClosestTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, unsigned short &, bool &, float *) const;
    bool FindClosestTriangleForLocation(const NiPoint3 &, unsigned short &, bool &, float *) const;
    bool FindClosestOpenEdgeForLocation(const NiPoint3 &, float, unsigned short *, int *, bool);
    bool IsPointInsideTriangle(unsigned short, const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    bool IsPointInsideTriangle(unsigned short, const NiPoint3 &, float &) const;
    bool ComputeTriangleZForLocation(unsigned short, const NiPoint3 &, float &) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 &, float, float, float &) const;
    bool FindRandomPointAroundRadius(const NiPoint3 &, float, NiPoint3 *);
    bool FindRandomPointWithinRadius(const NiPoint3 &, float, NiPoint3 *);
    NiPoint3 MoveAwayFromEdge(const NiPoint3 &, float);
    void BuildEdgeList(BSTArray<BSNavmeshEdge,BSTArrayHeapAllocator> *);
    BSNavmeshEdgeExtraInfo *SetEmptyEdgeExtraInfo(unsigned short, int);
    void ClearPortal(unsigned short, int);
    int FindInterectingEdge(unsigned short, int, const NiPoint2 &, const NiPoint2 &, NiPoint2 *);
    int FindExitEdge(const unsigned short, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    bool DoesSegmentCrossEdge(unsigned short, int, const NiPoint2 &, const NiPoint2 &);
    bool AddObstacle(const NiPointer<BSNavmeshObstacleData> &);
    bool RemoveObstacle(unsigned int, const bool);
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData> &, const bool);
    void ClearAllObstacles(const bool);
    void ClearAllClosedDoors();
    bool IsTriangleOverlapped(const unsigned short, const NiPointer<BSNavmeshObstacleData> &, const NiPoint3 &);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> &);
    unsigned int AddObstacleUndoData(BSNavmeshObstacleUndoData *);
    void RemoveObstacleUndoData(unsigned int);
    unsigned int GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData> &);
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData *);
    bool GetObstacleForTriangle(unsigned short, NiPointer<BSNavmeshObstacleData> &) const;
    bool RemoveClosedDoor(unsigned int);
    unsigned int GetGridCellCount() const;
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTrianglesForGridCell(unsigned int, unsigned int) const;
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTrianglesForGridCell(unsigned int) const;
    void DeleteOrphanVertices();
    void ClipByPlane(const NiPoint3 &, const float, const float);
    void AddPrecut(const unsigned int, const unsigned short);
    void RemovePrecutsForTriangle(const unsigned short);
    void RemovePrecutsForID(const unsigned int);
    void RemovePrecutsForTriangleRange(const unsigned short, const unsigned short);
    void ClearPrecuts();
    void UpdatePrecutState(const unsigned int, const bool);
    void ResolvePortal(const unsigned short, const int, unsigned short &, int &) const;
    void SetPortalSwap(const unsigned short, const int, const unsigned short, const int);
    void DisablePortal(const unsigned short, const int);
    void ReenablePortal(const unsigned short, const int);
    void ClearPortalSwapsForTriangleRange(const unsigned short, const unsigned short);
    bool IsWaterTriangle(unsigned short) const;
    bool Validate();
    bool TryGetDisabledLinkForEdge(const unsigned short, const int, unsigned short &, int &) const;

    BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> Vertices;   // 0x10
    BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> Triangles;   // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> ExtraEdgeInfo;   // 0x40
    BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> DoorPortals;   // 0x58
    BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator> ClosedDoors;   // 0x70
    BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> CoverArray;   // 0x88
    __declspec(align(8)) uint8_t CoverMap[0x30];   // BSTHashMap<unsigned short,unsigned short,BSTDefaultScatterTable>, 0xa0
    BSNavmeshGrid MeshGrid;   // 0xd0
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator> Obstacles;   // 0x100
    void *pTriangleToObstacleMap;   // BSTHashMap<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable> *, 0x118
    BSTArray<unsigned short,BSTArrayHeapAllocator> ObstaclePOVs;   // 0x120
    __declspec(align(8)) uint8_t Precuts[0x30];   // BSTHashMap<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTDefaultScatter, 0x138
    __declspec(align(8)) uint8_t ActivePrecutsA[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x168
    __declspec(align(8)) uint8_t PortalSwapsA[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x198
    __declspec(align(8)) uint8_t DisabledLinksA[0x18];   // BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator>, 0x1c8
    __declspec(align(8)) uint8_t spParentCell[0x8];   // BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>, 0x1e0
    BSNavmeshInfo *pNavmeshInfo;   // 0x1e8
    BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator> WaypointsA;   // 0x1f0
};   // 0x208
