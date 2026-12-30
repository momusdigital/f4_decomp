#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "AIProcess.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}
#include <intrin.h>
#include <float.h>
#include "NiPointer.h"

#include <DirectXMath.h>
#include "types/BSPathingAvoidNode.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"
#include "types/IAITarget.h"
#include "types/IVisitProcedures.h"

extern const __m128 DirectX_g_XMInfinity;   // DirectX::g_XMInfinity

// Q14: a point copied into the first three lanes of a 16-byte aligned vector (the shared NiPoint3A declares no
// alignment, so its temporaries would be read unaligned)
inline DirectX::XMVECTOR ToVector(const NiPoint3& arPoint)
{
    DirectX::XMVECTOR kVector;
    kVector.m128_f32[0] = arPoint.x;
    kVector.m128_f32[1] = arPoint.y;
    kVector.m128_f32[2] = arPoint.z;
    return kVector;
}
inline DirectX::XMVECTOR SubToVector(const NiPoint3& a, const NiPoint3& b)
{
    DirectX::XMVECTOR kVector;
    kVector.m128_f32[0] = a.x - b.x;
    kVector.m128_f32[1] = a.y - b.y;
    kVector.m128_f32[2] = a.z - b.z;
    return kVector;
}

// Q14: the length of a SIMD point, zero when infinite
inline float LengthA(DirectX::FXMVECTOR aPoint)
{
    DirectX::XMVECTOR length = DirectX::XMVector3Length(aPoint);
    return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(length, DirectX_g_XMInfinity), length));
}

// Q14: the squared distance between two points
inline float SqrDistance(const NiPoint3& kA, const NiPoint3& kB)
{
    float dx = kA.x - kB.x;
    float dy = kA.y - kB.y;
    float dz = kA.z - kB.z;
    return dx * dx + dy * dy + dz * dz;
}

// Q14: the smaller of two values, by value
template <class T> inline T NiMin(T a, T b)
{
    return a > b ? b : a;
}

class TESObjectCELL;
class TESWorldSpace;
class TESBoundObject;
class Actor;
class TESPackage;
class PackageLocation;
class BSPathingCell;
class BSPathingRequest;
class BSPathingSolution;
class PathingRequestClosePoint;

template<class TPointerTarget, template<class> class TRefPolicy> class BSTSmartPointer;
template<class TPointerTarget> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    long refCount;
    unsigned char unknown00c[4];
};

template<> class BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSPathingCell* pCell = pPtr;
        if (pCell && _InterlockedDecrement(&pCell->refCount) == 0)
            delete pCell;
    }
    BSPathingCell* operator->() const { return pPtr; }
    BSPathingCell* pPtr;
};


struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
    float unknown008;
    float unknown00c;
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& kOther);
    // Q14: takes another location but keeps this one's client data
    void SetKeepClientData(const BSPathingLocation& kOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = kOther;
        uiClientData = ucClientData;
    }
    bool ResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& kFilter);
    NiPoint3 Location;
    unsigned char unknown00c[4];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    unsigned char unknown02c[4];
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    BSPathingRequest();
    void SetActorAvoidanceParametersNoActor();
    long refCount;
    BSPathingLocation unknown010;
    unsigned char unknown040[0x18];
    BSPathingLocation unknown058;
    unsigned char unknown088[0x32];
    unsigned short usFlags;
    unsigned char unknown0bc[0x84];
};

struct PathingSolutionPoint
{
    NiPoint3 point;
    unsigned char unknown00c[0x3c];
};

class BSPathingSolution
{
public:
    BSPathingSolution();
    ~BSPathingSolution();
    bool IsValid() const;
    float ComputeDetailedPathLength() const;
    void ComputeApproxLocationForDistance(float fA, float fB, float& fC, NiPoint3& kPoint) const;
    // Q14: the last point of the path, null when it is empty
    PathingSolutionPoint* GetLastPoint() const { return count == 0 ? 0 : &points[count - 1]; }
    long refCount;
    unsigned char unknown004[0x8c];
    PathingSolutionPoint* points;
    unsigned char unknown098[8];
    unsigned int count;
    unsigned char unknown0a4[0xc];
};

template<> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(BSPathingRequest* pRequest) : pPtr(pRequest)
    {
        if (pPtr) _InterlockedIncrement(&pPtr->refCount);
    }
    ~BSTSmartPointer()
    {
        BSPathingRequest* pRequest = pPtr;
        if (pRequest && _InterlockedDecrement(&pRequest->refCount) == 0)
            delete pRequest;
    }
    BSPathingRequest* operator->() const { return pPtr; }
    BSPathingRequest* pPtr;
};

template<> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(BSPathingSolution* pSolution) : pPtr(pSolution)
    {
        if (pPtr) _InterlockedIncrement(&pPtr->refCount);
    }
    ~BSTSmartPointer()
    {
        BSPathingSolution* pSolution = pPtr;
        if (pSolution && _InterlockedDecrement(&pSolution->refCount) == 0)
        {
            pSolution->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(pSolution, false);
        }
    }
    BSPathingSolution* operator->() const { return pPtr; }
    BSPathingSolution* pPtr;
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    long refCount;
    BSPathingLocation unknown010;
    unsigned char unknown040[0x9c];
    unsigned char ActorAttributes_ucTraversalFlags;
    unsigned char unknown0dd[0x63];
};

class PathingRequestClosePoint : public PathingRequest
{
public:
    PathingRequestClosePoint();
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> unknown140;
    BSPathingLocation unknown148;
    float fMinDistance;
    float unknown17c;
    bool unknown180;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    unsigned char unknown183[0xd];
};

template<class TRequestType> class BSPathfindingTemporary;

template<> class BSPathfindingTemporary<PathingRequestClosePoint> : public PathingRequestClosePoint
{
public:
    BSPathfindingTemporary() { _InterlockedIncrement(&refCount); }
    ~BSPathfindingTemporary() { _InterlockedDecrement(&refCount); }
};

template<> class BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(PathingRequestClosePoint* pRequest) : pPtr(pRequest)
    {
        if (pPtr) _InterlockedIncrement(&pPtr->refCount);
    }
    ~BSTSmartPointer()
    {
        PathingRequestClosePoint* pRequest = pPtr;
        if (pRequest && _InterlockedDecrement(&pRequest->refCount) == 0)
            delete pRequest;
    }
    PathingRequestClosePoint* operator->() const { return pPtr; }
    PathingRequestClosePoint* pPtr;
};

class TESRace
{
public:
    unsigned char unknown000[0x1a0];
    unsigned int uiFlags;
    // Q14: race flag bit 9 (its name is not known)
    unsigned char GetFlag9() const { return (unsigned char)(uiFlags >> 9) & 1; }
};

enum PACK_LOC_TYPE { PACK_LOC_TYPE_3 = 3 };

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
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
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual bool IsHeadingMarker() const;
    unsigned char unknown008[8];
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    struct RefCountedSubobject
    {
        void** pVtable;
        long refCount;
        void DecRefCount()
        {
            if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
                reinterpret_cast<void (*)(RefCountedSubobject*)>(pVtable[1])(this);
        }
    };
    void IncRefCount() { _InterlockedIncrement(&refObject.refCount); }
    void DecRefCount() { refObject.DecRefCount(); }
    unsigned char unknown008[0x18];
    RefCountedSubobject refObject;
    unsigned char unknown030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0e8[0x28];
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    void SetLocationOnReference(const NiPoint3& kPoint);
};


class ActorState
{
public:
    virtual ~ActorState();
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
    virtual float DoGetMovementRadius() const;
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual int DoGetSitSleepState() const;
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int unknown017 : 15;
    unsigned int unknown00c;
};

class ActorMover
{
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest) const;
};

void BSTArrayHeapAllocator_Deallocate(void* pAllocator);
void BSTArrayHeapAllocator_ctor(void* pAllocator);
void BSTArrayHeapAllocator_dtor(void* pAllocator);
void BSTArrayBase_ctor(void* pBase);
void BSTArrayBase_dtor(void* pBase);

class BSPathingAvoidNodeArrayAllocator
{
public:
    BSPathingAvoidNodeArrayAllocator() { BSTArrayHeapAllocator_ctor(this); }
    ~BSPathingAvoidNodeArrayAllocator() { BSTArrayHeapAllocator_dtor(this); }
    void* data;
    unsigned int capacity;
    unsigned int unknown00c;
};

class BSPathingAvoidNodeArrayBase
{
public:
    BSPathingAvoidNodeArrayBase() { BSTArrayBase_ctor(this); }
    ~BSPathingAvoidNodeArrayBase() { BSTArrayBase_dtor(this); }
    unsigned int size;
    unsigned int unknown004;
};

class BSPathingAvoidNodeArray
{
public:
    BSPathingAvoidNodeArrayAllocator allocator;
    BSPathingAvoidNodeArrayBase base;
    unsigned int unknown018;
    BSPathingAvoidNodeArray() : unknown018(0) {}
    ~BSPathingAvoidNodeArray()
    {
        if (allocator.data)
        {
            BSTArrayHeapAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        if (allocator.data)
        {
            BSTArrayHeapAllocator_Deallocate(&allocator);
            base.size = 0;
        }
    }
};


class BSPathing
{
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& spSolution);
};

class Pathing : public BSPathing
{
public:
    class AddAvoidNodesForActorFunctor
    {
    public:
        AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& kArray, const Actor& kActor, float fValue);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle);
        BSPathingAvoidNodeArray* pArray;
        unsigned char unknown008[0x28];
    };
    BSPathingLocation MakePathingLocation(const NiPoint3& kPoint, TESObjectCELL* pCell, TESWorldSpace* pWorldSpace);
    BSPathingLocation MakePathingLocation(const NiPoint3& kPoint, TESObjectREFR* pRef);
    bool GetPathingCell(const NiPoint3& kPoint, TESObjectCELL* pCell, TESWorldSpace* pWorldSpace, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& spCell);
    bool FindClosestPointOnNavmesh(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& spCell, const NiPoint3& kPoint, NiPoint3& kOutPoint);
    bool FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>& spRequest, NiPoint3* pPoint);
    static Pathing* QInstance();
};

class TES
{
public:
    bool IsCoordInLoadedArea(const NiPoint3& kPoint);
};

class TaskQueueInterface
{
public:
    void QueueActorSetPosition(Actor* pActor, TESObjectCELL* pCell, const NiPoint3& kPoint, float fHeading, bool bA, bool bB);
};

class NavMeshSearchFitSphere
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();
    bool FindClosestLocationForSphere(BSPathingLocation& kLocation, float fA, float fB, BSPathingLocation& kOutLocation, BSPathingAvoidNodeArray* pAvoidNodes, unsigned char ucFlags, bool bValue);
    unsigned char unknown008[0x1a0];
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual bool unknown028(Actor* pActor);
    virtual float unknown030() const;
    virtual NiPoint3* unknown038() const;
    virtual void* unknown040() const;
    virtual void* unknown048() const;
    virtual void unknownVirtual050();
    virtual float unknown058() const;
    virtual void unknownVirtual060();
    virtual bool unknown068() const;
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual float unknown0a8() const;
};


class BGSVisitProceduresInitActorLocation : public IVisitProcedures
{
public:
    BGSVisitProceduresInitActorLocation()
    {
        unknown008 = 0;
        unknown010 = 0;
        unknown018 = 0;
        bRandomizeLocationInInterior = false;
        bRandomizeLocationAtPerimeter = false;
        bPreferredTrisOnly = false;
        bLookingForSafePos = true;
        bAllowMovingToSafePos = true;
        bLocationFound = false;
    }
    virtual ~BGSVisitProceduresInitActorLocation();
    IAIWorldLocation* unknown008;
    IAITarget* unknown010;
    unsigned int unknown018;
    bool bRandomizeLocationInInterior;
    bool bRandomizeLocationAtPerimeter;
    bool bPreferredTrisOnly;
    bool bLookingForSafePos;
    bool bAllowMovingToSafePos;
    bool bLocationFound;
    unsigned char unknown022[6];
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char ucFlags, float fA, float fB);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);
    unsigned char unknown010[8];
};

class FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationFilterCheckDeltaZ()
    {
        unknown008 = FLT_MAX;
        unknown00c = FLT_MAX;
    }
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);
};

namespace InterfaceStrings
{
    const BSFixedString& QFaderMenu();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& kName);
    static UI* QInstance();
};

struct ActorHandleArray
{
    unsigned char unknown000[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* handles;
    unsigned char unknown048[8];
    unsigned int count;
    static ActorHandleArray* QInstance();
    // Q14: calls the functor on each actor handle of the list until it returns false
    template<class TFunctor> void ForEachHighActor(TFunctor& kFunctor)
    {
        bool bContinue = true;
        for (unsigned int i = 0; i < count && bContinue; ++i)
            bContinue = kFunctor(handles[i]);
    }
};

ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* pProcess);
bool AIProcess_VisitProcedureTree(AIProcess* pProcess, Actor& kActor, ActorPackage& kPackage, IVisitProcedures& kVisitor, float fValue, bool bA, bool bB, bool bC);
unsigned int BSTArray_Add_BSPathingAvoidNode_NiPoint3(BSPathingAvoidNodeArray* pArray, const NiPoint3& kPoint, float fA, float fB);
bool Pathing_AddAvoidNodesForActorFunctor_operator_call(Pathing::AddAvoidNodesForActorFunctor* pFunctor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pHandle);
inline bool Pathing::AddAvoidNodesForActorFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle) { return Pathing_AddAvoidNodesForActorFunctor_operator_call(this, &hHandle); }

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// Q14: the singleton accessor of the static-buffer Pathing instance
inline Pathing* Pathing::QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_Pathing;
}
extern TES* tes_2;
extern NiPointer<Actor> pPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// Q14: the singleton accessor of the static-buffer UI instance
inline UI* UI::QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}
extern unsigned char TES_bLoadingMenuOpen;
extern float appTimer_fDelta;
extern ActorHandleArray* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Q14: the singleton accessor of the static-buffer process lists
inline ActorHandleArray* ActorHandleArray::QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_ProcessLists;
}

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool DoesFloat() const;
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual void unknownVirtual458();
    virtual void unknownVirtual460();
    virtual void unknownVirtual468();
    virtual void unknownVirtual470();
    virtual void unknownVirtual478();
    virtual void unknownVirtual480();
    virtual void unknownVirtual488();
    virtual void unknownVirtual490();
    virtual void unknownVirtual498();
    virtual void unknownVirtual4a0();
    virtual void unknownVirtual4a8();
    virtual void unknownVirtual4b0();
    virtual void unknownVirtual4b8();
    virtual void unknownVirtual4c0();
    virtual void unknownVirtual4c8();
    virtual void unknownVirtual4d0();
    virtual void unknownVirtual4d8();
    virtual void unknownVirtual4e0();
    virtual void unknownVirtual4e8();
    virtual void unknownVirtual4f0();
    virtual void unknownVirtual4f8();
    virtual void unknownVirtual500();
    virtual void unknownVirtual508();
    virtual void unknownVirtual510();
    virtual void unknownVirtual518();
    virtual void unknownVirtual520();
    virtual void unknownVirtual528();
    virtual void unknownVirtual530();
    virtual void unknownVirtual538();
    virtual void unknownVirtual540();
    virtual void unknownVirtual548();
    virtual void unknownVirtual550();
    virtual void unknownVirtual558();
    virtual void unknownVirtual560();
    virtual void unknownVirtual568();
    virtual void unknownVirtual570();
    virtual void unknownVirtual578();
    virtual void unknownVirtual580();
    virtual void unknownVirtual588();
    virtual void unknownVirtual590();
    virtual void unknownVirtual598();
    virtual void unknownVirtual5a0();
    virtual void unknownVirtual5a8();
    virtual void unknownVirtual5b0();
    virtual void unknownVirtual5b8();
    virtual void unknownVirtual5c0();
    virtual void unknownVirtual5c8();
    virtual void unknownVirtual5d0();
    virtual void unknownVirtual5d8();
    virtual void unknownVirtual5e0();
    virtual void unknownVirtual5e8();
    virtual void unknownVirtual5f0();
    virtual void unknownVirtual5f8();
    virtual void unknownVirtual600();
    virtual void unknownVirtual608();
    virtual void unknownVirtual610();
    virtual void unknownVirtual618();
    virtual void unknownVirtual620();
    virtual void unknownVirtual628();
    virtual void unknownVirtual630();
    virtual float GetHeading() const;
    virtual void unknownVirtual640();
    virtual void unknownVirtual648();
    virtual void SetPosition(const NiPoint3& pt, bool bFlag);
    virtual void unknownVirtual658();
    virtual void unknownVirtual660();
    virtual void unknownVirtual668();
    virtual void unknownVirtual670();
    virtual void unknownVirtual678();
    virtual void unknownVirtual680();
    virtual void unknownVirtual688();
    virtual void unknownVirtual690();
    virtual void unknownVirtual698();
    virtual void unknownVirtual6a0();
    virtual void unknownVirtual6a8();
    virtual void unknownVirtual6b0();
    virtual void unknownVirtual6b8();
    virtual void unknownVirtual6c0();
    virtual void unknownVirtual6c8();
    virtual void unknownVirtual6d0();
    virtual void unknownVirtual6d8();
    virtual void unknownVirtual6e0();
    virtual void unknownVirtual6e8();
    virtual void unknownVirtual6f0();
    virtual void unknownVirtual6f8();
    virtual void unknownVirtual700();
    virtual void unknownVirtual708();
    virtual void unknownVirtual710();
    virtual void unknownVirtual718();
    virtual void unknownVirtual720();
    virtual void unknownVirtual728();
    virtual void unknownVirtual730();
    virtual void unknownVirtual738();
    virtual void unknownVirtual740();
    virtual void unknownVirtual748();
    virtual void unknownVirtual750();
    virtual void unknownVirtual758();
    virtual void unknownVirtual760();
    virtual void unknownVirtual768();
    virtual void unknownVirtual770();
    virtual void unknownVirtual778();
    virtual void unknownVirtual780();
    virtual void unknownVirtual788();
    virtual void unknownVirtual790();
    virtual void unknownVirtual798();
    virtual void unknownVirtual7a0();
    virtual void unknownVirtual7a8();
    virtual void unknownVirtual7b0();
    virtual void unknownVirtual7b8();
    virtual void unknownVirtual7c0();
    virtual void unknownVirtual7c8();
    virtual void unknownVirtual7d0();
    virtual void unknownVirtual7d8();
    virtual void unknownVirtual7e0();
    virtual void unknownVirtual7e8();
    virtual bool IsInCombat() const;
    unsigned char unknown138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x418 - 0x308];
    TESRace* pRace;
    unsigned char unknown420[0x70];
    bool MoveToSafePoint(bool abForceMove);
    bool CanMove() const;
    bool DetectMalformedPath(NiPoint3& kPoint);
    void BuildRequestForAnalysisOnly(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, BSPathingLocation& kLocation, float fValue, BSPathingAvoidNodeArray* pAvoidNodes);
    unsigned char GetTraversalFlags() const;
    ActorMover* GetCurrentActorMover() const;
    float GetFloatHeight() const;
    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& spMount) const;
};

class TESPackage
{
public:
    virtual ~TESPackage();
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
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual bool IsActorAtLocation(Actor* pActor, int iValue, float fValue, bool bValue);
    unsigned char unknown008[0x1c];
    char cType;
    unsigned char unknown025[0x13];
    PackageLocation* pLocation;
    unsigned char unknown040[0x40];
    TESObjectREFR* GetLocationReference(Actor* pActor);
    unsigned int GetLocationRadius(Actor* pActor);
    bool GetLoadIntoFurniture() const;
};

// Q14: the search radius as a namespace-scope constant (kept in memory rather than in a register)
static const float SAFE_POINT_SEARCH_RADIUS = 256.0f;

// src: PC_PDB_2019 0x140d99110
bool Actor::MoveToSafePoint(bool abForceMove)
{
    bool bResult = false;
    if (DoGetSitSleepState() == 0
        && (CanMove() ? (((unsigned char)(pRace->uiFlags >> 8) & 1) != 0 || ((unsigned char)(pRace->uiFlags >> 6) & 1) == 0 || ((unsigned char)(pRace->uiFlags >> 7) & 1) != 0 || abForceMove) : abForceMove)
        && (nFlyState == 0 || nFlyState == 5) && !DoesFloat() && !(pRace ? pRace->GetFlag9() : (unsigned char)0))
    {
        {
        TESPackage* pPackage = 0;
        bool bBlocked = false;
        if (pCurrentProcess)
        {
            pPackage = pCurrentProcess->CurrentPackage.pPackage;
            if (pPackage && pPackage->pLocation && pPackage->IsActorAtLocation(this, 0, -1.0f, false))
            {
                if (pPackage->cType == 6 && pPackage->GetLocationReference(this))
                {
                    if (pPackage->GetLocationReference(this)->data.pObjectReference->IsHeadingMarker())
                        bBlocked = true;
                }
                if (!bBlocked && pPackage->pLocation->GetLocType() == PACK_LOC_TYPE_3 && pPackage->GetLocationRadius(this) == 0)
                    bBlocked = true;
            }
        }
        if (!bBlocked)
        {
        NiPoint3 originalPt(data.Location);
        NiPoint3 dest = originalPt;
        float fVisitDistance = 0.0f;
        float fHeading = GetHeading();
        BGSVisitProceduresInitActorLocation initActorLocationVisitor;
        bool bMoved = false;
        if (DetectMalformedPath(dest))
            bMoved = true;
        else if (abForceMove)
        {
            bool bMenuOpen = false;
            if (TES_bLoadingMenuOpen != 0)
                bMenuOpen = true;
            else
                bMenuOpen = UI::QInstance()->GetMenuOpen(InterfaceStrings::QFaderMenu());
            if (bMenuOpen && !(pPackage && pPackage->GetLoadIntoFurniture() && !IsInCombat()))
            {
                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> currentRequest;
                if (GetCurrentActorMover()->GetCurrentRequest(currentRequest))
                {
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest(new BSPathingRequest());
                    BuildRequestForAnalysisOnly(sprequest, currentRequest->unknown010, -1.0f, 0);
                    sprequest->unknown010.SetKeepClientData(currentRequest->unknown058);
                    sprequest->SetActorAvoidanceParametersNoActor();
                    sprequest->usFlags |= 0x100;
                    {
                        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath(new BSPathingSolution());
                        Pathing::QInstance()->BuildPath(sprequest, sppath);
                        if (sppath.pPtr && sppath->IsValid() && sppath->count > 1)
                        {
                            float fDetailedLength = sppath->ComputeDetailedPathLength();
                            float fDistance = LengthA(SubToVector(sppath->GetLastPoint()->point, data.Location));
                            if (fDetailedLength > fDistance)
                            {
                                float fOutDistance;
                                sppath->ComputeApproxLocationForDistance(0.0f, fDetailedLength - fDistance, fOutDistance, dest);
                            }
                            else
                            {
                                dest = sppath->GetLastPoint()->point;
                            }
                            bMoved = true;
                        }
                    }
                }
            }
        }
        bool bUsedVisit = false;
        if (pPackage && !bMoved)
        {
            {
                bool bVisitFlag;
                int iPackageType = pPackage->cType;
                ActorPackage* pRunningPackage = AIProcess_GetActorPackageThatIsRunning(pCurrentProcess);
                if (pRunningPackage && iPackageType == 0x12)
                {
                    GetWorldspace();
                    AIProcess_VisitProcedureTree(pCurrentProcess, *this, *pRunningPackage, initActorLocationVisitor, appTimer_fDelta, true, false, true);
                    if (!initActorLocationVisitor.bAllowMovingToSafePos)
                        goto CleanupVisitor;
                    IAIWorldLocation* pResult = initActorLocationVisitor.unknown008;
                    if (initActorLocationVisitor.bRandomizeLocationInInterior)
                    {
                        if (pResult)
                        {
                            if (pResult->unknown028(this))
                            {
                                dest = *pResult->unknown038();
                                void* pA = pResult->unknown040();
                                void* pB = pResult->unknown048();
                                bVisitFlag = initActorLocationVisitor.bPreferredTrisOnly;
                                if (pA || pB)
                                {
                                    float fResultDistance = pResult->unknown058();
                                    fVisitDistance = fResultDistance > 5000.0f ? 5000.0f : fResultDistance;
                                }
                            }
                            else
                                bVisitFlag = false;
                        }
                        else
                            bVisitFlag = false;
                    }
                    else
                        bVisitFlag = false;
                    if (pResult && pResult->unknown068())
                        fHeading = pResult->unknown030();
                    {
                        if (fVisitDistance > 0.0f || bVisitFlag)
                        {
                            bUsedVisit = true;
                            BSPathingLocation outLoc = Pathing::QInstance()->MakePathingLocation(dest, GetParentCell(), GetWorldspace());
                            FindTriangleForLocationTraversableFilter filter(GetTraversalFlags(), 0.0f, 64.0f);
                            if (pResult)
                            {
                                filter.unknown00c = pResult->unknown0a8();
                                filter.unknown008 = FLT_MAX;
                            }
                            bool bResolved = outLoc.ResolveToClosestNavmeshAndTriangle(filter);
                            float fMaxDistance = NiMin(fVisitDistance * 0.5f, SAFE_POINT_SEARCH_RADIUS);
                            if (bResolved)
                            {
                                bool bRaceFlag6 = ((pRace->uiFlags >> 6) & 1) != 0;  // held across the close point calls (3789 bytes with it, 3773 without)
                                {
                                    BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
                                    closePointRequest.ActorAttributes_ucTraversalFlags = GetTraversalFlags();
                                    closePointRequest.unknown010.SetKeepClientData(outLoc);
                                    closePointRequest.fMinDistance = fMaxDistance;
                                    closePointRequest.unknown148 = outLoc;
                                    closePointRequest.unknown17c = fVisitDistance;
                                    closePointRequest.unknown180 = bVisitFlag;
                                    closePointRequest.NonPreferredTrisOnly = bVisitFlag ? false : closePointRequest.NonPreferredTrisOnly;
                                    if (((unsigned char)(pRace->uiFlags >> 8) & 1) == 0 && bRaceFlag6)
                                        closePointRequest.ActorAttributes_ucTraversalFlags |= 2;
                                    else
                                        closePointRequest.ActorAttributes_ucTraversalFlags &= 0xfd;
                                    closePointRequest.bStochastic = true;
                                    {
                                        BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spClose(&closePointRequest);
                                        Pathing::QInstance()->FindClosePointViaNavMesh(spClose, &dest);
                                    }
                                    if (bVisitFlag || bRaceFlag6)
                                    {
                                        float fSqrDistance = SqrDistance(dest, outLoc.Location);
                                        const float fVisitDistanceSq = fVisitDistance * fVisitDistance;
                                        // Q14: Retry when clamping to the visit radius shortens the move.
                                        if (fSqrDistance > (fSqrDistance < fVisitDistanceSq ? fSqrDistance : fVisitDistanceSq))
                                        {
                                            BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest2;
                                            closePointRequest2.ActorAttributes_ucTraversalFlags = GetTraversalFlags();
                                            closePointRequest2.unknown010.SetKeepClientData(outLoc);
                                            closePointRequest2.fMinDistance = fMaxDistance;
                                            closePointRequest2.unknown148 = outLoc;
                                            closePointRequest2.unknown17c = fVisitDistance;
                                            closePointRequest2.unknown180 = false;
                                            closePointRequest2.bStochastic = true;
                                            {
                                                BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spClose2(&closePointRequest2);
                                                Pathing::QInstance()->FindClosePointViaNavMesh(spClose2, &dest);
                                            }
                                        }
                                    }
                                    float fFinalSqrDistance = SqrDistance(dest, outLoc.Location);
                                    if (fFinalSqrDistance > fVisitDistance * fVisitDistance)
                                        dest = outLoc.Location;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (!bMoved)
        {
            if (!bUsedVisit)
            {
                {
                    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spcell;
                    if (Pathing::QInstance()->GetPathingCell(dest, GetParentCell(), GetWorldspace(), spcell))
                        Pathing::QInstance()->FindClosestPointOnNavmesh(spcell, data.Location, dest);
                }
            }
            if (!tes_2->IsCoordInLoadedArea(dest))
                dest = originalPt;
            BSPathingLocation actorLoc = Pathing::QInstance()->MakePathingLocation(dest, this);
            BSPathingAvoidNodeArray avoidNodeArray;
            {
                Pathing::AddAvoidNodesForActorFunctor addAvoidNodes(avoidNodeArray, *this, SAFE_POINT_SEARCH_RADIUS);
                ActorHandleArray::QInstance()->ForEachHighActor(addAvoidNodes);
            }
            float fOtherRadius = 0.0f;
            float fOwnRadius = DoGetMovementRadius();
            if (pPlayer_2->pParentCell)
            {
                fOtherRadius = pPlayer_2->DoGetMovementRadius();
                if (pPlayer_2->IsOnMount())
                {
                    NiPointer<Actor> spmount;
                    if (pPlayer_2->GetMount(spmount) && spmount)
                        fOtherRadius = spmount->DoGetMovementRadius();
                }
                BSTArray_Add_BSPathingAvoidNode_NiPoint3(&avoidNodeArray, pPlayer_2->data.Location, fOwnRadius + fOtherRadius, fOtherRadius);
            }
            if (!actorLoc.ResolveNavMeshInfo())
            {
                FindTriangleForLocationFilterCheckDeltaZ ignoreZFilter;
                actorLoc.ResolveToClosestNavmeshAndTriangle(ignoreZFilter);
            }
            BSPathingLocation actorLoc2;
            NavMeshSearchFitSphere fitSphere;
            if (fitSphere.FindClosestLocationForSphere(actorLoc, 512.0f, fOwnRadius, actorLoc2, &avoidNodeArray, GetTraversalFlags(), true))
            {
                dest.x = actorLoc2.Location.x;
                dest.y = actorLoc2.Location.y;
                dest.z = actorLoc2.Location.z;
            }
        }
        SetLocationOnReference(dest);
        TaskQueueInterface_pInstance->QueueActorSetPosition(this, pParentCell, dest, fHeading, false, false);
        bResult = true;
    CleanupVisitor:;
        }
        }
    }
    else if (DoesFloat() && !(pRace ? pRace->GetFlag9() : (unsigned char)0) && DoGetSitSleepState() == 0 && !IsInCombat() && (CanMove() || abForceMove))
    {
        NiPoint3 originalPt(data.Location);
        __declspec(align(16)) NiPoint3 closestPoint;
        {
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spcell;
            if (Pathing::QInstance()->GetPathingCell(originalPt, GetParentCell(), GetWorldspace(), spcell) && Pathing::QInstance()->FindClosestPointOnNavmesh(spcell, originalPt, closestPoint))
            {
                float fHeight = GetFloatHeight();
                if (originalPt.z - closestPoint.z < fHeight)
                {
                    closestPoint.z += fHeight;
                    SetPosition(closestPoint, true);
                }
            }
        }
    }
    return bResult;
}
