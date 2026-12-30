// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTSingletonImplicit.h"
#include "BSPathingLocation.h"
#include <stdlib.h>
#include <float.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "shared/IPathBuilder.h"
#include "shared/IPathBuilderTracker.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/MovementMessage.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingRestrictions.h"
#include "types/ScrapHeap.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshEdgeLocation.h"
#include "types/BSPathManager.h"
#include "types/BSNavmeshTriangle.h"
#include "enums/RAYCAST_REQUEST_TYPE.h"

// @f4 0x142520750  bspathfinding/BSPathBuilder.cpp:223
namespace ns_BSPathBuilder_BuildPath {
struct FindTriangleForLocationFilter;

class BSPathingLocation {
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&);
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    bool HasNavMeshData() const;

    enum FacingMode { kFaceAngle = 1 };
    union FacingFlags {
        uint8_t value;
        struct {
            uint8_t mode : 2;
            uint8_t options : 6;
        } bits;
    };

    void SetFacingMode(FacingMode mode) { facing.bits.mode = mode; }

    float position[3];
    const BSNavmeshInfo* primaryNavmesh;
    const BSNavmeshInfo* secondaryNavmesh;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t navmeshFlags;
    FacingFlags facing;
};

class BSPathingStart : public BSPathingLocation {
public:
    void SetLocation(const BSPathingLocation& location) {
        const uint8_t facingFlags = facing.value;
        BSPathingLocation::operator=(location);
        facing.value = facingFlags;
    }

    float facingAngle;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float maxRise;
    float maxDrop;
    uint8_t traversalFlags;
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float waterHeight, uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float waterHeight;
    bool allowSwimming;
};

class BSPathingCellManager {
    // The base interface entries before GetWaterHeight are not used here.
    virtual void UnmappedSlot0() = 0;
    virtual void UnmappedSlot1() = 0;
    virtual void UnmappedSlot2() = 0;
    virtual void UnmappedSlot3() = 0;
    virtual void UnmappedSlot4() = 0;
    virtual void UnmappedSlot5() = 0;
    virtual void UnmappedSlot6() = 0;
    virtual void UnmappedSlot7() = 0;
    virtual void UnmappedSlot8() = 0;

public:
    virtual float GetWaterHeight(const BSPathingLocation&) const = 0;
};

extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern __declspec(thread) uint32_t etMemContextS;

class ScopedPathingMemoryContext {
public:
    ScopedPathingMemoryContext() : savedContext(etMemContextS) { etMemContextS = kPathing; }
    ~ScopedPathingMemoryContext() { etMemContextS = savedContext; }

private:
    enum { kPathing = 74 };
    uint32_t savedContext;
};

class IPathBuilderTracker {
public:
    void Message(const char*, ...);
    void MessageWithPathingLocation(const BSPathingLocation&, const char*, ...);
};

class NullPathBuilderTracker : public IPathBuilderTracker {};


void IPathBuilderTracker_Error(IPathBuilderTracker*, const char*, ...);

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    IPathBuilderTracker& GetPathBuilderTracker() const;

    struct OptionalStarts : BSTArrayHeapAllocator, BSTArrayBase {
        BSPathingStart& Back() const { return static_cast<BSPathingStart*>(data)[size - 1]; }
        void PopBack() {
            Back().~BSPathingStart();
            --size;
        }
    };

    uint32_t intrusiveRefCount;
    BSPathingStart start;
    float startParameters[4];
    BSPathingLocation destination;
    uint8_t destinationAndActorParameters[0x32];
    uint16_t searchFlags;
    uint8_t smoothingParameters[0x20];
    uint8_t traversalFlags;
    uint8_t avoidanceParameters[0x43];
    OptionalStarts optionalStarts;

    bool SnapDestinationToNavmesh() const {
        const unsigned int snapDestinationBit = 10;
        return ((searchFlags >> snapDestinationBit) & 1) != 0;
    }
};

class BSPathingSolution {
public:
    uint32_t intrusiveRefCount;
    uint8_t virtualPathStorage[0x7c];
    uint32_t virtualNodeCount;
    uint8_t detailedPathStorage[0x28];
    bool allowPartialPath;
};

class BSPathBuilder {
public:
    virtual ~BSPathBuilder();
    virtual bool BuildPath();

private:
    bool BuildHighLevelPath(const BSNavmeshInfo*, const BSNavmeshInfo*);
    bool BuildDetailedPath(uint32_t);

    static IPathBuilderTracker& GetTracker(const BSPathingRequest* pathRequest) {
        if (pathRequest) {
            return pathRequest->GetPathBuilderTracker();
        }
        return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    BSPathingLocation origin;
    BSPathingRequest* request;
    BSPathingSolution* solution;
};

static_assert(sizeof(BSPathingLocation) == 0x30, "pathing location layout");
static_assert(sizeof(BSPathingStart) == 0x38, "optional path start layout");
static_assert(sizeof(FindTriangleForLocationTraversableFilter) == 0x18, "traversal filter layout");
static_assert(sizeof(FindTriangleForLocationWaterFilter) == 0x20, "water filter layout");

// src: PC_PDB_2019 0x142520750
bool BSPathBuilder::BuildPath() {
    ScopedPathingMemoryContext memoryContext;
    bool builtPath = false;

    if (request && solution) {
        origin.ClearTriangleData();
        request->destination.ClearTriangleData();

        const float maxDrop = 64.0f;
        const uint8_t originTraversalFlags = request->traversalFlags;
        const float originWaterHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetWaterHeight(origin);
        FindTriangleForLocationWaterFilter originWaterFilter(originWaterHeight, originTraversalFlags, 0.0f, maxDrop);

        const uint8_t destinationTraversalFlags = request->traversalFlags;
        const float destinationWaterHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetWaterHeight(request->destination);
        FindTriangleForLocationWaterFilter destinationWaterFilter(
            destinationWaterHeight, destinationTraversalFlags, 0.0f, maxDrop);

        if (solution->virtualNodeCount == 0) {
            const BSNavmeshInfo* originNavmesh = nullptr;
            const BSNavmeshInfo* destinationNavmesh = nullptr;

            GetTracker(request).Message("Building New Path");
            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            BSPathingRequest* destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");
            GetTracker(request).Message("Resolving Navmesh Infos");

            if (origin.ResolveNavMeshInfo(originWaterFilter)) {
                originNavmesh = origin.GetBestNavMeshInfo();
            }
            while (!origin.HasNavMeshData() && request->optionalStarts.size > 0) {
                request->start.SetLocation(request->optionalStarts.Back());
                origin = request->optionalStarts.Back();
                if (request->optionalStarts.Back().facing.bits.mode == BSPathingLocation::kFaceAngle) {
                    BSPathingRequest* currentRequest = request;
                    currentRequest->start.facingAngle = currentRequest->optionalStarts.Back().facingAngle;
                    currentRequest->start.SetFacingMode(BSPathingLocation::kFaceAngle);
                }
                request->optionalStarts.PopBack();

                if (origin.ResolveNavMeshInfo(originWaterFilter)) {
                    originNavmesh = origin.GetBestNavMeshInfo();
                }
            }

            if (request->SnapDestinationToNavmesh()) {
                FindTriangleForLocationTraversableFilter traversalFilter(request->traversalFlags, 0.0f, maxDrop);
                request->destination.ResolveToClosestNavmeshAndTriangle(traversalFilter);
            }
            if (request->destination.ResolveNavMeshInfo(destinationWaterFilter)) {
                destinationNavmesh = request->destination.GetBestNavMeshInfo();
            }

            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");

            builtPath = BuildHighLevelPath(originNavmesh, destinationNavmesh) && solution->virtualNodeCount > 1;
            if (!builtPath) {
                if (request) {
                    IPathBuilderTracker_Error(&request->GetPathBuilderTracker(), "Cannot build High-level path");
                } else {
                    IPathBuilderTracker_Error(&BSTSingletonImplicit<NullPathBuilderTracker>::QInstance(),
                                  "Cannot build High-level path");
                }
            }
        } else if (solution->virtualNodeCount > 1) {
            origin.ResolveNavMeshInfo(originWaterFilter);
            request->destination.ResolveNavMeshInfo(destinationWaterFilter);
            builtPath = true;
        } else {
            solution->allowPartialPath = false;
        }

        if (builtPath || solution->allowPartialPath) {
            GetTracker(request).Message("Building Detailed Path");
            const bool builtDetailedPath = BuildDetailedPath(0);
            builtPath = builtPath && builtDetailedPath;
        }
    }
    return builtPath;
}
}   // namespace ns_BSPathBuilder_BuildPath

// @f4 0x142521d00  bspathfinding/BSPathBuilder.cpp:542
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_BuildNavMeshInfoPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingLockData;
class BSPathingDoor;

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        RefManager<T>::Acquire(arRhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSPathingDoor
class BSPathingDoor : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingDoor();
    virtual void Unused08() = 0;
    virtual void Unused10() = 0;
    virtual void Unused18() = 0;
    virtual void Unused20() = 0;
    virtual void Unused28() = 0;
    virtual void Unused30() = 0;
    virtual void Unused38() = 0;
    virtual void Unused40() = 0;
    virtual void Unused48() = 0;
    // the door's location on the side the path arrives from, and on the side it leaves to
    virtual bool GetThisSideLocation(BSPathingLocation& arLocation) const = 0;
    virtual bool GetOtherSideLocation(BSPathingLocation& arLocation) const = 0;
};

// src: PC_PDB_2019 BSPathingLockData
class BSPathingLockData : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingLockData();
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        if (auiCount)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + auiStart;
            for (uint64_t i = auiCount; i; --i, ++pItem)
                pItem->~T();
        }
    }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    template <class A> unsigned int Add(A aArg);
    template <class A, class B> unsigned int Add(A aArg1, B aArg2);
    template <class A, class B, class C> unsigned int Add(A aArg1, B aArg2, C aArg3);
};

// src: PC_PDB_2019 BSNavmeshInfoPathBase<BSScrapArrayAllocator>
template <class Allocator> struct BSNavmeshInfoPathBase
{
    BSTArray<const BSNavmeshInfo*, Allocator> Infos;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, Allocator> Doors;
};

// src: PC_PDB_2019 BSScrapNavmeshInfoPath
struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator>
{
    BSScrapNavmeshInfoPath();
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo* apNavmeshInfo, const NiPoint3& arLocation,
                                       const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor);
    unsigned int AddVirtualPathingNode(const NiPoint3& arLocation, const BSNavmeshInfo* apNavmeshInfo);

    // Q14: inline copies of the two AddVirtualPathingNode bodies; the loop's calls are inlined, the first door's are not
    unsigned int AddDoorNodes(const BSNavmeshInfo* apInfo, const NiPoint3& arThisSide,
                              const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
    {
        return VirtualPathingNodes.Add(apInfo, arThisSide, arspDoor);
    }
    unsigned int AddOtherSideNode(const NiPoint3& arOtherSide, const BSNavmeshInfo* apInfo)
    {
        return VirtualPathingNodes.Add(arOtherSide, apInfo);
    }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<void*, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};


// src: PC_PDB_2019 NullPathBuilderTracker
class NullPathBuilderTracker : public IPathBuilderTracker
{
};


// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
  public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};



// src: PC_PDB_2019 BSPathingActorAttributes
class BSPathingActorAttributes
{
  public:

    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    // bits 2-3: 1 when locked doors may be opened, 2 when doors are ignored
    union
    {
        unsigned int uiData;
        struct
        {
            unsigned char uiSearchType : 2;
            unsigned char uiDoorMode : 2;
        };
    };
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    IPathBuilderTracker& GetPathBuilderTracker() const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019 BSPathing
class BSPathing
{
  public:
    enum DOOR_LOCK_DISPOSITION
    {
        DOORS_LOCKED = 0,
        DOORS_UNLOCKABLE = 1
    };

    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apLockData, const NiPoint3& arStart,
                                                   const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoal,
                                                   const BSNavmeshInfo* apGoalMesh, BSScrapNavmeshInfoPath& arPath,
                                                   DOOR_LOCK_DISPOSITION aeDisposition);
};

// The pathing singleton.
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// The error reported when no navmesh path joins start and goal.
extern const char str_BuildNavMeshInfoPath_returning_only_1_Vi[];
void IPathBuilderTracker_Error(IPathBuilderTracker* apTracker, const char* apFormatString, ...);  // IPathBuilderTracker::Error


// src: PC_PDB_2019 BSPathBuilder
class BSPathBuilder : public IPathBuilder
{
  public:
    IPathBuilderTracker& QPathBuilderTracker() const
    {
        if (spRequest)
            return spRequest->GetPathBuilderTracker();
        return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

  private:
    bool BuildNavMeshInfoPath(const BSNavmeshInfo* apStartMesh, const BSNavmeshInfo* apGoalMesh);

    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;
};

// src: PC_PDB_2019 BSPathBuilder::BuildNavMeshInfoPath
bool BSPathBuilder::BuildNavMeshInfoPath(const BSNavmeshInfo* apStartMesh, const BSNavmeshInfo* apGoalMesh)
{
    BSScrapNavmeshInfoPath infoPath;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    if ((spRequest->ActorAttributes.uiData & 0xc) != 8)
        spLockData = spRequest->ActorAttributes.spLockData;
    bool bResult = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildNavmeshInfoPathUsingPrecomputedPaths(
        spLockData.get(), StartLocation.Location, apStartMesh, spRequest->Goal.Location.Location, apGoalMesh, infoPath,
        spRequest->ActorAttributes.uiDoorMode == 1 ? BSPathing::DOORS_UNLOCKABLE : BSPathing::DOORS_LOCKED);

    if (infoPath.Infos.QSize() >= 2)
    {
        spSolution->VirtualPathingNodes.Add(BSPathingLocation(StartLocation));

        if (infoPath.Doors[0])
        {
            BSPathingLocation thisSideDoorLoc;
            BSPathingLocation otherSideDoorLoc;
            if (infoPath.Doors[0]->GetThisSideLocation(thisSideDoorLoc) &&
                infoPath.Doors[0]->GetOtherSideLocation(otherSideDoorLoc))
            {
                spSolution->AddVirtualPathingNode(infoPath.Infos[0], thisSideDoorLoc.Location, infoPath.Doors[0]);
                spSolution->AddVirtualPathingNode(otherSideDoorLoc.Location, infoPath.Infos[1]);
            }
            else
            {
                IPathBuilderTracker_Error(&QPathBuilderTracker(), "Found an invalid Teleport Door location");
                bResult = false;
            }
        }

        bool bValidDoors = true;
        for (unsigned int i = 1; i < infoPath.Infos.QSize() - 1; ++i)
        {
            if (!bValidDoors)
                break;
            if (infoPath.Doors[i])
            {
                BSPathingLocation thisSideDoorLoc;
                BSPathingLocation otherSideDoorLoc;
                if (infoPath.Doors[i]->GetThisSideLocation(thisSideDoorLoc) &&
                    infoPath.Doors[i]->GetOtherSideLocation(otherSideDoorLoc))
                {
                    spSolution->AddDoorNodes(infoPath.Infos[i], thisSideDoorLoc.Location, infoPath.Doors[i]);
                    spSolution->AddOtherSideNode(otherSideDoorLoc.Location, infoPath.Infos[i + 1]);
                }
                else
                {
                    IPathBuilderTracker_Error(&QPathBuilderTracker(), "Found an invalid Teleport Door location");
                    bValidDoors = false;
                }
            }
            else if (i < infoPath.Infos.QSize() - 2 || !infoPath.Doors[i - 1])
            {
                spSolution->VirtualPathingNodes.Add(infoPath.Infos[i]);
            }
        }

        if (!bValidDoors)
            bResult = false;
        if (bResult)
            spSolution->VirtualPathingNodes.Add(BSPathingLocation(spRequest->Goal.Location));
        else
            spSolution->bIncompletePath = spSolution->VirtualPathingNodes.QSize() > 1;
    }
    else if (infoPath.Infos.QSize() == 1 && !bResult)
    {
        IPathBuilderTracker_Error(&QPathBuilderTracker(), str_BuildNavMeshInfoPath_returning_only_1_Vi);
    }

    return bResult;
}
}   // namespace ns_BSPathBuilder_BuildNavMeshInfoPath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142522350  bspathfinding/BSPathBuilder.cpp:664
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_FindLoadedNodeIndices {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142522350 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingSpace;
class BSPathingStreamWrite;
class BSPathingNumericIDVisitor;
class BSTArrayHeapAllocator;
class IDebugText;
class ScrapHeap;
class bhkWorld;
template <class T, class TAllocator> class BSTArray;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (struct)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, primary vtable slots 0 to 11; the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite&) const = 0;
    virtual void Read(BSPathingStreamRead&) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor&) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bhkWorld* GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
    virtual bool QLoaded() const = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) const = 0;

    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (members, GetCell)
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    uint8_t unknown00c[4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[4];
};

class MovementMessage;

// src: PDB 1.10.155 (members, IsVirtualTeleportDoorNode; the size, 0x38)
class BSVirtualPathingNode
{
public:
    bool IsVirtualTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

// src: PDB 1.10.155 (struct, members, the constructor, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize();

    unsigned int QAllocSize() const;

    void* QBuffer();
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template, the buffer union, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const;
    void* QBuffer();
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate();

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class BSTArray over the allocator and the kit base: the const subscript)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template, base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumeration FLAGS, the enumerators)
struct BSPathingSearchParameters
{
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS = 2,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 0x10,
        AVOID_PREFERRED_PATH = 0x20,
        MUST_QUEUE = 0x40,
        CAN_SHORTCUT = 0x80,
        ALLOW_UNATTACHED_CELL = 0x100,
        PROCESS_SYNCHRONOUSLY = 0x200,
        RESOLVE_GOAL_TO_CLOSEST = 0x400
    };

    bool QFlag(FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

// src: PDB 1.10.155 (class, base, members, QAllowUnattachedCell; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText*) const;
    virtual bool UpdateRequest();

    bool QAllowUnattachedCell() const { return SearchParameters.QFlag(BSPathingSearchParameters::ALLOW_UNATTACHED_CELL); }

    uint8_t unknown00c[4];
    uint8_t unknown010[0x38];
    uint8_t unknown048[0x50];
    uint8_t unknown098[0x18];
    BSPathingSearchParameters SearchParameters;
    uint8_t unknown0bc[0x84];
};

// src: PDB 1.10.155 (class, base, members; the size, 0xb0)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[4];
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    uint8_t unknown088[0x28];
};

// src: PDB 1.10.155 (interface, primary vtable slots 1 and 2)
class IPathBuilder
{
public:
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
};

// src: PDB 1.10.155 (class, base, members; the size, 0x58)
class BSPathBuilder : public IPathBuilder
{
public:
    bool BuildPath();
    bool CheckSearchFinished() const;

private:
    bool FindLoadedNodeIndices(unsigned int aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex);

    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;
    uint8_t unknown051[7];
};

// src: PC_PDB_2019 0x142522350
bool BSPathBuilder::FindLoadedNodeIndices(unsigned int aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex)
{
    // Q14: the counted copy of the first node's cell, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell = spSolution->VirtualPathingNodes[aiFirstHighLevelNode].Location.GetCell();
    bool bLoadedNodesFound = false;
    if (spCell.GetPtr() && (spCell->QAttached() || (spCell->QLoaded() && spRequest->QAllowUnattachedCell())))
    {
        arFirstLoadedNodeIndex = aiFirstHighLevelNode;
        arLastLoadedNodeIndex = aiFirstHighLevelNode + 1;
        bLoadedNodesFound = true;

        bool bDone = false;
        for (; arLastLoadedNodeIndex < (int)spSolution->VirtualPathingNodes.size && !bDone; ++arLastLoadedNodeIndex)
        {
            // Q14: the counted copy of this node's cell, kept for the bytes (the PDB lists no such local)
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spNodeCell = spSolution->VirtualPathingNodes[arLastLoadedNodeIndex].Location.GetCell();
            if (spNodeCell.GetPtr() && (spNodeCell->QAttached() || (spCell->QLoaded() && spRequest->QAllowUnattachedCell())))
            {
                if (spSolution->VirtualPathingNodes[arLastLoadedNodeIndex].IsVirtualTeleportDoorNode()) bDone = true;
            }
            else
            {
                --arLastLoadedNodeIndex;
                bDone = true;
            }
        }
        --arLastLoadedNodeIndex;
    }
    return bLoadedNodesFound;
}
}   // namespace ns_BSPathBuilder_FindLoadedNodeIndices
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142523780  bspathfinding/BSPathBuilder.cpp:1805
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_AddNodesFromNavMesh {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;

template <class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

template <class K, class V> class BSTScrapHashMap;

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};

extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &arOther);
extern BSPathingLocation *BSPathingLocation_ctor_BSFastNavmeshTriLocation(BSPathingLocation *self, const BSFastNavmeshTriLocation &arTriLocation);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern void BSPathingLocation_SetLocation(BSPathingLocation *self, const NiPoint3 &arLocation);
extern void BSPathingLocation_SetTriangleIndex(BSPathingLocation *self, unsigned short aiTriIndex);
extern void BSPathingLocation_SetNavMeshInfo(BSPathingLocation *self, const BSNavmeshInfo *apNavMeshInfo);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);

// Each smoothing location owns its cell until the search leaves its scope.
struct ScopedLocation : BSPathingLocation {
  explicit ScopedLocation(const BSPathingLocation &arOther) { BSPathingLocation_ctor_2(this, arOther); }
  explicit ScopedLocation(const BSFastNavmeshTriLocation &arTriLocation) { BSPathingLocation_ctor_BSFastNavmeshTriLocation(this, arTriLocation); }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
  NiPoint3 Tangent;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(unsigned int auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    T *pItem = static_cast<T *>(this->QBuffer());
    if (pItem) {
      if (size) {
        size_t uiCount = size;
        do {
          pItem->~T();
          ++pItem;
        } while (--uiCount);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->QBuffer())[auiIndex]; }
  unsigned int GetSize() const { return size; }
  T *GetLast() { return !size ? 0 : &static_cast<T *>(this->QBuffer())[size - 1]; }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class T, unsigned int N> class BSTSmallArray {
public:
  unsigned int uiCapacity;
  union {
    T *pHeapBuffer;
    char LocalBuffer[sizeof(T) * N];
  };
  unsigned int uiSize;
};

class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};

class BSPathingSolution {
public:
  unsigned int uiRefCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
  bool bRequestGoalUnused;
};

class IPathBuilderTracker {
public:
  virtual void reserved0();
  virtual void TrackMessageWithPathingLocation();
  virtual void TrackMessage();
  virtual void ReportTriangles(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                                  const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks);
  void Message(const char *apFormatString, ...);
};
// Separate tracker entry points report errors and warnings.
extern void IPathBuilderTracker_Error(IPathBuilderTracker *self, const char *apFormatString, ...);
extern void IPathBuilderTracker_Warning(IPathBuilderTracker *self, const char *apFormatString, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};
struct BSPathingLockData {
  virtual ~BSPathingLockData();
  volatile long refCount;
};

struct BSPathSmootherRayCastParams {
  float fCost;
  BSPathingLockData *pFilter;
  bool bCheckHeight;
  bool bUseCost;
  BSPathSmootherRayCastParams() : pFilter(0) {}
  ~BSPathSmootherRayCastParams() {
    BSPathingLockData *p = pFilter;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

struct IPathSmootherRayCast {
  virtual ~IPathSmootherRayCast();
};
class PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast {
public:
  PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams &arParams);
  virtual ~PathSmootherRayCastUsePreferredTris();
  unsigned char rayCastData[0x18];
};

struct BSPathingAvoidNodeArray;
class BSPathingRequest {
public:
  IPathBuilderTracker &GetPathBuilderTracker() const;
  void GetSmoothingParameters(BSPathSmootherRayCastParams &arOutParams) const;

  unsigned char beforeGoal[0x58];
  BSPathingLocation GoalLocation;               // Goal.Location, 0x58
  unsigned char beforeAvoidNodes[0x10];
  BSPathingAvoidNodeArray *spAvoidNodeArray;    // Restrictions.spAvoidNodeArray, 0x98
  unsigned char beforeRetryCount[0x18];
  unsigned short uiRetryCount;                  // SearchParameters.uiRetryCount, 0xb8
  unsigned short uiSearchFlags;                 // SearchParameters.uiFlags
  bool TestSearchFlag(unsigned int bit) const { return ((uiSearchFlags >> bit) & 1) != 0; }
  unsigned char beforeOptionalStarts[0x64];
  BSTArray<int, BSTArrayHeapAllocator> OptionalStartArray;   // 0x120
};

class BSPathing {
public:
  bool PiecewiseSmoothPath(BSPathingRequest &arRequest, BSPathingSolution &arSolution,
                           IPathSmootherRayCast &arPreferredRayCast, const NiPoint3 &arStartLocation,
                           const NiPoint3 &arGoalLocation, BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                           const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks) const;
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern bool bUseStraightLineCheckFirst_uValue_str;
extern unsigned int uSmallNavmeshInfoPathSC_uValue_str;
// The distance check reads its extra radius from memory on each pass.
extern const float real_43800000;

// BSNavmesh::QNavmeshInfo
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *self);
// `anonymous namespace'::AddLoadedPathMeshes
extern void AddLoadedPathMeshes(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSPathingSolution &arPathSoFar, unsigned int auiFirstLoadedVirtualNode,
                          unsigned int auiLastLoadedVirtualNode,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::AddConnectedPreferredMeshes
extern void AddConnectedPreferredMeshes(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSNavmeshInfo &arOriginInfo, const NiPoint3 &arOrigin,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::UseAllLoadedNavmeshes
extern void UseAllLoadedNavmeshes(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::CheckEndLocationAgainstHighLevelPath
enum CHECK_END_LOCATION_RESULT { CHECK_END_FAR, CHECK_END_CLOSE, CHECK_END_WITHIN_RADIUS };
extern CHECK_END_LOCATION_RESULT CheckEndLocationAgainstHighLevelPath(const BSPathingRequest &arRequest,
                                               const BSPathingSolution &arPathSoFar,
                                               unsigned int auiLastLoadedVirtualNode,
                                               const NiPoint3 &arEndLocation, float afAdditionalRadius);
// `anonymous namespace'::MakePathFromNodeCenters
extern void MakePathFromNodeCenters(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, BSPathingSolution &arPathSoFar);

class BSPathBuilder : public IPathBuilder {
  enum ADD_NODES_FROM_NAVMESH_RESULT {
    ADD_NODES_NONE = -1,
    ADD_NODES_SUCCESS = 0,
    ADD_NODES_INCOMPLETE = 1,
    ADD_NODES_FAILED = 2
  };

  bool TryBuildStraightPath(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation);
  bool RunNavMeshSearch(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                        BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
                        const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos);
  ADD_NODES_FROM_NAVMESH_RESULT
  AddNodesFromNavMesh(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                      unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex,
                      const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
  IPathBuilderTracker &GetTracker() {
    return spRequest.pPtr ? spRequest->GetPathBuilderTracker()
                          : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  BSPathingLocation StartLocation;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spSolution;
  ScrapHeap *pScrapHeap;
  bool bPathUpdate;
};

// src: PC_PDB_2019 0x142523780
BSPathBuilder::ADD_NODES_FROM_NAVMESH_RESULT BSPathBuilder::AddNodesFromNavMesh(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation, unsigned int aiFirstVirtualNodeIndex,
    unsigned int aiLastVirtualNodeIndex,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes) {
  ADD_NODES_FROM_NAVMESH_RESULT eResult = ADD_NODES_NONE;
  if (bUseStraightLineCheckFirst_uValue_str && !spRequest->spAvoidNodeArray && !(spRequest->GoalLocation.uiClientData & 0xC)) {
    GetTracker().Message("Running straight-line check first");
    if (TryBuildStraightPath(aStartLocation, aGoalLocation)) {
      GetTracker().Message("Straight-line check succeeded");
      eResult = ADD_NODES_SUCCESS;
    } else {
      GetTracker().Message("Straight-line check failed, using navmesh search");
    }
  }
  if (eResult == ADD_NODES_NONE) {
    GetTracker().Message("Running navmesh search");

    BSScrapArray<BSFastNavmeshEdgeHandle> BadNodes(32);
    unsigned short usNumPasses = spRequest->uiRetryCount;
    if (usNumPasses > 5)
      usNumPasses = 5;
    else if (usNumPasses < 1)
      usNumPasses = 1;
    BSScrapArray<const BSNavmeshInfo *> detailedPathInfos(spSolution->VirtualPathingNodes.uiSize);

    const unsigned short iNumPasses = usNumPasses;
    bool bDone = false;
    for (unsigned short usPass = 0; usPass < iNumPasses; ++usPass) {
      if (bDone)
        break;
      GetTracker().Message("Pass %u of %u", usPass, iNumPasses);
      BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
      BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
      ScopedLocation smoothingStartLocation(aStartLocation);
      ScopedLocation smoothingGoalLocation(aGoalLocation);
      bool bAttemptSmoothing = true;

      if (usPass == 0) {
        AddLoadedPathMeshes(detailedPathInfos, *spSolution.pPtr, aiFirstVirtualNodeIndex, aiLastVirtualNodeIndex,
                      aspLoadedNavmeshes);
        if (detailedPathInfos.size == 0) {
          UseAllLoadedNavmeshes(detailedPathInfos, aspLoadedNavmeshes);
        } else if (detailedPathInfos.size <= uSmallNavmeshInfoPathSC_uValue_str) {
          const BSNavmeshInfo *pStartInfo = detailedPathInfos[0];
          const BSNavmeshInfo *pGoalInfo = detailedPathInfos[detailedPathInfos.size - 1];
          if (pStartInfo && pGoalInfo) {
            AddConnectedPreferredMeshes(detailedPathInfos, *pStartInfo, aStartLocation.Location, aspLoadedNavmeshes);
            AddConnectedPreferredMeshes(detailedPathInfos, *pGoalInfo, aGoalLocation.Location, aspLoadedNavmeshes);
          }
        }
      } else if (usPass == 1) {
        UseAllLoadedNavmeshes(detailedPathInfos, aspLoadedNavmeshes);
      }

      if (detailedPathInfos.size == 0) {
        bAttemptSmoothing = false;
        eResult = ADD_NODES_FAILED;
        IPathBuilderTracker_Error(&GetTracker(), "Search did not find any loaded navmeshes to use for detailed path");
        bDone = true;
      } else {
        bool bSearchSucceeded =
            RunNavMeshSearch(aStartLocation, aGoalLocation, BadNodes, nodes, links, detailedPathInfos);
        if (bSearchSucceeded)
          GetTracker().Message("Triangle search succeeded and returned %u triangles", nodes.GetSize());
        else
          GetTracker().Message("Triangle search failed, but returned %u triangles", nodes.GetSize());

        if (nodes.GetSize()) {
          if (spRequest->OptionalStartArray.size > 0) {
            BSPathingLocation_SetLocation(&smoothingStartLocation, nodes[0].Location);
            BSPathingLocation_SetTriangleIndex(&smoothingStartLocation, nodes[0].usTriangle);
            BSPathingLocation_SetNavMeshInfo(&smoothingStartLocation, BSNavmesh_QNavmeshInfo(nodes[0].pNavmesh));
          }
          ScopedLocation lastLoc(nodes[nodes.GetSize() - 1]);
          if (!bSearchSucceeded) {
            CHECK_END_LOCATION_RESULT eEnd = CheckEndLocationAgainstHighLevelPath(*spRequest.pPtr, *spSolution.pPtr,
                                                           aiLastVirtualNodeIndex, lastLoc.Location, real_43800000);
            if (eEnd == CHECK_END_WITHIN_RADIUS) {
              BSPathingLocation_operator_assign(&smoothingGoalLocation, lastLoc);
              GetTracker().Message("Incomplete triangle path ends within goal radius, will attempt to smooth it");
            } else if (eEnd == CHECK_END_CLOSE) {
              GetTracker().Message("Incomplete triangle path is close to goal radius, will attempt to smooth it");
            } else if (usPass == 0) {
              bAttemptSmoothing = false;
              IPathBuilderTracker_Warning(&GetTracker(), "Triangle Search failed, will try to use more navmeshes");
            } else {
              bDone = true;
              IPathBuilderTracker_Error(&GetTracker(), "Triangle search failed and incomplete path ends too far from goal point");
            }
          }
        } else {
          bAttemptSmoothing = false;
          if (usPass == 0) {
            IPathBuilderTracker_Warning(&GetTracker(),
                          "Triangle Search failed and returned 0 triangles, will try to use more navmeshes");
          } else {
            eResult = ADD_NODES_FAILED;
            bDone = true;
            IPathBuilderTracker_Error(&GetTracker(), "Triangle search failed and returned 0 triangles");
          }
        }
        GetTracker().ReportTriangles(nodes, links);
      }
      bDone = bDone || usPass == iNumPasses - 1;

      if (bAttemptSmoothing) {
        GetTracker().Message("Running Pathsmoother");
        unsigned int uiPrevNodeCount = spSolution->CurrentPathingNodes.size;
        unsigned int uiPrevBadNodeCount = BadNodes.GetSize();
        bool bSmoothed;
        {
          BSPathSmootherRayCastParams params;
          spRequest->GetSmoothingParameters(params);
          PathSmootherRayCastUsePreferredTris preferredRayCast(params);
          bSmoothed = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->PiecewiseSmoothPath(*spRequest.pPtr, *spSolution.pPtr, preferredRayCast,
                                                         smoothingStartLocation.Location,
                                                         smoothingGoalLocation.Location, BadNodes, nodes, links);
        }
        if (bSmoothed)
          GetTracker().Message("Path Smoothing completed");
        else
          IPathBuilderTracker_Warning(&GetTracker(), "Path Smoothing failed and returned %u bad nodes", BadNodes.GetSize());

        if (spSolution->CurrentPathingNodes.size > 1) {
          BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
          if (CheckEndLocationAgainstHighLevelPath(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex, pLastNode->Location.Location,
                            0.0f) == CHECK_END_WITHIN_RADIUS) {
            bDone = true;
            eResult = ADD_NODES_SUCCESS;
            if (!bSmoothed)
              GetTracker().Message("End of smoothed path is within goal radius, path completed");
          } else if (!bDone && (usPass <= 0 || BadNodes.GetSize() > uiPrevBadNodeCount)) {
            bDone = false;
            while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
              BSPathingSolution *solution = spSolution.pPtr;
              solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
            }
            GetTracker().Message("Trying the search again");
          } else {
            bDone = true;
            if (spRequest->uiSearchFlags & 1) {
              eResult = ADD_NODES_INCOMPLETE;
              IPathBuilderTracker_Warning(&GetTracker(), "End of smoothed path is NOT within goal radius, path is incomplete");
            } else {
              while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                BSPathingSolution *solution = spSolution.pPtr;
                solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
              }
              eResult = ADD_NODES_FAILED;
              IPathBuilderTracker_Error(&GetTracker(), "End of smoothed path is NOT within goal radius, and incomplete paths "
                                           "are not allowed, path failed");
            }
          }
        } else if (bDone) {
          if (spRequest->TestSearchFlag(2)) {
            MakePathFromNodeCenters(nodes, *spSolution.pPtr);
            if (spSolution->CurrentPathingNodes.size > 1) {
              BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
              IPathBuilderTracker_Warning(&GetTracker(), "Smoothing failed but request allows ignoring it, using triangle centers");
              if (CheckEndLocationAgainstHighLevelPath(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex,
                                pLastNode->Location.Location, 0.0f) == CHECK_END_WITHIN_RADIUS) {
                eResult = ADD_NODES_SUCCESS;
                GetTracker().Message("Last triangle center is within goal radius, path succeeded");
              } else if (spRequest->uiSearchFlags & 1) {
                eResult = ADD_NODES_INCOMPLETE;
                IPathBuilderTracker_Warning(&GetTracker(), "Last triangle center is NOT within goal radius, path incomplete");
              } else {
                while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                  BSPathingSolution *solution = spSolution.pPtr;
                  solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
                }
                eResult = ADD_NODES_FAILED;
                IPathBuilderTracker_Error(&GetTracker(), "Last triangle center is NOT within goal radius, and incomplete paths "
                                             "are not allowed, path failed");
              }
            } else {
              eResult = ADD_NODES_FAILED;
              IPathBuilderTracker_Error(&GetTracker(), "No triangle path, Smoothing Failed");
            }
          } else {
            eResult = ADD_NODES_FAILED;
            IPathBuilderTracker_Error(&GetTracker(), "Smoothing Failed, no more attempts");
          }
        }
      }
    }
  }
  return eResult;
}
}   // namespace ns_BSPathBuilder_AddNodesFromNavMesh
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142524c70  bspathfinding/BSPathBuilder.cpp:1187
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_BuildPathToValidNavMeshTriangle {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator> class BSTArray;

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        if (aOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aOther.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (layout)
class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;                                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                                       // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell> spCell;                               // 0x20
    unsigned short usTriangle;                                           // 0x28
    unsigned char uiFlags;                                               // 0x2a
    unsigned char uiClientData;                                          // 0x2b
};


class BSPathingNode
{
public:
    ~BSPathingNode();

    BSPathingLocation Location;              // 0x00
    BSTSmartPointer<MovementMessage> spAction;   // 0x30
    NiPoint3 Tangent;                        // 0x38
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arArray) const;

    template <class Arg>
    uint32_t Add(Arg aItem);

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (layouts of the members up to ActorAttributes)
class BSPathingStart
{
public:
    BSPathingLocation Location;   // 0x00
    float fTangent;               // 0x30  src: reasoned
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;             // 0x00
    float fTargetAngleTolerance;      // 0x0c
    BSPathingLocation Location;       // 0x10
    float fZDelta;                    // 0x40
    float fGoalRadius;                // 0x44
    float fNormalizedSpeedAtGoal;     // 0x48
};




class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                          // 0x10
    BSPathingGoal Goal;                            // 0x48
    BSPathingRestrictions Restrictions;            // 0x98
    BSPathingSearchParameters SearchParameters;    // 0xb0
    BSPathingActorAttributes ActorAttributes;      // 0xc0
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_IN_PROGRESS = 0,   // src: reasoned
    RAYCASTPATH_SUCCESS = 1,       // src: reasoned
    RAYCASTPATH_FAILED = 2         // src: reasoned
};

class BSPathing
{
public:
    enum FIND_CLOSEST_EDGES_RESULT
    {
        FIND_CLOSEST_EDGES_NONE = 0,        // src: reasoned
        FIND_CLOSEST_EDGES_ON_NAVMESH = 1,  // src: reasoned
        FIND_CLOSEST_EDGES_FOUND = 2        // src: reasoned
    };

    FIND_CLOSEST_EDGES_RESULT FindClosestEdges(BSPathingLocation& arLocation, unsigned char aucTraversalFlags,
                                               unsigned int auiMaxEdges, BSScrapArray<BSNavmeshEdgeLocation>& arEdges);
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPathManager
{
public:
    static BSPathManager* QInstance();
    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                               const BSScrapArray<BSNavmeshEdgeLocation>& arEdges,
                                               const BSPathingLocation& arStartLocation,
                                               BSScrapArray<BSPathingNode>& arRetPath, bool abStart);
};

// src: PC_PDB_2019 0x142524c70 (BSRayCastPathRequest, a callee name); layout reasoned from this function's stack use
struct BSRayCastPathRequest
{
    ~BSRayCastPathRequest();

    unsigned int uiMode;                                               // 0x00
    BSTSmartPointer<BSPathingRequest> spRequest;                       // 0x08
    BSPathingLocation GoalLocation;                                    // 0x10
    BSPathingLocation StartLocation;                                   // 0x40
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> EdgesA;     // 0x70
};

// src: reasoned (layout from this function's stack use)
struct BSRayCastPath
{
    unsigned __int64 uiUnknown00;                              // meaning unknown
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathA;      // 0x08
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afTimeLimit);
    virtual ~BSPathingSearchRayCast();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& arRequest, BSRayCastPath& arRetPath);

    // layout from the constructor 0x142555620; names are guesses
    BSPathingLocation CurrentLocation;      // 0x08
    BSPathingLocation NextLocation;         // 0x38
    BSPathingRequest* pUnknown68;                       // 0x68  meaning unknown
    unsigned __int64 uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;   // meaning unknown
    unsigned int uiUnknown90;               // 0x90  meaning unknown
    unsigned __int64 uiUnknown98;           // 0x98  meaning unknown
    unsigned __int64 uiUnknownA0;           // 0xa0  meaning unknown
    unsigned __int64 uiStartTime;           // 0xa8  set from a timer call when a time limit is given
    __int64 iTimeLimit;                     // 0xb0  the constructor's float scaled to timer units
    float fUnknownB8;                       // 0xb8  256.0 by default
    float fUnknownBC;                       // 0xbc  32.0 by default
    float fUnknownC0;                       // 0xc0  meaning unknown
    unsigned __int64 uiUnknownC8;           // 0xc8  meaning unknown
};

class BSPathBuilder : public IPathBuilder
{
public:
    RAYCASTPATH_RESULT BuildPathToValidNavMeshTriangle(BSPathingLocation& aStartLocation, BSScrapArray<BSPathingNode>& aRetPath,
                                                       bool abStart, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges);

private:
    bool FindClosestOpenEdge(BSPathingLocation aLocation, BSPathingLocation& arRetLocation, bool abStart);

public:
    BSPathingLocation StartLocation;          // 0x08
    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x38
};

extern bool bUseRayCasts_uValue_str;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;   // BSPathing::pInstanceS
extern float real_7f7fffff;

// src: PC_PDB_2019 0x142524c70
RAYCASTPATH_RESULT BSPathBuilder::BuildPathToValidNavMeshTriangle(BSPathingLocation& aStartLocation,
                                                                  BSScrapArray<BSPathingNode>& aRetPath, bool abStart,
                                                                  BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    if (bUseRayCasts_uValue_str)
    {
        switch (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindClosestEdges(aStartLocation, spRequest->ActorAttributes.ucTraversalFlags, 10, aRetEdges))
        {
        case BSPathing::FIND_CLOSEST_EDGES_FOUND:
            if (BSPathManagerUtils::QIsTaskletThread())
            {
                return BSPathManager::QInstance()->GetRayCastPathToNavMesh(spRequest, aRetEdges, aStartLocation, aRetPath,
                                                                           abStart);
            }
            else
            {
                BSRayCastPathRequest rayCastRequest;
                rayCastRequest.StartLocation = aStartLocation;
                rayCastRequest.uiMode = !abStart;
                rayCastRequest.spRequest = spRequest;
                aRetEdges.CopyTo(rayCastRequest.EdgesA);

                BSRayCastPath retPath;
                BSPathingSearchRayCast rayCastSearch(real_7f7fffff);
                RAYCASTPATH_RESULT eResult = RAYCASTPATH_SUCCESS;
                RAYCASTPATH_RESULT eSearchResult = rayCastSearch.BuildPath(rayCastRequest, retPath);
                while (eSearchResult == RAYCASTPATH_IN_PROGRESS)
                    eSearchResult = rayCastSearch.BuildPath(rayCastRequest, retPath);

                if (eSearchResult == RAYCASTPATH_SUCCESS)
                    retPath.PathA.CopyTo(aRetPath);
                else
                    eResult = RAYCASTPATH_FAILED;
                return eResult;
            }
        case BSPathing::FIND_CLOSEST_EDGES_ON_NAVMESH:
            aRetPath.Add(aStartLocation);
            return RAYCASTPATH_SUCCESS;
        case BSPathing::FIND_CLOSEST_EDGES_NONE:
            return RAYCASTPATH_FAILED;
        }
        return RAYCASTPATH_FAILED;
    }

    RAYCASTPATH_RESULT eResult;
    BSPathingLocation goalLoc;
    if (FindClosestOpenEdge(aStartLocation, goalLoc, abStart))
    {
        aRetPath.Add(aStartLocation);
        aRetPath.Add(goalLoc);
        eResult = RAYCASTPATH_SUCCESS;
    }
    else
    {
        eResult = RAYCASTPATH_FAILED;
    }
    return eResult;
}
}   // namespace ns_BSPathBuilder_BuildPathToValidNavMeshTriangle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142524f60  bspathfinding/BSPathBuilder.cpp:1260
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_BuildStraightPathUsingRayCasts {
#define BSTARRAY_SPECIAL_MEMBERS

enum RAYCASTPATH_RESULT { Pending, Success, Failure };
class BSPathingLocation {
public:
  NiPoint3 Location;
  const class BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  class BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation();
  BSPathingLocation &operator=(const BSPathingLocation &);
  ~BSPathingLocation();
};
class MovementMessage;
class BSPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode();
};
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline ~PathArray() {
    T *node = static_cast<T *>(data);
    if (node) {
      if (size) {
        size_t count = size;
        do {
          node->~T();
          ++node;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
struct EdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~EdgeArray() { if (data) { Deallocate(); size = 0; } }
};
struct RequestPtr {
  BSPathingRequest *ptr;
  RequestPtr() : ptr(0) {}
  ~RequestPtr() {
    BSPathingRequest *old = ptr;
    if (old && !_InterlockedDecrement(&old->refs)) delete old;
  }
  void assign(BSPathingRequest *next) {
    BSPathingRequest *old = ptr;
    if (next != old) {
      if (next) _InterlockedIncrement(&next->refs);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->refs)) delete old;
    }
  }
};
struct BSRayCastPathRequest {
  int eType;
  RequestPtr spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  EdgeArray Edges;

};
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  PathArray<BSPathingNode> Nodes;
};
class BSPathingSearchRayCast {
public:
  virtual ~BSPathingSearchRayCast();
  char searchState[192];
  BSPathingSearchRayCast(float);
  RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest &, BSRayCastPath &);
};

extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void BSPathManager_ctor(BSPathManager *);
extern void atexit_BSPathManager_QInstance_instance();
extern bool bUseRayCasts_uValue_str;
namespace BSPathManagerUtils { bool QIsTaskletThread(); }
extern RAYCASTPATH_RESULT BSPathManager_GetRayCastPath(BSPathManager *, const RequestPtr &, const BSPathingLocation &, const BSPathingLocation &, BSScrapArray<BSPathingNode> &);
extern bool BSTArray_CopyTo_BSPathManager(const PathArray<BSPathingNode> *, BSScrapArray<BSPathingNode> &);
class BSPathBuilder {
  void *pathBuilderVirtuals;
  BSPathingLocation StartLocation;
  RequestPtr spRequest;
  RAYCASTPATH_RESULT BuildStraightPathUsingRayCasts(BSPathingLocation &, BSPathingLocation &, BSScrapArray<BSPathingNode> &);
};

RAYCASTPATH_RESULT BSPathBuilder::BuildStraightPathUsingRayCasts(BSPathingLocation &aStartLocation,
    BSPathingLocation &aGoalLocation, BSScrapArray<BSPathingNode> &aRetPath) {
  if (bUseRayCasts_uValue_str) {
    if (BSPathManagerUtils::QIsTaskletThread()) {
      if (!(BSPathManager_QInstance_local_static_guard & 1)) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance);
      }
      return BSPathManager_GetRayCastPath(&BSPathManager_QInstance_instance, spRequest, aStartLocation, aGoalLocation, aRetPath);
    }
    BSRayCastPathRequest rayCastRequest;
    rayCastRequest.StartLocation = aStartLocation;
    rayCastRequest.GoalLocation = aGoalLocation;
    rayCastRequest.eType = RCRT_NOMESH;
    rayCastRequest.spInitialPathRequest.assign(spRequest.ptr);
    BSRayCastPath retPath;
    BSPathingSearchRayCast rayCastSearch(FLT_MAX);
    if (rayCastSearch.BuildPath(rayCastRequest, retPath) == Success) {
      BSTArray_CopyTo_BSPathManager(&retPath.Nodes, aRetPath);
      return Success;
    }
    return Failure;
  }
  return Failure;
}
}   // namespace ns_BSPathBuilder_BuildStraightPathUsingRayCasts
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142525640  bspathfinding/BSPathBuilder.cpp:1304
namespace ns_BSPathBuilder_CheckClosestEdgeToGoal {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &k) {
    x += k.x;
    y += k.y;
    z += k.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &k) {
    x -= k.x;
    y -= k.y;
    z -= k.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};
class MovementMessage;
class BSPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode();
};
struct BSNavmeshEdgeLocation {
  const BSNavmeshInfo *meshInfo;
  unsigned short triangle;
  unsigned locationFlags;
  int edge;
  BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation &v)
      : meshInfo(v.meshInfo), triangle(v.triangle),
        locationFlags(v.locationFlags), edge(v.edge) {}
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  size_t capacity;
  BSTArrayBase count;
};
class BSNavmesh {
public:
  void *methods;
  size_t references;
  NiPoint3 *Vertices;
  size_t vertexCapacity, vertexCount;
  BSNavmeshTriangle *Triangles;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
};
struct BSPathingSolution {
  size_t referenceCount;
  unsigned capacity;
  union {
    BSVirtualPathingNode *heap;
    unsigned char local[2 * sizeof(BSVirtualPathingNode)];
  };
  const BSVirtualPathingNode &node(unsigned i) const {
    return (capacity >> 31
                ? reinterpret_cast<const BSVirtualPathingNode *>(local)
                : heap)[i];
  }
};
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingRequest {
  void *methods;
  size_t referenceCount;
  char Start[56];
  BSPathingGoal Goal;
};
extern bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo *, BSNavmesh *&);
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
extern void BSNavmeshMath_ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern unsigned BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(void *, BSPathingLocation);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  bool CheckClosestEdgeToGoal(unsigned,
                              const BSScrapArray<BSNavmeshEdgeLocation> &,
                              BSScrapArray<BSPathingNode> &);
};

// src: PC_PDB_2019 0x142525640
bool BSPathBuilder::CheckClosestEdgeToGoal(
    unsigned aiLastVirtualNodeIndex,
    const BSScrapArray<BSNavmeshEdgeLocation> &aEndEdges,
    BSScrapArray<BSPathingNode> &aEndNodes) {
  BSNavmeshEdgeLocation newClosestEdge = aEndEdges.data[0];
  NiPoint3 vert1(NiPoint3_ZERO), vert2(NiPoint3_ZERO);
  BSNavmesh *pmesh = 0;
  if (BSNavmeshInfo_GetNavMesh(newClosestEdge.meshInfo, pmesh)) {
    BSNavmesh_GetEdgeVertices_NiPoint3(pmesh, newClosestEdge.triangle, newClosestEdge.edge, &vert1,
                  &vert2);
    NiPoint3 goalLoc(
        spSolution->node(aiLastVirtualNodeIndex).Location.Location);
    NiPoint3 pointOnEdge(NiPoint3_INFINITY_POINT3);
    BSNavmeshMath_ProjectPointOntoSegment(goalLoc, vert1, vert2, pointOnEdge);
    float dx = pointOnEdge.x - goalLoc.x;
    float dy = pointOnEdge.y - goalLoc.y;
    float radius = spRequest->Goal.fGoalRadius;
    if (!(dx * dx + dy * dy >= radius * radius) &&
        pointOnEdge.z - goalLoc.z > -64.0f &&
        !(pointOnEdge.z - goalLoc.z >= 180.0f)) {
      const BSNavmeshTriangle &tri = pmesh->Triangles[newClosestEdge.triangle];
      NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
      center += pmesh->Vertices[tri.Vertices[1]];
      center += pmesh->Vertices[tri.Vertices[2]];
      center *= 0.333333f;
      center -= pointOnEdge;
      center *= 0.1f;
      pointOnEdge += center;
      BSPathingNode *node = aEndNodes.data;
      if (node) {
        unsigned count = aEndNodes.count.size;
        if (count) {
          size_t n = count;
          do {
            node->~BSPathingNode();
            ++node;
          } while (--n);
        }
        aEndNodes.count.size = 0;
      }
      BSPathingLocation location(pointOnEdge, newClosestEdge.meshInfo,
                                 newClosestEdge.triangle);
      BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aEndNodes, location);
      return true;
    }
  }
  return false;
}
}   // namespace ns_BSPathBuilder_CheckClosestEdgeToGoal

// @f4 0x142527000  bspathfinding/BSPathBuilder.cpp:2161
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_CheckStraightPath {
#define BSTARRAY_SPECIAL_MEMBERS
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* heap; uint64_t inlineFilters[8]; };
    void Deallocate();
};
class FilterStorage : public BSTSmallArrayHeapAllocatorCore {
public:
    FilterStorage() {
        BSTSmallArrayHeapAllocatorCore* core = this;
        core->capacity = 0;
        core->local = 1;
    }
};
struct TriangleFilters : FilterStorage, BSTArrayBase {
    void* context;
    TriangleFilters() : context(0) {}
    ~TriangleFilters() {
        if (local) {
            Deallocate();
            size = 0;
        } else if (heap) {
            Deallocate();
            size = 0;
        }
    }
};
struct RequestPtr { BSPathingRequest* request; void CreateFilters(TriangleFilters&) const; };
class BSPathing { public:
    struct CheckLineOfSightFilter { virtual ~CheckLineOfSightFilter() {} };
    bool BuildStraightPath(BSPathingLocation&, BSPathingLocation&, const BSPathingRequest&, CheckLineOfSightFilter&, BSPathingSolution*) const;
};
namespace {
class CheckLineOfSightTriangleFlagFiltersAdapter : public BSPathing::CheckLineOfSightFilter {
public:
    explicit CheckLineOfSightTriangleFlagFiltersAdapter(TriangleFilters& filters) : flags(filters) {}
    TriangleFilters& flags;
};
}
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSPathBuilder { public: virtual ~BSPathBuilder(); BSPathingLocation StartLocation; RequestPtr spRequest;
    bool CheckStraightPath(BSPathingLocation&, BSPathingLocation&) const;
};
// src: PC_PDB_2019 0x142527000
bool BSPathBuilder::CheckStraightPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation) const {
    TriangleFilters flagFilters;
    spRequest.CreateFilters(flagFilters);
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter(flagFilters);
    return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildStraightPath(aStartLocation, aGoalLocation, *spRequest.request, triangleFlagsAdapter, 0);
}
}   // namespace ns_BSPathBuilder_CheckStraightPath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142527b60  bspathfinding/BSPathBuilder.cpp:1663
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UseAllLoadedNavmeshes {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x1424acdf0 (BSNavmesh::QNavmeshInfo)
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pOld != pNew)
        {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};


template <class K, class V, template <class, class> class Storage, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator
{
public:
    typedef typename Traits::Entry Entry;

    struct ConstIterator
    {
        const Entry* pCurrent;
        const Entry* pEnd;

        void operator++()
        {
            do
            {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }

        bool operator!=(const ConstIterator& arOther) const
        {
            return pCurrent != arOther.pCurrent;
        }

        explicit ConstIterator(const Entry* apEnd) : pCurrent(apEnd), pEnd(apEnd) {}
        explicit ConstIterator(const BSTScatterTableBase& arTable)
            : pCurrent(0), pEnd(0)
        {
            Entry* pTable = arTable.pTable;
            if (pTable)
            {
                pCurrent = pTable;
                pEnd = pTable + arTable.uiSize;
                while (pCurrent < pEnd ? pCurrent->pNext == 0 : false) // Q14: Keep the initial scan test at the loop head.
                    ++pCurrent;
            }
        }
    };

    ConstIterator begin() const { return ConstIterator(*this); }
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0); }

    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > >
{
};

namespace
{
// src: PC_PDB_2019 0x142527b60
void UseAllLoadedNavmeshes(
    BSScrapArray<const BSNavmeshInfo*>& arOutAllowedMeshesA,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& aspLoadedNavmeshes)
{
    if (arOutAllowedMeshesA.QBuffer())
        arOutAllowedMeshesA.size = 0;

    typedef BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > NavmeshMap;
    for (NavmeshMap::ConstIterator it = aspLoadedNavmeshes.begin(); it != aspLoadedNavmeshes.end(); ++it)
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
        if (it.pCurrent && it.pCurrent->Value.pPtr) // Q14: Test the incoming pointer before assigning the smart pointer.
            spNavmesh = it.pCurrent->Value;
        const BSNavmeshInfo* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.pPtr);
        uint32_t uiIndex = arOutAllowedMeshesA.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOutAllowedMeshesA),
            arOutAllowedMeshesA.QAllocSize(), sizeof(pInfo));
        if (uiIndex != uint32_t(-1))
            new (static_cast<const BSNavmeshInfo**>(arOutAllowedMeshesA.QBuffer()) + uiIndex)
                const BSNavmeshInfo*(pInfo);
    }
}
}
}   // namespace ns_UseAllLoadedNavmeshes
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
