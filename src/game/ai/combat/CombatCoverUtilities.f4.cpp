// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathBuilder.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/IBSTCreator.h"
#include "BSReadWriteLock.h"
#include <xmmintrin.h>
#include "shared/CombatBlackboardKey.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "Actor.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/CombatObjectBase.h"
#include "TESObjectREFR.h"
#include "types/BSPathingSolution.h"
#include "enums/ACTOR_STANCE.h"

// @f4 0x141009a60  game/ai/combat/CombatCoverUtilities.cpp:616
namespace ns_CombatCoverSearchData_dtor {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};



// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class CombatCoverSearchData {
public:
    ~CombatCoverSearchData();
    uint8_t pad00[0x58];
    HeapArray unk58;  // BSTArray  src: reasoned (offset)
    NiPointer<NiRefObject> unk70;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141009a60
CombatCoverSearchData::~CombatCoverSearchData()
{
}
}   // namespace ns_CombatCoverSearchData_dtor

// @f4 0x14100aa20  game/ai/combat/CombatCoverUtilities.cpp:913
namespace ns_CombatCoverSearch_ctor_CombatCoverSearchData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// NiRefObject::ms_uiObjects, the count of live reference-counted objects.
extern long NiRefObject_ms_uiObjects;

// The sentinels of the two key sets.
extern const uint32_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;
extern const uint32_t BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors, BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// A point.  src: PC_PDB_2019 (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A BSTArray on the heap allocator.
template <class T>
struct Unknown_Array {
    explicit Unknown_Array(uint32_t count)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTSet on the default scatter table.  src: PC_PDB_2019 (BSTSet layout)
struct Unknown_Set {
    explicit Unknown_Set(const uint32_t* sentinel)
    {
        uiCapacity = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = sentinel;
        pEntries = nullptr;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const uint32_t* pSentinel;
    void* pAllocator;
    void* pEntries;
};

// A navmesh edge.  src: PC_PDB_2019 (BSNavmeshEdgeHandle, 24 bytes)
class BSNavmeshInfo;
struct BSNavmeshEdgeHandle {
    BSNavmeshInfo* pNavMeshInfo;
    void* spNavmesh;
    uint16_t usTriangle;
    uint8_t ucEdge;
};

// A stretch of cover.  src: PC_PDB_2019 (CombatCoverEdge layout)
struct CombatCoverEdge {
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    uint32_t uiCoverKey;
    uint16_t usCoverEdgeIndexArray[2];
};

// A part of a stretch of cover.  src: PC_PDB_2019 (CombatCoverEdgeSegment layout)
struct CombatCoverEdgeSegment {
    int32_t eCoverType;
    uint8_t ucMinCoverHeight;
    uint8_t ucMaxCoverHeight;
    int16_t Flags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};


// The zero point.  src: PC_PDB_2019 (NiPoint3::ZERO)
extern NiPoint3 NiPoint3_ZERO;

// A BSSpinLock that starts unlocked.
struct Unknown_Lock : BSSpinLock {
    Unknown_Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// What a cover search is looking for.  src: PC_PDB_2019 (CombatCoverSearchData layout)
class CombatAimController;
class CombatCoverSearchData {
public:
    CombatCoverSearchData(const CombatCoverSearchData& other);

    uint32_t hActor;
    int32_t Flags;
    float OptimalRange;
    float OptimalRangeMax;
    float MaximumRange;
    float MaximumRangeMax;
    float fActorRadius;
    float fActorHighAttackOffset;
    float fActorLowAttackOffset;
    float fActorSpeed;
    uint8_t ucActorMinCoverHeight;
    uint8_t ucActorVeryLowCoverHeight;
    uint8_t ucActorLowCoverHeight;
    uint8_t ucActorLowNarrowCoverHeight;
    uint8_t ucActorMidCoverHeight;
    uint8_t ucActorHighCoverHeight;
    uint8_t ucActorStandCoverHeight;
    uint8_t ucActorCrouchCoverHeight;
    NiPoint3 ActorLocation;
    NiPoint3 ThreatLocation;
    NiPoint3 ThreatAimLocation;
    Unknown_Array<NiPoint3> SecondaryThreatArray;
    CombatAimController* spAimController;
};

// One cover search of a combat actor.  src: PC_PDB_2019 (CombatCoverSearch layout)
class CombatCoverSearchResult;
class CombatPathingRequest;
class CombatPathingSearchArea;
class CombatCoverSearch : public CombatObject {
public:
    explicit CombatCoverSearch(const CombatCoverSearchData& arSearchData);
    virtual ~CombatCoverSearch();

    CombatCoverSearchData SearchData;
    Unknown_Array<CombatCoverEdge> CoverEdgeArray;
    Unknown_Array<CombatCoverEdgeSegment> CoverEdgeSegmentArray;
    Unknown_Array<CombatCoverEdgeLocation> CoverEdgeLocationArray;
    Unknown_Set CoverKeySet;
    Unknown_Set CoverLocationKeySet;
    CombatCoverSearchResult* pCoverSearchResult;
    const CombatPathingRequest* pRequest;
    CombatPathingSearchArea* spSearchArea;
    int32_t eResult;
    NiPoint3 CoverLocation;
    NiPoint3 CurrentLocation;
    float fCurrentDistance;
    float fCurrentCoverOffset;
    Unknown_Lock ResultLock;
};

// src: PC_PDB_2019 0x14100aa20
CombatCoverSearch::CombatCoverSearch(const CombatCoverSearchData& arSearchData)
    : SearchData(arSearchData),
      CoverEdgeArray(0x40),
      CoverEdgeSegmentArray(0x80),
      CoverEdgeLocationArray(0x100),
      CoverKeySet(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy),
      CoverLocationKeySet(&BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy),
      pCoverSearchResult(nullptr),
      pRequest(nullptr),
      spSearchArea(nullptr),
      eResult(0),
      CoverLocation(NiPoint3_ZERO),
      CurrentLocation(NiPoint3_ZERO),
      fCurrentDistance(-FLT_MAX),
      fCurrentCoverOffset(-FLT_MAX)
{
}
}   // namespace ns_CombatCoverSearch_ctor_CombatCoverSearchData

// @f4 0x14100ae70  game/ai/combat/CombatCoverUtilities.cpp:1034
namespace ns_CombatCoverSearch_SetCoverLocation {

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = object;
        T* newObject = other.object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCoverLocation : public NiRefObject {
public:

    uint64_t CoverEdge_hEdge_pNavMeshInfo;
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
    uint64_t CoverEdgeSegment_fOffsetArray;
    uint64_t CoverEdgeSegment_fLOSOffsetArray;
    NiPoint3 location;      // src: reasoned name
    NiPoint3 coverLocation; // src: reasoned name
    uint64_t unk98;
    uint64_t unkA0;
    int32_t type;           // src: reasoned name
};

// The search's pending request, which holds the chosen cover location.  src: reasoned name
struct CombatCoverSearchResult {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spCoverSearch;
    NiPointer<CombatCoverLocation> coverLocation;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class CombatCoverSearch {
public:
    // src: PC_PDB_2019 0x14100ae70
    void SetCoverLocation(const NiPointer<CombatCoverLocation>& location);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t SearchData_SecondaryThreatArray_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t SearchData_spAimController_m_pObject;
    uint64_t CoverEdgeArray_pBuffer;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t CoverEdgeSegmentArray_pBuffer;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t CoverEdgeLocationArray_pBuffer;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t CoverKeySet_pTerminator;
    uint64_t unk0F0;
    uint64_t CoverKeySet_pTable;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t CoverLocationKeySet_pTerminator;
    uint64_t unk120;
    uint64_t CoverLocationKeySet_pTable;
    CombatCoverSearchResult* request;  // src: reasoned name
    uint64_t pRequest;
    uint64_t spSearchArea_m_pObject;
    uint32_t state;         // src: reasoned name
    NiPoint3 location;      // src: reasoned name
    uint32_t CurrentLocation_x;
    uint32_t CurrentLocation_y;
    uint32_t CurrentLocation_z;
    uint32_t fCurrentDistance;
    uint32_t fCurrentCoverOffset;
    BSSpinLock lock;
};

// Records the found cover location: the search state becomes found, the search position is the location's cover
// point for cover types 2 to 5 and its plain point otherwise, and a pending request takes the location.
// src: PC_PDB_2019 0x14100ae70
void CombatCoverSearch::SetCoverLocation(const NiPointer<CombatCoverLocation>& arspCoverLocation)
{
    state = 0x15;
    CombatCoverLocation* cover = arspCoverLocation.object;
    const NiPoint3* point;
    switch (cover->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        point = &cover->coverLocation;
        break;
    default:
        point = &cover->location;
        break;
    }
    this->location = *point;
    BSAutoLock<BSSpinLock> guard(lock);
    if (request) {
        request->coverLocation = arspCoverLocation;
    }
}
}   // namespace ns_CombatCoverSearch_SetCoverLocation

// @f4 0x14100b560  game/ai/combat/CombatCoverUtilities.cpp:1102
namespace ns_CombatCoverSearchResult_dtor {
class CombatSearchData {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;          // +0x08
    uint8_t unk0c[0x130 - 0x0c];
    uint64_t searchResult;           // +0x130
    uint8_t unk138[0x16c - 0x138];
    BSSpinLock lock;                 // +0x16c
};

template <class T>
struct RefPtr {
    ~RefPtr()
    {
        T* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* ptr;
};


class CombatCoverSearchResult : public CombatObjectBase {
public:
    virtual ~CombatCoverSearchResult();

    RefPtr<CombatSearchData> search;   // +0x10
    RefPtr<CombatSearchData> other;    // +0x18
};

// src: RTTI (vtable ??_7CombatCoverSearchResult@@6B@)
// Clears the search's result under its lock, then drops both references.
CombatCoverSearchResult::~CombatCoverSearchResult()
{
    CombatSearchData* data = search.ptr;
    BSAutoLock<BSSpinLock> guard(data->lock);
    data->searchResult = 0;
}
}   // namespace ns_CombatCoverSearchResult_dtor

// @f4 0x14100cd80  game/ai/combat/CombatCoverUtilities.cpp:2327
namespace ns_CombatCoverUtilities_FixCoverEdge {
struct BSTSmartPointerIntrusiveRefCount;

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    unsigned int uiRefCount;
    uint16_t QCoverEdgeCount() const;
    const class BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;
    bool GetEdgeForCoverEdge(uint16_t ausCoverEdge, uint16_t& arusEdge, int& ariTriangle) const;
};

class BSNavmeshCoverEdge {
public:
    uint32_t pad;
    uint32_t uiCoverKey;
};

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)))
            delete p;
    }
    T* pObject;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavmesh) const;
};
struct BSNavmeshEdgeHandle { BSNavmeshInfo* pInfo; };
// A navmesh pointer with an edge and a triangle index, as the cover edge constructor takes it.
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    int iTriangle;
};
class CombatCoverEdge {
public:
    CombatCoverEdge(const BSFastNavmeshEdgeHandle& arEdge, uint16_t ausFirst, uint16_t ausLast, const NiPoint3& arStart, const NiPoint3& arEnd);
    BSNavmeshEdgeHandle hEdge;   // 0x00
    uint16_t usEdge;             // 0x08
    uint32_t uiTriangle;         // 0x10
    uint32_t uiUnk14;            // 0x14
    NiPoint3 kStart;             // 0x18
    NiPoint3 kEnd;               // 0x24
    uint32_t aUnk30[8];          // 0x30
    uint16_t usFirst;            // 0x50
    uint16_t usLast;             // 0x52
};
namespace BSNavmeshCoverUtilities {
void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausFirst, uint16_t ausLast, NiPoint3& arStart, NiPoint3& arEnd);
}
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern float fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str;

struct FixCoverEdgeCapture {
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* spnavmesh;
    CombatCoverEdge* arCoverEdge;
    bool* bresult;
    // The closure's own function (the game compiles it out of line in this file). Its caller depends on the body
    // being visible; it follows the game's function but is not checked byte for byte here.
    int CombatCoverUtilities_lambda_d07c7cfd_operator_call(uint16_t first, uint16_t last)
    {
        NiPoint3 kStart;
        NiPoint3 kEnd;
        BSNavmeshCoverUtilities::GetCoverEdgeVertices(spnavmesh->pObject, first, last, kStart, kEnd);
        if (AbsDiff(kStart.x, arCoverEdge->kStart.x) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str && AbsDiff(kStart.y, arCoverEdge->kStart.y) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str
            && AbsDiff(kStart.z, arCoverEdge->kStart.z) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str && AbsDiff(kEnd.x, arCoverEdge->kEnd.x) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str
            && AbsDiff(kEnd.y, arCoverEdge->kEnd.y) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str && AbsDiff(kEnd.z, arCoverEdge->kEnd.z) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str)
        {
            BSFastNavmeshEdgeHandle hEdge;
            hEdge.pNavmesh = spnavmesh->pObject;
            hEdge.usEdge = 0xffff;
            hEdge.iTriangle = 0xffff;
            if (spnavmesh->pObject->GetEdgeForCoverEdge(first, hEdge.usEdge, hEdge.iTriangle))
            {
                const CombatCoverEdge kEdge(hEdge, first, last, kStart, kEnd);
                arCoverEdge->hEdge = kEdge.hEdge;
                arCoverEdge->usEdge = kEdge.usEdge;
                arCoverEdge->uiTriangle = kEdge.uiTriangle;
                arCoverEdge->kStart.x = kEdge.kStart.x;
                arCoverEdge->kStart.y = kEdge.kStart.y;
                arCoverEdge->kStart.z = kEdge.kStart.z;
                arCoverEdge->kEnd.x = kEdge.kEnd.x;
                arCoverEdge->kEnd.y = kEdge.kEnd.y;
                arCoverEdge->kEnd.z = kEdge.kEnd.z;
                for (int i = 0; i < 8; ++i)
                    arCoverEdge->aUnk30[i] = kEdge.aUnk30[i];
                arCoverEdge->usFirst = kEdge.usFirst;
                arCoverEdge->usLast = kEdge.usLast;
                *bresult = true;
            }
        }
        return *bresult == false;
    }
    static float AbsDiff(float afA, float afB) { return fabsf(afA - afB); }
};

class CombatCoverUtilities {
public:
    static bool FixCoverEdge(CombatCoverEdge& arCoverEdge);
};

// src: PC_PDB_2019 0x14100cd80
bool CombatCoverUtilities::FixCoverEdge(CombatCoverEdge& arCoverEdge)
{
    bool bresult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pInfo && arCoverEdge.hEdge.pInfo->GetNavMesh(spnavmesh)) {
        BSNavmesh* pNavmesh = spnavmesh.pObject;
        FixCoverEdgeCapture fn = { &spnavmesh, &arCoverEdge, &bresult };
        uint16_t usStart = 0;
        uint16_t i = 0;
        int rc = 1;
        for (; i < pNavmesh->QCoverEdgeCount() && rc == 1; ++i) {
            if (!(BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask & pNavmesh->QCoverEdge(i).uiCoverKey)) {
                rc = fn.CombatCoverUtilities_lambda_d07c7cfd_operator_call(usStart, i);
                usStart = i + 1;
            }
        }
    }
    return bresult;
}
}   // namespace ns_CombatCoverUtilities_FixCoverEdge

// @f4 0x14100d6d0  game/ai/combat/CombatCoverUtilities.cpp:2387
namespace ns_CombatCoverUtilities_GetCoverHeight {
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->kRefCount.IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject && apObject->kRefCount.DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(NULL) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    T* operator->() const { return pObject; }

    T* pObject;
};

// Reference count shared by intrusively counted objects.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return static_cast<uint32_t>(_InterlockedDecrement(&uiRefCount)); }

    volatile long uiRefCount;
};

// One cover edge of a navmesh.
class BSNavmeshCoverEdge
{
public:
    uint16_t usVertex[2];
    uint8_t ucData;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    const BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;

    BSIntrusiveRefCounted kRefCount;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arspNavmesh) const;
};

class BSNavmeshEdgeHandle
{
public:

    BSNavmeshInfo* pNavmeshInfo;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
};

class CombatCoverUtilities
{
public:
    static uint16_t GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset);
    static unsigned char GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afOffset);
};

// Mask of the height bits of a cover edge's data.
extern const uint8_t BSNavmeshCoverEdgeBase_HEIGHT_MASK;

// src: PC_PDB_2019 0x14100d6d0
unsigned char CombatCoverUtilities::GetCoverHeight(const CombatCoverEdge& arCoverEdge, float afOffset)
{
    unsigned char ucHeight = 0;
    uint16_t usCoverIndex = GetCoverIndex(arCoverEdge, afOffset);
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (usCoverIndex != 0xFFFF && arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
        ucHeight = spnavmesh->QCoverEdge(usCoverIndex).ucData & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
    return ucHeight;
}
}   // namespace ns_CombatCoverUtilities_GetCoverHeight

// @f4 0x14100d960  game/ai/combat/CombatCoverUtilities.cpp:2455
namespace ns_CombatCoverUtilities_GetConnectedCoverHeight {
class BSNavmesh;
class BSNavmeshInfo;

struct BSTSmartPointerIntrusiveRefCount {};

class BSNavmesh {
public:
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* object = pObject;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Destroy(1);
        }
    }
    T* pObject;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& result) const;
};

namespace BSNavmeshCoverUtilities {
void GetConnectedCoverHeight(const BSNavmesh* navmesh, unsigned short startIndex, unsigned short endIndex,
                             unsigned int direction, unsigned char& minHeight, unsigned char& maxHeight);
}

struct BSNavmeshEdgeHandle {
    BSNavmeshInfo* pInfo;
    unsigned char reserved[16];
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities {
public:
    static void GetConnectedCoverHeight(const CombatCoverEdge& arStartCoverEdge, float afStartOffset,
                                        const CombatCoverEdge& arEndCoverEdge, float afEndOffset,
                                        unsigned int auiDirection, unsigned char& arucMinHeight,
                                        unsigned char& arucMaxHeight);
    static void GetCoverHeight(const CombatCoverEdge& edge, float startOffset, float endOffset,
                               unsigned char& minHeight, unsigned char& maxHeight);
    static unsigned short GetCoverIndex(const CombatCoverEdge& edge, float offset);
};

// src: PC_PDB_2019 0x14100d960
void CombatCoverUtilities::GetConnectedCoverHeight(const CombatCoverEdge& arStartCoverEdge, float afStartOffset,
                                                   const CombatCoverEdge& arEndCoverEdge, float afEndOffset,
                                                   unsigned int auiDirection, unsigned char& arucMinHeight,
                                                   unsigned char& arucMaxHeight) {
    arucMinHeight = 0;
    arucMaxHeight = 0;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;

    if (arStartCoverEdge.uiCoverKey == arEndCoverEdge.uiCoverKey) {
        float firstOffset = afStartOffset;
        float secondOffset = afEndOffset;
        if (auiDirection == 1) {
            secondOffset = afEndOffset;
        } else {
            secondOffset = firstOffset;
            firstOffset = afEndOffset;
        }
        GetCoverHeight(arStartCoverEdge, firstOffset, secondOffset, arucMinHeight, arucMaxHeight);
    } else if (arStartCoverEdge.hEdge.pInfo->GetNavMesh(spnavmesh)) {
        unsigned short startIndex = GetCoverIndex(arStartCoverEdge, afStartOffset);
        unsigned short endIndex = GetCoverIndex(arEndCoverEdge, afEndOffset);
        BSNavmeshCoverUtilities::GetConnectedCoverHeight(spnavmesh.pObject, startIndex, endIndex, auiDirection,
                                                         arucMinHeight, arucMaxHeight);
    }
}
}   // namespace ns_CombatCoverUtilities_GetConnectedCoverHeight

// @f4 0x141010ce0  game/ai/combat/CombatCoverUtilities.cpp:2363
namespace ns_CombatCoverUtilities_GetDynamicCoverUpdateTimeStamp {
class BSNavmeshObstacleData:public NiRefObject {public:unsigned __int64 LastUpdateTime()const{return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this)+272);}};
class BSNavmesh {public:bool GetObstacleForTriangle(unsigned short,NiPointer<BSNavmeshObstacleData>&)const;};
class AITimeStamp {public:float fTimeStamp;AITimeStamp():fTimeStamp(-FLT_MAX){}};
extern unsigned __int64 appTimer_uiLastTime;
extern float AITimer_fTimer;
extern const float real_3a83126f;
class CombatCoverUtilities {protected:static AITimeStamp GetDynamicCoverUpdateTimeStamp(const BSNavmesh*,unsigned short);};
// src: PC_PDB_2019 0x141010ce0
AITimeStamp CombatCoverUtilities::GetDynamicCoverUpdateTimeStamp(const BSNavmesh*apNavmesh,unsigned short ausTriangle){
 AITimeStamp timestamp;
 NiPointer<BSNavmeshObstacleData> spObstacle;
 if(apNavmesh->GetObstacleForTriangle(ausTriangle,spObstacle)&&spObstacle->LastUpdateTime()!=0){
  unsigned __int64 elapsed=appTimer_uiLastTime-spObstacle->LastUpdateTime();
  timestamp.fTimeStamp=AITimer_fTimer-static_cast<float>(elapsed)*real_3a83126f;
 }
 return timestamp;
}

}   // namespace ns_CombatCoverUtilities_GetDynamicCoverUpdateTimeStamp

// @f4 0x141012c60  game/ai/combat/CombatCoverUtilities.cpp:3221
namespace ns_CombatEnterCoverPathController_EnterCoverLocation {

class CombatPath
{
public:
    void Pause();
    void Fail();
};

class CombatCoverEdge
{
public:
    float GetHeading() const;

    unsigned char hEdgeAndVertices[0x30];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverLocation : public NiRefObject
{
public:
    CombatCoverEdge CoverEdge;     // 0x10
    unsigned char CoverEdgeSegment[0x1c];
    NiPoint3 CoverLocation;        // 0x80
    NiPoint3 AttackLocation;       // 0x8c
    NiPoint3 ThreatLocation;       // 0x98
    unsigned int hActor;           // 0xa4
    unsigned int eActorStance;           // 0xa8

    const NiPoint3& GetPosition() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }
};

class CombatPathingTweener : public NiRefObject
{
public:
    CombatPathingTweener(Actor* apActor, const NiPoint3& arLocation, float afHeading, float afTime, float afEndTime);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    unsigned char pad_0010[0x20];
};

class CombatPathController : public NiRefObject
{
public:
    unsigned long long pad_0010;
};


class CombatCoverUtilities
{
public:
    static void UpdateCoverLocation(Actor& arActor, CombatCoverLocation& arCoverLocation);
};

namespace CombatCoverActorUtilities
{
bool EnterCoverLocation(Actor* apActor, CombatCoverLocation* apCoverLocation);
}

class CombatEnterCoverPathController : public CombatPathController
{
public:
    bool EnterCoverLocation(Actor* apActor, CombatPath* apPath);

    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x18
    NiPointer<NiRefObject> spDisableAimController;      // 0x20
    NiPointer<CombatPathingTweener> spTweener;          // 0x28
    float fEnterCoverDistance;                          // 0x30
    float fEnterCoverTweenTime;                         // 0x34
};

// src: PC_PDB_2019 0x141012c60
bool CombatEnterCoverPathController::EnterCoverLocation(Actor* apActor, CombatPath* apPath)
{
    CombatCoverUtilities::UpdateCoverLocation(*apActor, *spCoverLocation);
    if (CombatCoverActorUtilities::EnterCoverLocation(apActor, spCoverLocation))
    {
        fEnterCoverDistance = -3.402823466e+38f;
        switch (spCoverLocation->eActorStance)
        {
        case STANCE_COVER_VERY_LOW:
        case STANCE_COVER_LOW:
        case STANCE_COVER_MID:
        case STANCE_COVER_HIGH:
        {
            float fTimeRemaining = apActor->GetTweenerTimeRemaining();
            spTweener = new CombatPathingTweener(apActor, spCoverLocation->GetPosition(),
                                                 spCoverLocation->CoverEdge.GetHeading(),
                                                 fTimeRemaining, fTimeRemaining + fEnterCoverTweenTime);
            apPath->Pause();
            break;
        }
        }
    }
    else
    {
        apPath->Fail();
    }
    return fEnterCoverDistance < 0.0f;
}
}   // namespace ns_CombatEnterCoverPathController_EnterCoverLocation

// @f4 0x141012e60  game/ai/combat/CombatCoverUtilities.cpp:3295
namespace ns_CombatMantlePathController_dtor {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};



// src: PC_PDB_2019 (class name; destructor bound)
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    uint8_t pad08[0x8];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class CombatMantlePathController : public CombatObjectBase {
public:
    ~CombatMantlePathController();
    NiPointer<NiRefObject> unk10;  // src: reasoned (offset)
    HeapArray unk18;  // BSTArray  src: reasoned (offset)
    NiPointer<NiRefObject> unk30;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141012e60
CombatMantlePathController::~CombatMantlePathController()
{
}
}   // namespace ns_CombatMantlePathController_dtor

// @f4 0x141013370  game/ai/combat/CombatCoverUtilities.cpp:3334
namespace ns_CombatMantlePathController_Update {
// src: PC_PDB_2019 0x141013370

class CombatCoverLocation;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};



template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspPointer);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0x48 - 0x30];
    IAnimationGraphManagerHolder kGraphHolder;
};

class Actor : public TESObjectREFR
{
public:
    bool IsAnimationDriven() const;
};

struct bhkCollisionQueryResultHandle
{
    void* pQuery;
};

struct hknpCollisionResult
{
    char pad00[0x20];
    float m_fraction;
};

struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : pHits(0), uiNumHits(0), uiFlags(7) {}
    unsigned int GetHitCount() const;
    hknpCollisionResult* pHits;
    uint32_t uiNumHits;
    uint32_t uiFlags;
};

class bhkCollisionQueryRequest;

namespace bhkCollisionQuery
{
    enum ResultsState
    {
        RS_PENDING,
        RS_DONE,
        RS_FAILED
    };
    ResultsState GetResults(const bhkCollisionQueryResultHandle& arHandle, bhkCollisionQueryResult& arResult, bhkCollisionQueryRequest* apRequest);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[auiIndex]; }
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(Allocator::data);
    }
    iterator end()
    {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(Allocator::data) + size;
    }
    template <class F>
    void ForEach(F& arFunctor)
    {
        ForEachFrom(begin(), arFunctor);
    }
    template <class F>
    void ForEachFrom(iterator&& aFirst, F& arFunctor)
    {
        iterator itEnd = end();
        for (; aFirst != itEnd; ++aFirst) {
            arFunctor(*aFirst);
        }
    }
    void clear()
    {
        if (Allocator::data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTTuple<bhkCollisionQueryResultHandle, float> QueryEntry;

struct MatchHeight
{
    MatchHeight() {}
    bool operator()(const QueryEntry& arEntry, const float& arfHeight) const { return arEntry.second == arfHeight; }
};

struct MaxHeightFunctor
{
    void operator()(QueryEntry& arEntry)
    {
        float f = arEntry.second; rfMax = rfMax > f ? rfMax : f;
    }
    float& rfMax;
};

// Find<BSTTuple<bhkCollisionQueryResultHandle,float>,lambda,BSTArrayHeapAllocator,float>
__declspec(noalias) unsigned int Find_bhkCollisionQueryResultHandle(const BSTArray<QueryEntry>& arArray, const float& arKey, unsigned int auiStart, const MatchHeight& arFunctor);

extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight;
extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance;
extern SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset;
extern "C" BSFixedString FixedStrings_strMantleHeight;
extern "C" BSFixedString FixedStrings_strMantleDistance;

class CombatPath
{
public:
    void Resume();
    void RemovePathController(class CombatPathController* apController);
    char pad00[0x10];
    BSPointerHandle<Actor> hActor;
};

class CombatPathController
{
public:
    virtual ~CombatPathController();
    virtual void Update(CombatPath* apPath);
    char pad08[0x10];
};

class CombatMantlePathController : public CombatPathController
{
public:
    virtual void Update(CombatPath* apPath);
    BSTArray<QueryEntry> CollisionQueryArray;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

template <class T> struct CombatHandlePtr { NiPointer<T> sp; T* pPtr; };
void CombatMantlePathController::Update(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor;
    BSPointerHandle<Actor> hActor(apPath->hActor);
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor.sp);
    spactor.pPtr = spactor.sp;
    Actor* pActor = spactor.pPtr;
    if (!pActor) {
        return;
    }
    if (!pActor->IsAnimationDriven()) {
        apPath->Resume();
        apPath->RemovePathController(this);
    } else if (CollisionQueryArray.size) {
        bool bAllDone = true;
        for (uint32_t i = 0; i < CollisionQueryArray.size; ++i) {
            if (CollisionQueryArray[i].second < 0.0f) {
                bhkCollisionQueryResult result;
                bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(CollisionQueryArray[i].first, result, 0);
                float fHeight;
                if (eState == bhkCollisionQuery::RS_DONE && result.GetHitCount()) {
                    float fValue = fCombatCoverMantleCollisionQueryHeight.uValue.f - fCombatCoverMantleCollisionQueryDistance.uValue.f * result.pHits->m_fraction;
                    fHeight = fValue > 0.0f ? fValue : 0.0f;
                } else if (eState == bhkCollisionQuery::RS_FAILED) {
                    fHeight = -1.0f;
                } else {
                    fHeight = 0.0f;
                }
                CollisionQueryArray[i].second = fHeight;
                bAllDone = bAllDone && !(CollisionQueryArray[i].second < 0.0f);
            }
        }
        if (bAllDone) {
            float fmaxHeight = 0.0f;
            MaxHeightFunctor findMax = { fmaxHeight };
            CollisionQueryArray.ForEach(findMax);
            if (fmaxHeight > 0.0f) {
                MatchHeight matcher;
                float fMax = fmaxHeight;
                unsigned int uiIndex = Find_bhkCollisionQueryResultHandle(CollisionQueryArray, fmaxHeight, 0, matcher);
                if (uiIndex < 0xFFFFFFFF) {
                    float fIndex = (float)uiIndex * fCombatCoverMantleCollisionQueryResultOffset.uValue.f;
                    pActor->kGraphHolder.SetGraphVariable(FixedStrings_strMantleHeight, fMax);
                    pActor->kGraphHolder.SetGraphVariable(FixedStrings_strMantleDistance, fIndex);
                }
            }
            CollisionQueryArray.clear();
        }
    }
}
}   // namespace ns_CombatMantlePathController_Update

// @f4 0x141013e10  game/ai/combat/CombatCoverUtilities.cpp:2616
namespace ns_CombatCoverUtilities_lambda_48f9435a_operator_call {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;


// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The walk over a path's doors in CombatCoverUtilities.cpp is a lambda that captures by reference the result flag and
// the actor opening the doors: a closed door is activated, and the walk goes on while every door is open, opening or
// was opened.
struct OpenPathDoorsLambda
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<PathingDoor>& arspDoor) const;

    bool& rbOpen;
    TESObjectREFR*& rpActor;
};

// src: PC_PDB_2019 0x141013e10
BSContainer::ForEachResult OpenPathDoorsLambda::operator()(const BSTSmartPointer<PathingDoor>& arspDoor) const
{
    NiPointer<TESObjectREFR> spdoor = GetReference(arspDoor->QDoor());
    BGSOpenCloseForm::OPEN_STATE eState = BGSOpenCloseForm::GetOpenState(spdoor);
    rbOpen = eState == BGSOpenCloseForm::OPEN_STATE_CLOSED ? spdoor->ActivateRef(rpActor, 0, 1, false, false, false)
                                                         : eState != BGSOpenCloseForm::OPEN_STATE_CLOSING;
    return rbOpen ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_CombatCoverUtilities_lambda_48f9435a_operator_call

// @f4 0x141015120  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities

// @f4 0x141015210  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoverUtilities_2

// @f4 0x141018430  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    uint8_t unk008[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 170
    uint8_t unk178[0x50];
    uint32_t eState;  // 1C8
    uint32_t unk1CC;
};

struct CombatCoverSearch {
    uint8_t unk000[0x138];
    CombatPathingRequest* pRequest;  // 138
};

class CombatPathingGoalPolicyFindCover {
public:
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pData;

    CombatPathingGoalPolicyFindCover() : pSearch(0), pData(0) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        pData->pRequest = apSearch->spRequest.pPtr;
    }
};

class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    uint16_t unk10;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;

    CombatPathingSearchPolicyStandard() : pSearch(0), pRequest(0), unk10(0), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}

    void Setup(CombatNavmeshSearch* apSearch);
};

template <class T>
class CombatPathingSearchPolicyTunnel : public T {
public:
    float fTunnelCost;
    bool bTunnelCostValid;

    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bTunnelCostValid(false) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        T::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        bTunnelCostValid = false;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// Builds the navmesh search, then lets the goal and search policies set themselves up.
// src: PC_PDB_2019 0x141018430
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        eState = 2;
    CombatPathingGoalPolicyFindCover::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x1410184f0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1410184f0
class CombatNavmeshSearch;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void GetType(); virtual void CopyTo(); virtual void Write(); virtual void Read();
    virtual void CheckValid(); virtual void PrintDebugText(); virtual void UpdateRequest();
    virtual bool InitSearch(CombatNavmeshSearch* apSearch); // slot 8 (+0x40)
};

struct CombatCoverSearch
{
    char pad[0x138];
    CombatPathingRequest* pRequest;
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();
    char pad08[0x168];
    CombatPathingRequest* pRequest;  // +0x170
    char pad178[0x50];
    unsigned int eState;             // +0x1c8
    unsigned int pad1cc;
};

class CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyFindCover() : pSearch(0), pData(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        pData->pRequest = apSearch->pRequest;
    }
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pData;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pField00(0), pField08(0), usField10(0), usField12(1), bField14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pField00;
    CombatPathingRequest* pField08;
    unsigned short usField10;
    unsigned short usField12;
    bool bField14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!pRequest->InitSearch(this))
            eState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest>&);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101b030
namespace ns_CombatCoverLocation_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14101b030
// Game/AI/Combat/CombatCoverUtilities.cpp: CombatCoverLocation::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class CombatCoverLocation;

class CombatCoverMap
{
public:
    void UnreserveCover(CombatCoverLocation* pLocation);
};

// The combat cover map singleton.
extern CombatCoverMap* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;

class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();

    unsigned int uiRefCount;
};

class CombatObject : public CombatObjectBase
{
};

template <class T>
struct CombatFlagsT
{
    bool IsSet(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }
    void Clear(unsigned int uiBit) { uiFlags &= ~(T(1) << uiBit); }
    T uiFlags;
};

class CombatCoverLocation : public CombatObject
{
public:
    enum { RESERVED_BIT = 12 };

    virtual ~CombatCoverLocation()
    {
        if (Flags.IsSet(RESERVED_BIT))
        {
            BSTSingletonSDMBase_pinstanceS_CombatCoverMap->UnreserveCover(this);
            Flags.Clear(RESERVED_BIT);
        }
    }

    unsigned char CoverEdge[88];
    unsigned char CoverEdgeSegment[24];
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    unsigned int hActor;
    int eActorStance;
    CombatFlagsT<unsigned int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;
};

void* CombatCoverLocation_scalar_deleting_dtor(CombatCoverLocation* pLocation, unsigned int uiFlags)
{
    pLocation->CombatCoverLocation::~CombatCoverLocation();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pLocation, false);
    return pLocation;
}
}   // namespace ns_CombatCoverLocation_scalar_deleting_dtor

// @f4 0x14101c540  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindCover {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class BSPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(BSPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    BSPathingRequest* object;
};


BSPathingSolution* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(BSPathingSolution* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(BSPathingSolution* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->uiRefCount));
    }
    ~RequestRef()
    {
        BSPathingSolution* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    BSPathingSolution* request;
};

// The object whose first field the request is made for.
struct Source {
    BSPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFindCover(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindCover

// @f4 0x14101c6b0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindCover {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct BSPathingSolution {
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(BSPathingSolution* object);

inline void BSPathingSolution::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    BSPathingSolution* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindCover(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindCover

// @f4 0x14101cce0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
class CombatPathController;
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    CombatPathController* spPathController;
    int Flags;
};
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatAimController;
class CombatSuppressiveFireBehavior;
class __declspec(novtable) CombatCoveredPath : public CombatPath {
    int eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    CombatAimController* spAimController;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};
extern void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();
};
class CombatCoverSearch;
class CombatPathingGoalPolicyFindCover {
    CombatPathingRequest* pRequest;
    CombatCoverSearch* spCoverSearch;
public:
    CombatPathingGoalPolicyFindCover() : pRequest(nullptr), spCoverSearch(nullptr) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};


typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14101cce0
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatCoverUtilities

// @f4 0x14101d0d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatCoverSearchDebugData_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

class CombatCoverSearch;
class CombatPathingDebugData;
class CombatPathingSearchArea;
class CombatCoverSearchDebugData : public CombatObject {
    struct EdgeData;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatPathingDebugData> spPathingDebugData;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTArray<EdgeData, BSTArrayHeapAllocator> ResultArray;
    NiPoint3 ThreatLocation, ThreatAimLocation;
public:
    virtual ~CombatCoverSearchDebugData();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14101d0d0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatCoverSearchDebugData_CombatObjectBase_Create

// @f4 0x14101fd50  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindCover {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindCover(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindCover

// @f4 0x14101fe50  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class BGSLoadGameBuffer;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class CombatObject : public NiRefObject {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatObjectSaveLoadManager;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0xb8 - 0x10];
  int eState;
  char padbc[0xc0 - 0xbc];
};
class CombatCoveredPath : public CombatPath {};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0xd0 - sizeof(T)];
};

class CombatPathDestinationNone {
public:
  void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14101fe50
template <>
void CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatCoveredPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationNone::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020000  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class CombatObject : public NiRefObject {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0x80 - 0x10];
  int eState;
  char pad84[0x88 - 0x84];
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x98 - sizeof(T)];
};


class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141020000
template <>
void CombatPathT<CombatSharedPathT<CombatPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410201b0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class BGSLoadGameBuffer;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class CombatObject : public NiRefObject {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatObjectSaveLoadManager;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  char pad10[0x40 - 0x10];
  int eState;
  char pad44[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationNone {
public:
  void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410201b0
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationNone::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020350  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class CombatObject : public NiRefObject {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void Slot4();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad10[0x14 - 0x10];
  int eState;
  char pad18[0x40 - 0x18];
};

class CombatPathDestinationNone {
public:
  void LoadGame(BGSLoadGameBuffer *) {}
};

class CombatPathingSearchPolicyStandard {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x18];
};

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char pad[0x10];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public R, public D {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141020350
template <>
void CombatPathT<CombatPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>,
                 CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationNone::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021010  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover {
// src: PC_PDB_2019 0x141021010

class BGSLoadGameBuffer;
class BSPathingRequest;
class CombatObject;
class CombatObjectSaveLoadManager;

// The raw block a save game buffer fills.
class BGSSaveLoadBuffer
{
public:
    void* pBuffer;                  // 0x00
};


// A pathing object that carries its own reference count after its vtable.
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long iRefCount;        // 0x08
};

class BSTSmartPointerIntrusiveRefCount { };

// A counted pointer to a pathing object; copying it takes a reference.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }

    ~BSTSmartPointer()
    {
        T* pCounted = pObject;
        if (pCounted && _InterlockedDecrement(&pCounted->iRefCount) == 0)
            delete pCounted;
    }

    T* pObject;                     // 0x00
};

// The write side of the pathing stream hierarchy.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();                                                                        // 0
    virtual void Unused01();                                                                                // 1
    virtual void Unused02();                                                                                // 2
    virtual void Unused03();                                                                                // 3
    virtual void Unused04();                                                                                // 4
    virtual void Unused05();                                                                                // 5
    virtual void Unused06();                                                                                // 6
    virtual void Unused07();                                                                                // 7
    virtual void Unused08();                                                                                // 8
    virtual void Unused09();                                                                                // 9
    virtual void Unused10();                                                                                // 10
    virtual void Unused11();                                                                                // 11
    virtual void WritePath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arPath);  // 12
};

// A stream that writes pathing data into a save game buffer.
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* pBuffer;     // 0x08
};

// The save/load half of the combat object hierarchy.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// Where a find-cover pathing request looks for its cover.
class CombatPathingGoalPolicyFindCover
{
public:
    unsigned int uiFlags;           // 0x00
    unsigned int uiGoalType;        // 0x04
    CombatObject* pGoalObject;      // 0x08
};

// How a standard pathing search walks its way.
class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned int uiFlags;           // 0x00
    unsigned int uiSearchType;      // 0x04
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPath;     // 0x08
    unsigned int uiNodeCount;       // 0x10
    unsigned int uiMaxNodes;        // 0x14
};

// The pathing request a combat request wraps.
template <class TDerived>
class CombatPathRequest
{
public:
    BSPathingRequest* pRequest;     // 0x00
};

// The request a combat object builds when it wants a path.
template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathRequestGeneric<TGoalPolicy, TSearchPolicy> >
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    TGoalPolicy GoalData;           // 0x08
    TSearchPolicy SearchData;       // 0x18
};

template class CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>;

void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::SaveGame(
    BGSSaveGameBuffer* apSaveGameBuffer) const
{
    // The pathing request is streamed out and the stream is closed before the
    // goal object and the search policy are saved.
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite* pStream = &stream;
        pStream->WritePath(this->pRequest);
    }

    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer, GoalData.pGoalObject);

    SearchData.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover

// @f4 0x141021f80  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindCover {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141021f80
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindCover

// @f4 0x141011160  game/ai/combat/CombatCoverUtilities.cpp:2737
namespace ns_CombatCoverActorUtilities_GetCoverLocation {

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCoverLocation, 192 bytes)
class CombatCoverLocation : public CombatObject
{
};


// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 (CombatController: its blackboard at 0x58)
class CombatController
{
public:
    const CombatBlackboard& GetBlackboard() const { return *pBlackboard; }

    char cData[0x58];
    CombatBlackboard* pBlackboard;
};

// src: PC_PDB_2019 (Actor, 1168 bytes: pCombatController at 0x328)
class Actor
{
public:
    char cData[0x328];
    CombatController* pCombatController;
};

extern const CombatBlackboardKey<NiPointer<CombatCoverLocation> > CombatCurrentCoverLocationKey;   // the blackboard key of the cover location

namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor);
}

// The cover location on the actor's combat blackboard, or null out of combat.
// src: PC_PDB_2019 0x141011160
CombatCoverLocation* CombatCoverActorUtilities::GetCoverLocation(const Actor& arActor)
{
    CombatController* pController = arActor.pCombatController;
    return pController ? pController->GetBlackboard().GetValue(CombatCurrentCoverLocationKey) : NiPointer<CombatCoverLocation>();
}
}   // namespace ns_CombatCoverActorUtilities_GetCoverLocation

// @f4 0x141011c00  game/ai/combat/CombatCoverUtilities.cpp:2918
namespace ns_CombatCoverActorUtilities_CalculateMantleLocation {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    inline NiPoint3() {}
    inline NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    inline NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z) {}

    inline NiPoint3 operator-(const NiPoint3& arRhs) const
    {
        return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z);
    }

    inline float Dot(const NiPoint3& arRhs) const
    {
        return x * arRhs.x + y * arRhs.y + z * arRhs.z;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;

    inline NiPoint3A() {}
    inline NiPoint3A(const NiPoint3& arPoint) : NiPoint3(arPoint.x, arPoint.y, arPoint.z) {}
    inline NiPoint3A(__m128 aVec)
    {
        _mm_store_ps(&x, aVec);
    }

    inline NiPoint3A operator+(const NiPoint3A& arRhs) const
    {
        return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x)));
    }
};

extern const NiPoint3 NiPoint3_ZERO;
extern float fCombatCoverMantleHeightDeltaAbove_uValue_str;
extern float fCombatCoverMantleHeightDeltaBelow_uValue_str;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    inline NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    inline ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->uiRefCount) == 0)
            m_pObject->DeleteThis();
    }

    inline NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    inline T* operator->() const { return m_pObject; }
    inline operator T*() const { return m_pObject; }
};

class CombatCoverEdge
{
public:
    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 StartPos;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t Normal_x;
    uint32_t Normal_y;
    uint32_t Normal_z;
    NiPoint3 Direction;

    bool GetCoverHeight(float afMinOffset, float afMaxOffset, unsigned char& aucMinHeight, unsigned char& aucMaxHeight) const;
    float GetHeading() const;
};

class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t pad0c;
    CombatCoverEdge Edge;
    uint64_t unk58;
    uint64_t unk60;
    int eType;
    uint32_t unk6c;
    uint64_t CoverEdgeSegment_fOffsetArray;
    uint64_t CoverEdgeSegment_fLOSOffsetArray;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint32_t eActorStance;
    uint8_t uiFlags;

    inline bool IsLowCover() const
    {
        switch (eType)
        {
        case 2:
        case 3:
        case 4:
            return true;
        default:
            return false;
        }
    }
};


namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInit);
}


extern CombatBlackboardKey<NiPointer<CombatCoverLocation> > CombatCurrentCoverLocationKey;

class CombatBlackboard
{
public:
    struct Entry
    {
        const void* pKey;
        uint32_t uiOffset;
        uint32_t pad0c;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
    uint8_t* pBuffer;
    uint64_t unk38;
    mutable BSReadWriteLock Lock;

    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arValue) const
    {
        Lock.LockForRead();
        unsigned int uiHash = 0;
        int iOffset = -1;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(&arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pCur = &pEntries[uiHash & (uiSize - 1)];
            if (pCur && pCur->pNext)
            {
                while (pCur)
                {
                    if (pCur->pKey == &arKey)
                    {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->pNext;
                    if (pCur == pSentinel)
                        break;
                }
            }
        }
        if (pFound)
        {
            iOffset = static_cast<int>(pFound->uiOffset);
            if ((iOffset & 0xf0000000) == 0)
            {
                arValue = *reinterpret_cast<T*>(pBuffer + iOffset);
            }
        }
        bool bOk = (iOffset & 0xf0000000) == 0;
        Lock.UnlockRead();
        return bOk;
    }
};

class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, Normal_x, unk38, unk40, unk48, unk50;
    CombatBlackboard* pBlackboard;
    uint64_t unk60, unk68;
    uint32_t hLastTarget_iBits;
    uint32_t eState;
};

class TESObjectREFR
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, Normal_x, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, eActorStance, unkb0, unkb8;
    uint64_t unkc0, unkc8;
    NiPoint3A Location;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320;
    CombatController* pCombatController;

    unsigned char GetTraversalFlags() const;
};

float Actor_GetWidth(Actor* apActor);

class ActionInput
{
public:
    struct Data
    {
        union
        {
            int iData;
            float fData;
        };
        inline Data() : fData(0.0f) {}
    };
};

class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_MANTLE = 0x1c
    };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, Normal_x, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData = ActionInput::Data());
    ~CombatAnimation();

    bool Check();
    bool GetTranslation(NiPoint3& arTranslation);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
};


class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    unsigned char ucTraversalFlags;
    uint8_t pad11;
    uint16_t pad12;
    uint32_t pad14;
    uint64_t unk18;

    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinHeight, float afMaxHeight);
};

class BSPathingLocation
{
public:
    NiPoint3 Location;
    uint32_t pad0c;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint32_t pad2c;

    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

namespace CombatCoverActorUtilities
{
// src: PC_PDB_2019 0x141011c00
bool CalculateMantleLocation(Actor* apActor, BSPathingLocation& arMantleLocation);
}

bool CombatCoverActorUtilities::CalculateMantleLocation(Actor* apActor, BSPathingLocation& arMantleLocation)
{
    bool bResult = false;
    NiPointer<CombatCoverLocation> spcurrentCoverLocation(0);
    unsigned char ucminCoverHeight;
    unsigned char ucmaxCoverHeight;
    CombatController* pCombatController = apActor->pCombatController;

    if (pCombatController && pCombatController->eState == 3
        && pCombatController->pBlackboard->Get(CombatCurrentCoverLocationKey, spcurrentCoverLocation))
    {
        if (spcurrentCoverLocation->IsLowCover() || (spcurrentCoverLocation->uiFlags & 0x60))
        {
            NiPoint3 mantleTranslation = NiPoint3_ZERO;
            CombatAnimation mantleAnimation(apActor, CombatAnimation::ANIM_MANTLE);
            if (mantleAnimation.Check() && mantleAnimation.GetTranslation(mantleTranslation))
            {
                ucminCoverHeight = 0;
                ucmaxCoverHeight = 0;
                float fHalfWidth = Actor_GetWidth(apActor) * 0.5f;
                const CombatCoverEdge& rEdge = spcurrentCoverLocation->Edge;
                float fOffset = (apActor->Location - rEdge.StartPos).Dot(rEdge.Direction);
                if (rEdge.GetCoverHeight(fOffset - fHalfWidth, fOffset + fHalfWidth, ucminCoverHeight, ucmaxCoverHeight)
                    && ucminCoverHeight == ucmaxCoverHeight && ucminCoverHeight <= 0x50)
                {
                    float fHeading = rEdge.GetHeading();
                    BSUtilities::RotateVector(mantleTranslation, -fHeading, 2);
                    FindTriangleForLocationTraversableFilter filter(apActor->GetTraversalFlags(), 0.0f, fCombatCoverMantleHeightDeltaBelow_uValue_str);
                    BSPathingLocation mantleLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(
                        apActor->Location + NiPoint3A(mantleTranslation), apActor);
                    if (mantleLocation.ResolveNavMeshLocation(filter)
                        && !(apActor->Location.z - mantleLocation.Location.z >= fCombatCoverMantleHeightDeltaAbove_uValue_str))
                    {
                        arMantleLocation = mantleLocation;
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}
}   // namespace ns_CombatCoverActorUtilities_CalculateMantleLocation
