// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <cmath>
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stddef.h>
#include <cstdint>
#include "shared/AStarSearchBase.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/CombatRange.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "BSScrapArray.h"
#include "fields/CombatEnterCoverPathController.h"
#include "fields/CombatPath.h"
#include "types/CombatState.h"
#include "types/CombatAnimation.h"

// @f4 0x141011200  game/ai/combat/CombatCoverUtilities.cpp:2747
namespace ns_CombatCoverActorUtilities_CheckCoverLocation {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
};
struct CombatCoverEdge {
  char hEdgeAndVertices[0x30];
  NiPoint3 Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatFlags {
  unsigned flags;
  bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct CombatCoverLocation {
  char refData[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[0x80 - 16 - sizeof(CombatCoverEdge)];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  unsigned hActor, eActorStance;
  CombatFlags Flags;
  const NiPoint3 &position() const {
    return eActorStance >= 2 && eActorStance <= 5 ? AttackLocation
                                                  : CoverLocation;
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void Release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned a) : value(a) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char targets[0x1c];
  ActorHandle hTarget;
  char cache[0x110];
  Actor *spCachedTarget;
};
struct MovementState {
  struct Methods {
    void *entries[16];
    float (*GetEyeHeight)(MovementState *);
  } *methods;
};
class TESObjectREFR {
public:
  char form[0x20];
  NiRefObject handle;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  MovementState movement;
  char actorState[0x328 - 0x130];
  CombatController *pCombatController;
};
extern bool CombatCoverUtilities_CheckCoverEdge(const CombatCoverEdge &);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &, Actor *&);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern const NiPoint3 &CombatState_GetTargetLocation(const CombatState *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern bool CombatCoverActorUtilities_CheckCoverSafe(const Actor *, const CombatCoverLocation *,
                          const NiPoint3 &);
extern float DEG_90_CombatCoverUtilities;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(const ActorHandle &h, Actor *a)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  Actor *held, *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle.value) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
namespace CombatCoverActorUtilities {
// src: PC_PDB_2019 0x141011200
bool CheckCoverLocation(const Actor *apActor,
                        const CombatCoverLocation *apCoverLocation,
                        const CombatRange &arCoverRange) {
  bool valid = true;
  if (!apCoverLocation->Flags.Test(12) || apCoverLocation->Flags.Test(15) ||
      (apCoverLocation->Flags.Test(9) &&
       !CombatCoverUtilities_CheckCoverEdge(apCoverLocation->CoverEdge)))
    valid = false;
  else {

    CombatController *controller = apActor->pCombatController;
    if (controller && controller->pCombatState->bTargetSuspected) {
      ActorRef sptarget(ActorSource(ActorHandle(controller->hTarget),
                                    controller->spCachedTarget));
      Actor *owned = sptarget.held;
      Actor *target = sptarget.actor;
      if (target) {
        NiPoint3 targetAnticipatedLocation;
        if (apActor->pCombatController->pCombatState->bTargetKnown)
          CombatUtilities_CalculateAnticipatedLocation(target, 0.5f, targetAnticipatedLocation);
        else
          targetAnticipatedLocation =
              CombatState_GetTargetLocation(apActor->pCombatController->pCombatState);
        NiPoint3 delta =
            targetAnticipatedLocation - apCoverLocation->position();
        float distance = delta.dot(delta);
        if (!(distance >= arCoverRange.fMinRange * arCoverRange.fMinRange &&
              distance <= arCoverRange.fMaxRange * arCoverRange.fMaxRange))
          valid = false;
        if (valid && (targetAnticipatedLocation - apCoverLocation->position())
                             .dot(apCoverLocation->CoverEdge.Normal) > 0.0f)
          valid = false;
        if (valid && (!apCoverLocation->Flags.Test(13) ||
                      Actor_IsPointInAimCone(target, apCoverLocation->position(),
                                    DEG_90_CombatCoverUtilities))) {
          float height =
              target->movement.methods->GetEyeHeight(&target->movement);
          if (!CombatCoverActorUtilities_CheckCoverSafe(apActor, apCoverLocation,
                             targetAnticipatedLocation +
                                 NiPoint3(0, 0, height)))
            valid = false;
        }
      }
      if (owned)
        owned->handle.Release();
    }
  }
  return valid;
}
} // namespace CombatCoverActorUtilities
}   // namespace ns_CombatCoverActorUtilities_CheckCoverLocation

// @f4 0x141012220  game/ai/combat/CombatCoverUtilities.cpp:3057
namespace ns_CombatPathingGoalPolicyFindCover_GetHeuristic {
struct CombatCoverSearch
{
    uint8_t unknown000[0x18];
    float SearchData_OptimalRange_fMinRange;
    float SearchData_OptimalRange_fMaxRange;
    uint8_t unknown020[0x2c];
    float SearchData_ThreatLocation_x;
    float SearchData_ThreatLocation_y;
    float SearchData_ThreatLocation_z;
};

struct CombatPathingGoalPolicyFindCover
{
    uint8_t unknown000[0x8];
    CombatCoverSearch* spCoverSearch;
};

struct CombatNavmeshSearchNode
{
    uint8_t unknown000[0x10];
    float Location_x;
    float Location_y;
    float Location_z;
};

float CombatPathingGoalPolicyFindCover_GetHeuristic(const CombatPathingGoalPolicyFindCover* object, const CombatNavmeshSearchNode& arNode)
{
    CombatCoverSearch* shape = object->spCoverSearch;
    float dx = arNode.Location_x - shape->SearchData_ThreatLocation_x;
    float dy = arNode.Location_y - shape->SearchData_ThreatLocation_y;
    float dz = arNode.Location_z - shape->SearchData_ThreatLocation_z;
    float distanceSquared = dx * dx + dy * dy + dz * dz;
    float innerRadius = shape->SearchData_OptimalRange_fMinRange;
    if (distanceSquared < innerRadius * innerRadius)
        return innerRadius - sqrtf(distanceSquared);
    float outerRadius = shape->SearchData_OptimalRange_fMaxRange;
    if (distanceSquared > outerRadius * outerRadius)
        return sqrtf(distanceSquared) - outerRadius;
    return 0.0f;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_GetHeuristic

// @f4 0x141012930  game/ai/combat/CombatCoverUtilities.cpp:3204
typedef int64_t code_t(...);

extern float real_ff7fffff;

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);
uint32_t CombatAnimation_Execute_Actor(int64_t a1, int32_t a2, uint32_t a3);
void CombatCoverActorUtilities_ExitCoverLocation(int64_t);

void CombatEnterCoverPathController_Fail(int64_t self,int64_t apPath)
{
  uint32_t i2;
  uint32_t h10;
  int64_t l3;
  int64_t s18[2];
  float animValue;

  h10 = ((fields::CombatPath *)apPath)->hActor_iBits;
  s18[0] = 0;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint64_t)&h10, (uint64_t)s18);
  l3 = s18[0];
  if (s18[0] != 0) {
    if (real_ff7fffff == ((fields::CombatEnterCoverPathController *)self)->fEnterCoverDistance) {
      CombatCoverActorUtilities_ExitCoverLocation(l3);
    }
    else if (real_ff7fffff == ((fields::CombatEnterCoverPathController *)self)->fCoverSprintDistanceMin) {
      animValue = 0.0f;
      CombatAnimation_Execute_Actor(l3, CombatAnimation::COVER_SPRINT_STOP, *(uint32_t *)&animValue);
    }
    int64_t *sub90 = (int64_t *)(l3 + 0x20);
    i2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i2 - 1U & 0x3ff) != 0) {
      return;
    }
    (**(code_t **)(*sub90 + 8))(sub90);
  }
}

// @f4 0x141015300  bscore/bstarrayalg.h:197
namespace ns_Find_bhkCollisionQueryResultHandle {
extern "C" float fCombatCoverMantleCollisionQueryHeightThreshold_uValue_str;

// src: PDB 1.10.155
struct CoverQueryResult {
    uint64_t handle;  // +0
    float value;      // +8
};

// src: PDB 1.10.155
struct CoverQueryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

unsigned int Find_bhkCollisionQueryResultHandle(const CoverQueryArray* arArray, const float* arValue,
                           unsigned int aiStartIndex, const void* arFunctor)
{
    unsigned int iSize = arArray->size;
    unsigned int result = 0xFFFFFFFFu;
    uint64_t index = aiStartIndex;
    if (aiStartIndex >= iSize)
        goto done;

    float fThreshold = fCombatCoverMantleCollisionQueryHeightThreshold_uValue_str;

    if ((int)(iSize - aiStartIndex) < 4)
        goto scalar;

    uint64_t byteOffset = 16 * index;

unrolled_top:
    if (result != 0xFFFFFFFFu)
        goto done;
    {
        const char* items = (const char*)arArray->data;
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 8)))
            goto u2;
        result = aiStartIndex;
        if (aiStartIndex != 0xFFFFFFFFu)
            goto done;
u2:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 24)))
            goto u3;
        result = aiStartIndex + 1;
        if (result != 0xFFFFFFFFu)
            goto done;
u3:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 40)))
            goto u4;
        result = aiStartIndex + 2;
        if (result != 0xFFFFFFFFu)
            goto done;
u4:
        if (*arValue - fThreshold <= *(const float*)(items + byteOffset + 56))
            result = aiStartIndex + 3;
    }
    index += 4;
    byteOffset += 64;
    aiStartIndex += 4;
    if (aiStartIndex < iSize - 3)
        goto unrolled_top;

scalar:
    if (aiStartIndex >= iSize)
        goto done;
    {
        uint64_t scalarIndex = index;
scalar_top:
        if (result != 0xFFFFFFFFu)
            goto done;
        const CoverQueryResult* items = (const CoverQueryResult*)arArray->data;
        if (*arValue - fThreshold <= items[scalarIndex].value)
            result = aiStartIndex;
        ++aiStartIndex;
        ++scalarIndex;
        if (aiStartIndex < iSize)
            goto scalar_top;
    }

done:
    return result;
}
}   // namespace ns_Find_bhkCollisionQueryResultHandle

// @f4 0x141015490  game/ai/combat/CombatCoverUtilities.cpp:1633
// src: PC_PDB_2019 0x141015490

struct CoverSearchData
{
    uint32_t unk00;
    uint32_t flags;

};

struct CoverEntry
{
    uint8_t grade;
    float weight;
};

struct CoverData
{
    uint32_t mode;
    CoverEntry* table;
    uint8_t unk10[0x1F8];
    uint32_t count;
    uint8_t unk20C[4];
    uint8_t unk210;
    uint8_t unk211;
};

struct GradeFilter
{
    uint8_t minGrade;
    uint8_t maxGrade;
};

struct FloatRange
{
    float min;
    float max;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CoverSearchData* search, int coverType);
extern "C" void BSTArray_Add_CoverSegment(void* output, uint16_t first, uint16_t last,
                   int coverType, uint8_t minGrade, uint8_t maxGrade);

void FindCoverSegments_BetweenFunctor(CoverSearchData* search, CoverData* source,
                   int coverType, uint16_t offset,
                   const GradeFilter* filter,
                   const FloatRange* range, void* output)
{
    if (CombatCoverSearchData_GetCoverHeight(search, coverType) >= 0xff)
        return;

    uint32_t flags = search->flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);

    unsigned int supported = 1u;
    if ((mode & 1) != 0) {
        supported = (unsigned int)(coverType >= 6);
    } else if ((flags & 5) == 0) {
        if (coverType < 3) return;
    }
    if (supported == 0) return;

    if (source->unk210 > filter->maxGrade || source->unk211 < filter->minGrade)
        return;

    float sum = 0.0f;
    uint16_t bestIndex = 0xffff;
    uint8_t minGrade = 0xff;
    uint8_t maxGrade = 0;

    for (; static_cast<uint32_t>(index) < source->count + 1; ++index)
    {
        if (static_cast<uint32_t>(index) < source->count)
        {
            uint32_t indirect = source->mode >> 31;
            CoverEntry* entries = reinterpret_cast<CoverEntry*>(&source->table);
            if (!indirect)
                entries = source->table;

            uint8_t grade = entries[index].grade;
            if (grade != 0 && grade >= filter->minGrade && grade <= filter->maxGrade)
            {
                bestIndex = (bestIndex < index) ? bestIndex : index;
                minGrade = (minGrade < grade) ? minGrade : grade;
                maxGrade = (maxGrade > grade) ? maxGrade : grade;

                CoverEntry* weights = reinterpret_cast<CoverEntry*>(&source->table);
                if (!indirect)
                    weights = source->table;
                sum += weights[index].weight;
                continue;
            }
        }

        if (bestIndex != 0xffff)
        {
            if (range->min <= sum && sum <= range->max)
            {
                BSTArray_Add_CoverSegment(output, offset + bestIndex,
                              offset + static_cast<uint16_t>(index - 1),
                              coverType, minGrade, maxGrade);
            }
            bestIndex = 0xffff;
            minGrade = 0xff;
            maxGrade = 0;
            sum = 0.0f;
        }
    }
}

// @f4 0x14101b510  game/ai/combat/CombatPathBuilder.inl:266
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct TraversalFlags;
struct Coverage
{
    TraversalFlags flag() const;
    unsigned value;
    Coverage(bool v) : value(v) {}
};
struct TraversalFlags
{
    enum
    {
        ParentFlags = 3,
        Covered = 4
    };
    signed char bits;
    TraversalFlags(signed char b) : bits(b) {}
    operator signed char() const { return bits; }
    TraversalFlags operator|(TraversalFlags v) const { return TraversalFlags(bits | v.bits); }
};

inline TraversalFlags Coverage::flag() const
{
    if (!static_cast<unsigned char>(value))
        return 0;
    return TraversalFlags::Covered;
}
struct PathTriangle
{
    struct NavMeshInfo* mesh;
    unsigned short triangle;
    PathTriangle() {}
    PathTriangle& operator=(const PathTriangle& p)
    {
        mesh = p.mesh;
        triangle = p.triangle;
        return *this;
    }
    PathTriangle(const PathTriangle& p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct CombatNavmeshSearchNode
{
    PathTriangle surface;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth;
    signed char flags;
    bool hasTraversalFlag() const { return ((static_cast<unsigned>(flags) >> 2) & 1) != 0; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& p)
        : surface(p.surface), position(p.position), distance(p.distance), edge(p.edge), depth(p.depth),
          flags(p.flags)
    {
    }
};
struct BSFastNavmeshEdgeHandle
{
    PathTriangle surface;
    unsigned edge;
};
struct SearchNode
{
    float cost, heuristic;
    CombatNavmeshSearchNode location;
    BSFastNavmeshEdgeHandle entry;
    unsigned long long key;
    SearchNode* parent;
    SearchNode** previous;
    SearchNode* next;
    SearchNode(const CombatNavmeshSearchNode& value)
        : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0), next(0)
    {
    }
};
struct CombatPathingSearchArea;
extern bool CombatPathingSearchArea_CheckPreferredLocation(const CombatPathingSearchArea*, const NiPoint3&, float);
struct CombatPathingRequest
{
    char parameters[0xc0];
    float ActorAttributes_fRadius;
    char filters[0x94];
    CombatPathingSearchArea* spSearchArea;
    Coverage coverageAt(const NiPoint3& point) const
    {
        if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
            return Coverage(true);
        return Coverage(false);
    }
};
struct InitialCost
{
    float cost, heuristic;
};
struct CombatNavmeshSearch
{
    char searchState[0x118];
    InitialCost* pLastSearchedNode;
};
struct CombatCoverSearch
{
    char policyState[0x18];
    float nearDistance, farDistance;
    char pathState[0x2c];
    NiPoint3 center;
    char coverState[0x60];
    CombatCoverEdgeLocation* entries;
    float rangeError(const NiPoint3& candidatePoint) const
    {
        float cost;
        NiPoint3 diff = candidatePoint - center;
        float d = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
        if (d < nearDistance * nearDistance)
            cost = nearDistance - sqrtf(d);
        else if (d > farDistance * farDistance)
            cost = sqrtf(d) - farDistance;
        else
            cost = 0;
        return cost;
    }
};
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard&, const CombatNavmeshSearchNode&,
                           const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);
struct CombatCostPolicy : CombatPathingSearchPolicyStandard
{
    float fallback;
};
struct FindCoverTunnelSearch
{
    char header[0x10];
    char pool[0x58];
    char openList[0x108];
    CombatPathingRequest* settings;
    char searchData[0x58];
    CombatNavmeshSearch* pathState;
    CombatCoverSearch* goal;
    CombatCostPolicy policy;
};

extern unsigned CombatCoverSearch_CalculateCoverRank(const CombatCoverSearch*, const CombatCoverEdgeLocation&);
extern void* BSTObjectArena_Reserve_CombatNavmeshSearchNode(void*);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void* self, void* apNode);
extern float fCombatPathingPreferredAreaCostMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str, fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
extern const float real_7f7fffff, real_3f800000;

// src: RTTI identifies the FindCover tunnel search specialization.
SearchNode* CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover(FindCoverTunnelSearch* search, SearchNode* arNode, const NiPoint3& arLocation,
                          unsigned short ausUserData)
{
    SearchNode* result = 0;
    TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
    unsigned char level = arNode->location.depth;
    float lengthSoFar = arNode->location.distance;
    Coverage covered = search->settings->coverageAt(arNode->location.position);
    CombatNavmeshSearchNode goalNode(arNode->location);
    goalNode.edge = ausUserData;
    goalNode.depth = level;
    goalNode.flags = covered.flag() | flags;
    goalNode.distance = lengthSoFar;
    goalNode.position = arLocation;
    const NiPoint3 candidatePoint = goalNode.position;
    bool hasTraversal = arNode->location.hasTraversalFlag();
    float scale = hasTraversal ? fCombatPathingPreferredAreaCostMult_uValue_str : real_3f800000;
    float cost = 0;
    switch (goalNode.depth + 1)
    {
    case 1:
        cost = search->pathState->pLastSearchedNode->heuristic;
        break;
    case 2: {
        CombatCoverSearch* goal = search->goal;
        cost = goal->rangeError(candidatePoint);
        if (cost > 0)
        {
            cost *= fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str;
            cost += fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
        }
        const unsigned index = ausUserData;
        CombatCoverEdgeLocation* entries = goal->entries;
        unsigned rank = CombatCoverSearch_CalculateCoverRank(goal, entries[index]);
        cost += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
        break;
    }
    }
    scale *= cost;
    if (scale < real_7f7fffff)
    {
        SearchNode* parent = arNode->parent ? arNode->parent : arNode;
        NiPoint3 delta(candidatePoint - parent->location.position);
        float length = sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
        // Tunnel pricing tests this local edge before the triangle index has been initialized.
        BSFastNavmeshEdgeHandle link;
        const CombatCostPolicy& policy = search->policy;
        float segment;
        if (link.surface.triangle == 0xffff)
        {
            segment = policy.fallback;
        }
        else
        {
            segment = CombatPathingSearchPolicyStandard_CalculateCost(policy, parent->location, goalNode, link, length);
            // Only the pricing call receives the destination by reference.
            level = goalNode.depth;
        }
        if (segment < real_7f7fffff)
        {
            goalNode.distance = parent->location.distance + length;
            goalNode.depth = level + 1;
            float accumulated = parent->cost;
            SearchNode* node = ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
            node->cost = accumulated + segment;
            node->heuristic = scale;
            AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
            node->parent = parent;
            node->entry = arNode->entry;

            result = node;
        }
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14101b890  game/ai/combat/CombatPathBuilder.inl:266
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatNavmeshSearchT::AddGoalNode, and the project's
// verified Follow/Standard instantiation for its shared node and flag operations.

struct TraversalFlags;
struct PreferredLocationResult {
  TraversalFlags flag() const;
  unsigned value;
  PreferredLocationResult(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Preferred = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags PreferredLocationResult::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Preferred;
}
inline float distanceSquared(const NiPoint3& a, const NiPoint3& b) {
  NiPoint3 delta = a - b;
  return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}
struct BSFastNavmeshTriHandle {
  const struct BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriHandle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  BSFastNavmeshTriHandle surface;
  NiPoint3 position;
  unsigned char padding1C[4];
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
template <class Node, class Link> struct AStarNode {
  float cost, heuristic;
  Node location;
  Link entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
struct CombatPathingSearchArea;
struct CombatPathingRequest {
  char parameters[0xc0];
  float radius;
  char filters[0x94];
  CombatPathingSearchArea *searchArea;
};
struct CombatNavmeshSearch {
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode&, const NiPoint3&, unsigned short) = 0;
  unsigned int refCount;
  unsigned int alignment;
  char pool[0x58];
  char openList[0xb0];
  CombatAStarNode* lastSearchedNode;
  char searchState[0x170 - 0x120];
  CombatPathingRequest *settings;
  char goalState[0x1d0 - 0x178];
};

class CombatCoverSearch
{
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation&) const;

    uint8_t pad00[0x18];
    float minimumRange;
    float maximumRange;
    uint8_t pad20[0x2c];
    NiPoint3 rangeOrigin;
    uint8_t pad58[0x60];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> coverLocations;
    const CombatCoverEdgeLocation& getLocation(unsigned short index) const {
      return (static_cast<const CombatCoverEdgeLocation*>(coverLocations.QBuffer()))[static_cast<size_t>(index)];
    }

};

struct CombatPathingGoalPolicyFindCover {
  CombatNavmeshSearch* goalSearch;
  const CombatCoverSearch* coverSearch;
  float GetHeuristic(const CombatNavmeshSearchNode& node) const;
  float GetGoalHeuristic(const CombatNavmeshSearchNode& node) const;
};
template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode& source, const NiPoint3& position, unsigned short edge);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CombatPathingSearchArea *, const NiPoint3 &, float);
inline PreferredLocationResult checkPreferredLocation(const CombatPathingRequest &settings,
                         const NiPoint3 &point) {
  if (settings.searchArea && CombatPathingSearchArea_CheckPreferredLocation(settings.searchArea, point, settings.radius))
    return PreferredLocationResult(true);
  return PreferredLocationResult(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatAStarNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str; // preferred-area cost multiplier
extern float fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str; // range penalty scale
extern float fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str; // range penalty offset
extern float fCombatCoverGoalHeuristicCoverRankMult_uValue_str; // cost per cover rank
extern const float real_7f7fffff; // Maximum path cost (FLT_MAX)
inline float CombatPathingGoalPolicyFindCover::GetHeuristic(const CombatNavmeshSearchNode& node) const {
    const CombatCoverSearch& cover = *coverSearch;
    const float squared = distanceSquared(node.position, cover.rangeOrigin);
    float delta;
    if (squared < cover.minimumRange * cover.minimumRange) { delta = cover.minimumRange; delta -= sqrtf(squared); }
    else if (squared > cover.maximumRange * cover.maximumRange) { delta = sqrtf(squared); delta -= cover.maximumRange; }
    else delta = 0.0f;
    return delta;
}
__forceinline float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& node) const {
  float estimate = 0.0f;
  switch (1 + static_cast<int>(node.depth)) {
  case 2: {
    estimate = GetHeuristic(node);
    if (estimate > 0.0f)
      estimate = estimate * fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str + fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
    const unsigned int rank = coverSearch->CalculateCoverRank(static_cast<const CombatCoverEdgeLocation*>(coverSearch->coverLocations.QBuffer())[node.edge]);
    estimate += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
    break;
  }
  case 1:
    estimate = goalSearch->lastSearchedNode->heuristic;
    break;
  }
  return estimate;
}
// src: RTTI identifies the FindCover goal and Standard search policy.
template <>
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::AddGoalNode(
    CombatAStarNode& arNode, const NiPoint3& arLocation, unsigned short ausUserData) {
  CombatAStarNode *result = 0;
  TraversalFlags flags(arNode.location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.location.depth;
  float lengthSoFar = arNode.location.distance;
  PreferredLocationResult preferred = checkPreferredLocation(*this->settings, arNode.location.position);
  CombatNavmeshSearchNode goalNode(arNode.location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = preferred.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = (arNode.location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f) * GetGoalHeuristic(goalNode);
  if (!(cost >= real_7f7fffff)) {
    CombatAStarNode *parent = arNode.parent ? arNode.parent : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(distanceSquared(candidatePoint, parent->location.position));
    float segment = CombatPathingSearchPolicyStandard_CalculateCost(*this, parent->location, goalNode,
                                  segmentKey, length);
    if (!(segment >= real_7f7fffff)) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      CombatAStarNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) CombatAStarNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->parent = parent;
      node->entry = arNode.entry;
      result = node;
    }
  }
  return result;
}

}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14101bc50  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x14101bc50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode

extern float fCombatPathingAddNodeMaxCost_uValue_str; // largest cost one step may add


struct BSNavmeshInfoMap
{
    virtual void v0();
    virtual uint32_t GetNavmeshIndex() const; // +0x08
};

struct BSFastNavmeshTriHandle
{
    BSNavmeshInfoMap* pNavmesh;
    uint16_t usTriangle; // +0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex; // +0x10

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other)
    {
        pNavmesh = other.pNavmesh;
        usTriangle = other.usTriangle;
        iEdgeIndex = other.iEdgeIndex;
        return *this;
    }

    bool IsValid() const { return usTriangle != 0xffff; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 kPosition; // +0x10
};

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;

    uint32_t GetKey() const
    {
        return (pNavmesh->GetNavmeshIndex() << 16) | usTriangle;
    }
};

struct AStarNode
{
    float fCost;
    float fHeuristic;
    CombatNavmeshSearchNode NodeData;        // +0x08
    BSFastNavmeshEdgeHandle ParentLink;      // +0x30
    uint64_t iKey;                           // +0x48
    AStarNode* pParentAStarNode;             // +0x50
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct CombatPathingSearchPolicyStandard
{
    uint8_t policyData[0x18];
    float fTunnelCost; // +0x18

    float CombatPathingSearchPolicyStandard_CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const; // CalculateCost
};

struct CombatPathingSearchPolicyTunnel : CombatPathingSearchPolicyStandard
{
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance) const
    {
        if (!arLink.IsValid())
            return fTunnelCost;
        return CombatPathingSearchPolicyStandard_CalculateCost(arFrom, arTo, arLink, afDistance);
    }
};

inline float ClampCost(float value, float minimum, float maximum)
{
    if (value > maximum)
        return maximum;
    if (value < minimum)
        return minimum;
    return value;
}

struct CombatCoverSearchArea
{
    uint8_t areaData[0x18];
    float fMinDistance; // +0x18
    float fMaxDistance; // +0x1c
    uint8_t moreAreaData[0x2c];
    NiPoint3 kCenter;   // +0x4c
};

struct CombatNavmeshSearch
{
    void* vtable;
    uint8_t searchData[0x1c8];
    void* goalPolicyData;              // +0x1d0
    CombatCoverSearchArea* pCoverArea; // +0x1d8
    CombatPathingSearchPolicyTunnel searchPolicy; // +0x1e0

    AStarNode* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(uint64_t aiKey, const CombatNavmeshSearchNode& arNode, float afCost,
                             float afHeuristic); // AStarSearch::AddNode
    AStarNode* CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                             AStarNode* apParentNode, float afCostMult);

};

AStarNode* CombatNavmeshSearch::CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(const CombatNavmeshSearchNode& arNode,
                                              const BSFastNavmeshEdgeHandle& arLink, AStarNode* apParentNode,
                                              float afCostMult)
{
    const CombatNavmeshSearchNode& parentData = apParentNode->NodeData;
    const NiPoint3 step = parentData.kPosition - arNode.kPosition;
    float cost = searchPolicy.CalculateCost(parentData, arNode, arLink,
                                            sqrtf(step.x * step.x + step.y * step.y + step.z * step.z));
    if (cost > fCombatPathingAddNodeMaxCost_uValue_str)
        cost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (cost < 0.0f)
        cost = 0.0f;
    cost = cost * afCostMult + apParentNode->fCost;

    const uint32_t key = arNode.GetKey();
    const CombatCoverSearchArea* area = pCoverArea;
    const NiPoint3 offset = arNode.kPosition - area->kCenter;
    const float distanceSquared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    float heuristic;
    const float minDistance = area->fMinDistance;
    if (distanceSquared < minDistance * minDistance)
        heuristic = minDistance - sqrtf(distanceSquared);
    else
    {
        const float maxDistance = area->fMaxDistance;
        if (distanceSquared > maxDistance * maxDistance)
            heuristic = sqrtf(distanceSquared) - maxDistance;
        else
            heuristic = 0.0f;
    }

    AStarNode* node = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(key, arNode, cost, heuristic);
    if (node)
    {
        node->pParentAStarNode = apParentNode;
        node->ParentLink = arLink;
    }
    return node;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101bdf0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();
};

struct CombatNavmeshSearchNode {
    BSNavmesh* pNavMesh;  // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    NiPoint3 position;   // +0x10
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;      // +0x00
    uint16_t usTriangle;  // +0x08
    uint16_t unk0A;
    uint32_t unk0C;
    uint32_t edge;      // +0x10
};

struct SearchNode {
    float cost;                // +0x00
    uint32_t unk04;            // +0x04
    CombatNavmeshSearchNode location;  // +0x08
};

struct OpenNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* edgeNavmesh;      // +0x30
    uint16_t edgeTriangle;  // +0x38
    uint16_t unk3A;
    uint32_t unk3C;
    uint32_t edge;          // +0x40
    uint32_t unk44;
    uint64_t unk48;
    SearchNode* parent;     // +0x50
};

struct SearchGoal {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float innerRadius;  // +0x18
    float outerRadius;  // +0x1c
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    NiPoint3 position;  // +0x4c

    float GetHeuristic(const NiPoint3& point) const
    {
        float gx = point.x - position.x;
        float gy = point.y - position.y;
        float gz = point.z - position.z;
        float distanceSquared = gx * gx + gy * gy + gz * gz;
        if (distanceSquared < innerRadius * innerRadius)
            return innerRadius - sqrtf(distanceSquared);
        if (distanceSquared > outerRadius * outerRadius)
            return sqrtf(distanceSquared) - outerRadius;
        return 0.0f;
    }
};

struct GoalPolicy {
    float CombatPathingSearchPolicyStandard_CalculateCost(const CombatNavmeshSearchNode& from, const CombatNavmeshSearchNode& location, const BSFastNavmeshEdgeHandle& edge, float distance);
};

struct CombatNavmeshSearch {
    SearchGoal* GetGoal() const { return *reinterpret_cast<SearchGoal* const*>(reinterpret_cast<const uint8_t*>(this) + 0x1d8); }
    GoalPolicy& GetPolicy() { return *reinterpret_cast<GoalPolicy*>(reinterpret_cast<uint8_t*>(this) + 0x1e0); }

    OpenNode* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(uint64_t key, const CombatNavmeshSearchNode& location, float cost, float heuristic);
    void CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(const CombatNavmeshSearchNode& location, const BSFastNavmeshEdgeHandle& edge, SearchNode* parent, float weight);
};

extern float fCombatPathingAddNodeMaxCost_uValue_str;

void CombatNavmeshSearch::CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& from = apParentNode->location;
    float dx = from.position.x - arNode.position.x;
    float dy = from.position.y - arNode.position.y;
    float dz = from.position.z - arNode.position.z;
    float stepCost = GetPolicy().CombatPathingSearchPolicyStandard_CalculateCost(from, arNode, arLink, sqrtf(dx * dx + dy * dy + dz * dz));
    if (stepCost > fCombatPathingAddNodeMaxCost_uValue_str)
        stepCost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (stepCost < 0.0f)
        stepCost = 0.0f;
    float cost = stepCost * afCostMult + apParentNode->cost;
    uint32_t key = (arNode.pNavMesh->GetID() << 16) | arNode.usTriangle;
    float heuristic = GetGoal()->GetHeuristic(arNode.position);
    OpenNode* node = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(key, arNode, cost, heuristic);
    if (node) {
        node->parent = apParentNode;
        node->edgeNavmesh = arLink.pNavMesh;
        node->edgeTriangle = arLink.usTriangle;
        node->edge = arLink.edge;
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101bf70  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct BSNavmesh { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { BSNavmesh* q00; uint16_t w08; uint8_t pad0a[6]; NiPoint3 pos; };
struct NavState {
    BSNavmesh* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NiPoint3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
class CombatPathingSearchArea;
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    CombatPathingSearchArea* spSearchArea;
};
struct CombatCoverSearch {
    uint8_t pad00[0x18];
    float SearchData_OptimalRange_fMinRange;
    float SearchData_OptimalRange_fMaxRange;
    uint8_t pad20[0x2c];
    NiPoint3 SearchData_ThreatLocation;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    CombatPathingRequest* p170;
    uint8_t pad178[0x60];
    CombatCoverSearch* goal;

    // src: PC_PDB_2019 0x14101bf70
    void* CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(const BSFastNavmeshTriLocation* src, float arg3);
};

void* NavSearchNode::CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->p170;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->pos), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    BSNavmesh* obj = arStartNode->q00;
    uint16_t w = arStartNode->w08;
    NavState node;
    float x = arStartNode->pos.x; float y = arStartNode->pos.y; float z = arStartNode->pos.z;
    node.f20 = 0.0f; node.w24 = 0;
    node.pos.x = x; node.pos.y = y; node.pos.z = z;
    node.q00 = obj; node.w08 = w;
    node.b27 = fl;
    NavVt* vt = obj->vtbl;
    node.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    CombatCoverSearch* g = this->goal;
    float dx = x - g->SearchData_ThreatLocation.x;
    float rmin = g->SearchData_OptimalRange_fMinRange;
    float dy = y - g->SearchData_ThreatLocation.y;
    float dz = z - g->SearchData_ThreatLocation.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->SearchData_OptimalRange_fMaxRange;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101c0f0  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct BSNavmesh { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { BSNavmesh* q00; uint16_t w08; uint8_t pad0a[6]; NiPoint3 pos; };
struct NavState {
    BSNavmesh* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NiPoint3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
class CombatPathingSearchArea;
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    CombatPathingSearchArea* spSearchArea;
};
struct CombatCoverSearch {
    uint8_t pad00[0x18];
    float SearchData_OptimalRange_fMinRange;
    float SearchData_OptimalRange_fMaxRange;
    uint8_t pad20[0x2c];
    NiPoint3 SearchData_ThreatLocation;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    CombatPathingRequest* p170;
    uint8_t pad178[0x60];
    CombatCoverSearch* goal;

    // src: PC_PDB_2019 0x14101c0f0
    void* CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(const BSFastNavmeshTriLocation* src, float arg3);
};

void* NavSearchNode::CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->p170;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->pos), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    BSNavmesh* obj = arStartNode->q00;
    uint16_t w = arStartNode->w08;
    NavState node;
    float x = arStartNode->pos.x; float y = arStartNode->pos.y; float z = arStartNode->pos.z;
    node.f20 = 0.0f; node.w24 = 0;
    node.pos.x = x; node.pos.y = y; node.pos.z = z;
    node.q00 = obj; node.w08 = w;
    node.b27 = fl;
    NavVt* vt = obj->vtbl;
    node.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    CombatCoverSearch* g = this->goal;
    float dx = x - g->SearchData_ThreatLocation.x;
    float rmin = g->SearchData_OptimalRange_fMinRange;
    float dy = y - g->SearchData_ThreatLocation.y;
    float dz = z - g->SearchData_ThreatLocation.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->SearchData_OptimalRange_fMaxRange;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101c7f0  game/ai/combat/CombatDefs.h:123
struct Data
{
    float unknown000;
    float unknown004;
};

float CombatRange_CalculateDistanceFromRangeSquared(Data* object, float value)
{
    float first = object->unknown000;
    float firstSquared = first * first;
    if (value < firstSquared)
        return first - sqrtf(value);
    float second = object->unknown004;
    float secondSquared = second * second;
    if (value > secondSquared)
        return sqrtf(value) - second;
    return 0.0f;
}

// @f4 0x14101d440  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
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
struct TunnelSearchFindCover {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(TunnelSearchFindCover::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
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
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(TunnelSearchFindCover *search, SearchNode *source,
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
        float cost =
            search->policy.evaluateCost(source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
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
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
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
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101d7d0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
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
struct CostPolicy {};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavmeshSearchFindCoverStandard {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[88];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(NavmeshSearchFindCoverStandard::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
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
// src: RTTI on the calling combat navmesh search.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(NavmeshSearchFindCoverStandard *search,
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
          if (search->frontierState.index.find(key, node)) {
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
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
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
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101e900  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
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
extern int BSTArray_ForEach_lambda_e9b7368c(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e9b7368c(this, visitor) == 1;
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
class CombatCoverSearch;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14101e900
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindCover,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101eef0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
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
extern int BSTArray_ForEach_lambda_e9b7368c(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e9b7368c(this, visitor) == 1;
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
class CombatCoverSearch;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14101eef0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101fbb0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x14101fbb0

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavmesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavmesh(arRhs.pNavmesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavmesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* pUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101fc70  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x14101fc70

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavmesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavmesh(arRhs.pNavmesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavmesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* pUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x1410208d0  game/ai/combat/CombatPathUtilities.h:249
// Reasoned: whether the value at 0x28 has not passed the limit at 0x2c.
struct CombatPathingTweener_QFinished_Object
{
    bool CombatPathingTweener_QFinished() const;

    uint8_t unk00[0x28];
    float   value; // 0x28
    float   limit; // 0x2c
};

bool CombatPathingTweener_QFinished_Object::CombatPathingTweener_QFinished() const
{
    return value <= limit;
}

// @f4 0x141020930  game/ai/combat/CombatCoverUtilities.h:507

struct MovementTracker {
    bool CombatCoverLocation_QHasAttackLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 previous;
    NiPoint3 current;
};

// Returns whether the position changed.
bool MovementTracker::CombatCoverLocation_QHasAttackLocation() const {
    return !(previous == current);
}

// @f4 0x1410219a0  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFindCover {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover(void* self);
}

struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& o) {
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

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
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
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x3c];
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
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const NiPoint3* verts = mesh->verts;
            NiPoint3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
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
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFindCover
