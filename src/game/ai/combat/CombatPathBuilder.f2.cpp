// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "shared/MovementMessage.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingNode.h"

// @f4 0x1411e4540  game/ai/combat/CombatPathBuilder.cpp:472
namespace ns_CombatPathBuilder_FinishPath {
template <class T>
struct BSTArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    T* data() const { return (T*)BSTArrayHeapAllocator::data; }
};
struct BSPathingSolution {
    char pad00[0x90];
    BSTArrayData<BSPathingNode> CurrentPathingNodes;
};
struct CombatPathingRequest {
    char pad00[0x48];
    BSPathingGoal Goal;
    char padGoal[0x120 - 0x48 - sizeof(BSPathingGoal)];
    BSTArrayData<BSPathingStart> OptionalStartArray;
    char padArray[0x144 - 0x120 - sizeof(BSTArrayData<BSPathingStart>)];
    uint32_t Flags;
};
struct CombatPathBuilder {
    void* vtable;
    CombatPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    void FinishPath();
};
extern "C" {
    extern float fDefaultAngleTolerance_uValue_str, DEG_1_CombatPathBuilder, real_38d1b717;
    void CombatPathBuilder_SetupPath(CombatPathingRequest*, BSPathingSolution*);
    BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation*);
    void BSPathingGoal_SetPointToFace(BSPathingGoal*, const NiPoint3*, float);
}

void CombatPathBuilder::FinishPath() {
    BSPathingSolution* sol = this->spSolution;
    unsigned int index = 0;
    if (sol->CurrentPathingNodes.size != 0) {
        CombatPathingRequest* req = this->spRequest;
        if ((req->Goal.Location.uiFlags & 2u) > 0u) {
            BSPathingSolution* sol2 = this->spSolution;
            uint32_t count = sol2->CurrentPathingNodes.size;
            const BSPathingLocation* loc = (count == 0) ? nullptr : &sol2->CurrentPathingNodes.data()[count - 1].Location;
            uint8_t cd = req->Goal.Location.uiClientData;
            BSPathingLocation_operator_assign(&req->Goal.Location, loc);
            req->Goal.Location.uiClientData = cd;
        }
    }

    CombatPathingRequest* request = this->spRequest;
    if (((unsigned char)(request->Flags >> 20) & 1) != 0) {
        BSPathingGoal_SetPointToFace(&request->Goal, &request->Goal.Location.Location, DEG_1_CombatPathBuilder * fDefaultAngleTolerance_uValue_str);
    }

    BSPathingSolution* curSolution = this->spSolution;
    if (curSolution->CurrentPathingNodes.size != 0) {
        CombatPathBuilder_SetupPath(this->spRequest, curSolution);
        CombatPathingRequest* curRequest = this->spRequest;
        if (curRequest->OptionalStartArray.size == 0)
            return;
        BSPathingSolution* s = this->spSolution;
        const float* buffer = s->CurrentPathingNodes.size == 0 ? nullptr : (const float*)s->CurrentPathingNodes.data();
        for (uint32_t i = 0; i < curRequest->OptionalStartArray.size; ++i) {
            BSPathingStart* start = &curRequest->OptionalStartArray.data()[i];
            if (fabsf(start->Location.Location.x - buffer[0]) < real_38d1b717 &&
                fabsf(start->Location.Location.y - buffer[1]) < real_38d1b717) {
                start->Location.uiClientData |= 4;
                break;
            }
        }
    }
}
}   // namespace ns_CombatPathBuilder_FinishPath

// @f4 0x1411e54a0  game/ai/combat/CombatPathBuilder.cpp:1012
namespace ns_CombatPathBuilderStandard_FinishPath {
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};


class BSPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    uint32_t unk44;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unkAE;
    uint8_t unkAF;

    unsigned int GetNodeCount() const { return CurrentPathingNodes.size; }
    BSPathingNode* GetLastNode()
    {
        return CurrentPathingNodes.size == 0
            ? 0
            : &static_cast<BSPathingNode*>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1];
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    NiPoint3 GoalTargetPoint;
    float fGoalTargetAngleTolerance;
    BSPathingLocation GoalLocation;
    float fGoalZDelta;
    float fGoalRadius;
    float fGoalNormalizedSpeed;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float fActorRadius;
    float fActorHeight;
    uint64_t unkC8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    uint32_t hActor_iBits;
    unsigned int Flags;
    float fTargetHeight;
};

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
    virtual float GetGoalRadius() const;
    virtual void BuildPathStep() = 0;

protected:
    virtual void FinishPath();

public:
    float GetGoalHeight() const
    {
        return spSolution->bRequestGoalUnused ? 10.0f : spRequest->fTargetHeight;
    }

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
protected:
    virtual void FinishPath();
};

class CombatUtilities
{
public:
    static float CalculatePathingHeightOffset(
        const NiPoint3& arLocation1,
        const NiPoint3& arLocation2,
        float afLocationHeight1,
        float afLocationHeight2);
};

// src: PC_PDB_2019 0x1411e54a0
void CombatPathBuilderStandard::FinishPath()
{
    CombatPathBuilder::FinishPath();

    if (spSolution->bRequestGoalUnused)
        return;

    if (!spSolution->GetNodeCount())
        return;

    float fHeightOffset = CombatUtilities::CalculatePathingHeightOffset(
        spSolution->GetLastNode()->Location.Location,
        spRequest->GoalLocation.Location,
        spRequest->fActorHeight,
        GetGoalHeight());
    if (fHeightOffset <= 0.0f)
        return;

    float fGoalRadius = spRequest->fGoalRadius;
    float fAdjustedGoalRadius = fHeightOffset <= fGoalRadius
        ? sqrtf(fGoalRadius * fGoalRadius - fHeightOffset * fHeightOffset)
        : 10.0f;
    if (fAdjustedGoalRadius <= 10.0f)
        fAdjustedGoalRadius = 10.0f;
    spSolution->fGoalRadius = fAdjustedGoalRadius;
}
}   // namespace ns_CombatPathBuilderStandard_FinishPath

// @f4 0x1411e66e0  game/ai/combat/CombatPathBuilder.cpp:1383
namespace ns_CombatPathBuilderOpen_ConstructDetailedPath {
struct NiPoint3 {
    float x, y, z;
    float DistanceSquared(const NiPoint3 &p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
class BSNavmeshInfo;
class BSPathingCell;
struct BSPathingLocation {
    NiPoint3 Location;
    BSNavmeshInfo* pNavMesh;
    void *pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class MovementMessage;
struct BSPathingNode {
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
    T *front() { return size ? static_cast<T *>(data) : 0; }
    T *back() {
        if (!size)
            return 0;
        return &(*this)[size - 1];
    }
    unsigned Add(const T &);
};
struct BSVirtualPathingNode {
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};
struct BSPathingSolution {
    unsigned refCount;
    struct {
        unsigned capacity;
        union {
            void *heap;
            BSVirtualPathingNode localNodes[2];
        };
        unsigned count;
    } VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode> CurrentPathingNodes;
    bool CombatPathBuilder_SetupIncompletePath();
};
struct CombatNavmeshSearch {
    virtual ~CombatNavmeshSearch();
    long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct CombatPathingRequest {
    struct Table {
        void *precedingMethods[12];
        void (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
    } *methods;
    unsigned refCount;
    struct {
        BSPathingLocation location;
        float radius;
    } Start;
    BSPathingGoal Goal;
    unsigned long long Restrictions[3];
    struct {
        float distanceLimit, timeLimit;
        unsigned short maxRetries;
        unsigned char flags;
    } SearchParameters;
};
struct CombatRayCastPath {
    CombatPathingRequest *spRequest;
    BSPathingLocation StartLocation, EndLocation;
    unsigned eResult;
    BSTArray<BSPathingNode> PathNodeArray;
};
class CombatPathBuilder {
  public:
    virtual ~CombatPathBuilder();
    CombatPathingRequest *spRequest;
    BSPathingSolution *spSolution;
    BSPathingLocation StartLocation;
    unsigned eState, uiStage;
    CombatNavmeshSearch *spSearch;
    void *NavmeshLock;
    BSTArray<unsigned> BadLinkArray;
    unsigned uiRetryCount;
    bool ConstructPath(const CombatNavmeshSearch *);
    void RetryPathSearch(unsigned);
};
class CombatPathBuilderOpen : public CombatPathBuilder {
    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;

  protected:
    void ConstructDetailedPath();
};
extern float fCombatPathingIncompletePathMinDistance_uValue_str;
extern void BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation *);

// src: PC_PDB_2019 0x1411e66e0
void CombatPathBuilderOpen::ConstructDetailedPath() {
    unsigned badLinks = BadLinkArray.size;
    int count = RayCastPath.PathNodeArray.size;
    if (count) {
        if ((RayCastPath.StartLocation.uiFlags & 2u) <= 0) {
            if ((RayCastPath.EndLocation.uiFlags & 2u) > 0)
                --count;
            for (int i = 0; i < count; ++i)
                spSolution->CurrentPathingNodes.Add(RayCastPath.PathNodeArray[i]);
        } else {
            for (int i = count - 2; i >= 0; --i)
                spSolution->CurrentPathingNodes.Add(RayCastPath.PathNodeArray[i]);
        }
    }
    bool success = ConstructPath(spSearch);
    spRequest->methods->FinishSearch(spRequest, spSearch);
    if (spSearch) {
        CombatNavmeshSearch *search = spSearch;
        spSearch = 0;
        if (search)
            search->DecRef();
    }
    if (success) {
        CombatPathingRequest *request = spRequest;
        if (!(request->Goal.Location.Location.x != Destination.x ||
              request->Goal.Location.Location.y != Destination.y ||
              request->Goal.Location.Location.z != Destination.z)) {
            BSTArray<BSPathingNode> &nodes = spSolution->CurrentPathingNodes;
            BSPathingNode *last = nodes.size ? &nodes[nodes.size - 1] : 0;
            unsigned char clientData = request->Goal.Location.uiClientData;
            BSPathingLocation_operator_assign(&request->Goal.Location, &last->Location);
            request->Goal.Location.uiClientData = clientData;
        }
    } else {
        if (BadLinkArray.size != badLinks &&
            ++uiRetryCount < spRequest->SearchParameters.maxRetries) {
            RetryPathSearch(1);
        } else if (spSolution->CurrentPathingNodes.size &&
                   (spRequest->SearchParameters.flags & 1)) {
            BSPathingNode *last = spSolution->CurrentPathingNodes.back();
            BSPathingNode *first = spSolution->CurrentPathingNodes.front();
            if (first->Location.Location.DistanceSquared(last->Location.Location) >
                    fCombatPathingIncompletePathMinDistance_uValue_str * fCombatPathingIncompletePathMinDistance_uValue_str &&
                spSolution->CombatPathBuilder_SetupIncompletePath()) {
                success = true;
            }
        }
    }
    if (success)
        eState = 4;
    else
        eState = uiStage == 1 ? 2 : 5;
}
}   // namespace ns_CombatPathBuilderOpen_ConstructDetailedPath

// @f4 0x1411e97a0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatNavmeshSearchNode_ArrayEqualFunctor {
struct NiPoint3 {
    float x, y, z;
    bool operator==(const NiPoint3 &other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};
struct PathTriangle {
    const void *navigation;
    unsigned short triangle;
};
struct CombatNavmeshSearchNode {
    PathTriangle surface;
    NiPoint3 Location;
    unsigned char traversalData[12];

    bool operator==(const CombatNavmeshSearchNode &other) const {
        return surface.navigation == other.surface.navigation && surface.triangle == other.surface.triangle &&
               Location == other.Location;
    }
};
static_assert(sizeof(CombatNavmeshSearchNode) == 40, "path location layout");
struct PathLocations : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatNavmeshSearchNode &operator[](unsigned index) const {
        return static_cast<const CombatNavmeshSearchNode *>(data)[index];
    }
};

// src: REASONED from the combat path caller and the location equality test.
unsigned Find_CombatNavmeshSearchNode(const PathLocations &arArray, const CombatNavmeshSearchNode &arValue, unsigned aiStartIndex) {
    unsigned result = unsigned(-1);
    for (unsigned i = aiStartIndex; i < arArray.size && result == unsigned(-1); ++i)
        if (arArray[i] == arValue)
            result = i;
    return result;
}
}   // namespace ns_Find_CombatNavmeshSearchNode_ArrayEqualFunctor
