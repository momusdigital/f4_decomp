// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/PathingRequestClosePoint.h"

// @f4 0x140781020  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:183
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchClosePoint_SetNodeData {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFastNavmeshTriLocation: the navmesh, the triangle and the point on it)
struct BSFastNavmeshTriLocation
{
    BSNavmesh* pNavmesh;            // 0x00
    unsigned short usTriangle; // 0x08
    char cData0A[6];
    NiPoint3 kLocation;        // 0x10
};


// src: PC_PDB_2019 (BSNavmeshTriangle: the flags byte at 0x14; bit 1 is reasoned as the "preferred" mark)
struct BSNavmeshTriangle
{
    char cData00[0x14];
    unsigned char ucFlags;     // 0x14
};

// src: PC_PDB_2019 (AStarNode<Location, Edge>: the node's score at 0x04 and its location at 0x08)
template <class Location, class Edge>
class AStarNode
{
public:
    unsigned int uiIndex;      // 0x00
    float fCost;               // 0x04
    Location kLocation;        // 0x08
};


// The score scale for a preferred triangle (in writable data; its name is not in the symbol map).
extern float fPreferredTriangleMultiplierSC_uValue_str;

// src: PC_PDB_2019 (NavMeshSearchClosePoint: the target point at 0x1AC and the search radius at 0x1B8)
class NavMeshSearchClosePoint
{
public:
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arLocation, const BSNavmeshTriangle* apTriangle) const;

    char cData000[0x168];
    PathingRequestClosePoint* pSettings;   // 0x168
    char cData170[0x3C];
    NiPoint3 kTarget;                   // 0x1AC
    float fRadius;                      // 0x1B8
};

// The node's score: how far inside the search radius its point lies, scaled down on a preferred triangle and kept
// between 0 and the radius.
// src: PC_PDB_2019 0x140781020
void NavMeshSearchClosePoint::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arTriLocation, const BSNavmeshTriangle* apTriangle) const
{
    apNode->kLocation.pNavmesh = arTriLocation.pNavmesh;
    apNode->kLocation.usTriangle = arTriLocation.usTriangle;
    apNode->kLocation.kLocation = arTriLocation.kLocation;
    const bool bMarked = ((apTriangle->ucFlags >> 1) & 1) != 0;
    const bool bPreferHere = pSettings->bPreferredTrisOnly && bMarked;
    const bool bPreferOther = pSettings->NonPreferredTrisOnly && !bMarked;
    const float fScale = (bPreferHere || bPreferOther) ? fPreferredTriangleMultiplierSC_uValue_str : 1.0f;
    NiPoint3 kOffset = arTriLocation.kLocation;
    kOffset -= kTarget;
    const float fDistance = kOffset.Length();
    const float fCost = (fRadius - fDistance) * fScale;
    apNode->fCost = fCost > fRadius ? fRadius : (fCost < 0.0f ? 0.0f : fCost);
}
}   // namespace ns_NavMeshSearchClosePoint_SetNodeData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140781560  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:291
namespace ns_NavMeshSearchClosePoint_IsGoalNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared2D(const NiPoint3 &other) const {
    float dx = x - other.x, dy = y - other.y;
    return dx * dx + dy * dy;
  }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float height;
  unsigned flags;
  unsigned char traversalFlags;
  bool isWater() const { return (traversalFlags & 2) != 0; }
};
class BSNavmesh {
public:
  char base[16];
  NiPoint3 *Vertices;
  char vertexArray[16];
  BSNavmeshTriangle *Triangles;
  BSNavmeshInfo *QNavmeshInfo() const throw();
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &other)
      : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &tri,
                           const NiPoint3 &pt)
      : BSFastNavmeshTriHandle(tri), position(pt) {}
};
template <class Data, class Link> class AStarNode {
public:
  float cost, heuristic;
  Data nodeData;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;

class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  void *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *) throw();
  BSPathingLocation(const BSFastNavmeshTriLocation &) throw();
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
};
class BSPathingAvoidNodeArray {
public:
  float GetCostForPoint(const NiPoint3 &) const throw();
};
class PathingRequestClosePoint {
public:
  char base[16];
  BSPathingLocation start;
  char startData[0x18];
  BSPathingLocation destination;
  char destData[0x10];
  BSPathingAvoidNodeArray *spAvoidNodes;
  char traversalData[0x20];
  float radius;
  char actorData[0x18];
  unsigned char traversalFlags;
  char requestData[0x148 - 0xdd];
  NiPoint3 origin;
  char settings[0x172 - 0x154];
  unsigned char flags;
  char options[5];
  float fMinDistance, fMaxDistance;
  bool waterOnly, landOnly, randomPoint, foundGoal;
  bool ignoresMinimum() const { return (flags & 2) > 0; }
  bool ValidateGoal(const BSPathingLocation &,
                    const BSPathingLocation &) throw();
  void setGoal(const BSPathingLocation &goal) {
    unsigned char data = destination.uiClientData;
    destination = goal;
    destination.uiClientData = data;
  }
};
class BSPathing {
public:
  bool CheckSphere(BSPathingLocation &, float, unsigned char) const throw();
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSNavmeshMath {
public:
  static void RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &,
                                    const NiPoint3 &, NiPoint3 &) throw();
};
class NavMeshSearchClosePoint {
public:
  virtual bool IsGoalNode(const Node *);
  char searchState[0x160];
  PathingRequestClosePoint *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  float fMinDistance;
};
// src: PC_PDB_2019 0x140781560
bool NavMeshSearchClosePoint::IsGoalNode(const Node *apNode) {
  bool success = false;
  PathingRequestClosePoint &request = *spCurrentRequest;
  if (request.randomPoint) {
    const BSNavmeshTriangle &tri =
        apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle];
    if ((!request.waterOnly && !request.landOnly) ||
        request.waterOnly == tri.isWater()) {
      float dz = apNode->nodeData.position.z - request.start.Location.z;
      if ((dz >= 0.0f && dz <= 180.0f) || (dz < 0.0f && -dz <= 64.0f)) {
        float maxDist = request.fMaxDistance;
        float minDist = request.fMinDistance < maxDist * .5f
                            ? request.fMinDistance
                            : maxDist * .5f;
        maxDist *= maxDist;
        minDist *= minDist;
        const NiPoint3 &a = apNode->nodeData.mesh->Vertices[tri.Vertices[0]];
        const NiPoint3 &b = apNode->nodeData.mesh->Vertices[tri.Vertices[1]];
        const NiPoint3 &c = apNode->nodeData.mesh->Vertices[tri.Vertices[2]];
        unsigned tries = 0;
        if (request.ignoresMinimum())
          tries = 20;
        else {
          if (request.origin.distanceSquared2D(apNode->nodeData.position) >=
              minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(a) >= minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(b) >= minDist)
            tries += 10;
          if (request.origin.distanceSquared2D(c) >= minDist)
            tries += 10;
        }
        for (unsigned i = 0; i < tries; ++i) {
          NiPoint3 goalPt;
          BSNavmeshMath::RandomPointOnTriangle(a, b, c, goalPt);
          if (!(request.start.Location.distanceSquared2D(goalPt) <= maxDist))
            continue;
          bool valid = true;
          if (!request.ignoresMinimum())
            valid = request.origin.distanceSquared2D(goalPt) >= minDist;
          if (valid) {
            BSPathingLocation TempLoc(goalPt,
                                      apNode->nodeData.mesh->QNavmeshInfo());
            if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckSphere(TempLoc, spCurrentRequest->radius,
                                           spCurrentRequest->traversalFlags) &&
                spCurrentRequest->ValidateGoal(spCurrentRequest->start,
                                               TempLoc) &&
                (!spCurrentRequest->spAvoidNodes ||
                 spCurrentRequest->spAvoidNodes->GetCostForPoint(goalPt) <=
                     0.0f)) {
              BSFastNavmeshTriLocation goalTriLoc(apNode->nodeData, goalPt);
              BSPathingLocation goal(goalTriLoc);
              spCurrentRequest->setGoal(goal);
              spCurrentRequest->foundGoal = true;
              success = true;
              break;
            }
          }
        }
      }
    }
  } else {
    if (request.waterOnly) {
      if (!apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle]
               .isWater())
        return false;
    } else if (request.landOnly &&
               apNode->nodeData.mesh->Triangles[apNode->nodeData.triangle]
                   .isWater())
      return false;
    bool validGoal = false;
    if (sqrtf(request.start.Location.distanceSquared2D(
            apNode->nodeData.position)) >= fMinDistance) {
      BSPathingLocation TempLoc(apNode->nodeData.position,
                                apNode->nodeData.mesh->QNavmeshInfo());
      if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckSphere(TempLoc, spCurrentRequest->radius,
                                     spCurrentRequest->traversalFlags)) {
        float cost = 0.0f;
        if (spCurrentRequest->spAvoidNodes)
          cost = spCurrentRequest->spAvoidNodes->GetCostForPoint(
              apNode->nodeData.position);
        validGoal = cost <= 0.0f;
      }
    }
    success = validGoal;
  }
  return success;
}
}   // namespace ns_NavMeshSearchClosePoint_IsGoalNode

// @f4 0x140782000  bspathfinding/astarsearch.h:610
unsigned char BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(__int64);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_DefaultConstructNodeHelper(__int64 value, __int64 value2, float x, __int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value4;
    value3 = value + 80;
    if (BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(value3, (__int64)&value2, obj2) != 0) {
        ptr = *(__int64*)obj2;
        if (!(x < *(float*)ptr)) {
            result = 2;
            goto done;
        }
        ptr2 = *(__int64*)(ptr + 0x50);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)(ptr + 0x58);
        }
        ptr3 = *(__int64*)(ptr + 0x58);
        if (ptr3 != 0) {
            *(__int64*)(ptr3 + 0x50) = *(__int64*)(ptr + 0x50);
        }
        *(__int64*)(ptr + 0x50) = 0;
        *(__int64*)(ptr + 0x58) = 0;
        *(float*)*(__int64*)obj2 = x;
        result = (unsigned int)0 + 1;
        goto done;
    }
    ptr4 = BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(*(__int64*)obj);
    if (ptr4 != 0) {
        *(__int64*)ptr4 = 0;
        *(__int64*)(ptr4 + 0x40) = 0;
        *(__int64*)(ptr4 + 0x48) = 0;
        *(__int64*)(ptr4 + 0x50) = 0;
        *(__int64*)(ptr4 + 0x58) = 0;
    } else {
        ptr4 = 0;
    }
    *(__int64*)obj2 = ptr4;
    *(__int64*)(ptr4 + 0x40) = value2;
    ptr5 = *(__int64*)obj2;
    value4 = value3;
    *(float*)ptr5 = x;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(value4, (__int64)&value2, obj2);
    result = 0;
    done:
    return result;
}

// @f4 0x140784410  bspathfinding/astarsearch.h:521
namespace ns_AStarSearch_BuildPathStep_BSFastNavmeshTriLocation {
struct Node {
    float f00;
    float f04;
    uint8_t pad08[0x40];
    Node* parent;
    Node** prev;
    Node* next;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData[3];
    };
    uint32_t size;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* buckets[20];
    Node* bestNode;
    Node* curNode;
    uint8_t pad120[0x18];
    SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BuildPathStep_BSFastNavmeshTriLocation
