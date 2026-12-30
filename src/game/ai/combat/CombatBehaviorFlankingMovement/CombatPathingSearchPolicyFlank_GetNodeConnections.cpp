#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "BSTSmallArrayHeapAllocator_4.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "Setting.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/AStarSearchBase.h"

// src: PC_PDB_2019 0x14111afa0 (function name, parameter and local names, the policy's layout)
// Reduced type views use the fields through the last member read here.
// Our names include AlignedPoint3A, the node map views, GridHash, the math helpers,
// and the scalar temporaries and lookup value absent from the symbol record.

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
    // Q14: Index through the storage policy buffer accessor.
    T* GetBuffer() { return static_cast<T*>(this->QBuffer()); }
    T& operator[](unsigned int uiIndex) { return GetBuffer()[uiIndex]; }
    template <class A0, class A1> unsigned int Add(A0 a0, A1 a1);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

template <class T0, class T1>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple(const T0& aFirst, const T1& aSecond) : First(aFirst), Second(aSecond) {}
    BSTTuple& operator=(const BSTTuple& arOther)
    {
        // Q14: Compare the source address first.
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
    // Q14: Copy members as in 0x141132c40 so Add builds its argument in place.
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        iEdgeIndex = arOther.iEdgeIndex;
    }

    int iEdgeIndex;   // 0x10
};

template <class Storage> class CombatFlagsT
{
public:
    Storage Flags;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    // Q14: Copy members as in 0x141132c40 so Add builds its argument in place.
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fDistance = arOther.fDistance;
        usUserData = arOther.usUserData;
        ucGoalIndex = arOther.ucGoalIndex;
        Flags = arOther.Flags;
    }

    float fDistance;              // 0x20
    unsigned short usUserData;    // 0x24
    unsigned char ucGoalIndex;    // 0x26
    CombatFlagsT<char> Flags;        // 0x27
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
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019. Pointers stand in for pointer-sized handles in unread members.
struct BSPathingSearchAreaRestrictions
{
    NiPoint3 Center;
    float fRadius;
};

struct BSPathingRestrictions
{
    class BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};



struct MovementActorAvoidanceParameters
{
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > Actors;
    unsigned int uiFlags;
};

struct MeanderSettingsData
{
    int eType;
    NiPoint2 AmplitudeRange, WavelengthRange;
};

// Q14: Flatten BSPathingRequest and align its first derived member at the base size, 0x140.
class CombatPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~CombatPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    class IMovementParameters* spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
    __declspec(align(8)) unsigned int hActor;
    CombatFlagsT<int> Flags;
    // Q14: read the update bit with the shift used in Setup.
    bool Updating() const { return (static_cast<unsigned int>(Flags.Flags) >> 1) & 1; }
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

class CombatPathingGoalPolicyFlank
{
public:
    class CombatNavmeshSearch* pSearch;
    BSFastNavmeshTriLocation Goal;   // 0x08
};



template <class Node, class Link, int QueueCount>
class AStarSearch : public AStarSearchBase {
    typedef AStarNode<Node, Link> Entry;
protected:
    virtual ~AStarSearch();
    struct {
        struct {
            struct Page;
            Page *pHead, **ppTail, *pCurr, *pAvail;
            char *pCurrAddPos, *pCurrHeadPos;
            unsigned Size;
        } Arena;
    } NodeHeap;
    struct {
        struct MapTraits {} traits;
        struct {
            unsigned uiActiveEntry, uiAllocatedSize;
            struct Page;
            Page *root, *pAvailNodes;
        } policy;
    } AStarNodeMap;
    struct {
        float fMaxFitness;
        Entry* Buckets[20];
    } SearchQueue;
    Entry *pBestNodeSoFar, *pLastSearchedNode, *pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTArray<Entry*, BSTSmallArrayHeapAllocator<sizeof(Entry*) * QueueCount> > ConnectedNodes;
    bool bIsRunningInTasklet;
public:
    void ClearSearchNodes();
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation& arLocation);
    template <class T> T* GetGoalPolicy();

    // Q14: Read the builder through an inline accessor.
    CombatPathBuilder* GetBuilder() const { return pBuilder; }
    CombatPathBuilder* pBuilder;                                                         // 0x168
    BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
};

// CombatObjectBase derives from NiRefObject. The intervening bases add no fields.
struct CombatFlankingSearchData : NiRefObject {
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
    unsigned uiDirection;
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
    BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;
};

typedef BSTTuple<unsigned char, bool> NodeMapValue;

struct NodeMapEntry
{
    unsigned int uiKey;
    NodeMapValue Value;
    NodeMapEntry* pNext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// Q14: Give each CRC call a temporary for its output.
struct GridHash
{
    unsigned result;
    explicit GridHash(unsigned key) { BSCRC32::GenerateCRC(result, key, 0); }
};

// Q14: Default construction of the empty callback writes no data.
struct NoOpPreviousValueFunctor
{
    NoOpPreviousValueFunctor() {}
};

class NodeMapTable
{
public:
    // Q14: stand-in for the hash map's GetAt (hash, find, copy the value)
    bool GetAt(unsigned int auiKey, NodeMapValue& arValue) const;
    // Q14: stand-in for the hash map's lookup without a value (hash, find)
    bool Contains(unsigned int auiKey) const;
    // Q14: stand-in for the hash map's SetAt (hash, insert until it succeeds, rehash otherwise)
    void SetAt(const unsigned int& arKey, unsigned uiHash, const NodeMapValue& arValue, const NoOpPreviousValueFunctor& noPreviousValue);

    // Q14: stand-in for the scatter table's hash of a key
    static unsigned int Hash(unsigned int auiKey)
    {
        return GridHash(auiKey).result;
    }

    // Q14: stand-in for the scatter table's bucket of a hash
    NodeMapEntry* GetEntryAt(unsigned int auiHash) const { return pTable ? &pTable[auiHash & (uiCapacity - 1)] : 0; }

    // Q14: stand-in for the scatter table lookup (bucket walk to the sentinel)
    bool Find(unsigned int auiKey, const NodeMapEntry*& arpFound) const
    {
        const unsigned int uiHash = Hash(auiKey);
        arpFound = 0;
        const NodeMapEntry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->uiKey == auiKey)
                {
                    arpFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        return arpFound != 0;
    }

    struct TableTraits {} traits;
    struct HashPolicy {} hashPolicy;
    uint32_t uiCapacity;        // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    NodeMapEntry* pSentinel;    // 0x10
    struct HeapAllocator {} allocator;
    NodeMapEntry* pTable;       // 0x20
};

bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(NodeMapTable* apTable, NodeMapEntry* apEntries, unsigned int auiHash, const unsigned int& arKey,
                   const NodeMapValue& arValue, const NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BSTTuple_uchar(NodeMapTable* apTable);

class NodeMapType
{
public:
    struct NodeMapTraits {} nodeMapPolicy;
    NodeMapTable Table;   // 0x08
};

inline bool NodeMapTable::GetAt(unsigned int auiKey, NodeMapValue& arValue) const
{
    const NodeMapEntry* pEntry;
    const bool bFound = Find(auiKey, pEntry);
    if (bFound)
        arValue = pEntry->Value;
    return bFound;
}

inline bool NodeMapTable::Contains(unsigned int auiKey) const
{
    const NodeMapEntry* pEntry;
    return Find(auiKey, pEntry);
}

inline void NodeMapTable::SetAt(const unsigned int& arKey, unsigned uiHash, const NodeMapValue& arValue,
                                const NoOpPreviousValueFunctor& noPreviousValue)
{
    while (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(this, pTable, uiHash, arKey, arValue, noPreviousValue))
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

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
                            BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    NiPointer<CombatFlankingSearchData> spSearchData;               // 0x18
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x20
    NodeMapType NodeMap;                                            // 0x28
};

class CombatUtilities
{
public:
    static bool CheckPathingLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arResult);
};

class CombatAIFormulas
{
public:
    static float Interpolate(float afValue, float afMin, float afMax, float afMinResult, float afMaxResult);
    static float Interpolate(float afValue, float afX0, float afX1, float afX2, float afY0, float afY1, float afY2);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
    static void RotateVector(const NiPoint3& arVector, float afAngle, NiPoint3& arResult, unsigned int auiAxis);
};

float GetAngleDelta(float afFrom, float afTo);

extern SettingT<GameSettingCollection> fCombatFlankingLocationGridSize;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult;
extern SettingT<GameSettingCollection> fCombatFlankingAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax;
extern SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount;
extern SettingT<GameSettingCollection> iCombatFlankingAngleOffsetGoalCount;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionMult;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult;
extern SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingRotateAngle;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal;

extern const float DEG_1_CombatBehaviorFlankingMovement;
extern const float DEG_45_CombatBehaviorFlankingMovement;
extern const float DEG_180_CombatBehaviorFlankingMovement;
extern const float DEG_360_CombatBehaviorFlankingMovement;
extern const float TWOPI_CombatBehaviorFlankingMovement;
extern const __m128 DirectX_g_XMInfinity;

// Q14: Align vectors and point temporaries to 16 bytes for aligned loads and stores.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    // Q14: Construct the heading as a temporary in sine, cosine order.
    explicit AlignedPoint3A(float heading) { x = sinf(heading); y = cosf(heading); z = 0.0f; }
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { *this = kV; }
    const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    const AlignedPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    AlignedPoint3A operator-(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
};

// Q14: Pass the goal distance and both limits by value.
static inline float ClampDistance(float distance, float minimum, float maximum)
{
    return distance > maximum ? maximum : distance < minimum ? minimum : distance;
}

// Q14: Use three scalar loads when converting the signed axis.
static inline AlignedPoint3A Axis(const NiPoint3& pt)
{
    AlignedPoint3A axis;
    axis.x = _mm_cvtss_f32(_mm_load_ss(&pt.x));
    axis.y = _mm_cvtss_f32(_mm_load_ss(&pt.y));
    axis.z = _mm_cvtss_f32(_mm_load_ss(&pt.z));
    return axis;
}

// Q14: Compute the perpendicular length in the caller's vector. The two helpers
// differ in where they keep the length and which result the caller needs.
static inline void Normalize(AlignedPoint3A& arPoint, __m128& length, const __m128& zero = _mm_setzero_ps())
{
    __m128 vector = arPoint;
    __m128 finite = DirectX_g_XMInfinity;
    length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
    vector = _mm_div_ps(vector, length);
    finite = _mm_cmpneq_ps(finite, length);
    vector = _mm_and_ps(vector, _mm_cmpneq_ps(length, zero));
    arPoint = _mm_and_ps(vector, finite);
}

// Q14: Keep this length local and return its finite scalar component.
static inline float UnitizeA(AlignedPoint3A& arPoint, const __m128& zero = _mm_setzero_ps())
{
    __m128 vector = arPoint;
    __m128 finite = DirectX_g_XMInfinity;
    __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
    vector = _mm_div_ps(vector, length);
    finite = _mm_cmpneq_ps(finite, length);
    vector = _mm_and_ps(vector, _mm_cmpneq_ps(length, zero));
    arPoint = _mm_and_ps(vector, finite);
    return _mm_cvtss_f32(_mm_and_ps(length, finite));
}

// Q14: Compute the current vector in z, y, x order before storing it.
static inline void Difference(NiPoint3& out, const NiPoint3& lhs, const NiPoint3& rhs)
{
    const float z = lhs.z - rhs.z;
    const float y = lhs.y - rhs.y;
    const float x = lhs.x - rhs.x;
    out.x = x;
    out.y = y;
    out.z = z;
}

// Q14: Inline the two directions together. Pass the axis and multiplier by reference,
// read the multiplier with a scalar load and reread the range after normalization.
static __forceinline float BuildDirections(
    AlignedPoint3A& originalVector, AlignedPoint3A& perpendicular, bool clockwise, float directionScale,
    float fFlankDistance, float fRange, const NiPoint3& up, const float& directionMult,
    const CombatFlankingSearchData* searchData)
{
    __m128 perpendicularLength;
    const float length = UnitizeA(originalVector);
    const float range = length - searchData->fRange;
    const float distanceScale = directionScale * _mm_cvtss_f32(_mm_load_ss(&directionMult)) + 1.0f;
    float rangeFraction = range / (distanceScale * (fFlankDistance - fRange));
    if (!(rangeFraction > 0.0f))
        rangeFraction = 0.0f;

    perpendicular = DirectX::XMVector3Cross(originalVector, Axis(clockwise ? up : -up));
    Normalize(perpendicular, perpendicularLength);
    return rangeFraction;
}

// Q14: helper of ours for the squared length of an aligned point
static inline float SqrLengthA(const AlignedPoint3A& arPoint)
{
    return _mm_cvtss_f32(DirectX::XMVector3Dot(arPoint, arPoint));
}

// Q14: Mask both coordinates before shifting and keep the direction in the low four bits.
static inline unsigned int MakeLocationKey(const NiPoint3& arLocation, unsigned int auiDirection)
{
    const float fInverseGridSize = 1.0f / fCombatFlankingLocationGridSize.Float();
    return ((static_cast<int>(fInverseGridSize * arLocation.x) & 0x3FFF) << 18) |
           ((static_cast<int>(fInverseGridSize * arLocation.y) & 0x3FFF) << 4) | (auiDirection & 0xF);
}

// src: PC_PDB_2019 0x14111afa0
bool CombatPathingSearchPolicyFlank::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    const unsigned int direction = static_cast<unsigned int>(apNode->iKey) & 0xF;
    const CombatNavmeshSearchNode& nodeData = apNode->NodeData;
    const bool clockwise = (direction & 1) > 0;
    // Q14: Copy the goal and reuse the first parent test for the two starting conditions.
    const AlignedPoint3A goalLocation(pSearch->spRequest->Goal.Location.Location);
    const unsigned int directionIndex = direction >> 1;
    const int directionSign = (directionIndex & 1) ? -1 : 1;
    const int directionOffset = (static_cast<int>(directionIndex + 1) / 2) * directionSign;
    const bool atStart = apNode->pParentAStarNode == 0;
    const bool startOnGoal = atStart && !pSearch->spRequest->Updating();
    const bool fromGoal = !atStart && apNode->ParentLink.pNavMesh == 0 && apNode->ParentLink.usTriangle == 0xFFFF;
    const float directionScale = static_cast<float>(directionOffset);
    const float goalAngle =
        (fCombatFlankingDirectionGoalAngleOffset.Float() * directionScale + spSearchData->fGoalAngle) * DEG_1_CombatBehaviorFlankingMovement;
    AlignedPoint3A currentVector;
    Difference(currentVector, nodeData.Location, goalLocation);
    AlignedPoint3A originalVector(nodeData.Location - spSearchData->GoalLocation);
    const float currentDistanceSq = SqrLengthA(currentVector);

    float angle;
    if (originalVector.x == 0.0f && originalVector.y == 0.0f)
        angle = spSearchData->fStartAngle;
    else
        angle = originalVector.GetZAngleFromVector();
    float relativeAngle;
    if (startOnGoal)
        relativeAngle = 0.0f;
    else if (clockwise)
        relativeAngle = angle - spSearchData->fStartAngle;
    else
        relativeAngle = spSearchData->fStartAngle - angle;
    const float currentAngle = spSearchData->fCurrentAngle;
    float angleTravelled = fmodf(relativeAngle, DEG_360_CombatBehaviorFlankingMovement);
    if (angleTravelled < 0.0f)
        angleTravelled += DEG_360_CombatBehaviorFlankingMovement;
    if (!(angleTravelled > currentAngle))
        angleTravelled = currentAngle;

    float tangent;
    if (apNode->pParentAStarNode)
    {
        // Q14: Use the difference temporary directly for the parent tangent.
        tangent = (nodeData.Location - apNode->pParentAStarNode->NodeData.Location).GetZAngleFromVector();
    }
    else
    {
        tangent = pSearch->spRequest->Start.Tangent;
    }

    // Q14: Keep the lookup output addressable and select the stored flag only on a hit.
    NodeMapValue value;
    bool reached = NodeMap.Table.GetAt(MakeLocationKey(nodeData.Location, direction), value) ? value.Second : false;
    if (angleTravelled > goalAngle || fromGoal)
        reached = true;

    // Q14: Select the maximum or the clamped distance before testing reached.
    const float goalCheckDistance = fromGoal ? fCombatFlankingGoalCheckDistanceMax.Float() :
        ClampDistance(fCombatFlankingGoalCheckDistanceMult.Float() * spSearchData->fFlankDistance,
                      fCombatFlankingGoalCheckDistanceMin.Float(), fCombatFlankingGoalCheckDistanceMax.Float());

    if (reached && currentDistanceSq < goalCheckDistance * goalCheckDistance)
    {
        const bool close = fromGoal || currentDistanceSq < spSearchData->fRange * spSearchData->fRange;
        if (close ||
            fabsf(GetAngleDelta(tangent, (currentVector.x == 0.0f && currentVector.y == 0.0f)
                                             ? tangent
                                             : currentVector.GetZAngleFromVector() + DEG_180_CombatBehaviorFlankingMovement)) <
                fCombatFlankingMaxTurnAngleGoal.Float() * DEG_1_CombatBehaviorFlankingMovement)
        {
            if (spTargetLocationSearch && spTargetLocationSearch->GoalLocationArray.GetSize())
            {
                BSPathingLocation currentPathingLocation(nodeData);
                // Q14: Read the count before construction and reserve explicitly. Reread the count in the loop.
                const unsigned int goalCount = spTargetLocationSearch->GoalLocationArray.GetSize();
                BSScrapArray<BSTTuple<float, unsigned int> > LocationIndexDistanceArray;
                LocationIndexDistanceArray.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&LocationIndexDistanceArray),
                                                          goalCount, sizeof(BSTTuple<float, unsigned int>));
                for (unsigned int i = 0; i < spTargetLocationSearch->GoalLocationArray.GetSize(); ++i)
                {
                    const NiPoint3 offset = spTargetLocationSearch->GoalLocationArray[i].Location - nodeData.Location;
                    const float distanceSq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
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
                            const float middleDistanceSq = LocationIndexDistanceArray[middle].First;
                            if (distanceSq <= middleDistanceSq)
                            {
                                if (middleDistanceSq > distanceSq)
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
                        LocationIndexDistanceArray.InsertAt(index, BSTTuple<float, unsigned int>(distanceSq, i));
                }

                for (unsigned int i = 0; i < LocationIndexDistanceArray.GetSize(); ++i)
                {
                    const unsigned int goalIndex = LocationIndexDistanceArray[i].Second;
                    // Q14: Bind the position field by reference and share the zero case for both vectors.
                    const NiPoint3& goalPosition = spTargetLocationSearch->GoalLocationArray[goalIndex].Location;
                    AlignedPoint3A vec1 = goalLocation - AlignedPoint3A(goalPosition);
                    const AlignedPoint3A vec2(goalPosition - nodeData.Location);
                    float angleDelta;
                    if ((vec1.x == 0.0f && vec1.y == 0.0f) || (vec2.x == 0.0f && vec2.y == 0.0f))
                        angleDelta = 0.0f;
                    else
                        angleDelta = fabsf(GetAngleDelta(vec1.GetZAngleFromVector(), vec2.GetZAngleFromVector()));
                    if (close || angleDelta < DEG_45_CombatBehaviorFlankingMovement)
                    {
                        BSPathingLocation newPathingLocation(goalPosition, currentPathingLocation);
                        FindTriangleForLocationTraversableFilter filter(pSearch->spRequest->ActorAttributes.ucTraversalFlags, 0.0f,
                                                                        64.0f);
                        if (newPathingLocation.ResolveNavMeshInfo(filter) && newPathingLocation.HasNavMeshData() &&
                            pSearch->GetBuilder()->CheckStraightPath(currentPathingLocation, newPathingLocation, false) &&
                            spTargetLocationSearch->ReserveGoalLocation(goalIndex))
                        {
                            AlignedPoint3A goalVec(currentPathingLocation.Location - goalLocation);
                            if (goalVec.x != 0.0f || goalVec.y != 0.0f)
                            {
                                // Q14: Cache the buffer and compute the direction before indexing it.
                                const CombatTargetLocationData* goalLocations = &spTargetLocationSearch->GoalLocationArray[0];
                                const float goalDirection = goalVec.GetUnclampedZAngleFromVector();
                                if (fabsf(GetAngleDelta(goalLocations[goalIndex].Angle.fAngle, goalDirection)) <
                                    goalLocations[goalIndex].Angle.fWidth * 0.5f)
                                {
                                    float distance = UnitizeA(goalVec);
                                    if (distance >= spSearchData->fRange)
                                        distance = spSearchData->fRange;
                                    // Q14: Load the normalized goal as a vector and scale it directly in the sum.
                                    BSPathingLocation chosenLocation(
                                        AlignedPoint3A(_mm_add_ps(
                                            _mm_mul_ps(_mm_load_ps(&goalVec.x), _mm_set1_ps(distance)), goalLocation)),
                                        newPathingLocation);
                                    chosenLocation.ResolveNavMeshLocation(filter);
                                    NiPoint3& chosenGoalLocation = spSearchData->ChosenLocation;
                                    chosenGoalLocation.x = chosenLocation.Location.x;
                                    chosenGoalLocation.y = chosenLocation.Location.y;
                                    chosenGoalLocation.z = chosenLocation.Location.z;
                                }
                            }
                            arConnectionArray.Add(pSearch->CreateSearchNode(newPathingLocation), BSFastNavmeshEdgeHandle());
                            pSearch->ClearSearchNodes();
                            break;
                        }
                    }
                }
            }
            else
            {
                BSPathingLocation currentPathingLocation(nodeData);
                BSPathingLocation goalPathingLocation(pSearch->GetGoalPolicy<CombatPathingGoalPolicyFlank>()->Goal);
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

    if (arConnectionArray.GetSize() == 0 && (currentVector.x != 0.0f || currentVector.y != 0.0f) && !fromGoal)
    {
        float stepMult;
        if (reached)
            stepMult = CombatAIFormulas::Interpolate(angleTravelled, goalAngle, DEG_360_CombatBehaviorFlankingMovement,
                                                     fCombatFlankingStepDistanceGoalMultMax.Float(),
                                                     fCombatFlankingStepDistanceGoalMultMin.Float());
        else
            stepMult = fCombatFlankingStepDistanceMult.Float();
        const CombatFlankingSearchData* searchData = spSearchData;
        const float fFlankDistance = searchData->fFlankDistance;
        float stepDistance = fFlankDistance * stepMult;
        if (stepDistance > fCombatFlankingStepDistanceMax.Float())
            stepDistance = fCombatFlankingStepDistanceMax.Float();
        else if (stepDistance < fCombatFlankingStepDistanceMin.Float())
            stepDistance = fCombatFlankingStepDistanceMin.Float();
        if (reached && currentDistanceSq < stepDistance * stepDistance)
            stepDistance = sqrtf(currentDistanceSq);

        // Q14: Cache the range and share the zero for negation and final normalization.
        const float fRange = searchData->fRange;
        const __m128 zero = _mm_setzero_ps();
        AlignedPoint3A dir(_mm_sub_ps(zero, currentVector));
        if (!reached)
        {
            // Q14: Keep the perpendicular separate from the rotated points.
            AlignedPoint3A perpendicular;
            float rangeFraction = BuildDirections(originalVector, perpendicular, clockwise,
                directionScale, fFlankDistance, fRange, NiPoint3::UNIT_Z,
                fCombatFlankingDirectionDistanceMult.uValue.f, searchData);
            const float rotateAngle =
                fCombatFlankingDirectionRotateAngleOffset.Float() * directionScale + fCombatFlankingRotateAngle.Float();
            // Q14: Name the signed conversion factor after computing the rotation angle.
            const float angleScale = clockwise ? -DEG_1_CombatBehaviorFlankingMovement : DEG_1_CombatBehaviorFlankingMovement;
            AlignedPoint3A rotatedDirection;
            BSUtilities::RotateVector(spSearchData->StartDirection,
                                      angleScale * rotateAngle, rotatedDirection, 2);

            float transverseWeight = (angleTravelled / goalAngle) * (rangeFraction < 1.0f ? rangeFraction : 1.0f);
            const float minWeight = CombatAIFormulas::Interpolate(
                rangeFraction, 1.0f - fCombatFlankingDirectionDistancePercentRange.Float(), 1.0f,
                fCombatFlankingDirectionDistancePercentRange.Float() + 1.0f, 0.0f,
                fCombatFlankingDirectionDistancePercentMult.Float(), 0.0f);
            if (!(transverseWeight > minWeight))
                transverseWeight = minWeight;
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

            const __m128 steerScale = _mm_set1_ps(fCombatFlankingDirectionMult.Float());
            // Q14: Compute radial, aligned transverse and forward in order. Add before subtracting radial.
            NiPoint3A radial;
            radial = _mm_mul_ps(_mm_mul_ps(_mm_load_ps(&originalVector.x), _mm_set1_ps(rangeFraction)), steerScale);
            __declspec(align(16)) NiPoint3A transverse;
            transverse = _mm_mul_ps(_mm_mul_ps(_mm_load_ps(&perpendicular.x), _mm_set1_ps(transverseWeight)), steerScale);
            NiPoint3A steering;
            steering = _mm_mul_ps(_mm_set1_ps(1.0f - transverseWeight), _mm_load_ps(&rotatedDirection.x));
            steering = NiPoint3A(_mm_add_ps(steering, transverse)) - radial;

            dir = static_cast<__m128>(steering);
        }
        UnitizeA(dir, zero);

        if (tangent < 3.402823466e+38f && (dir.x != 0.0f || dir.y != 0.0f))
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
                        delta += TWOPI_CombatBehaviorFlankingMovement;
                    }
                }
                else if (delta > 3.14159265f)
                {
                    delta = TWOPI_CombatBehaviorFlankingMovement - delta;
                    turnSign = -1.0f;
                }
            }
            delta = fabsf(delta);
            float maxTurn;
            if (atStart)
            {
                maxTurn = fCombatFlankingMaxTurnAngleStart.Float();
            }
            else
            {
                angleTravelled -= goalAngle;
                maxTurn = CombatAIFormulas::Interpolate(angleTravelled, 0.0f,
                                                        fCombatFlankingMaxTurnAngleRange.Float() * DEG_1_CombatBehaviorFlankingMovement,
                                                        fCombatFlankingMaxTurnAngleMin.Float(),
                                                        fCombatFlankingMaxTurnAngleMax.Float());
            }
            maxTurn *= DEG_1_CombatBehaviorFlankingMovement;
            if (delta > maxTurn)
            {
                const float heading = maxTurn * turnSign + tangent;
                dir = AlignedPoint3A(heading);
            }
        }

        unsigned int connectionCount;
        if (atStart)
            connectionCount = 1;
        else
            connectionCount = reached ? iCombatFlankingAngleOffsetGoalCount.uValue.u
                                      : iCombatFlankingAngleOffsetCount.uValue.u;
        for (unsigned int index = 0; index < connectionCount; ++index)
        {
            AlignedPoint3A rotatedDir = dir;
            if (index != 0)
            {
                const float sign = (index & 1) ? -1.0f : 1.0f;
                float offset = static_cast<float>((index + 1) >> 1) * fCombatFlankingAngleOffset.Float() * sign;
                const float maximumOffset = fCombatFlankingAngleOffsetMax.Float();
                const float minimumOffset = -maximumOffset;
                if (offset > maximumOffset)
                    offset = maximumOffset;
                else if (offset < minimumOffset)
                    offset = minimumOffset;
                BSUtilities::RotateVector(rotatedDir, offset * (clockwise ? DEG_1_CombatBehaviorFlankingMovement : -DEG_1_CombatBehaviorFlankingMovement), 2);
            }

            // Q14: Use an aligned load and add each displacement lane to its coordinate.
            const __m128 displacement = _mm_mul_ps(_mm_load_ps(&rotatedDir.x), _mm_set1_ps(stepDistance));
            AlignedPoint3A newLocation;
            newLocation.x = _mm_cvtss_f32(displacement) + nodeData.Location.x;
            newLocation.y = _mm_cvtss_f32(_mm_shuffle_ps(displacement, displacement, 0x55)) + nodeData.Location.y;
            newLocation.z = _mm_cvtss_f32(_mm_shuffle_ps(displacement, displacement, 0xAA)) + nodeData.Location.z;
            const unsigned int uinewKey = MakeLocationKey(newLocation, direction);
            // Q14: Hash a copy and pass the original key by reference.
            const unsigned gridKey = uinewKey;
            if (!NodeMap.Table.Contains(gridKey))
            {
                BSPathingLocation currentPathingLocation(nodeData);
                BSPathingLocation newPathingLocation;
                if (CombatUtilities::CheckPathingLineOfSight(currentPathingLocation, newLocation, newPathingLocation) &&
                    pSearch->GetBuilder()->CheckStraightPath(currentPathingLocation, newPathingLocation, true))
                {
                    arConnectionArray.Add(pSearch->CreateSearchNode(newPathingLocation), BSFastNavmeshEdgeHandle());
                    // Q14: Compute the insert hash here and pass a temporary tuple and callback.
                    NodeMap.Table.SetAt(uinewKey, GridHash(gridKey).result,
                                        NodeMapValue(static_cast<unsigned char>(index), reached),
                                        NoOpPreviousValueFunctor());
                }
            }
        }
    }
    return true;
}
