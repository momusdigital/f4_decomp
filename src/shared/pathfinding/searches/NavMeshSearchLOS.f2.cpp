// Functions of shared/pathfinding/searches/NavMeshSearchLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshVertex.h"
#include "types/PathingRequestLOS.h"
#include "types/BSPathingLOSMap.h"

// @f4 0x14078a9e0  shared/pathfinding/searches/NavMeshSearchLOS.cpp:66
namespace ns_NavMeshSearchLOS_BuildNodePath {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float length2D() const { return sqrtf(x * x + y * y); }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  virtual unsigned GetID() const;
  volatile long refs;
  void Release() throw() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
  NiPoint3 *Vertices;
  unsigned char vertexArray[16];
  BSNavmeshTriangle *Triangles;
  __forceinline void GetCenter(unsigned short index, NiPoint3 &point) const {
    const BSNavmeshTriangle &tri = Triangles[index];
    NiPoint3 sum = Vertices[tri.Vertices[0]];
    sum += Vertices[tri.Vertices[1]];
    sum += Vertices[tri.Vertices[2]];
    point = sum * 0.333333f;
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short i)
      : mesh(m), triangle(i) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &h)
      : mesh(h.mesh), triangle(h.triangle) {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &h, const NiPoint3 &p)
      : BSFastNavmeshTriHandle(h), position(p) {}
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  void assign(T *next) {
    T *old = ptr;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->refs);
      ptr = next;
      if (old)
        old->Release();
    }
  }
};
class BSPathingLocation;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSPathingLocation_ctor_2(BSPathingLocation *,
                          const BSPathingLocation &) throw();
extern void BSPathingLocation_dtor(BSPathingLocation *) throw();
class BSPathingLocation {
public:
  NiPoint3 Location;
  BSNavmeshInfo* mesh;
  void *meshes;
  BSPathingCell* cell;
  unsigned short triangle;
  unsigned char flags, client;
  BSPathingLocation(const BSPathingLocation &s) throw() {
    BSPathingLocation_ctor_2(this, s);
  }
  ~BSPathingLocation() throw() { BSPathingLocation_dtor(this); }
};
class BSPathingLOSGridMap {
public:
  char state[64];
  BSPathingLocation Center;
  float fRadius;
  float GetRadius() const { return fRadius; }
  NiPoint3 GetCenter() const { return Center.Location; }
};
class BSPathingLOSMap {
public:
  char storage[93];
  signed char iMinScore;
  char mapData[26];
  BSPathingLOSMap(NiPoint3, float) throw();
  static void operator delete(void *) throw();
  static void *operator new(size_t n) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
};
class PathingRequestLOS {
public:
  virtual ~PathingRequestLOS() throw();
  volatile long refs;
  void Release() throw() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
  char start[76];
  BSPathingLocation goal;
  char searchData[184];
  BSPathingLOSGridMap *grid;
};
typedef BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount>
    RequestPtr;
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
typedef BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> NodeArray;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;
class NavMeshSearchLOS {
public:
  char search[288];
  void *start;
  char searchState[64];
  RequestPtr spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  BSPathingLOSMap *spLOSMap;
  bool bHasGoalNode;
  BSFastNavmeshTriLocation GoalNode;
  signed char cMinLOSScore;
  void *pFirstIgnoredGoal;
  bool BuildNodePath(const RequestPtr &, const BSFastNavmeshTriLocation &,
                     NodeArray &, LinkArray &);
};
extern void *BSTSmartPointer_operator_assign_NavMeshSearchLOS(BSPathingLOSMap **, BSPathingLOSMap *);
extern bool BSPathingLOSGridMap_SetLOSMapFromSeenTriangles(BSPathingLOSGridMap *, BSPathingLOSMap **);
extern void *AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(NavMeshSearchLOS *, unsigned __int64,
                           const BSFastNavmeshTriLocation &, float, float);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *) throw();
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *, MeshPtr &,
                          unsigned short &) throw();
extern bool AStarSearch_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(NavMeshSearchLOS *, NodeArray &, LinkArray &,
                          bool) throw();
// src: PC_PDB_2019 0x14078a9e0
bool NavMeshSearchLOS::BuildNodePath(
    const RequestPtr &aspRequest, const BSFastNavmeshTriLocation &arStartNode,
    NodeArray &arReturnNodeArray, LinkArray &arReturnLinkArray) {
  spCurrentRequest.assign(aspRequest.ptr);
  StartNode = arStartNode;
  if (!aspRequest.ptr->grid)
    return false;
  BSPathingLOSMap *&map = spLOSMap;
  BSTSmartPointer_operator_assign_NavMeshSearchLOS(&map, new BSPathingLOSMap(aspRequest.ptr->grid->GetCenter(),
                                          aspRequest.ptr->grid->GetRadius()));
  BSPathingLOSGridMap_SetLOSMapFromSeenTriangles(aspRequest.ptr->grid, &map);
  pFirstIgnoredGoal = 0;
  StartNode.mesh = arStartNode.mesh;
  StartNode.triangle = arStartNode.triangle;
  StartNode.mesh->GetCenter(StartNode.triangle, StartNode.position);
  float h =
      bHasGoalNode ? (StartNode.position - GoalNode.position).length2D() : 0.0f;
  const BSFastNavmeshTriLocation &startNode = StartNode;
  void *node =
      AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(this,
                    (startNode.mesh->GetID() << 16) |
                        static_cast<unsigned __int64>(startNode.triangle),
                    startNode, 0, h);
  if (!start)
    start = node;
  MeshPtr spgoalNodeMesh;
  unsigned short usgoalNodeTri;
  bHasGoalNode = false;
  BSPathingLocation goalLoc(spCurrentRequest.ptr->goal);
  if (BSPathingLocation_ResolveNavMeshInfo(&goalLoc) &&
      BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&goalLoc, spgoalNodeMesh, usgoalNodeTri)) {
    bHasGoalNode = true;
    GoalNode.mesh = spgoalNodeMesh.ptr;
    GoalNode.triangle = usgoalNodeTri;
    GoalNode.mesh->GetCenter(usgoalNodeTri, GoalNode.position);
  }
  int score = map->iMinScore + 1;
  cMinLOSScore = static_cast<signed char>(score < -1 ? score : -1);
  return AStarSearch_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(this, arReturnNodeArray, arReturnLinkArray, false) !=
         false;
}
}   // namespace ns_NavMeshSearchLOS_BuildNodePath

// @f4 0x14078ade0  shared/pathfinding/searches/NavMeshSearchLOS.cpp:144
namespace ns_NavMeshSearchLOS_SetNodeData {
struct BSNavmesh;    // src: PDB 1.10.155



// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};


// src: PDB 1.10.155
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSNavmesh
{
    void* pVtbl;                    // 0x00
    char pad08[8];                  // 0x08 BSIntrusiveRefCounted
    BSNavmeshVertexArray Vertices;    // 0x10
    BSNavmeshTriangleArray Triangles; // 0x28
};

// src: PDB 1.10.155
template <class TLocation, class TEdge>
struct AStarNode
{
    float fCost;
    float fHeuristic;
    TLocation NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// src: PDB 1.10.155
struct NavMeshSearchLOS
{
    char pad00[0x168];                       // AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>
    PathingRequestLOS* spCurrentRequest;                  // 0x168
    BSFastNavmeshTriLocation StartNode;      // 0x170
    BSPathingLOSMap* spLOSMap;                          // 0x190
    bool bHasGoalNode;                       // 0x198
    BSFastNavmeshTriLocation GoalNode;       // 0x1a0

    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                     BSNavmesh* apNavMesh, unsigned short aiTriangle) const;
};

// src: PC_PDB_2019 0x14078ade0
void NavMeshSearchLOS::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                                   BSNavmesh* apNavMesh, unsigned short aiTriangle) const
{
    apNode->NodeData.pNavMesh = apNavMesh;
    apNode->NodeData.usTriangle = aiTriangle;

    const BSNavmeshVertex* pVertices = (const BSNavmeshVertex*)apNavMesh->Vertices.data;
    const BSNavmeshTriangle* pTriangles = (const BSNavmeshTriangle*)apNavMesh->Triangles.data;
    const BSNavmeshTriangle& triangle = pTriangles[aiTriangle];

    NiPoint3 vCenter = pVertices[triangle.Vertices[0]].Location;
    vCenter.x += pVertices[triangle.Vertices[1]].Location.x;
    vCenter.y += pVertices[triangle.Vertices[1]].Location.y;
    vCenter.z += pVertices[triangle.Vertices[1]].Location.z;
    vCenter.x += pVertices[triangle.Vertices[2]].Location.x;
    vCenter.y += pVertices[triangle.Vertices[2]].Location.y;
    vCenter.z += pVertices[triangle.Vertices[2]].Location.z;
    vCenter.x *= 0.333333f;
    vCenter.y *= 0.333333f;
    vCenter.z *= 0.333333f;

    NiPoint3& location = apNode->NodeData.Location;
    location.x = vCenter.x;
    location.y = vCenter.y;
    location.z = vCenter.z;

    if (bHasGoalNode)
    {
        float fDeltaX = vCenter.x - GoalNode.Location.x;
        float fDeltaY = vCenter.y - GoalNode.Location.y;
        apNode->fHeuristic = sqrtf(fDeltaY * fDeltaY + fDeltaX * fDeltaX);
    }
    else
    {
        apNode->fHeuristic = 0.0f;
    }
}
}   // namespace ns_NavMeshSearchLOS_SetNodeData

// @f4 0x14078b630  shared/pathfinding/searches/NavMeshSearchLOS.cpp:305
struct Point { volatile float x; volatile float y; volatile float z; };

struct vc0 {
    virtual void s0();
    virtual int s1();
};

extern "C" char BSPathingLOSMap_GetAt(__int64, int, int);

__forceinline void Help_1(float& v1048, float v1046, float& v1049, float v1047, float& v1050)
{
    v1048 = (float)(v1046 * v1046);
    v1049 = (float)(v1047 * v1047);
    v1050 = (float)(v1048 + v1049);
}

static inline bool Cond_1(float v1075, __int64 v1004)
{
    return !(v1075 >= (float)*(float*)((char*)(v1004) + 480));
}

static __forceinline void Help_2(float& v1068, float v1066, __int64 v1006, float& v1069, float v1065)
{
    v1068 = (float)(v1066 - (float)*(float*)((char*)(v1006) + 28));
    v1069 = (float)(v1065 - (float)*(float*)((char*)(v1006) + 24));
}

bool NavMeshSearchLOS_IsGoalNode(__int64 self, __int64 apNode)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1013;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    unsigned int v1038;
    unsigned int v1039;
    float v1040;
    float v1041;
    float v1042;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    bool v1051;
    bool v1055;
    bool v1059;
    unsigned int v1063;
    __int64 v1064;
    float v1065;
    float v1066;
    float v1067;
    float v1068;
    float v1069;
    float v1070;
    float v1071;
    float v1072;
    float v1073;
    float v1074;
    float v1075;
    bool v1078;
    char vGet;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(apNode)) + 8));
    v1006 = (__int64)((__int64)(apNode));
    v1007 = (__int64)(*(__int64*)((char*)(v1005)));
    v1008 = (__int64)(*(__int64*)((char*)(v1004) + 400));
    v1013 = (int)((vc0*)(v1005))->s1();
    v1022 = (unsigned int)(*(unsigned short*)((char*)(v1006) + 16));
    v1023 = (__int64)(v1008);
    v1024 = (unsigned int)(v1013);
    vGet = BSPathingLOSMap_GetAt((__int64)(v1023), (int)((int)(v1024)), (int)((int)(v1022)));
    if (vGet < 0) {
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 360));
        v1038 = (unsigned int)((unsigned int)0);
        v1039 = (unsigned int)(*(int*)((char*)(v1029) + 344));
        if (v1039 != (unsigned int)0) {
            v1040 = (float)(*(float*)((char*)(v1029) + 352));
            v1041 = (float)(*(float*)((char*)(v1006) + 24));
            v1042 = (float)(*(float*)((char*)(v1006) + 28));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 328));
            v1043 = (float)(v1040 * v1040);
            do {
                v1044 = (float)(v1041);
                v1045 = (float)(v1042);
                v1046 = (float)(v1044 - (float)*(float*)((char*)(v1029)));
                v1047 = (float)(v1045 - (float)*(float*)((char*)(v1029) + 4));
                Help_1(v1048, v1046, v1049, v1047, v1050);
                if (v1050 < v1043) goto LocalL;
                v1038 = (unsigned int)(v1038 + (unsigned int)1);
                v1029 = (__int64)(v1029 + (__int64)12);
            } while (v1038 < v1039);
        }
        v1051 = true;
        return v1051;
        LocalL:;
        if ((__int64)*(__int64*)((char*)(v1004) + 456) != (__int64)0) goto LCopy;
        *(__int64*)((char*)(v1004) + 456) = (__int64)(v1006);
        v1055 = false;
        return v1055;
    }
    if (vGet != 127) {
        *(__int64*)((char*)(v1004) + 464) = (__int64)(v1006);
        v1059 = false;
        return v1059;
    }
    if ((__int64)*(__int64*)((char*)(v1004) + 464) == (__int64)0) {
        v1063 = (unsigned int)(*(unsigned short*)((char*)(v1004) + 376));
        if ((unsigned short)*(unsigned short*)((char*)(v1006) + 16) == (unsigned short)(v1063)) {
            v1029 = (__int64)(*(__int64*)((char*)(v1004) + 368));
            if ((__int64)*(__int64*)((char*)(v1006) + 8) == v1029) goto LCopy;
        }
        v1064 = (__int64)(*(__int64*)((char*)(v1004) + 400));
        v1029 = (__int64)(v1064 + (__int64)96);
        Point* pt = (Point*)(v1029);
        v1065 = (float)(pt->x);
        v1066 = (float)(pt->y);
        v1067 = (float)(pt->z);
        Help_2(v1068, v1066, v1006, v1069, v1065);
        v1070 = (float)(v1067 - (float)*(float*)((char*)(v1006) + 32));
        v1071 = (float)(v1068 * v1068);
        v1072 = (float)(v1069 * v1069);
        v1073 = (float)(v1070 * v1070);
        v1074 = (float)(v1071 + v1072);
        v1075 = (float)(v1074 + v1073);
        if (Cond_1(v1075, v1004)) {
            *(float*)((char*)(v1004) + 480) = (float)(v1075);
            *(__int64*)((char*)(v1004) + 472) = (__int64)(v1006);
        }
    }
    LCopy:;
    v1078 = false;
    return v1078;
}
