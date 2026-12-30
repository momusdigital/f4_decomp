#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "Setting.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <float.h>
#include <math.h>
#include <new.h>
#include <string.h>
#include "Actor.h"

extern SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius;
extern SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin;
extern SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax;
extern SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd;
extern SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset;
extern SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin;
extern SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax;
extern SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold;
extern SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance;

namespace CombatMathUtilities
{
    class GenericShape;
}

class BSNavmeshInfo;
class BSNavmesh;
class BSPathingCell;
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;
class CombatPathingRequest;
class CombatPathingSearchArea;
class CombatNavmeshSearch;
class CombatPathBuilder;
class BSPathingSolution;

template <class TPointerTarget, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TPointerTarget* pPtr;
};

template <class TFlagValue>
class CombatFlagsT
{
public:
    CombatFlagsT() : unknown000(0) {}
    CombatFlagsT(TFlagValue aValue) : unknown000(aValue) {}
    CombatFlagsT(CombatFlagsT&& o) : unknown000(o.unknown000) {}
    TFlagValue unknown000;
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : first(aFirst), second(aSecond) {}
    TFirst first;
    TSecond second;
};

struct BSFastNavmeshTriHandle
{
    const BSNavmeshInfo* unknown000;
    unsigned short unknown008;
    unsigned char unknown00a[6];
};

// src: PDB 1.10.155 (member layout)
struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriHandle unknown000;
    NiPoint3 Location;
    unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (member layout)
struct BSFastNavmeshEdgeHandle
{
    unsigned __int64 unknown000;
    unsigned short unknown008;
    unsigned char unknown00a[0xE];
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

// src: PDB 1.10.155 (member layout)
class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char aTraversable, float aMinHeight, float aMaxHeight);
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) override;

    unsigned char unknown008;
    unsigned char unknown009[3];
    float unknown00c;
    float unknown010;
    unsigned char unknown014[4];
};

// src: PDB 1.10.155 (member layout)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& aFilter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& aTriLocation) const;

    NiPoint3 Location;
    unsigned char unknown00c[4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode
{
public:
    unsigned char unknown000[0x48];
};

// src: PDB 1.10.155 (member layout)
class CombatNavmeshSearchNode
{
public:
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& aOther)
        : unknown000(aOther.unknown000), unknown008(aOther.unknown008), unknown010(aOther.unknown010),
          unknown020(aOther.unknown020), unknown024(aOther.unknown024), ucGoalIndex(aOther.ucGoalIndex), unknown027(aOther.unknown027)
    {
    }

    const void* unknown000;
    unsigned short unknown008;
    unsigned char unknown00a[6];
    NiPoint3 unknown010;
    unsigned char unknown01c[4];
    unsigned int unknown020;
    unsigned short unknown024;
    unsigned char ucGoalIndex;
    unsigned char unknown027;
};

template <class TNode, class TLink>
class AStarNode
{
public:
    unsigned char unknown000[8];
    TNode unknown008;
};


template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(TElement));
    }

    unsigned int Add(const TElement& aValue)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(TElement));
        if (uiIndex != (unsigned int)-1)
            new (static_cast<TElement*>(QBuffer()) + uiIndex) TElement(aValue);
        return uiIndex;
    }

    template <class TTargetElement, class TTargetAllocator>
    bool PrependTo(BSTArray<TTargetElement, TTargetAllocator>& aTarget) const;

    template <class TTargetElement, class TTargetAllocator>
    bool AppendTo(BSTArray<TTargetElement, TTargetAllocator>& aTarget) const;
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiReserveSize)
    {
        this->InitialReserve(auiReserveSize);
    }
};

class ExpiredNavmeshesAutoReadLock
{
public:
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();
};

// src: PDB 1.10.155 (member layout)
class CombatCoverSearchData
{
public:
    unsigned int unknown000;
    unsigned int unknown004;
    float unknown008;
    unsigned char unknown00c[0x30];
    NiPoint3 unknown03c;
    NiPoint3 unknown048;
    unsigned char unknown054[0x24];
};

class CombatCoverSearch
{
public:
    void ClearDebugData();
    void ClearSearchData();
    void FinishedSearch();
    void FinishedPath();
    void SetSearchArea(CombatPathingSearchArea* apSearchArea);
    void AddCoverKey(unsigned int auiKey);

    inline void SetThreatLocation(const NiPoint3& aLocation)
    {
        SearchData.unknown048 += aLocation - SearchData.unknown03c;
        SearchData.unknown03c = aLocation;
        SearchData.unknown004 |= 0x40000;
    }

    unsigned char unknown000[0x10];
    CombatCoverSearchData SearchData;
    unsigned char unknown088[0xF0];
};

// src: PDB 1.10.155 (member layout)
class BSPathingSolution
{
public:
    void ClearCurrentPathingNodes();

    unsigned char unknown000[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    unsigned char unknown0ae[2];
};

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void FinishedSearch(CombatNavmeshSearch* apSearch);

    void AddSearchArea(const CombatMathUtilities::GenericShape& aShape, unsigned short ausShapeId, bool abEnabled);
    void RemoveSearchAreas(unsigned short ausShapeId);

    unsigned char unknown000[8];
    NiPoint3 unknown010;
    unsigned char unknown01c[0xC0];
    unsigned char ActorAttributes_ucTraversalFlags;
    unsigned char unknown0dd[0x63];
    unsigned int hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    unsigned char unknown154[4];
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;
};

// src: PDB 1.10.155 (member layout; the covered fields at their offsets)
class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    virtual void FinishedSearch(CombatNavmeshSearch* apSearch) override;

    CombatCoverSearch* spCoverSearch_m_pObject;
    BSPathingSolution* spPath_pPtr;
    float Parameters_fAdvanceDistance;
    float Parameters_fStopDistance;
    float Parameters_fActorHeading;
    unsigned int Parameters_uiCoverKey;
    unsigned int uiPathNode;
    unsigned char unknown18c[4];
};

struct IPathBuilder
{
    virtual ~IPathBuilder();
};

// src: PDB 1.10.155 (member layout)
class CombatPathBuilder : public IPathBuilder
{
public:
    enum STATE
    {
        STATE_0 = 0,
        STATE_1,
        STATE_2,
        STATE_3,
        STATE_4,
        STATE_5
    };

    virtual bool BuildPath();
    virtual bool CheckSearchFinished() const;
    virtual float GetGoalRadius() const;
protected:
    virtual void BuildPathStep() = 0;
public:
    virtual void FinishPath();
    virtual CombatNavmeshSearch* CreateNavmeshSearch() = 0;

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    BSPathingLocation StartLocation;
    STATE eState;
    unsigned int uiStage;
    BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> spSearch;
    unsigned char unknown058[8];
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> BadLinkArray;
    unsigned int uiRetryCount;
    unsigned char unknown07c[4];

protected:
    bool ConstructPath(const CombatNavmeshSearch* apSearch);
};

// src: PC_PDB_2019 0x1408ade60 (class layout)
class CombatPathBuilderCovered : public CombatPathBuilder
{
protected:
    virtual void BuildPathStep();
public:
    virtual CombatNavmeshSearch* CreateNavmeshSearch();
};

class CombatNavmeshSearch
{
public:
    enum STATE
    {
        STATE_0 = 0,
        STATE_1
    };

    virtual ~CombatNavmeshSearch();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& aLocation, float afRadius) = 0;
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual STATE Search() = 0;
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();

    unsigned char unknown000[0x160];
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray;
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
    STATE eState;
};

extern const float DEG_1_CombatCoveredPath;
extern const float DEG_45_CombatCoveredPath;
extern const unsigned short usCoveredPathShapeIDConst;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

template <int iBytes>
class BSTSmallArrayHeapAllocator;

// Keeps up to 320 bytes of elements in place, and moves to the heap when it needs more.
template <>
class BSTSmallArrayHeapAllocator<320>
{
public:
    void* QBuffer() { return bLocal ? Buffer.Local : Buffer.pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        unsigned char Local[320];
    } Buffer;
};

template <class TElement>
class BSTArray<TElement, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320>, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }

    template <class TSource>
    unsigned int Add(TSource aValue);
};

namespace CombatMathUtilities
{
    // The header every combat shape starts with: the shape's id, its kind and its flags.
    class Shape
    {
    public:
        inline Shape() {}
        inline Shape(unsigned char aucType) : unknown000(0), unknown002(aucType), unknown003(0) {}

        unsigned short unknown000;
        unsigned char unknown002;
        unsigned char unknown003;
    };

    class GenericShape : public Shape
    {
    public:
        unsigned char unknown004[0x9C];
    };

    class Cone : public Shape
    {
    public:
        inline Cone(const NiPoint3& aStart, const NiPoint3& aEnd, float afR1, float afR2)
            : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType), unknown004(aStart), unknown010(aEnd - aStart)
        {
            unknown01c = unknown010.x * unknown010.x + unknown010.y * unknown010.y + unknown010.z * unknown010.z;
            unknown020 = afR1;
            unknown024 = afR2;
        }

        NiPoint3 unknown004;
        NiPoint3 unknown010;
        float unknown01c;
        float unknown020;
        float unknown024;
    };

    class Sphere : public Shape
    {
    public:
        inline Sphere(const NiPoint3& aCenter, float afRadius)
            : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unknown004(aCenter), unknown010(afRadius)
        {
        }

        NiPoint3 unknown004;
        float unknown010;
    };

    class ShapeCollection
    {
    public:
        template <class TShape>
        void AddShape(const TShape& aShape)
        {
            unknown000.Add(aShape);
        }
        template <class TShape>
        void AddShape(const TShape& aShape, unsigned short ausShapeId, CombatFlagsT<char> aFlags)
        {
            unsigned int uiIndex = unknown000.Add(aShape);
            unknown000[uiIndex].unknown000 = ausShapeId;
            unknown000[uiIndex].unknown003 |= aFlags.unknown000;
        }

        BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> > unknown000;
    };
}

// src: PDB 1.10.155 (member layout)
class CombatPathingSearchArea : public NiRefObject
{
public:
    CombatPathingSearchArea();

    CombatMathUtilities::ShapeCollection unknown010;
};

class CombatPathingGoalPolicyFindCover
{
public:
    unsigned char unknown000[8];
    NiPointer<CombatPathingSearchArea> unknown008;
};

// src: PDB 1.10.155 (member layout)
class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member layout)
class CombatPathingSearchPolicyCovered
{
public:
    unsigned char unknown000[0x18];
    NiPoint3 unknown018;
    float unknown024;
    unsigned char unknown028[8];
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);

    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& aLocation, float afRadius) override;
    STATE Search() override;

    TGoalPolicy goalPolicy;
    TSearchPolicy searchPolicy;
};

float GetAngleDelta(float afFirst, float afSecond);
float MapRangeClamped(float afValue, float afInputMin, float afInputMax, float afOutputMin, float afOutputMax);
// Q14: invented helpers, all inlined. GetConeOffset is how far along the segment the search cone starts: ahead of the
// builder up to the covered path, or behind it by at most fMax. Each radius test squares the radius member again.
inline float GetConeOffset(float fLength, float fPath, float fMax)
{
    if (fLength < fPath)
        return fPath - fLength;
    return -(fLength - fPath < fMax ? fLength - fPath : fMax);
}
inline float MaxV(float a, float b) { return a > b ? a : b; }
inline float Square(float afValue) { return afValue * afValue; }

// Q14: the lambda, functor and raycast helpers below are stand-ins for compiler-generated closure types
// and template instances whose real names are not known; their layouts follow the stack objects of the function.
struct PathLocationCapture;
extern "C" void BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448(void* apArray, const PathLocationCapture& apLambda);
extern "C" unsigned char BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a(void* apRaycast, void* apArgument, void* apFunctor, void* apEdgeLocation);
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingSearchPolicyCovered(void* apSearch);
extern "C" unsigned int BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(void* apArray, const void* apNode);

struct PathLocationCapture
{
    inline PathLocationCapture(BSScrapArray<BSPathingLocation>* apArray) : unknown000(apArray) {}
    BSScrapArray<BSPathingLocation>* unknown000;
};

struct CastEdgeLocation
{
    inline CastEdgeLocation(const void* apNavMesh, unsigned short ausTri, int aiEdge, const NiPoint3& aLoc)
        : unknown000(apNavMesh), unknown008(ausTri), unknown010(aiEdge), Location(aLoc.x, aLoc.y, aLoc.z)
    {
    }

    const void* unknown000;
    unsigned short unknown008;
    unsigned char unknown00a[6];
    int unknown010;
    unsigned char unknown014[4];
    NiPoint3 Location;
};

struct CastRaycast
{
    CastEdgeLocation* unknown000;
    NiPoint3* unknown008;
};

struct CastLambda
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
};

struct CastFunctor
{
    BSFastNavmeshTriLocation* unknown000;
    bool* unknown008;
    CombatNavmeshSearchNode* unknown010;
    CastLambda* unknown018;
    int* unknown020;
};

struct CastEmptyArg
{
};

// Q14: invented inline helper for the edge raycast step; it inlines fully, as the original body does.
inline bool DoRaycastCheck(CombatNavmeshSearchNode* pSearchNodeData, BSFastNavmeshTriLocation& endLocation, CastLambda& castLambda)
{
    int iEdgeIndex = -1;
    bool bFoundEdge = false;
    if (pSearchNodeData->unknown008 == endLocation.unknown000.unknown008 && pSearchNodeData->unknown000 == endLocation.unknown000.unknown000)
        return true;

    CastFunctor castFunctor;
    castFunctor.unknown000 = &endLocation;
    castFunctor.unknown008 = &bFoundEdge;
    castFunctor.unknown010 = pSearchNodeData;
    castFunctor.unknown018 = &castLambda;
    castFunctor.unknown020 = &iEdgeIndex;

    CastEdgeLocation castEdgeLocation(pSearchNodeData->unknown000, pSearchNodeData->unknown008, -1, pSearchNodeData->unknown010);

    CastRaycast castRaycast;
    castRaycast.unknown000 = &castEdgeLocation;
    castRaycast.unknown008 = &endLocation.Location;

    CastEmptyArg castArgument;
    BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a(&castRaycast, &castArgument, &castFunctor, &castEdgeLocation);
    return bFoundEdge;
}

// src: PC_PDB_2019 0x1408ade60
void CombatPathBuilderCovered::BuildPathStep()
{
    ExpiredNavmeshesAutoReadLock lockNavmeshes;
    CombatPathingRequestCovered* pRequest = static_cast<CombatPathingRequestCovered*>(spRequest.pPtr);
    CombatCoverSearchData* pSearchData = &pRequest->spCoverSearch_m_pObject->SearchData;

    BSScrapArray<BSPathingLocation> pathLocationArray(pRequest->spPath_pPtr->CurrentPathingNodes.size);
    BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448(&pRequest->spPath_pPtr->CurrentPathingNodes, PathLocationCapture(&pathLocationArray));

    float fLengthSoFar = (pRequest->unknown010 - pathLocationArray[0].Location).Length();
    float fTotalLength = fLengthSoFar;
    unsigned int uiBestIndex = (unsigned int)-1;

    unsigned int uiNodeCount = pRequest->spPath_pPtr->CurrentPathingNodes.size;
    BSScrapArray<BSTTuple<NiPoint3, float> > pathSegmentArray(uiNodeCount - 1);
    for (unsigned int i = 1; i < pathLocationArray.size; ++i)
    {
        NiPoint3 kDirection = pathLocationArray[i].Location - pathLocationArray[i - 1].Location;
        float fSegmentLength = kDirection.UnitizeGetLength();
        fTotalLength += fSegmentLength;
        if (uiBestIndex == (unsigned int)-1 && (kDirection.x != 0.0f || kDirection.y != 0.0f))
            uiBestIndex = i - 1;
        pathSegmentArray.Add(BSTTuple<NiPoint3, float>(kDirection, fSegmentLength));
    }

    float fAngle = pRequest->Parameters_fActorHeading;
    bool bAngleSet = fAngle < FLT_MAX;
    float fFactor;
    if (bAngleSet)
    {
        fFactor = fCombatCoveredPathAdvanceCheckDistance.uValue.f;
    }
    else
    {
        fFactor = fCombatCoveredPathAdvancePathCheckDistance.uValue.f;
        if (uiBestIndex < (unsigned int)-1)
            fAngle = pathSegmentArray[uiBestIndex].first.GetZAngleFromVector();
        else
            fAngle = 0.0f;
    }

    float fPathVar = pRequest->Parameters_fAdvanceDistance;

    BSScrapArray<CombatNavmeshSearchNode> pathNodeArray(0x20);
    BSScrapArray<BSFastNavmeshEdgeHandle> pathLinkArray(0x20);

    static const float fMaxStepHeight = 64.0f; // Q14: a local static const here keeps the abs mask loaded once for the whole main loop
    FindTriangleForLocationTraversableFilter filter(spRequest.pPtr->ActorAttributes_ucTraversalFlags, 0.0f, fMaxStepHeight);

    unsigned int uiFirstIndex = (unsigned int)-1;
    BSFastNavmeshTriLocation startLocation;
    BSFastNavmeshTriLocation endLocation;

    for (unsigned int i = 1; i < pathLocationArray.size; fLengthSoFar += pathSegmentArray[i - 1].second, ++i)
    {
        if (eState != STATE_0)
            break;

        if (pathSegmentArray[i - 1].first.x == 0.0f && pathSegmentArray[i - 1].first.y == 0.0f)
            continue;

        if (!pathLocationArray[i - 1].ResolveNavMeshInfo(filter) || !pathLocationArray[i].ResolveNavMeshInfo(filter) ||
            !pathLocationArray[i - 1].GetFastNavMeshTriLocation(startLocation) || !pathLocationArray[i].GetFastNavMeshTriLocation(endLocation))
        {
            if (uiFirstIndex < (unsigned int)-1)
                eState = STATE_5;
            continue;
        }

        if (uiFirstIndex >= (unsigned int)-1)
            uiFirstIndex = i - 1;

        BSScrapArray<CombatNavmeshSearchNode> segmentNodeArray(0x20);
        BSScrapArray<BSFastNavmeshEdgeHandle> segmentLinkArray(0x20);
        const BSTTuple<NiPoint3, float>& rSegment = pathSegmentArray[i - 1];
        float fSegmentLength = rSegment.second;
        CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered> navmeshSearch(this, spRequest);

        CombatPathingSearchPolicyCovered* pSearchPolicy = static_cast<CombatPathingSearchPolicyCovered*>(CombatNavmeshSearchT_QSearchPolicy_CombatPathingSearchPolicyCovered(&navmeshSearch));
        pSearchPolicy->unknown018 = startLocation.Location;
        pSearchPolicy->unknown024 = rSegment.first.GetZAngleFromVector();

        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* psearchNode = navmeshSearch.AddStartNode(startLocation, 0.0f);
        segmentNodeArray.Add(psearchNode->unknown008);

        CastLambda castLambda;
        castLambda.unknown000 = &psearchNode;
        castLambda.unknown008 = &navmeshSearch;
        castLambda.unknown010 = &segmentNodeArray;
        castLambda.unknown018 = &segmentLinkArray;

        CombatNavmeshSearchNode* pSearchNodeData = &psearchNode->unknown008;
        if (DoRaycastCheck(pSearchNodeData, endLocation, castLambda))
        {
            --segmentNodeArray.size;

            if (i - 1 > uiBestIndex && fLengthSoFar < fPathVar && fLengthSoFar > fFactor)
            {
                float fSegmentAngle = rSegment.first.GetZAngleFromVector();
                float fAbsDelta = fabsf(GetAngleDelta(fAngle, fSegmentAngle));
                if (fAbsDelta > DEG_45_CombatCoveredPath)
                {
                    float fStartDist = fCombatCoveredPathSearchStartDistance.uValue.f;
                    float fClampedLength = fLengthSoFar < fStartDist ? fLengthSoFar : fStartDist;
                    fPathVar = fLengthSoFar - fStartDist;
                    if (!(fPathVar > fClampedLength))
                        fPathVar = fClampedLength;
                }
            }

            bool bOutside = true;
            if (pSearchData->unknown008 > 0.0f)
            {
                NiPoint3 kDiffStart = startLocation.Location - pSearchData->unknown03c;
                if (kDiffStart.x * kDiffStart.x + kDiffStart.y * kDiffStart.y + kDiffStart.z * kDiffStart.z < Square(pSearchData->unknown008))
                {
                    NiPoint3 kDiffEnd = endLocation.Location - pSearchData->unknown03c;
                    if (kDiffEnd.x * kDiffEnd.x + kDiffEnd.y * kDiffEnd.y + kDiffEnd.z * kDiffEnd.z < Square(pSearchData->unknown008))
                        bOutside = false;
                }
            }

            float fRemainingLength = fTotalLength - fLengthSoFar;
            float fBeforeSegment = fRemainingLength - fSegmentLength;
            float fSearchVar = pRequest->Parameters_fStopDistance - fBeforeSegment;
            float fEndDist = fCombatCoveredPathSearchEndDistance.uValue.f;
            if (!(fSearchVar > fEndDist))
                fSearchVar = fEndDist;

            if (bOutside && !(fSegmentLength + fLengthSoFar < fSearchVar + fPathVar + fCombatCoveredPathSearchMinDistance.uValue.f))
            {
                if (((unsigned char)((pSearchData->unknown004 >> 0x11) & 1)) != 0)
                {
                    NiPoint3 kScaled = rSegment.first * fCombatCoveredPathThreatLocationOffsetMin.uValue.f;
                    if (i < pathSegmentArray.size)
                    {
                        const BSTTuple<NiPoint3, float>& rNextSegment = pathSegmentArray[i];
                        float fDelta = fabsf(GetAngleDelta(rSegment.first.GetZAngleFromVector(), rNextSegment.first.GetZAngleFromVector()));
                        if (fDelta < fCombatCoveredPathThreatLocationAngleThreshold.uValue.f * DEG_1_CombatCoveredPath)
                        {
                            kScaled = rNextSegment.first * fCombatCoveredPathThreatLocationOffsetMax.uValue.f;
                        }
                    }
                    NiPoint3 kNewCenter = endLocation.Location + kScaled;
                    pRequest->spCoverSearch_m_pObject->SetThreatLocation(kNewCenter);
                }

                pRequest->spCoverSearch_m_pObject->ClearSearchData();

                float fOutputMin = (bAngleSet && i - 1 == 0) ? fCombatCoveredPathCoverSearchRadiusStartMin.uValue.f : fCombatCoveredPathCoverSearchRadiusStartMax.uValue.f;
                float fMapValue = (fPathVar - fLengthSoFar) - fOutputMin;
                if (!(fMapValue > 0.0f))
                    fMapValue = 0.0f;
                fMapValue += fLengthSoFar;
                if (!(fMapValue < fRemainingLength))
                    fMapValue = fRemainingLength;
                float fMapResult1 = MapRangeClamped(fMapValue, 0.0f, fCombatCoveredPathCoverSearchRadiusTaperDistance.uValue.f, fOutputMin, fCombatCoveredPathCoverSearchRadius.uValue.f);

                float fEndRadius = fCombatCoveredPathCoverSearchRadiusEnd.uValue.f;
                float fAdjust = MaxV(fSearchVar - fEndRadius, 0.0f);
                float fEndValue = fSegmentLength + fLengthSoFar;
                fBeforeSegment += fAdjust;
                if (!(fEndValue < fBeforeSegment))
                    fEndValue = fBeforeSegment;
                float fMapResult2 = MapRangeClamped(fEndValue, 0.0f, fCombatCoveredPathCoverSearchRadiusTaperDistance.uValue.f, fEndRadius, fCombatCoveredPathCoverSearchRadius.uValue.f);

                CombatMathUtilities::GenericShape genericShape;
                CombatMathUtilities::Cone pathSearchArea(
                    startLocation.Location - fCombatCoveredPathSearchStartDistance.uValue.f * rSegment.first,
                    endLocation.Location,
                    fMapResult1,
                    fMapResult2);
                float fRadiusOffset = fCombatCoveredPathPathSearchRadiusOffset.uValue.f;
                pathSearchArea.unknown020 = fRadiusOffset + fMapResult1;
                pathSearchArea.unknown024 = fRadiusOffset + fMapResult2;
                memcpy_s(&genericShape, sizeof(genericShape), &pathSearchArea, sizeof(pathSearchArea));
                pRequest->AddSearchArea(genericShape, usCoveredPathShapeIDConst, true);

                NiPoint3 kConeOrigin = startLocation.Location + rSegment.first * GetConeOffset(fLengthSoFar, fPathVar, fCombatCoveredPathSearchStartDistance.uValue.f);
                NiPoint3 kConeEnd = endLocation.Location - rSegment.first * fSearchVar;

                CombatPathingSearchArea* pSearchArea = new CombatPathingSearchArea();

                pSearchArea->unknown010.AddShape<CombatMathUtilities::Cone>(CombatMathUtilities::Cone(kConeOrigin, kConeEnd, fMapResult1, fMapResult2));

                pSearchArea->unknown010.AddShape<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere(pathLocationArray[0].Location, fFactor), 0, CombatFlagsT<char>(1));

                pRequest->spCoverSearch_m_pObject->SetSearchArea(pSearchArea);
                if (pRequest->Parameters_uiCoverKey != 0)
                    pRequest->spCoverSearch_m_pObject->AddCoverKey(pRequest->Parameters_uiCoverKey);

                if (navmeshSearch.Search() == CombatNavmeshSearch::STATE_1)
                {
                    pathNodeArray.PrependTo<CombatNavmeshSearchNode, BSTArrayHeapAllocator>(navmeshSearch.NodeArray);
                    pathLinkArray.PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(navmeshSearch.LinkArray);
                    const BSPathingLocation* pFirst = static_cast<const BSPathingLocation*>(pathLocationArray.QBuffer()) + uiFirstIndex;
                    CombatNavmeshSearchNode* pNode0 = static_cast<CombatNavmeshSearchNode*>(navmeshSearch.NodeArray.QBuffer());
                    pNode0->unknown010 = pFirst->Location;
                    for (unsigned int j = 0; j < uiFirstIndex; ++j)
                        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(&spSolution.pPtr->CurrentPathingNodes, &static_cast<BSPathingNode*>(pRequest->spPath_pPtr->CurrentPathingNodes.QBuffer())[j]);

                    if (ConstructPath(&navmeshSearch))
                    {
                        unsigned short usShapeId = usCoveredPathShapeIDConst;
                        pRequest->uiPathNode = i;
                        pRequest->RemoveSearchAreas(usShapeId);
                        eState = STATE_4;
                    }
                    else
                    {
                        spSolution.pPtr->ClearCurrentPathingNodes();
                    }
                }
            }

            pRequest->FinishedSearch(&navmeshSearch);
        }
        else
        {
            eState = STATE_5;
        }

        segmentNodeArray.AppendTo<CombatNavmeshSearchNode, BSScrapArrayAllocator>(pathNodeArray);
        segmentLinkArray.AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(pathLinkArray);
    }

    pRequest->spCoverSearch_m_pObject->ClearDebugData();
    pRequest->spCoverSearch_m_pObject->FinishedSearch();
    pRequest->spCoverSearch_m_pObject->FinishedPath();
    eState = spSolution.pPtr->CurrentPathingNodes.size > 0 ? STATE_4 : STATE_5;
}
