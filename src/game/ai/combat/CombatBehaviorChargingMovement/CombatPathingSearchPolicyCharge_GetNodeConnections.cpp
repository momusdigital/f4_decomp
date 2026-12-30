#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "Setting.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPrecisionTimer.h"

// src: PC_PDB_2019 0x140851e60 (function name, parameter and local names, the policy's layout)
// Partial layouts use the PDB bases and fields needed here. Unused bases are folded into their derived types.
// The helper names, short table and arena type names, and locals absent from the PDB are ours.

class BSNavmeshInfo;
class BSPathingCell;

// src: PDB 1.10.155 (bases, destructor, insertion, operator[])
template <class T, class StoragePolicy>
class BSTArray : public StoragePolicy, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (StoragePolicy::QBuffer())
        {
            StoragePolicy::Deallocate();
            size = 0;
        }
    }
    void InsertAt(unsigned int auiIndex, const T& aItem)
    {
        if (BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<StoragePolicy>(this), StoragePolicy::QBuffer(),
                                              StoragePolicy::QAllocSize(), auiIndex, sizeof(T)))
        {
            new (&static_cast<T*>(StoragePolicy::QBuffer())[auiIndex]) T(aItem);
        }
    }
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
    template <class A0, class A1> unsigned int Add(A0 a0, A1 a1);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T0, class T1>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple(const T0& aFirst, const T1& aSecond) : First(aFirst), Second(aSecond) {}
    BSTTuple& operator=(const BSTTuple& arOther)
    {
        if (&arOther != this)
        {
            First = arOther.First;
            Second = arOther.Second;
        }
        return *this;
    }

    T0 First;
    T1 Second;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Accept(const BSNavmeshInfo* apNavmesh, unsigned short ausTriangle) const;

    float fMinZ;   // 0x08
    float fMaxZ;   // 0x0c
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);

    unsigned char ucTraversalFlags;   // 0x10
};

struct BSFastNavmeshTriHandle
{
    const BSNavmeshInfo* pNavMesh;   // 0x00
    unsigned short usTriangle;       // 0x08
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;   // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle() {}
    // Q14: Copy the edge fields individually so Add can construct its argument in place (as in 0x141132c40).
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        iEdgeIndex = arOther.iEdgeIndex;
    }

    int iEdgeIndex;   // 0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    // Q14: Use the same member-wise copy for the returned node passed to Add.
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fDistance = arOther.fDistance;
        usUserData = arOther.usUserData;
        ucGoalIndex = arOther.ucGoalIndex;
        ucFlags = arOther.ucFlags;
    }

    float fDistance;              // 0x20
    unsigned short usUserData;    // 0x24
    unsigned char ucGoalIndex;    // 0x26
    unsigned char ucFlags;        // 0x27
};

template <class NODE, class LINK>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;                  // 0x08
    LINK ParentLink;                // 0x30
    uint64_t iKey;                  // 0x48
    AStarNode* pParentAStarNode;    // 0x50
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSFastNavmeshTriLocation& arLocation);
    BSPathingLocation(const NiPoint3& arPoint, const BSPathingLocation& arNearLocation);
    ~BSPathingLocation();
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};

struct BSPathingSearchAreaRestrictions
{
    NiPoint3 Center;
    float fRadius;
};

class BSPathingRestrictions
{
public:
    NiPointer<class BSPathingAvoidNodeArray> spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};



class CombatPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~CombatPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

template<> class BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }
    CombatPathingRequest* pPtr;
};

class CombatPathBuilder
{
public:
    bool CheckStraightPath(BSPathingLocation& arStart, BSPathingLocation& arEnd, bool abCheckAvoid);
    bool CheckNavmeshPath(BSPathingLocation& arStart, BSPathingLocation& arEnd);
};

class CombatPathingGoalPolicyCharge
{
public:
    class CombatNavmeshSearch* pSearch;
    BSFastNavmeshTriLocation Goal;   // 0x08
};

// src: PC_PDB_2019 AStarSearch and its member layouts. Local names for the arena and tree specializations.
struct SearchNodeArena
{
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct SearchNodeTree
{
    struct Node;
    uint64_t unk00;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};


template <class NODE, class LINK>
struct AStarQueue
{
    float fMaxFitness;
    AStarNode<NODE, LINK>* Buckets[20];
};

template <class NODE, class LINK, int QUEUES>
class AStarSearch : public BSIntrusiveRefCounted
{
public:
    typedef AStarNode<NODE, LINK> Node;
    virtual ~AStarSearch();
    void ClearSearchNodes();

    struct
    {
        SearchNodeArena Arena;
    } NodeHeap;
    SearchNodeTree AStarNodeMap;
    AStarQueue<NODE, LINK> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTArray<Node*, BSTSmallArrayHeapAllocator<QUEUES * sizeof(Node*)> > ConnectedNodes;
    bool bIsRunningInTasklet;
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    // Q14: Use the builder accessor to keep the search and builder loads in separate registers.
    CombatPathBuilder* GetBuilder() const { return pBuilder; }
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation& arLocation);
    template <class T> T* GetGoalPolicy();

    CombatPathBuilder* pBuilder;                                                         // 0x168
    BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
};

class CombatChargingSearchData : public NiRefObject
{
public:
    // Q14: Read the selected side before either flag store.
    void SetTargetSide(bool abSide)
    {
        bIsSideChosen = true;
        bSidePreference = abSide;
    }

    NiPoint3 StartLocation;     // 0x10
    NiPoint3 GoalLocation;      // 0x1c
    NiPoint3 StartDirection;    // 0x28
    NiPoint3 ChosenLocation;    // 0x34
    float fStartAngle;          // 0x40
    float fGoalAngle;           // 0x44
    float fCurrentAngle;        // 0x48
    float fStartDistance;       // 0x4c
    float fChargeDistance;      // 0x50
    float fRange;               // 0x54
    unsigned int uiDirection;
    bool bConsiderDirectPath;   // 0x5c
    bool bIsSideChosen;         // 0x5d
    bool bSidePreference;       // 0x5e
};

struct CombatTargetLocationAngle
{
    float fAngle, fWidth, fStart, fEnd;
};

struct CombatTargetLocationData
{
    unsigned int uiTriangleKey;
    CombatTargetLocationAngle Angle;
    NiPoint3 Location;
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
    bool ReserveGoalLocation(unsigned int auiIndex);

    class CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<unsigned int, BSTArrayHeapAllocator> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;   // 0x30
};

typedef BSTTuple<unsigned char, bool> NodeMapValue;

struct NodeMapEntry
{
    unsigned int uiKey;
    NodeMapValue Value;
    NodeMapEntry* pNext;
};

struct NoOpPreviousValueFunctor
{
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class NodeMapTable
{
public:
    // Q14: stand-in for the hash map's GetAt (hash, find, copy the value)
    bool GetAt(unsigned int auiKey, NodeMapValue& arValue) const;
    // Q14: stand-in for the hash map's lookup without a value (hash, find)
    bool Contains(unsigned int auiKey) const;
    // Q14: Pass the hash separately and keep it across retries. The functor lives through rehashing.
    void SetAt(const unsigned int& arKey, const NodeMapValue& arValue, unsigned int hash);

    // Q14: stand-in for the scatter table lookup (bucket walk to the sentinel)
    const NodeMapEntry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const NodeMapEntry* pFound = 0;
        if (pTable)
        {
            const NodeMapEntry* pEntry = &pTable[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Q14: An unnamed Hash object owns the output of each CRC call.
    struct Hash
    {
        explicit Hash(unsigned int key) { BSCRC32::GenerateCRC(value, key, 0); }
        unsigned int value;
    };
    static unsigned int GetHash(const unsigned int& key) { return Hash(key).value; }

    uint32_t unk00;
    uint32_t uiCapacity;        // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    NodeMapEntry* pSentinel;    // 0x10
    uint64_t unk18;
    NodeMapEntry* pTable;       // 0x20
};

bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(NodeMapTable* apTable, NodeMapEntry* apEntries, unsigned int auiHash, const unsigned int& arKey,
                   const NodeMapValue& arValue, NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BSTTuple_uchar(NodeMapTable* apTable);

class NodeMapType
{
public:
    uint64_t unk00;
    NodeMapTable Table;   // 0x08
    bool GetAt(const unsigned int& key, NodeMapValue& out) const { return Table.GetAt(key, out); }
    bool Contains(const unsigned int& key) const { return Table.Contains(key); }
    void SetAt(unsigned int hash, const unsigned int& key, const NodeMapValue& value) { Table.SetAt(key, value, hash); }
};

inline bool NodeMapTable::GetAt(unsigned int auiKey, NodeMapValue& arValue) const
{
    const unsigned int uiHash = GetHash(auiKey);
    const NodeMapEntry* pEntry = Find(auiKey, uiHash);
    const bool bFound = pEntry != 0;
    if (bFound)
        arValue = pEntry->Value;
    return bFound;
}

inline bool NodeMapTable::Contains(unsigned int auiKey) const
{
    const unsigned int uiHash = GetHash(auiKey);
    return Find(auiKey, uiHash) != 0;
}

inline void NodeMapTable::SetAt(const unsigned int& arKey, const NodeMapValue& arValue, unsigned int hash)
{
    NoOpPreviousValueFunctor noPreviousValue;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(this, pTable, hash, arKey, arValue, noPreviousValue))
        BSTScatterTableBase_Rehash_BSTTuple_uchar(this);
}

class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;   // 0x00
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;   // 0x10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
                            BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x18
    NiPointer<CombatChargingSearchData> spSearchData;               // 0x20
    NodeMapType NodeMap;                                            // 0x28
};

class CombatUtilities
{
public:
    static bool CheckPathingLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arResult);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
    static void RotateVector(const NiPoint3& arVector, float afAngle, NiPoint3& arResult, unsigned int auiAxis);
};

float GetAngleDelta(float afFrom, float afTo);

extern SettingT<GameSettingCollection> fCombatChargingLocationGridSize;
extern SettingT<GameSettingCollection> fCombatChargingStepDistanceMult;
extern SettingT<GameSettingCollection> fCombatChargingStepDistanceMin;
extern SettingT<GameSettingCollection> fCombatChargingStepDistanceMax;
extern SettingT<GameSettingCollection> fCombatChargingDirectionGoalAngleOffset;
extern SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread;
extern SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult;
extern SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin;
extern SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax;
extern SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal;
extern SettingT<GameSettingCollection> fCombatChargingDirectionDistanceMult;
extern SettingT<GameSettingCollection> fCombatChargingDirectionRotateAngleOffset;
extern SettingT<GameSettingCollection> fCombatChargingRotateAngle;
extern SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle;
extern SettingT<GameSettingCollection> iCombatChargingAngleOffsetCount;
extern SettingT<GameSettingCollection> iCombatChargingAngleOffsetGoalCount;
extern SettingT<GameSettingCollection> fCombatChargingAngleOffset;
extern SettingT<GameSettingCollection> fCombatChargingAngleOffsetMax;

extern const float DEG_1_CombatBehaviorChargingMovement;   // DEG_1
extern const float DEG_360_CombatBehaviorChargingMovement;   // DEG_360
extern const float DEG_180_CombatBehaviorChargingMovement;   // DEG_180
extern const float TWOPI_CombatBehaviorChargingMovement;   // TWOPI
extern const __m128 DirectX_g_XMInfinity;

typedef BSTTuple<float, BSTTuple<unsigned int, bool> > LocationIndexDistance;

// Q14: AlignedPoint3A supplies the 16-byte alignment and full-width loads, stores and copies missing from NiPoint3A.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& end, const NiPoint3& start)
    {
        x = end.x - start.x;
        y = end.y - start.y;
        z = end.z - start.z;
    }
    AlignedPoint3A(const AlignedPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    const AlignedPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const AlignedPoint3A& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3A operator-(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
    // Q14: In the candidate loop use the explicit shuffle reduction and mask the quotient before applying the infinity mask.
    static __m128 NormalizeXM(const __m128& aXM)
    {
        __m128 vLengthSq = _mm_mul_ps(aXM, aXM);
        __m128 vShuffle = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
        vLengthSq = _mm_add_ss(vLengthSq, vShuffle);
        vShuffle = _mm_shuffle_ps(vShuffle, vShuffle, 0x55);
        vLengthSq = _mm_add_ss(vLengthSq, vShuffle);
        __m128 vLength = _mm_sqrt_ps(_mm_shuffle_ps(vLengthSq, vLengthSq, 0));
        __m128 vResult = _mm_div_ps(aXM, vLength);
        __m128 vNotZero = _mm_cmpneq_ps(_mm_setzero_ps(), vLength);
        vLength = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        vNotZero = _mm_and_ps(vNotZero, vResult);
        vNotZero = _mm_and_ps(vNotZero, vLength);
        return vNotZero;
    }

    void Unitize() { *this = NormalizeXM(*this); }
};

// Q14: Load infinity into a register for the two direction normalizations. Keep the dot and mask operations inline.
static inline void UnitizeLoadedA(AlignedPoint3A& arPoint)
{
    const __m128 infinity = _mm_load_ps(reinterpret_cast<const float*>(&DirectX_g_XMInfinity));
    __m128 vector = arPoint;
    const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
    vector = DirectX::XMVectorDivide(vector, length);
    vector = DirectX::XMVectorAndInt(vector, DirectX::XMVectorNotEqual(length, DirectX::XMVectorZero()));
    vector = DirectX::XMVectorAndInt(vector, DirectX::XMVectorNotEqual(infinity, length));
    arPoint = vector;
}

// Q14: Use the vector length operation and clear infinite results before extracting the low lane.
static inline float LengthA(const AlignedPoint3A& arPoint)
{
    const __m128 infinity = _mm_load_ps(reinterpret_cast<const float*>(&DirectX_g_XMInfinity));
    const __m128 length = DirectX::XMVector3Length(arPoint);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(infinity, length), length));
}

// Q14: helper of ours for the dot product of two aligned points
static inline float DotA(const AlignedPoint3A& arA, const AlignedPoint3A& arB)
{
    return _mm_cvtss_f32(DirectX::XMVector3Dot(arA, arB));
}

// Q14: helper of ours for the grid key of a location (cell columns and rows, direction in the low bits)
static inline unsigned int MakeLocationKey(const NiPoint3& arLocation, unsigned int auiDirection)
{
    const float fInverseGridSize = 1.0f / fCombatChargingLocationGridSize.Float();
    return ((static_cast<int>(fInverseGridSize * arLocation.x) & 0x3FFF) << 18) |
           ((static_cast<int>(fInverseGridSize * arLocation.y) & 0x3FFF) << 4) | (auiDirection & 0xF);
}

// Q14: Inline the steering blend so its inputs stay live across RotateVector.
static __forceinline __m128 SteeringDirection(const AlignedPoint3A& originalVector, bool clockwise,
                                             const CombatChargingSearchData* searchData, float directionScale,
                                             float rangeFraction, float angleTravelled, float goalAngle)
{
    const AlignedPoint3A newLocation(clockwise ? -NiPoint3::UNIT_Z : NiPoint3::UNIT_Z);
    const AlignedPoint3A rotatedDir(DirectX::XMVector3Cross(originalVector, newLocation));
    const float rotateAngle =
        fCombatChargingDirectionRotateAngleOffset.Float() * directionScale + fCombatChargingRotateAngle.Float();
    AlignedPoint3A rotatedDirection;
    BSUtilities::RotateVector(searchData->StartDirection,
                              (clockwise ? DEG_1_CombatBehaviorChargingMovement : -DEG_1_CombatBehaviorChargingMovement) * rotateAngle,
                              rotatedDirection, 2);

    const float transverseWeight = (angleTravelled / goalAngle) * (rangeFraction < 1.0f ? rangeFraction : 1.0f);
    if (rangeFraction > 1.0f)
    {
        rangeFraction = rangeFraction * rangeFraction - 1.0f;
        if (rangeFraction >= 1.0f)
            rangeFraction = 1.0f;
    }
    else
    {
        rangeFraction = 0.0f;
    }

    // Q14: Materialize the radial term as a point and use direct packed multiplies for all three weights.
    const AlignedPoint3A radialSteering = _mm_mul_ps(originalVector, _mm_set1_ps(rangeFraction));
    const __m128 transverseSteering = _mm_mul_ps(rotatedDir, _mm_set1_ps(transverseWeight));
    const __m128 baseSteering = _mm_mul_ps(rotatedDirection, _mm_set1_ps(1.0f - transverseWeight));
    return _mm_sub_ps(_mm_add_ps(baseSteering, transverseSteering), radialSteering);
}

// Q14: Scale the aligned direction once and add the three lanes separately to the node position.
static inline void StepLocation(AlignedPoint3A& newLocation, const NiPoint3& start,
                                const AlignedPoint3A& rotatedDir, float stepDistance)
{
    const __m128 step = DirectX::XMVectorScale(rotatedDir, stepDistance);
    newLocation.x = DirectX::XMVectorGetX(step) + start.x;
    newLocation.y = DirectX::XMVectorGetY(step) + start.y;
    newLocation.z = DirectX::XMVectorGetZ(step) + start.z;
}

// Q14: Load the turn limit after folding the angle and apply the sign inside the helper.
static inline void LimitTurn(AlignedPoint3A& dir, float tangent, float delta, float turnSign)
{
    const float maxTurn = fCombatChargingMaxTurnAngle.Float() * DEG_1_CombatBehaviorChargingMovement;
    if (fabsf(delta) > maxTurn)
    {
        const float heading = maxTurn * turnSign + tangent;
        // Q14: temporary of ours for the clamped heading (sine and cosine are stored as a point, then copied)
        NiPoint3 heading2D;
        heading2D.x = sinf(heading);
        heading2D.y = cosf(heading);
        heading2D.z = 0.0f;
        dir = heading2D;
    }
}

// src: PC_PDB_2019 0x140851e60
bool CombatPathingSearchPolicyCharge::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    const CombatNavmeshSearchNode& node = apNode->NodeData;
    float stepDistance = fCombatChargingStepDistanceMult.Float() * spSearchData->fChargeDistance;
    // Q14: the aligned goal is built from the request first and the plain copy taken from it (the original stores each
    // loaded component to both before the clamp)
    const AlignedPoint3A goalVec(pSearch->spRequest->Goal.Location.Location);
    const NiPoint3 goalLocation = goalVec;
    if (stepDistance > fCombatChargingStepDistanceMax.Float())
        stepDistance = fCombatChargingStepDistanceMax.Float();
    else if (stepDistance < fCombatChargingStepDistanceMin.Float())
        stepDistance = fCombatChargingStepDistanceMin.Float();
    const unsigned int direction = static_cast<unsigned int>(apNode->iKey) & 0xF;
    const bool clockwise = (direction & 1) > 0;
    const unsigned int directionIndex = direction >> 1;
    const int directionSign = (directionIndex & 1) ? -1 : 1;
    const int directionOffset = (static_cast<int>(directionIndex + 1) / 2) * directionSign;
    const float directionScale = static_cast<float>(directionOffset);
    const float goalAngle =
        (fCombatChargingDirectionGoalAngleOffset.Float() * directionScale + spSearchData->fGoalAngle) * DEG_1_CombatBehaviorChargingMovement;
    const bool atStart = apNode->pParentAStarNode == 0;
    unsigned int connectionCount = 1;

    float spread = fCombatChargingSideswipePosAngleSpread.Float();
    if (spread > 90.0f)
        spread = 90.0f;
    else if (spread < 0.0f)
        spread = 0.0f;
    const float cosSpread = cosf((90.0f - spread) * DEG_1_CombatBehaviorChargingMovement);

    const bool considerDirectPath = spSearchData->bConsiderDirectPath;
    // Q14: Construct the current displacement component by component and use point subtraction for the original.
    AlignedPoint3A currentVector(node.Location, goalLocation);
    AlignedPoint3A originalVector(node.Location - spSearchData->GoalLocation);
    const float currentDistanceSq = DotA(currentVector, currentVector);

    float angle;
    if (originalVector.x == 0.0f && originalVector.y == 0.0f)
        angle = spSearchData->fStartAngle;
    else
        angle = originalVector.GetZAngleFromVector();
    float relativeAngle;
    if (clockwise)
        relativeAngle = spSearchData->fStartAngle - angle;
    else
        relativeAngle = angle - spSearchData->fStartAngle;
    const float currentAngle = spSearchData->fCurrentAngle;
    float angleTravelled = fmodf(relativeAngle, DEG_360_CombatBehaviorChargingMovement);
    if (angleTravelled < 0.0f)
        angleTravelled += DEG_360_CombatBehaviorChargingMovement;
    if (!(angleTravelled > currentAngle))
        angleTravelled = currentAngle;

    float tangent;
    if (apNode->pParentAStarNode)
    {
        const NiPoint3 dir = node.Location - apNode->pParentAStarNode->NodeData.Location;
        tangent = dir.GetZAngleFromVector();
    }
    else
    {
        tangent = pSearch->spRequest->Start.Tangent;
    }

    NodeMapValue nodeData;
    bool reached = NodeMap.GetAt(MakeLocationKey(node.Location, direction), nodeData) ? nodeData.Second : false;
    if (angleTravelled > goalAngle)
        reached = true;

    const float scaledDistance = fCombatChargingGoalCheckDistanceMult.Float() * spSearchData->fChargeDistance;
    float goalCheckDistance;
    if (scaledDistance > fCombatChargingGoalCheckDistanceMax.Float())
        goalCheckDistance = fCombatChargingGoalCheckDistanceMax.Float();
    else if (scaledDistance < fCombatChargingGoalCheckDistanceMin.Float())
        goalCheckDistance = fCombatChargingGoalCheckDistanceMin.Float();
    else
        goalCheckDistance = scaledDistance;

    if (reached && currentDistanceSq < goalCheckDistance * goalCheckDistance)
    {
        // Q14: local of ours for the in-range-or-facing test (the in-range part is kept as a bool before the angle test)
        bool approachable = spSearchData->fRange * spSearchData->fRange > currentDistanceSq;
        if (!approachable &&
            fabsf(GetAngleDelta(tangent, currentVector.GetZAngleFromVector() + DEG_180_CombatBehaviorChargingMovement)) <
                fCombatChargingMaxTurnAngleGoal.Float() * DEG_1_CombatBehaviorChargingMovement)
            approachable = true;
        if (approachable)
        {
            if (spTargetLocationSearch && spTargetLocationSearch->GoalLocationArray.GetSize())
            {
                BSPathingLocation currentPathingLocation(node);
                // Q14: Read the count first and expand the sized construction here to keep InitialReserve inline.
                const unsigned int goalCount = spTargetLocationSearch->GoalLocationArray.GetSize();
                BSScrapArray<LocationIndexDistance> LocationIndexDistanceArray;
                LocationIndexDistanceArray.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&LocationIndexDistanceArray),
                                                          goalCount, sizeof(LocationIndexDistance));
                for (unsigned int i = 0; i < spTargetLocationSearch->GoalLocationArray.GetSize(); ++i)
                {
                    // Q14: Widen the index before fetching the base pointer once for both components.
                    const size_t candidateIndex = i;
                    const CombatTargetLocationData* goalLocations = &spTargetLocationSearch->GoalLocationArray[0];
                    // Q14: Write the planar components individually and subtract the previous point at full width.
                    AlignedPoint3A targetToCandidatePoint;
                    targetToCandidatePoint.x = goalLocations[candidateIndex].Location.x - goalLocation.x;
                    targetToCandidatePoint.y = goalLocations[candidateIndex].Location.y - goalLocation.y;
                    targetToCandidatePoint.z = 0.0f;
                    AlignedPoint3A previousPathPointToTarget = goalVec - AlignedPoint3A(node.Location);
                    previousPathPointToTarget.z = 0.0f;
                    AlignedPoint3A tangentToCandidatePoint;
                    tangentToCandidatePoint.x = targetToCandidatePoint.y;
                    tangentToCandidatePoint.y = -targetToCandidatePoint.x;
                    tangentToCandidatePoint.z = 0.0f;
                    targetToCandidatePoint.Unitize();
                    previousPathPointToTarget.Unitize();
                    tangentToCandidatePoint.Unitize();
                    const float candidateDot = fabsf(DotA(targetToCandidatePoint, previousPathPointToTarget));
                    const float tangentDot = DotA(tangentToCandidatePoint, previousPathPointToTarget);

                    if (!considerDirectPath)
                    {
                        if (candidateDot >= cosSpread)
                            continue;
                        if (spSearchData->bIsSideChosen && (tangentDot > 0.0f) != spSearchData->bSidePreference)
                            continue;
                    }

                    const bool tangentPositive = tangentDot > 0.0f;
                    int index = -1;
                    if (LocationIndexDistanceArray.GetSize() == 0)
                    {
                        index = 0;
                    }
                    else
                    {
                        int low = 0;
                        int high = static_cast<int>(LocationIndexDistanceArray.GetSize()) - 1;
                        while (low <= high && index == -1)
                        {
                            const int middle = low + ((high - low) >> 1);
                            const float middleDot = LocationIndexDistanceArray[middle].First;
                            if (candidateDot <= middleDot)
                            {
                                if (middleDot > candidateDot)
                                    high = middle - 1;
                                else
                                    index = middle;
                            }
                            else
                            {
                                low = middle + 1;
                            }
                        }
                        if (index == -1)
                            index = low;
                    }
                    if (index != -1)
                        LocationIndexDistanceArray.InsertAt(
                            index, LocationIndexDistance(candidateDot, BSTTuple<unsigned int, bool>(i, tangentPositive)));
                }

                for (unsigned int i = 0; i < LocationIndexDistanceArray.GetSize(); ++i)
                {
                    const unsigned int goalIndex = LocationIndexDistanceArray[i].Second.First;
                    BSPathingLocation newPathingLocation(spTargetLocationSearch->GoalLocationArray[goalIndex].Location,
                                                         currentPathingLocation);
                    FindTriangleForLocationTraversableFilter filter(pSearch->spRequest->ActorAttributes.ucTraversalFlags, 0.0f,
                                                                    64.0f);
                    if (newPathingLocation.ResolveNavMeshInfo(filter) && newPathingLocation.HasNavMeshData() &&
                        pSearch->GetBuilder()->CheckStraightPath(currentPathingLocation, newPathingLocation, false) &&
                        spTargetLocationSearch->ReserveGoalLocation(goalIndex))
                    {
                        if (considerDirectPath)
                        {
                            AlignedPoint3A dir;
                            dir.x = currentPathingLocation.Location.x - goalLocation.x;
                            dir.y = currentPathingLocation.Location.y - goalLocation.y;
                            dir.z = currentPathingLocation.Location.z - goalLocation.z;
                            if (dir.x != 0.0f || dir.y != 0.0f)
                            {
                                // Q14: Cache the array base before the heading call and index it afterward.
                                const CombatTargetLocationData* goalLocations = &spTargetLocationSearch->GoalLocationArray[0];
                                const float heading = dir.GetUnclampedZAngleFromVector();
                                if (fabsf(GetAngleDelta(goalLocations[goalIndex].Angle.fAngle, heading)) <
                                    goalLocations[goalIndex].Angle.fWidth * 0.5f)
                                {
                                    UnitizeLoadedA(dir);
                                    // Q14: Compute the chosen point in parallel and store only its three position components.
                                    const AlignedPoint3A chosenLocation(
                                        _mm_add_ps(_mm_mul_ps(_mm_set1_ps(spSearchData->fRange), dir), goalVec));
                                    NiPoint3& chosenGoalLocation = spSearchData->ChosenLocation;
                                    chosenGoalLocation.x = chosenLocation.x;
                                    chosenGoalLocation.y = chosenLocation.y;
                                    chosenGoalLocation.z = chosenLocation.z;
                                }
                            }
                        }
                        spSearchData->SetTargetSide(LocationIndexDistanceArray[i].Second.Second);
                        arConnectionArray.Add(pSearch->CreateSearchNode(newPathingLocation), BSFastNavmeshEdgeHandle());
                        pSearch->ClearSearchNodes();
                        break;
                    }
                }
            }
            else if (considerDirectPath)
            {
                BSPathingLocation currentPathingLocation(node);
                BSPathingLocation goalPathingLocation(pSearch->GetGoalPolicy<CombatPathingGoalPolicyCharge>()->Goal);
                FindTriangleForLocationTraversableFilter filter(pSearch->spRequest->ActorAttributes.ucTraversalFlags, 0.0f, 64.0f);
                if (goalPathingLocation.ResolveNavMeshInfo(filter) &&
                    pSearch->GetBuilder()->CheckNavmeshPath(currentPathingLocation, goalPathingLocation))
                {
                    arConnectionArray.Add(pSearch->CreateSearchNode(goalPathingLocation), BSFastNavmeshEdgeHandle());
                    pSearch->ClearSearchNodes();
                }
            }
        }
    }

    if (arConnectionArray.GetSize() == 0 && (currentVector.x != 0.0f || currentVector.y != 0.0f))
    {
        if (apNode != pSearch->pStartAStarNode && reached && currentDistanceSq < stepDistance * stepDistance)
            stepDistance = sqrtf(currentDistanceSq);

        // Q14: locals of ours for the search data and its two distances (both are read before the reached test)
        const CombatChargingSearchData* searchData = spSearchData;
        const float chargeDistance = searchData->fChargeDistance;
        const float range = searchData->fRange;
        AlignedPoint3A dir(DirectX::XMVectorNegate(currentVector));
        if (!reached)
        {
            const float distanceBeyondRange = LengthA(originalVector) - spSearchData->fRange;
            float rangeFraction = distanceBeyondRange /
                                  ((fCombatChargingDirectionDistanceMult.Float() * directionScale + 1.0f) *
                                   (chargeDistance - range));
            if (!(rangeFraction > 0.0f))
                rangeFraction = 0.0f;

            dir = SteeringDirection(originalVector, clockwise, searchData, directionScale,
                                     rangeFraction, angleTravelled, goalAngle);
        }
        UnitizeLoadedA(dir);

        if (tangent < 3.402823466e+38f)
        {
            float delta = dir.GetZAngleFromVector() - tangent;
            float turnSign = 0.0f;
            if (delta != 0.0f)
            {
                turnSign = 1.0f;
                if (delta < 0.0f)
                {
                    if (delta > -3.14159265f)
                    {
                        delta = -delta;
                        turnSign = -1.0f;
                    }
                    else
                    {
                        delta += TWOPI_CombatBehaviorChargingMovement;
                    }
                }
                else if (delta > 3.14159265f)
                {
                    delta = TWOPI_CombatBehaviorChargingMovement - delta;
                    turnSign = -1.0f;
                }
            }
            LimitTurn(dir, tangent, delta, turnSign);
        }

        if (!atStart)
            connectionCount = (reached ? iCombatChargingAngleOffsetGoalCount.uValue.u
                                       : iCombatChargingAngleOffsetCount.uValue.u) + 1;
        for (unsigned int index = 0; index < connectionCount; ++index)
        {
            AlignedPoint3A rotatedDir = dir;
            if (index != 0)
            {
                const float sign = (index & 1) ? -1.0f : 1.0f;
                float offset = static_cast<float>((index + 1) >> 1) * fCombatChargingAngleOffset.Float() * sign;
                const float maximumOffset = fCombatChargingAngleOffsetMax.Float();
                const float minimumOffset = -maximumOffset;
                if (offset > maximumOffset)
                    offset = maximumOffset;
                else if (offset < minimumOffset)
                    offset = minimumOffset;
                BSUtilities::RotateVector(rotatedDir, offset * (clockwise ? -DEG_1_CombatBehaviorChargingMovement : DEG_1_CombatBehaviorChargingMovement), 2);
            }

            AlignedPoint3A newLocation;
            StepLocation(newLocation, node.Location, rotatedDir, stepDistance);
            // Q14: Keep the cell key for hashing and an addressable copy for insertion. Pass the hash first to SetAt.
            const unsigned int cellKey = MakeLocationKey(newLocation, direction);
            const unsigned int uinewKey = cellKey;
            if (!NodeMap.Contains(cellKey))
            {
                BSPathingLocation currentPathingLocation(node);
                BSPathingLocation newPathingLocation;
                if (CombatUtilities::CheckPathingLineOfSight(currentPathingLocation, newLocation, newPathingLocation) &&
                    pSearch->GetBuilder()->CheckStraightPath(currentPathingLocation, newPathingLocation, false))
                {
                    arConnectionArray.Add(pSearch->CreateSearchNode(newPathingLocation), BSFastNavmeshEdgeHandle());
                    NodeMap.SetAt(NodeMapTable::GetHash(cellKey), uinewKey,
                                  NodeMapValue(static_cast<unsigned char>(index), reached));
                }
            }
        }
    }
    return true;
}
