// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "Actor.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/AStarSearchBase.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x1411ee870  game/ai/combat/CombatPathingRequest.cpp:507
namespace ns_CombatPathingRequestMultiGoal_StartSearch {
// src: PC_PDB_2019 0x1411ee870

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingCell;
class BSPathingLockData;
class BSPathingSolution;
class CombatNavmeshSearch;
class CombatPathBuilder;
class CombatPathingSearchArea;
class IMovementParameters;

template <unsigned int UI_INDEX_BITS, unsigned int UI_GEN_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle {};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int auiSize);
    T* Buffer() { return static_cast<T*>(this->data); }
    const T* Buffer() const { return this->data; }
    T& operator[](unsigned int auiIndex) { return Buffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return Buffer()[auiIndex]; }
};

template <unsigned int UI_LOCAL_BYTES>
class BSTSmallArrayHeapAllocator {
public:
    union ExtendedBuffer {
        void* pHeap;
        unsigned char cLocal[UI_LOCAL_BYTES];
    } ExtendedBuffer;
    unsigned int uiCapacity;
};

template <class T, unsigned int UI_LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * UI_LOCAL_COUNT> > {};



template <class T>
struct CombatFlagsT {
    bool TestFlag(T aeFlag) const { return (Flags & aeFlag) != 0; }
    T Flags;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    static inline void CopyPoint(NiPoint3& arDst, const NiPoint3& arSrc) {
        arDst.x = arSrc.x;
        arDst.y = arSrc.y;
        arDst.z = arSrc.z;
    }

    void SetLocation(const BSFastNavmeshTriLocation& arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        CopyPoint(Location, arOther.Location);
    }

    NiPoint3 Location;
};


struct FindTriangleForLocationFilter {
    virtual bool CheckTriangle() const;
};

struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
    float fMaxDistAbove;
    float fMaxDistBelow;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMaxDistAbove, float afMaxDistBelow);
    unsigned char ucTraversalFlags;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arLocation) const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingSearchAreaRestrictions {
    void* pArea1;
    void* pArea2;
};

class BSPathingRestrictions {
public:
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

class BSPathingSearchParameters {
public:
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};


class MovementActorAvoidanceParameters {
public:
    BSTSmallArray<unsigned int, 1> Actors;
    unsigned int uiFlags;
};

struct MeanderSettingsData {
    int eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void Slot08();
    virtual bool StartSearch(CombatNavmeshSearch* apSearch);

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class CombatPathingRequest : public BSPathingRequest {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;
};

class CombatPathingLocationGoal {
public:
    BSPathingLocation Location;
    float fRadius;
};

class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal {
public:
    float fCost;
};

class CombatPathingGoalPolicy {
public:
    virtual ~CombatPathingGoalPolicy();
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicyLocation {};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class TNode, class TLink>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TLink ParentLink;
    unsigned __int64 iKey;
    AStarNode<TNode, TLink>* pParentAStarNode;
    AStarNode<TNode, TLink>** ppPrevNode;
    AStarNode<TNode, TLink>* pNextNode;
};


template <class T, class TAlloc, unsigned int UI_PAGE_SIZE>
class BSTObjectArena : public TAlloc {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class TNode, class TLink, unsigned int UI_PAGE_SIZE>
class AStarNodeHeap {
public:
    BSTObjectArena<AStarNode<TNode, TLink>, BSTObjectArenaHeapAlloc, UI_PAGE_SIZE> Arena;
};

struct AStarNodeMapStorage {
    void* pRoot;
    void* pArena;
    unsigned int uiCount;
    unsigned int uiReserved;
    void* pExtra;
};

template <class TNode, class TLink>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TLink>* Buckets[20];
};

class BSPrecisionTimer {
public:
    __int64 iStartTime;
    __int64 iTargetTime;
};

template <class TNode, class TLink, unsigned int UI_MAX_LINKS>
class AStarSearch : public AStarSearchBase {
public:
    virtual ~AStarSearch();
    virtual void GetType();
    virtual void CopyTo();
    virtual void AddStartNode(const BSFastNavmeshTriLocation& arLocation, float afCost); // slot 3 (+0x18)

    void ClearSearchData();

    AStarNodeHeap<TNode, TLink, 512> NodeHeap;
    AStarNodeMapStorage AStarNodeMap;
    AStarQueue<TNode, TLink> SearchQueue;
    AStarNode<TNode, TLink>* pBestNodeSoFar;
    AStarNode<TNode, TLink>* pLastSearchedNode;
    AStarNode<TNode, TLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<TNode, TLink>*, UI_MAX_LINKS> ConnectedNodes;
    bool bIsRunningInTasklet;
};

class CombatPathBuilder {
public:
    bool FindCloseLocation(BSPathingLocation& arLocation, float afRadius, const NiPoint3& arStartPos, BSPathingLocation& arOutLocation) const;
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE { STATE_NONE = 0 };

    template <class TPolicy>
    TPolicy* GetGoalPolicy();

    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray;
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
    STATE eState;
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest {
public:
    virtual bool StartSearch(CombatNavmeshSearch* apSearch);

    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> GoalArray;
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> GoalLocationArray;
    unsigned int uiChosenGoal;
};

// src: PC_PDB_2019 0x1411ee870
bool CombatPathingRequestMultiGoal::StartSearch(CombatNavmeshSearch* apSearch) {
    if (!Flags.TestFlag(2)) {
        CombatPathingGoalPolicyMultiGoal* pGoalPolicy = apSearch->GetGoalPolicy<CombatPathingGoalPolicyMultiGoal>();
        pGoalPolicy->Goal = apSearch->pStartAStarNode->NodeData;
        apSearch->ClearSearchData();

        Goal.fGoalRadius = 3.402823466e+38F;
        uiChosenGoal = 0xFFFFFFFF;
        GoalLocationArray.SetSize(GoalArray.size);

        FindTriangleForLocationTraversableFilter filter(apSearch->spRequest.pObject->ActorAttributes.ucTraversalFlags, 0.0f, 64.0f);
        for (unsigned int i = 0; i < GoalArray.size; ++i) {
            BSFastNavmeshTriLocation goalNode;
            if (GoalArray[i].fRadius >= 0.0f) {
                if (GoalArray[i].Location.ResolveNavMeshInfo(filter) &&
                    GoalArray[i].Location.GetFastNavMeshTriLocation(goalNode))
                {
                    apSearch->AddStartNode(goalNode, GoalArray[i].fCost);
                } else {
                    BSPathingLocation closeLocation;
                    if (apSearch->pBuilder->FindCloseLocation(GoalArray[i].Location, GoalArray[i].fRadius, apSearch->spRequest.pObject->Start.Location.Location, closeLocation) &&
                        closeLocation.GetFastNavMeshTriLocation(goalNode))
                    {
                        apSearch->AddStartNode(goalNode, GoalArray[i].fCost);
                    }
                }
            }
            GoalLocationArray[i].SetLocation(goalNode);
        }
    }
    if (apSearch->pStartAStarNode != 0) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatPathingRequestMultiGoal_StartSearch
