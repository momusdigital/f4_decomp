// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <float.h>
#include <stdlib.h>
#include <new>
#include "shared/IPathBuilder.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/CombatPathingRequest.h"
#include "shared/BSPrecisionTimer.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/BSPathingCell.h"

// @f4 0x1411e3cf0  game/ai/combat/CombatPathBuilder.cpp:619
namespace ns_CombatPathBuilder_FindCloseLocation_BSScrapArray {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator> class BSTArray;

// Field names and offsets are from the PDB.
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// 0x28 bytes; the navmesh, triangle and point are what this function passes to BSPathingLocation (names are guesses).
struct BSNavmeshEdgeLocation {
    const BSNavmeshInfo* pNavMesh;
    unsigned short usTriangle;
    uint16_t uiUnknown0A;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    NiPoint3 Location;
};


template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayConstIterator& operator++() { ++pEntry; return *this; }
    const T& operator*() const { return *pEntry; }

    const T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};


// 0x20 bytes; only the float at +4 is read here (passed as the first height to the pathing distance).
struct BSPathingActorAttributes {
    uint32_t uiUnknown00;   // meaning unknown
    float fUnknown04;       // meaning unknown; used as the actor's height
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

// Field offsets are from the PDB; the members before ActorAttributes are not used here.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // Start
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;   // Start, Goal
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;   // Goal
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;   // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;   // ActorAvoidanceParameters
    uint64_t uiUnknown100;   // spDefaultParameters
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118;   // MeanderSettings
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130;   // OptionalStartArray
    uint64_t uiUnknown138;   // the three path idle flags
};

// Field names and offsets are from the PDB; the members before fTargetHeight are not used here.
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t uiUnknown140;   // hActor
    int32_t iUnknown144;     // Flags
    float fTargetHeight;
};

// Field names and offsets are from the PDB.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    uint64_t uiUnknown08;   // VirtualPathingNodes capacity
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
    uint64_t uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80;   // VirtualPathingNodes size
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0;   // CurrentPathingNodes
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(const NiPoint3& arFrom, const NiPoint3& arTo, float afFromHeight, float afToHeight);
};

class CombatPathBuilder : public IPathBuilder {
public:
    bool FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const;

    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

extern const float real_7f7fffff;   // read-only float constant FLT_MAX (real name unknown); read from memory each time
extern const float real_41200000;   // read-only float constant 10.0 (real name unknown); used as the goal height

// src: PC_PDB_2019 0x1411e3cf0
bool CombatPathBuilder::FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
    const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const
{
    float fBestDistance = real_7f7fffff;
    for (const BSNavmeshEdgeLocation& rEdge : arEdgeArray) {
        float fDeltaX = arStartLocation.x - rEdge.Location.x;
        float fDeltaY = arStartLocation.y - rEdge.Location.y;
        float fDeltaZ = arStartLocation.z - rEdge.Location.z;
        float fDistance = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
        if (fDistance < fBestDistance) {
            float fGoalHeight = spSolution->bRequestGoalUnused ? real_41200000 : spRequest->fTargetHeight;
            if (CombatUtilities::CalculatePathingDistanceSquared(rEdge.Location, arLocation,
                    spRequest->ActorAttributes.fUnknown04, fGoalHeight) < afRadius * afRadius) {
                arCloseLocation = BSPathingLocation(rEdge.Location, rEdge.pNavMesh, rEdge.usTriangle);
                fBestDistance = fDistance;
            }
        }
    }
    // true when some edge point was accepted
    return !(fBestDistance >= real_7f7fffff);
}
}   // namespace ns_CombatPathBuilder_FindCloseLocation_BSScrapArray

// @f4 0x1411e40f0  game/ai/combat/CombatPathBuilder.cpp:941
namespace ns_CombatPathBuilder_CheckNavmeshPath {

struct BSNavmeshTriangle {
  char geometry[0x14];
  unsigned char uiFlags;
  char tail[3];
};

class BSNavmeshData {
public:
  char header[0x28];
  BSNavmeshTriangle *pTriangles;
};

struct BSFastNavmeshTriHandle {
  BSNavmeshData *pNavMesh;
  unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};

extern void BSPathingLocation_ctor(void *self) throw();
extern void BSPathingLocation_dtor(void *self) throw();

class BSPathingLocation {
public:
  NiPoint3 Location;
  float pad0c;
  char rest[0x20];
  BSPathingLocation() { BSPathingLocation_ctor(this); }
  ~BSPathingLocation() { BSPathingLocation_dtor(this); }
  bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &arRetLocation) const
      throw();
};

struct CombatPathingSearchPolicyStandard {
  CombatPathingRequest *pRequest;
  CombatPathingRequest* pState;
  bool bReverse;
  bool bAllowExtraRaycasts;
  bool bUseCustomCost;
  bool bPad13;
  bool bAvoidEdges;
  CombatPathingSearchPolicyStandard()
      : pRequest(0), pState(0), bReverse(false), bAllowExtraRaycasts(false),
        bUseCustomCost(true), bPad13(false), bAvoidEdges(false) {}
  void Setup(CombatPathingRequest *apRequest) throw();
};

extern const void *CheckNavmeshPathFilter_vftable[];
extern const void *BSPathing_CheckLineOfSightFilter_vftable[];

class BSPathing {
public:
  struct CheckLineOfSightFilter {
    const void *const *vtable;
  };
  bool CheckLineOfSightRadius(class BSPathingLocation &arStartLocation,
                              class BSPathingLocation &arGoalLocation,
                              float afRadius,
                              class BSPathingLocation &arOutLocation,
                              CheckLineOfSightFilter *apCenterFilter,
                              CheckLineOfSightFilter *apSideFilter,
                              bool abAllowExtraRaycasts) throw();
};

struct CheckNavmeshPathFilterBase : BSPathing::CheckLineOfSightFilter {
  __forceinline CheckNavmeshPathFilterBase() { vtable = CheckNavmeshPathFilter_vftable; }
};

struct CheckNavmeshPathFilter : CheckNavmeshPathFilterBase {
  CombatPathingSearchPolicyStandard policy;
  ~CheckNavmeshPathFilter() { vtable = BSPathing_CheckLineOfSightFilter_vftable; }
};

class BSPathingCellManager {
public:
  virtual void GetExteriorCellWidth();
  virtual void GetPathingCell();
  virtual void IsCloseTo();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual float GetHeight(const BSPathingLocation &arLocation);
};

class CombatPathingRequestData {
public:
  char header[0xc0];
  float fRadius;
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern BSPathingCellManager *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

class CombatPathBuilder : public IPathBuilder {
public:
  CombatPathingRequestData *spRequest;
  bool CheckNavmeshPath(BSPathingLocation &arStartLocation,
                        BSPathingLocation &arEndLocation);
};

// src: PC_PDB_2019 0x1411e40f0
bool CombatPathBuilder::CheckNavmeshPath(BSPathingLocation &arStartLocation,
                                         BSPathingLocation &arEndLocation) {
  bool bResult = false;
  BSPathingLocation endPathingLocation;
  BSFastNavmeshTriLocation endLocation;
  CheckNavmeshPathFilter filter;
  filter.policy.Setup(reinterpret_cast<CombatPathingRequest *>(spRequest));
  const bool bAllowExtraRaycasts = filter.policy.bAllowExtraRaycasts;
  const float fRadius = spRequest->fRadius;
  if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSightRadius(
          arStartLocation, arEndLocation, fRadius, endPathingLocation,
          &filter, 0, bAllowExtraRaycasts)) {
    if (endPathingLocation.GetFastNavMeshTriLocation(endLocation)) {
      if (endLocation.pNavMesh->pTriangles[endLocation.usTriangle]
              .uiFlags & 4) {
        float fHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetHeight(arEndLocation);
        float fMin = arEndLocation.Location.z;
        if (fMin >= fHeight)
          fMin = fHeight;
        if (endLocation.Location.z <= fMin)
          endLocation.Location.z = fMin;
      }
      float fDiff = arEndLocation.Location.z - endLocation.Location.z;
      if (fabsf(fDiff) < 180.0f)
        bResult = true;
    }
  }
  return bResult;
}
}   // namespace ns_CombatPathBuilder_CheckNavmeshPath

// @f4 0x1411e6c20  game/ai/combat/CombatPathBuilder.cpp:314
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearch_SetupSearch {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct FindTriangleForLocationFilter;
struct BSFastNavmeshTriLocation;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::QBuffer())[index]; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(Allocator::QBuffer())[index]) T(item);
        return index;
    }

    template<class A0, class A1> uint32_t Add(A0 arg0, A1 arg1);
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& source);
    BSPathingLocation(const NiPoint3& point, const BSPathingLocation& source);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& source);

    bool HasNavMeshData() const;
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& location) const;

    NiPoint3 Location;   // 0x00
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

class BSPathingNode : public BSPathingLocation
{
public:
    BSPathingNode(const BSPathingNode& source);
    bool IsTeleportDoorNode() const;

    uint64_t spActionAtNode_pPtr;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
};

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& source) : pNavMesh(source.pNavMesh), usTriangle(source.usTriangle) {}
    bool operator==(const BSFastNavmeshTriHandle& other) const { return usTriangle == other.usTriangle && pNavMesh == other.pNavMesh; }

    const BSNavmeshInfo* pNavMesh;   // 0x00
    unsigned short usTriangle;   // 0x08
};

struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriHandle Triangle;   // 0x00
    NiPoint3 Location;   // 0x10
};

struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& triangle, int edge) { Triangle.usTriangle = triangle.usTriangle; Triangle.pNavMesh = triangle.pNavMesh; iEdge = edge; }
    // Q14: builds an edge handle from a navmesh, a triangle index and an edge
    BSFastNavmeshEdgeHandle(const BSNavmeshInfo* navMesh, unsigned short triangle, int edge) { Triangle.usTriangle = triangle; Triangle.pNavMesh = navMesh; iEdge = edge; }

    BSFastNavmeshTriHandle Triangle;   // 0x00
    int iEdge;   // 0x10
};

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshTriLocation& triangle, int edge) : Edge(triangle.Triangle, edge), Location(triangle.Location) {}
    // Q14: builds an edge location from its parts
    BSFastNavmeshEdgeLocation(const BSNavmeshInfo* navMesh, unsigned short triangle, int edge, const NiPoint3& location) : Edge(navMesh, triangle, edge), Location(location) {}

    BSFastNavmeshEdgeHandle Edge;   // 0x00
    NiPoint3 Location;   // 0x18
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Filter(const BSNavmeshInfo* navmesh, unsigned short triangle) = 0;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char flags, float minimum, float maximum);
    bool Filter(const BSNavmeshInfo* navmesh, unsigned short triangle);

    unsigned char ucFlags;   // 0x08
    float fMinimum;   // 0x0c
    float fMaximum;   // 0x10
};

class BSPathingSolution
{
public:
    void FindClosestPointOnPath(const BSPathingLocation& location, float start, float& parameter, NiPoint3& point);
    // Q14: appends a node built from a location and a tangent
    void AddNode(const BSPathingLocation& location, const NiPoint3& point) { NodeArray.Add(location, point); }

    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;   // 0x90
};

template<> class BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* operator->() const { return pPtr; }
    operator BSPathingSolution*() const { return pPtr; }

    BSPathingSolution* pPtr;   // 0x0
};

class CombatPathingRequest
{
public:
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    BSPathingLocation StartLocation;   // 0x10
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t Goal_Location_pNavMesh;   // 0x68
    uint64_t Goal_Location_pNavMeshes;   // 0x70
    uint64_t Goal_Location_spCell_pPtr;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t ActorAttributes_spLockData_pPtr;   // 0xd0
    uint32_t ActorAttributes_uiData;   // 0xd8
    unsigned char ucNavmeshFlags;   // 0xdc
    uint8_t unkDD;   // 0xdd
    uint16_t unkDE;   // 0xde
    uint64_t unkE0;   // 0xe0
    uint64_t unkE8;   // 0xe8
    uint64_t unkF0;   // 0xf0
    uint64_t unkF8;   // 0xf8
    uint64_t spDefaultParameters_pPtr;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t OptionalStartArray_pBuffer;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint32_t hActor_iBits;   // 0x140
    uint32_t uiFlags;   // 0x144
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t spSearchArea_m_pObject;   // 0x158
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;   // 0x160

    // Q14: tests one bit of the request flags
    bool QFlag(uint32_t flag) const { return ((uiFlags >> flag) & 1) != 0; }
};

template<> class BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr;   // 0x0
};

class CombatPathBuilder
{
public:
    uint64_t unk00;   // 0x00
    uint64_t spRequest_pPtr;   // 0x08
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;   // 0x10
};


extern float BSPrecisionTimer_fFrequencyMSRecip;
extern float BSPrecisionTimer_fFrequencyMS;

class BSPathManager
{
public:
    BSPathManager();

    ~BSPathManager();

    static BSPathManager* QInstance()
    {
        static BSPathManager instance;
        return &instance;
    }

    // Q14: body as in the out-of-line copy of this member
    float QUpdateTimeRemaining() const
    {
        if (!iTimeBudget)
            return FLT_MAX;
        return (float)(iStartTime + iTimeBudget - BSPrecisionTimer::GetTimer()) * BSPrecisionTimer_fFrequencyMSRecip;
    }

    uint64_t pImpl;   // 0x00
    int64_t iStartTime;   // 0x08
    int64_t iTimeBudget;   // 0x10
};


namespace BSPathManagerUtils
{

    bool QIsTaskletThread();
}

// Q14: rounds a float up to the next whole number
inline float CeilFloat(float value)
{
    float result = (float)(int)value;
    if (result - value < 0.0f)
        result += 1.0f;
    return result;
}


template<class TNode, class TEdge>
class AStarNode
{
public:
    void* pParent;   // 0x00
    BSFastNavmeshTriLocation Location;   // 0x08
};

template<class TNode, class TEdge, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual void Unk08();
    virtual void Unk10();
    virtual AStarNode<TNode, TEdge>* AddStartNode(const BSFastNavmeshTriLocation& location, float cost);

    void ClearSearchData();

    // Q14: starts the search timer when a time limit is given
    void StartSearchTimer(float fSeconds)
    {
        if (fSeconds < FLT_MAX) {
            iSearchStartTime = BSPrecisionTimer::GetTimer();
            iSearchTimeLimit = (int64_t)(fSeconds * BSPrecisionTimer_fFrequencyMS);
        } else {
            iSearchTimeLimit = 0;
        }
    }

    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t ActorAttributes_spLockData_pPtr;   // 0xd0
    uint64_t ActorAttributes_uiData;   // 0xd8
    uint64_t unkE0;   // 0xe0
    uint64_t unkE8;   // 0xe8
    uint64_t unkF0;   // 0xf0
    uint64_t unkF8;   // 0xf8
    uint64_t spDefaultParameters_pPtr;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t pGoalNode;   // 0x118
    uint64_t OptionalStartArray_pBuffer;   // 0x120
    int64_t iSearchStartTime;   // 0x128
    int64_t iSearchTimeLimit;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t hActor_iBits;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t spSearchArea_m_pObject;   // 0x158
    uint64_t unk160;   // 0x160
};


class CombatNavmeshSearch;

// Q14: the search and node pointer that the edge test reads
struct SearchContext
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>** ppLastNode;
    CombatNavmeshSearch* pSearch;
};

// Q14: the references captured by the edge test passed to the raycast
struct MatchingEdgeTest
{
    const BSFastNavmeshTriLocation& location;
    bool& bFound;
    const BSFastNavmeshTriLocation& lastLocation;
    SearchContext& context;
    int& ilastEdge;
};

struct BSNavmeshRaycast
{
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& start, const NiPoint3& end) : pStart(&start), pEnd(&end) {}
    bool Cast(FindMatchingEdgeFunctorUseHandles& functor, MatchingEdgeTest& test, BSFastNavmeshEdgeLocation& start);

    const BSFastNavmeshEdgeLocation* pStart;
    const NiPoint3* pEnd;
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    void SetupSearch();

public:
    CombatPathBuilder* pBuilder;   // 0x168
    BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x170
};

// src: PC_PDB_2019 0x1411e6c20
void CombatNavmeshSearch::SetupSearch()
{
    FindMatchingEdgeFunctorUseHandles matcher;
    // Q14: the remaining time goes straight into the timer helper as a temporary, so the scale is applied in place
    StartSearchTimer(BSPathManagerUtils::QIsTaskletThread() ? FLT_MAX : BSPathManager::QInstance()->QUpdateTimeRemaining());

    if (pGoalNode)
        return;

    const BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>& spPath = spRequest->spPath;
    if (!spPath)
        return;

    NiPoint3 startLocation = NiPoint3::ZERO;
    float fcurrentParameter = 0.0f;
    const BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>& spNewPath = pBuilder->spPath;
    spPath->FindClosestPointOnPath(spRequest->StartLocation, 0.0f, fcurrentParameter, startLocation);

    uint32_t uiCurrent = fcurrentParameter > 0.0f ? (uint32_t)CeilFloat(fcurrentParameter) : 1;
    uint32_t uiStart = uiCurrent;

    if (spRequest->QFlag(19))
        return;

    uint32_t uiLast = 0xFFFFFFFF;
    for (int i = (int)spPath->NodeArray.size - 1; i >= 0 && uiLast == 0xFFFFFFFF; --i) {
        if (spPath->NodeArray[i].uiClientData & 8)
            uiLast = i;
    }

    BSPathingLocation startPathingLocation;
    if (uiLast != 0xFFFFFFFF && uiLast >= uiCurrent) {
        startPathingLocation = spPath->NodeArray[uiLast];
        startPathingLocation.ClearTriangleData();
        uiStart = uiLast + 1;
    } else {
        startPathingLocation = spRequest->StartLocation.HasNavMeshData() ? BSPathingLocation(spRequest->StartLocation) : BSPathingLocation(startLocation, spRequest->StartLocation);
    }

    FindTriangleForLocationTraversableFilter filter(spRequest->ucNavmeshFlags, 0.0f, 64.0f);
    BSFastNavmeshTriLocation triangleLocation;
    if (startPathingLocation.ResolveNavMeshInfo(filter) && startPathingLocation.GetFastNavMeshTriLocation(triangleLocation)) {
        BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator> locationArray;
        for (uint32_t i = uiStart; i < spPath->NodeArray.size; ++i) {
            if (spPath->NodeArray[i].IsTeleportDoorNode())
                break;
            BSPathingLocation currentPoint(spPath->NodeArray[i]);
            currentPoint.ClearTriangleData();
            BSFastNavmeshTriLocation pathLocation;
            if (!currentPoint.ResolveNavMeshInfo(filter) || !currentPoint.GetFastNavMeshTriLocation(pathLocation))
                break;
            locationArray.Add(pathLocation);
        }

        if (locationArray.size == spPath->NodeArray.size - uiStart) {
            if (uiCurrent < uiStart) {
                spNewPath->AddNode(BSPathingLocation(startLocation, spRequest->StartLocation), NiPoint3::ZERO);
                for (; uiCurrent < uiStart; ++uiCurrent)
                    spNewPath->NodeArray.Add(spPath->NodeArray[uiCurrent]);
            }

            ClearSearchData();
            int ilastEdge = -1;
            AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* plastNode = AddStartNode(triangleLocation, 0.0f);
            for (uint32_t i = 0; i < locationArray.size; ++i) {
                SearchContext context = { &plastNode, this };
                const BSFastNavmeshTriLocation& location = locationArray[i];
                const BSFastNavmeshTriLocation& lastLocation = plastNode->Location;
                // Q14: the last node's triangle index is read once, before the found flag, and reused for the start edge
                const BSFastNavmeshTriHandle& lastTriangle = lastLocation.Triangle;
                const unsigned short usLastTriangle = lastTriangle.usTriangle;
                bool bFound = false;
                if (!(usLastTriangle == location.Triangle.usTriangle && lastLocation.Triangle.pNavMesh == location.Triangle.pNavMesh)) {
                    MatchingEdgeTest test = { location, bFound, lastLocation, context, ilastEdge };
                    BSFastNavmeshEdgeLocation start(lastTriangle.pNavMesh, usLastTriangle, ilastEdge, lastLocation.Location);
                    BSNavmeshRaycast raycast(start, location.Location);
                    raycast.Cast(matcher, test, start);
                    if (!bFound)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_CombatNavmeshSearch_SetupSearch
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
