// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"
#include <type_traits>
#include "BSTArray.h"
#include <float.h>
#include <cstdint>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyFlankDistant.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSScrapArray.h"

// @f4 0x14111a9d0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:274
namespace ns_CombatFlankingSearchData_Setup {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float GetZAngleFromVector() const;
    float GetZAngle() const
    {
        return (x == 0.0f && y == 0.0f) ? 0.0f : GetZAngleFromVector();
    }
    float UnitizeGetLength();
};

class CombatFlankingSearchData {
public:
    void Setup(const NiPoint3& position, const NiPoint3& targetPosition);

private:
    unsigned char referenceObjectPrefix[0x10];
    NiPoint3 position;
    NiPoint3 targetPosition;
    NiPoint3 direction;
    NiPoint3 goal;
    float heading;
    float goalAngle;
    float bestScore;
    float distance;
    float maxDistance;
    float minDistance;
};

extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear;
extern SettingT<GameSettingCollection> fCombatFlankingNearDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin;
extern SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax;
float MapRangeClamped(float value, float fromLow, float fromHigh, float toLow, float toHigh);

// src: PC_PDB_2019 0x14111a9d0
void CombatFlankingSearchData::Setup(const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation)
{
    this->position = arStartLocation;
    this->targetPosition = arGoalLocation;
    direction = this->position - this->targetPosition;
    heading = direction.GetZAngle();
    distance = direction.UnitizeGetLength();
    goalAngle = fCombatFlankingGoalAngleNear.uValue.f;
    bestScore = 0.0f;
    if (distance > fCombatFlankingNearDistance.uValue.f + minDistance) {
        maxDistance = maxDistance >= distance ? distance : maxDistance;
        goalAngle = MapRangeClamped(distance, fCombatFlankingGoalAngleFarMinDistance.uValue.f,
            fCombatFlankingGoalAngleFarMaxDistance.uValue.f, fCombatFlankingGoalAngleFarMin.uValue.f,
            fCombatFlankingGoalAngleFarMax.uValue.f);
    }
}
}   // namespace ns_CombatFlankingSearchData_Setup

// @f4 0x141128f60  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct DistractTunnelCostPolicy {
  char state[0x58];
  float fallback;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct DistractTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x200 - 0x178];
  DistractTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyFlank_CalculateCost(const DistractTunnelCostPolicy &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float DistractTunnelCostPolicy::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyFlank_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Distract goal and Distract tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(DistractTunnelSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x1411291e0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatNavmeshSearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatNavmeshSearchNode *parent;
  CombatNavmeshSearchNode **previous;
  CombatNavmeshSearchNode *next;
  CombatNavmeshSearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CoverSet *spSearchArea;
  Coverage coverageAt(const NiPoint3 &point) const {
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatPathingGoalPolicyDistract {
  char state[0x30];
};
struct CombatPathingSearchPolicyDistract : CombatPathingSearchPolicyFlank {};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
                             CombatPathingSearchPolicyDistract>
    DistractNavmeshSearch;
extern float CombatPathingSearchPolicyFlank_CalculateCost(const CombatPathingSearchPolicyFlank &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatNavmeshSearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Distract goal and Distract search policy.
CombatNavmeshSearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(DistractNavmeshSearch *search,
                                       CombatNavmeshSearchNode *arNode,
                                       const NiPoint3 &arLocation,
                                       unsigned short ausUserData) {
  CombatNavmeshSearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = search->settings->coverageAt(arNode->location.position);
  PathNodeLocation goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    CombatNavmeshSearchNode *parent = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        CombatPathingSearchPolicyFlank_CalculateCost(*search, parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      CombatNavmeshSearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) CombatNavmeshSearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141129460  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct ChargeTunnelCostPolicy {
  char state[0x58];
  float fallback;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct ChargeTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x208 - 0x178];
  ChargeTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyFlank_CalculateCost(const ChargeTunnelCostPolicy &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float ChargeTunnelCostPolicy::price(const CombatNavmeshSearchNode &parent,
                                           const CombatNavmeshSearchNode &location,
                                           const BSFastNavmeshEdgeHandle &edge,
                                           float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyFlank_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Charge goal and Charge tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(ChargeTunnelSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x1411296e0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatNavmeshSearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatNavmeshSearchNode *parent;
  CombatNavmeshSearchNode **previous;
  CombatNavmeshSearchNode *next;
  CombatNavmeshSearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CoverSet *spSearchArea;
  Coverage coverageAt(const NiPoint3 &point) const {
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatPathingGoalPolicyFlank {
  char state[0x38];
};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
                             CombatPathingSearchPolicyFlank>
    FlankNavmeshSearch;
extern float CombatPathingSearchPolicyFlank_CalculateCost(const CombatPathingSearchPolicyFlank &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatNavmeshSearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Flank goal and Flank search policy.
CombatNavmeshSearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(FlankNavmeshSearch *search,
                                       CombatNavmeshSearchNode *arNode,
                                       const NiPoint3 &arLocation,
                                       unsigned short ausUserData) {
  CombatNavmeshSearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = search->settings->coverageAt(arNode->location.position);
  PathNodeLocation goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    CombatNavmeshSearchNode *parent = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        CombatPathingSearchPolicyFlank_CalculateCost(*search, parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      CombatNavmeshSearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) CombatNavmeshSearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x141129960  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct StandardTunnelCostPolicy {
  char state[0x18];
  float fallback;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct FlankDistantTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1f8 - 0x178];
  StandardTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardTunnelCostPolicy &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float StandardTunnelCostPolicy::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the FlankDistant goal and Standard tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(FlankDistantTunnelSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x141129be0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatNavmeshSearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatNavmeshSearchNode *parent;
  CombatNavmeshSearchNode **previous;
  CombatNavmeshSearchNode *next;
  CombatNavmeshSearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CoverSet *spSearchArea;
  Coverage coverageAt(const NiPoint3 &point) const {
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,
                             CombatPathingSearchPolicyStandard>
    FlankDistantNavmeshSearch;
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatNavmeshSearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the FlankDistant goal and Standard search policy.
CombatNavmeshSearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant(FlankDistantNavmeshSearch *search,
                                       CombatNavmeshSearchNode *arNode,
                                       const NiPoint3 &arLocation,
                                       unsigned short ausUserData) {
  CombatNavmeshSearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = search->settings->coverageAt(arNode->location.position);
  PathNodeLocation goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    CombatNavmeshSearchNode *parent = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        CombatPathingSearchPolicyStandard_CalculateCost(*search, parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      CombatNavmeshSearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) CombatNavmeshSearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFlankDistant

// @f4 0x141129e60  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {

struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
    NiPoint3 GetPosition() const { return position; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavmesh = rhs.triangle.pNavmesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        edge = rhs.edge;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link LinkData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;


template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyDistract {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x30 - 0x24];
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const
    {
        NiPoint3 kPos = arNode.GetPosition();
        float dz = kPos.z - GoalLocation.z;
        float dx = kPos.x - GoalLocation.x;
        float dy = kPos.y - GoalLocation.y;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct CombatFlankingSearchData {
    char pad[0x58];
    unsigned uiDirection;
};

class CombatPathingSearchPolicyFlank {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x18 - 8];
    CombatFlankingSearchData *pLayerData;
    char policyPad2[0x58 - 0x20];
    float fTunnelCost;
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress()) {
            CombatAStarNode *pLast = pSearch->GetLastSearchedNode();
            if (pLast->pParent && !pLast->LinkData.triangle.pNavmesh && pLast->LinkData.triangle.usTriangle == 0xffff)
                return 0xf;
            return (unsigned)pLast->uiKey & 0xf;
        }
        return pLayerData->uiDirection;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x141129e60
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &kParent = apParentNode->NodeData;
    float fCost = CalculateCost(kParent, arNode, arLink, GetDistance(kParent.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pNode = AStarSearch::AddNode(uiKey, arNode, fCost, GetHeuristic(arNode));
    if (pNode) {
        pNode->pParent = apParentNode;
        pNode->LinkData = arLink;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x14112a010  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;
struct UnknownLayerSource;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<Node, Link>* apNode) = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
    UnknownLayerSource* GetLayerSource() const { return pLayerSource; }
    // The members of this base are unknown, except the pointer the flank node key reads at +118.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +08..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118 meaning unknown (read as the node key layer source)
    unsigned __int64 uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    unsigned __int64 uiUnknown150, uiUnknown158, uiUnknown160;  // +120..+167 meaning unknown
};

class CombatPathingRequest;
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Fields from the PDB (CombatNavmeshSearch, size 0x1D0); this function uses none of them.
    CombatPathBuilder* pBuilder;                       // +168
    CombatPathingRequest* spRequest;                                   // +170 BSTSmartPointer<CombatPathingRequest> (not declared)
    // +178 NodeArray, +190 LinkArray, +1A8 WaypointArray: BSTArrays of 0x18 bytes, not declared here.
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8;
    const SearchNode* pAlternateGoalNode;              // +1C0
    int eState;                                        // +1C8 CombatNavmeshSearch::STATE
};

// Size 0x30 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyDistract {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28;      // +28..+2F meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct CombatFlankingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiLayer;                  // +58 used as the node key layer (name inferred)
};

// Size 0x18 is from the PDB (offset of the base in the FlankDistant search). Only the search pointer is used here.
class CombatPathingSearchPolicyStandard {
protected:
    CombatNavmeshSearch* pSearch;      // +00 (Setup takes a CombatNavmeshSearch*)
    unsigned __int64 uiUnknown08, uiUnknown10;  // +08..+17 meaning unknown
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
protected:
    unsigned GetLayer() const {
        return pSearch->pLayerSource ? pSearch->GetLayerSource()->Layer() : pFlankingData->uiLayer;
    }
    CombatFlankingSearchData* pFlankingData;  // +18 (Setup calls CombatFlankingSearchData::Setup on it)
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

// The distract search policy reuses the flank cost (the target calls the flank CalculateCost on it).
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a010
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    // Node key, as in the game's CombatPathingSearchPolicyFlank::GetNodeKey.
    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* result = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x14112a1b0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {

struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
    NiPoint3 GetPosition() const { return position; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavmesh = rhs.triangle.pNavmesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        edge = rhs.edge;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link LinkData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;


template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyFlank {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x38 - 0x24];
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const
    {
        NiPoint3 kPos = arNode.GetPosition();
        float dz = kPos.z - GoalLocation.z;
        float dx = kPos.x - GoalLocation.x;
        float dy = kPos.y - GoalLocation.y;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct CombatFlankingSearchData {
    char pad[0x58];
    unsigned uiDirection;
};

class CombatPathingSearchPolicyFlank {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x18 - 8];
    CombatFlankingSearchData *pLayerData;
    char policyPad2[0x58 - 0x20];
    float fTunnelCost;
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress()) {
            CombatAStarNode *pLast = pSearch->GetLastSearchedNode();
            if (pLast->pParent && !pLast->LinkData.triangle.pNavmesh && pLast->LinkData.triangle.usTriangle == 0xffff)
                return 0xf;
            return (unsigned)pLast->uiKey & 0xf;
        }
        return pLayerData->uiDirection;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x14112a1b0
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &kParent = apParentNode->NodeData;
    float fCost = CalculateCost(kParent, arNode, arLink, GetDistance(kParent.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pNode = AStarSearch::AddNode(uiKey, arNode, fCost, GetHeuristic(arNode));
    if (pNode) {
        pNode->pParent = apParentNode;
        pNode->LinkData = arLink;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112a360  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;

class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class T, unsigned int N> class BSTSmallArray;

// Virtual slots from the game vtables; this function uses none of them.
template<class Node, class Link, int Dimensions>
class AStarSearch {
public:
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<Node, Link>* apNode,
                                    BSTSmallArray<AStarNode<Node, Link>*, Dimensions>& arConnections) = 0;
    virtual void UnknownVirtual10() = 0;
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual SearchNode* AddStartNode(const BSFastNavmeshTriLocation& arLocation, float afCost);
    virtual void UnknownVirtual20();
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                SearchNode* apParentNode, float afCostMult);
private:
    // Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyFlank base); the members are unknown.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    unsigned __int64 uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    unsigned __int64 uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;  // +08..+1CF meaning unknown
};

// Size 0x38 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyFlank {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28, uiUnknown30;  // +28..+37 meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;  // +00..+2F meaning unknown
    void* pUnknown30;                  // +30 meaning unknown
    unsigned short usUnknown38;        // +38 meaning unknown (0xFFFF tested)
    unsigned short usUnknown3A, usUnknown3C, usUnknown3E;  // +3A..+3F meaning unknown
    unsigned __int64 uiUnknown40;      // +40 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned uiUnknown4C;              // +4C meaning unknown
    void* pUnknown50;                  // +50 meaning unknown
    unsigned Layer() const {
        if (pUnknown50 && !pUnknown30 && usUnknown38 == 0xFFFF)
            return 15;
        return uiFlags & 15;
    }
};
struct UnknownSearchContext {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    unsigned __int64 uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    unsigned __int64 uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +00..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118
    UnknownLayerSource* Source() const { return pLayerSource; }
};
struct CombatFlankingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiDirection;                  // +58
};

class CombatPathingSearchPolicyFlank {
protected:
    unsigned GetLayer() const {
        return pContext->pLayerSource ? pContext->Source()->Layer() : pDefault->uiDirection;
    }
    UnknownSearchContext* pContext;    // +00
    unsigned __int64 uiUnknown08, uiUnknown10;  // +08..+17 meaning unknown
    CombatFlankingSearchData* pDefault;     // +18
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x14112a360
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    float maxCost = fCombatPathingAddNodeMaxCost.uValue.f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    unsigned layer = GetLayer();
    const NiPoint3& location = arNode.Location;
    int x = static_cast<int>(location.x);
    int y = static_cast<int>(location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> Search;
    SearchNode* result = Search::AddNode(key, arNode, totalCost, arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x14112a500  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& pt) const
    {
        return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
    }
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }
};

class BSNavmesh
{
public:
    virtual void v0();
    virtual uint32_t GetMeshID() const;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pMesh;       // 0x00
    uint16_t usTriIndex;        // 0x08
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    NiPoint3 Location;          // 0x10
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;             // 0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 0x20
    uint16_t usUserData;            // 0x24
    uint8_t ucGoalIndex;            // 0x26
    char Flags;                     // 0x27
};

template <class N, class E>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class N, class E, int Size>
class AStarSearch
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AStarNode<N, E>* AddNode(const N& arNode, const E& arLink, AStarNode<N, E>* apParentNode, float afCostMult);
    AStarNode<N, E>* AddNode(uint64_t aiKey, const N& arNode, float afCost, float afHeuristic);

    char pad08[0x1d0 - 8];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
};


class CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo, const BSFastNavmeshEdgeHandle& arLink, float afDistance) const;
    char pad[24];
};

template <class Base>
class CombatPathingSearchPolicyTunnel : public Base
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo, const BSFastNavmeshEdgeHandle& arLink) const
    {
        NiPoint3 kDelta = arFrom.Location - arTo.Location;
        if (arLink.usTriIndex == 0xFFFF)
            return fTunnelCost;
        return Base::CalculateCost(arFrom, arTo, arLink, kDelta.Length());
    }
    float fTunnelCost;              // 0x18 (name guessed)
};

template <class Goal, class Search>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Search
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x14112a500
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult)
{
    float fCost = CalculateCost(apParentNode->NodeData, arNode, arLink);
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    float fParentCost = apParentNode->fCost;
    uint32_t key = (arNode.pMesh->GetMeshID() << 16) | arNode.usTriIndex;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNode = CombatNavmeshSearch::AddNode(key, arNode, fCost * afCostMult + fParentCost, 0.0f);
    if (pNode)
    {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink.pMesh = arLink.pMesh;
        pNode->ParentLink.usTriIndex = arLink.usTriIndex;
        pNode->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x14112a640  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetFormID() const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }
    uint32_t GetKey() const { return (pNavmesh->GetFormID() << 16) | usTriangle; }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arHandle)
    {
        BSFastNavmeshTriHandle::operator=(arHandle);
        iEdgeIndex = arHandle.iEdgeIndex;
        return *this;
    }
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class NodeT, class LinkT> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class NodeT, class LinkT, int N> class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<NodeT, LinkT>* AddNode(unsigned __int64 aiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult) = 0;

    uint64_t uiUnk008;
    uint64_t uiUnk010;
    uint64_t uiUnk018;
    uint64_t uiUnk020;
    uint64_t uiUnk028;
    uint64_t uiUnk030;
    uint64_t uiUnk038;
    uint64_t uiUnk040;
    uint64_t uiUnk048;
    uint64_t uiUnk050;
    uint64_t uiUnk058;
    uint64_t uiUnk060;
    uint64_t uiUnk068;
    uint64_t uiUnk070;
    uint64_t uiUnk078;
    uint64_t uiUnk080;
    uint64_t uiUnk088;
    uint64_t uiUnk090;
    uint64_t uiUnk098;
    uint64_t uiUnk0A0;
    uint64_t uiUnk0A8;
    uint64_t uiUnk0B0;
    uint64_t uiUnk0B8;
    uint64_t uiUnk0C0;
    uint64_t uiUnk0C8;
    uint64_t uiUnk0D0;
    uint64_t uiUnk0D8;
    uint64_t uiUnk0E0;
    uint64_t uiUnk0E8;
    uint64_t uiUnk0F0;
    uint64_t uiUnk0F8;
    uint64_t uiUnk100;
    uint64_t uiUnk108;
    uint64_t uiUnk110;
    uint64_t uiUnk118;
    uint64_t uiUnk120;
    uint64_t uiUnk128;
    uint64_t uiUnk130;
    uint64_t uiUnk138;
    uint64_t uiUnk140;
    uint64_t uiUnk148;
    uint64_t uiUnk150;
    uint64_t uiUnk158;
    uint64_t uiUnk160;
    uint64_t uiUnk168;
    uint64_t uiUnk170;
    uint64_t uiUnk178;
    uint64_t uiUnk180;
    uint64_t uiUnk188;
    uint64_t uiUnk190;
    uint64_t uiUnk198;
    uint64_t uiUnk1A0;
    uint64_t uiUnk1A8;
    uint64_t uiUnk1B0;
    uint64_t uiUnk1B8;
    uint64_t uiUnk1C0;
    uint64_t uiUnk1C8;
};


class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const;

    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
};

extern float fCombatPathingAddNodeMaxCost_uValue_str;   // the largest cost a single step may add

template <class GoalPolicy, class SearchPolicy> class CombatNavmeshSearchT;

template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>
    : public CombatNavmeshSearch, public CombatPathingGoalPolicyFlankDistant, public CombatPathingSearchPolicyStandard {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x14112a640
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, CombatAStarNode* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& kParentData = apParentNode->NodeData;
    const float fDistance = (kParentData.Location - arNode.Location).Length();
    float fCost = CalculateCost(kParentData, arNode, arLink, fDistance);
    if (fCost > fCombatPathingAddNodeMaxCost_uValue_str)
        fCost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(fCost >= 0.0f))
        fCost = 0.0f;
    const float fParentCost = apParentNode->fCost;
    CombatAStarNode* pNode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
        arNode.GetKey(), arNode, fParentCost + fCost * afCostMult, 0.0f);
    if (pNode) {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink = arLink;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x14112a770  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::AddStartNode.

class BSNavmesh;
class CombatPathingSearchArea;
class CombatFlankingSearchData;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyDistract
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatFlankingSearchData* spSearchData;             // 0x28
};

class CombatPathingSearchPolicyDistract
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0>
class CombatPathingSearchPolicyTunnel : public T0
{
public:
    float fTunnelCost;                                  // 0x58
    bool bTunneled;                                     // 0x5c
    uint8_t unk5d[0x3];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "BSFastNavmeshTriLocation size");
static_assert(sizeof(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>) == 104, "AStarNode size");
static_assert(sizeof(CombatNavmeshSearch) == 464, "CombatNavmeshSearch size");
static_assert(sizeof(CombatPathingGoalPolicyDistract) == 48, "CombatPathingGoalPolicyDistract size");
static_assert(sizeof(CombatPathingSearchPolicyDistract) == 88, "CombatPathingSearchPolicyDistract size");
static_assert(sizeof(CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>) == 96, "CombatPathingSearchPolicyTunnel size");
static_assert(sizeof(CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >) == 608,
              "CombatNavmeshSearchT size");

// src: PC_PDB_2019 0x14112a770
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112a8e0  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14112a8e0 (CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
// CombatPathingSearchPolicyDistract>::AddStartNode, parameters and local 'node',
// Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).

class BSNavmesh;
class CombatPathingSearchArea;
class CombatFlankingSearchData;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyDistract
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatFlankingSearchData* spSearchData;             // 0x28
};

class CombatPathingSearchPolicyDistract
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112a8e0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112aa50  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x14112aa50 (CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>::AddStartNode, parameters and local 'node', Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).
// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by this function.

class BSNavmesh;
class CombatPathingSearchArea;
class CombatFlankingSearchData;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyFlank
{
public:
    virtual ~CombatPathingGoalPolicyFlank();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatFlankingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyFlank
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112aa50
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112abc0  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14112abc0 (CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
// CombatPathingSearchPolicyFlank>::AddStartNode, parameters and local 'node', Game/AI/Combat/CombatBehaviorFlankingMovement.cpp).
// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by this function.

class BSNavmesh;
class CombatPathingSearchArea;
class CombatFlankingSearchData;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }
    AStarNode<T0, T1>* QParentNode() const { return pParentAStarNode; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode via a helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        if (pLastSearchedNode->QParentNode() && !pLastSearchedNode->ParentLink.pNavMesh && pLastSearchedNode->ParentLink.usTriangle == 0xffff)
            return 0xf;
        return static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatFlankingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyFlank
{
public:
    virtual ~CombatPathingGoalPolicyFlank();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatFlankingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyFlank
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatFlankingSearchData* spSearchData;             // 0x18
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14112abc0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14112c7e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {


// Layouts used here follow the PC development symbols and the 1.10.163 code.
class NavMeshInfo;

// src: PC_PDB_2019 0x14112c7e0 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;


// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry entries[kEntryCapacity];
        Node *children[kEntryCapacity + 1];
        unsigned count;
    };

    uint64_t treeState;
    Node *root;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->count;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->entries[hi].key == key)
                {
                    const Entry &entry = node->entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->children[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return root && Search(root, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatPathingRequest
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 center;
    std::aligned_storage<0x130, 4>::type filterState;
    float fSearchRadius;
    float fSearchDistance;
};

// src: PC_PDB_2019 0x14112c7e0 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatPathingRequest *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyDistract
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0xc, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank
{
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float real_7f7fffff;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112c7e0
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatPathingRequest *limits = pSearchLimits;
        const float radius = limits->fSearchRadius;
        if (radius >= real_7f7fffff ||
            !(SquaredDistance(arNode.Position, limits->center) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->fSearchDistance))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= real_7f7fffff))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x14112cbb0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyFlank_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern unsigned CombatPathingSearchPolicyFlank_GetNodeKey(CostPolicy &, const CombatNavmeshSearchNode &);
struct CostPolicy { unsigned char state; };
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchDistract {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  char goalOptions[12];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(NavmeshSearchDistract *search, SearchNode *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost = CombatPathingSearchPolicyFlank_CalculateCost(search->policy, source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          cost += source->cost;
          PathKey key = CombatPathingSearchPolicyFlank_GetNodeKey(search->policy, arNode);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(arNode.position.squaredDistance(search->goal));
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x14112cf60  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {


// Layouts used here follow the PC development symbols and the 1.10.163 code.

// src: PC_PDB_2019 0x14112cf60 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;


// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry entries[kEntryCapacity];
        Node *children[kEntryCapacity + 1];
        unsigned count;
    };

    uint64_t treeState;
    Node *root;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->count;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->entries[hi].key == key)
                {
                    const Entry &entry = node->entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->children[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return root && Search(root, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatPathingRequest
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 center;
    std::aligned_storage<0x130, 4>::type filterState;
    float fSearchRadius;
    float fSearchDistance;
};

// src: PC_PDB_2019 0x14112cf60 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatPathingRequest *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyFlank
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0x14, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x14111af30
class CombatPathingSearchPolicyFlank
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);

  private:
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float real_7f7fffff;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14112cf60
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatPathingRequest *limits = pSearchLimits;
        const float radius = limits->fSearchRadius;
        if (radius >= real_7f7fffff ||
            !(SquaredDistance(arNode.Position, limits->center) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->fSearchDistance))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= real_7f7fffff))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112d330  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyFlank_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern unsigned CombatPathingSearchPolicyFlank_GetNodeKey(CostPolicy &, const CombatNavmeshSearchNode &);
struct CostPolicy { unsigned char state; };
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchFlank {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  char goalOptions[20];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(NavmeshSearchFlank *search, SearchNode *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost = CombatPathingSearchPolicyFlank_CalculateCost(search->policy, source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          cost += source->cost;
          PathKey key = CombatPathingSearchPolicyFlank_GetNodeKey(search->policy, arNode);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(arNode.position.squaredDistance(search->goal));
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x14112d6e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearch {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x80];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(TunnelSearch *search,
                          SearchNode *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = 0.0f;
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x14112da60  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];
  float fallback;

};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearch {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x80];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant(TunnelSearch *search,
                          SearchNode *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = 0.0f;
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant

// @f4 0x1411303d0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pDistraction;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411303d0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x1411309c0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pDistraction;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyStandard {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411309c0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyDistract,
    CombatPathingSearchPolicyDistract>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyDistract::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141130fb0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pFlankTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141130fb0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x1411315a0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pFlankTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411315a0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyFlank>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyFlank::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x141131b90  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141131b90
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlankDistant,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x141132180  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_65d78d84(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_65d78d84(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141132180
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFlankDistant(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x1411344d0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1245
namespace ns_CombatPathingGoalPolicyDistract_IsGoal {

class CombatNavmeshSearchNode {
public:
    char precedingFields[0x10];
    NiPoint3 position;
};

class CombatPathBuilder {
public:
    char precedingFields[0x48];
    unsigned int flags;
};

class CombatNavmeshSearch {
public:
    char precedingFields[0x118];
    CombatPathBuilder* builder;
};

class CombatFlankingSearchData {
public:
    char precedingFields[0x34];
    NiPoint3 goal;
    char remainingSearchState[0x18];
    unsigned int goalFlags;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal };

protected:
    CombatNavmeshSearch* search;
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node);

private:
    char inheritedGoalLocation[0x20];
    CombatFlankingSearchData* flankingData;
};

// src: PC_PDB_2019 0x1411344d0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyDistract::IsGoal(const CombatNavmeshSearchNode& arNode) {
    const RESULT result = flankingData->goal == arNode.position ? kGoal : kNotGoal;
    if (result == kGoal)
        flankingData->goalFlags = search->builder->flags & 0xf;
    return result;
}
}   // namespace ns_CombatPathingGoalPolicyDistract_IsGoal

// @f4 0x141134620  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
// Ref-counted base of the destination data object: vtable and ref count.
struct CombatObject
{
    void* pVtbl;
    uint64_t uiRefCount;
};

// src: PDB 1.10.155
struct CombatFlankingSearchData : CombatObject
{
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    NiPoint3 StartDirection;
    NiPoint3 ChosenLocation;
    float fStartAngle;
    float fGoalAngle;
    float fCurrentAngle;
    float fStartDistance;
    float fFlankDistance;
    float fRange;
    uint32_t uiDirection;
};

struct BSNavmesh;


struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

struct CombatFlagsT
{
    char Flags;
};

// src: PDB 1.10.155
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT Flags;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

// src: PDB 1.10.155
template <class TNode, class TEdge>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatNavmeshSearchNodeT;

// src: PDB 1.10.155
template <class TNode, class TEdge, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    char pad000[0x110];
    AStarNode<TNode, TEdge>* pLastSearchedNode;
    char pad120[0xa0];
    AStarNode<TNode, TEdge>* pGoalNode;
    char pad1c8[8];

    void BuildPathStart();
};

// src: PDB 1.10.155
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual ~CombatNavmeshSearch();

    CombatNavmeshSearch* pSearch;          // CombatPathingGoalPolicy::pSearch
    BSFastNavmeshTriLocation Goal;         // CombatPathingGoalPolicyLocation::Goal
    CombatFlankingSearchData* pSearchData; // CombatPathingGoalPolicyDistract::spSearchData

protected:
    CombatNavmeshSearchNodeT* AddWaypoint(const CombatNavmeshSearchNodeT* apNode);
};

class CombatPathingGoalPolicyDistract;


// src: PDB 1.10.155
template <class TGoalPolicy, class TSearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
protected:
    virtual bool IsGoalNode(const CombatNavmeshSearchNodeT* apNode);
};

// src: PC_PDB_2019 0x141134620
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,
                          CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>>::
    IsGoalNode(const CombatNavmeshSearchNodeT* apNode)
{
    CombatFlankingSearchData* pData = pSearchData;
    int eMatch = (pData->ChosenLocation.x == apNode->NodeData.Location.x
                  && pData->ChosenLocation.y == apNode->NodeData.Location.y
                  && pData->ChosenLocation.z == apNode->NodeData.Location.z)
                     ? 1
                     : 0;
    char cMatch = (char)eMatch;
    int eResult = cMatch != 0;
    if (eResult == 1)
        pData->uiDirection = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey & 0xF);
    else if (eResult == 5)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == 2)
        pGoalNode = const_cast<CombatNavmeshSearchNodeT*>(apNode);
    return eResult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x1411346c0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct Request
{
    char pad00[0x18];
    float x;
    float y;
    float z;
};

struct CombatFlankingSearchData
{
    char pad00[0x34];
    float ChosenLocation_x;
    float ChosenLocation_y;
    float ChosenLocation_z;
    char pad40[0x58 - 0x40];
    uint32_t uiDirection;
};

struct Info
{
    char pad00[0x48];
    uint32_t flags;
};

struct CombatNavmeshSearch
{
    char pad00[0x118];
    Info* pLastSearchedNode;
};

class Search;
void CombatNavmeshSearch_AddWaypoint(Search* self, Request* request) throw();
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(Search* self) throw();

class Search
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract(Request* request) throw();

    char pad08[0x1c0 - 0x08];
    Request* current;     // 0x1c0
    char pad1c8[0x1d0 - 0x1c8];
    CombatNavmeshSearch* settings;   // 0x1d0
    char pad1d8[0x1f8 - 0x1d8];
    CombatFlankingSearchData* goal;           // 0x1f8
};


static inline int Same(const Request* r, const CombatFlankingSearchData* g)
{
    if (g->ChosenLocation_x == r->x && g->ChosenLocation_y == r->y && g->ChosenLocation_z == r->z)
        return 1;
    return 0;
}
bool Search::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract(Request* apNode) throw()
{
    CombatFlankingSearchData* g = goal;
    uint8_t same = Same(apNode, g);
    int state = same != 0;
    if (state == 1) {
        g->uiDirection = settings->pLastSearchedNode->flags & 0xf;
    } else if (state == 5) {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    } else if (state == 2) {
        current = apNode;
    }
    return state == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141138610  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
// src: reasoned names from the path result and endpoint checks.
enum SearchResult
{
    SearchPending,
    SearchComplete,
    SearchFailed
};


// src: RTTI, with the mesh and triangle fields inferred from the endpoint comparison.
class BSNavmesh;
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* mesh;
    uint16_t triangle;

    bool Matches(void* otherMesh, uint16_t otherTriangle) const
    {
        return mesh == otherMesh && triangle == otherTriangle;
    }
};

// src: reasoned name, one element of the resulting route.
struct CombatRoutePoint
{
    BSFastNavmeshEdgeHandle edge;
    NiPoint3 position;
    uint32_t flags;
    void* link;
};

// src: reasoned names from the two output arrays.
struct CombatRoute : BSTArrayHeapAllocator, BSTArrayBase
{
    CombatRoutePoint& Back() { return static_cast<CombatRoutePoint*>(data)[size - 1]; }
};

struct CombatRouteLinks : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: reasoned names from the endpoint query.
struct CombatEndpointQuery
{
    uint16_t filter;
    uint8_t defaultFlags;
    uint8_t flags;
    NiPoint3 position;
    float radius;
};

struct CombatEndpointQueryInput
{
    CombatEndpointQuery* query;
};

struct CombatEndpointQueryContext {};
struct CombatPathingSearchArea
{
    uint64_t : 64, : 64;
    CombatEndpointQueryContext ShapeArray;
};

// src: reasoned names from the stored goal and fallback position lookup.
struct CombatGoalLocation
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint32_t : 32;
    NiPoint3 position;
};

extern const NiPoint3 NiPoint3_ZERO;

struct CombatGoalSource
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    void* activeGoal;
    CombatGoalLocation* goal;

    bool GetEndpoint(NiPoint3& endpoint);
};

// src: RTTI.
class CombatPathingGoalPolicyFlank;
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT;
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> > FlankTunnelSearch;

// src: reasoned names from the search policy callbacks.
class CombatPathingRequest
{
public:
    virtual void Reserved0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool BeginSearch(FlankTunnelSearch*);
    virtual bool AcceptResult(FlankTunnelSearch*);

    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint16_t : 16;
    uint8_t : 8;
    uint8_t Start_Location_uiClientData;
    uint32_t : 32;
    float Start_Tangent;

    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint16_t : 16;
    uint8_t searchFlags;
    uint32_t : 32;
    float ActorAttributes_fRadius;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    CombatPathingSearchArea* spSearchArea;
};

// src: reasoned name from the endpoint validation distance.
class CombatPathBuilder
{
public:
    virtual void Reserved0();
    virtual void BuildPath();
    virtual void CheckSearchFinished();
    virtual float GetEndpointTolerance();
};

// src: RTTI.
template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual SearchResult UpdatePath();


    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    void* activeSearch;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    CombatPathBuilder* settings;
    CombatPathingRequest* policy;
    CombatRoute route;
    CombatRouteLinks routeLinks;
    uint64_t : 64, : 64, : 64;
    void* fallbackRoute;
    SearchResult result;
    CombatGoalSource goalSource;
    FlankTunnelSearch* nextSearch;
};

void CombatNavmeshSearch_SetupSearch(FlankTunnelSearch*);
bool AStarSearch_Search_CombatNavmeshSearchNode(FlankTunnelSearch*, CombatRoute&, CombatRouteLinks&, bool);
void AStarSearch_GetPathToNode_CombatNavmeshSearchNode(FlankTunnelSearch*, void*, CombatRoute&, CombatRouteLinks&);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(CombatRoute&, CombatRoutePoint*);
bool CombatPathingGoalPolicyFindTargetLocation_GetGoalLocation(CombatGoalSource*, NiPoint3*);
int BSTArray_ForEach_lambda_65d78d84(CombatEndpointQueryContext*, CombatEndpointQueryInput*);
bool CombatPathingRequest_CheckLocationBlocked(CombatPathingRequest*, NiPoint3*, float);

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

// src: reasoned name, uses the stored goal when it has a position.
inline bool CombatGoalSource::GetEndpoint(NiPoint3& endpoint)
{
    if (activeGoal && !(NiPoint3_ZERO == goal->position))
    {
        endpoint = goal->position;
        return true;
    }
    return CombatPathingGoalPolicyFindTargetLocation_GetGoalLocation(this, &endpoint);
}

// src: reasoned name, finishes and validates the flank tunnel search route.
SearchResult FlankTunnelSearch::UpdatePath()
{
    if (result != SearchFailed)
    {
        SearchResult update = SearchFailed;
        CombatNavmeshSearch_SetupSearch(this);
        bool hasSearch = activeSearch != nullptr;
        if (!hasSearch)
            hasSearch = policy->BeginSearch(this);
        if (hasSearch)
        {
            bool collected = AStarSearch_Search_CombatNavmeshSearchNode(this, route, routeLinks, (policy->searchFlags & 1) != 0);
            if (collected)
                update = SearchComplete;
            else
            {
                update = activeSearch == nullptr ? SearchFailed : SearchPending;

                if (update == SearchFailed)
                {
                    if (!fallbackRoute)
                        goto storeResult;
                    AStarSearch_GetPathToNode_CombatNavmeshSearchNode(this, fallbackRoute, route, routeLinks);
                    update = SearchComplete;
                }
            }

            if (update == SearchComplete && route.size)
            {
                if (route.size == 2)
                {
                    const CombatRoutePoint& lastPoint = route.Back();
                    const BSFastNavmeshEdgeHandle lastEdge = { lastPoint.edge.mesh, lastPoint.edge.triangle };
                    const CombatRoutePoint* points = static_cast<const CombatRoutePoint*>(route.data);
                    const BSFastNavmeshEdgeHandle firstEdge = { points->edge.mesh, points->edge.triangle };
                    if (firstEdge.Matches(lastEdge.mesh, lastEdge.triangle) && routeLinks.data)
                        routeLinks.size = 0;
                }

                NiPoint3 goalLocation;
                if (!goalSource.GetEndpoint(goalLocation))
                    goto storeResult;

                if (route.size == 1)
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(route, static_cast<CombatRoutePoint*>(route.data));

                CombatPathingRequest* pathPolicy = policy;
                float tolerance = settings->GetEndpointTolerance();
                CombatPathingSearchArea* queryOwner = pathPolicy->spSearchArea;
                if (queryOwner)
                {
                    CombatEndpointQuery query;
                    query.filter = 0;
                    query.defaultFlags = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
                    query.flags = 0;
                    CombatEndpointQueryInput input = { &query };
                    query.position.x = goalLocation.x;
                    query.position.y = goalLocation.y;
                    query.position.z = goalLocation.z;
                    query.radius = pathPolicy->ActorAttributes_fRadius;
                    if (BSTArray_ForEach_lambda_65d78d84(&queryOwner->ShapeArray, &input) != 1)
                        goto invalidEndpoint;
                }
                if (!CombatPathingRequest_CheckLocationBlocked(pathPolicy, &goalLocation, tolerance))
                {
                    static_cast<CombatRoutePoint*>(route.data)[route.size - 1].position = goalLocation;
                }
                else
                {
                invalidEndpoint:
                    update = SearchFailed;
                }
            }
        }
    storeResult:
        result = update;
    }

    if (result != SearchPending)
    {
        if (!policy->AcceptResult(this))
            result = SearchFailed;
        CombatPathingRequest* nextPolicy = nextSearch->policy;
        nextPolicy->Start_Location_uiClientData &= 0xfc;
        nextPolicy->Start_Tangent = FLT_MAX;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x141138920  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
};
extern NiPoint3 NiPoint3_ZERO;
struct TargetLocData {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
class CombatTargetLocationSearch;
class CombatPathingGoalPolicyFindTargetLocation {
public:
    uint8_t unk00[0x28];
    CombatTargetLocationSearch* pTargetCheck;       // +0x28 (+0x1f8)
    TargetLocData* pTarget;   // +0x30 (+0x200)
    bool GetGoalLocation(NiPoint3& loc);
};

class BSNavmesh;
struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return data[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_65d78d84(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_65d78d84(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_65d78d84(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    DistractHelper* pHelper; // +0x38 (+0x208)
    bool GetGoalLocation(NiPoint3& loc) {
        if (pTargetCheck &&
            !(NiPoint3_ZERO.x == pTarget->Location.x &&
              NiPoint3_ZERO.y == pTarget->Location.y &&
              NiPoint3_ZERO.z == pTarget->Location.z)) {
            loc = pTarget->Location;
            return true;
        }
        return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(loc);
    }
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138920
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x141138f10  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyDistract {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract(void* self);
}

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3& operator+=(const Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct Mesh {
    uint8_t pad00[0x10];
    Vec3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct Item40 {
    Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct Item24 {
    Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<Item40>* arr, uint32_t idx, const Item40* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, Item40* item);
}

struct CombatPathingGoalPolicyDistract {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<Item40> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x9c];
    uint8_t flag;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            Item40* arr = p178->data_ptr();
            Mesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const Vec3* verts = mesh->verts;
            Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(p190, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyDistract

// @f4 0x141139160  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFlank {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank(void* self);
}

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3& operator+=(const Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct Mesh {
    uint8_t pad00[0x10];
    Vec3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct Item40 {
    Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct Item24 {
    Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<Item40>* arr, uint32_t idx, const Item40* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, Item40* item);
}

struct CombatPathingGoalPolicyFlank {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<Item40> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0xa4];
    uint8_t flag;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlank(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            Item40* arr = p178->data_ptr();
            Mesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const Vec3* verts = mesh->verts;
            Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(p190, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFlank

// @f4 0x1411393b0  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFlankDistant {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant(void* self);
}

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3& operator+=(const Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct Mesh {
    uint8_t pad00[0x10];
    Vec3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct Item40 {
    Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct Item24 {
    Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<Item40>* arr, uint32_t idx, const Item40* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, Item40* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<Item40> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x54];
    uint8_t flag;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            Item40* arr = p178->data_ptr();
            Mesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const Vec3* verts = mesh->verts;
            Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(p190, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFlankDistant
