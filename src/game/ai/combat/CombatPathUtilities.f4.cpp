// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "OBJ_REFR.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <stddef.h>
#include "TESForm.h"
#include "Setting.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/NullPtr_.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/Zero_.h"
#include "shared/RefObject.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "TESObjectREFR.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathController.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/MovementMessage.h"
#include "shared/CombatPathBuilder.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESObjectCELL.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatPathingRequest.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/CombatPathingGoalPolicyFollow.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectBase.h"
#include "shared/CombatPathT.h"

// @f4 0x1411f85f0  game/ai/combat/CombatPathUtilities.cpp:293
namespace ns_CombatPathUtilities_CreateAnimatedPath {

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

template <class T>
class CombatFlagsT {
public:
    T iFlags;
};

class CombatPath {
public:
    unsigned char pad00[0x50];
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

};

class CombatPathUtilities {
public:
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 0x1411f85f0
CombatPath* CombatPathUtilities::CreateAnimatedPath(Actor* apActor, const NiPoint3& arDestination, CombatFlagsT<__int64> aParameters)
{
    return new CombatAnimatedPath(apActor, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateAnimatedPath

// @f4 0x1411f8670  game/ai/combat/CombatPathUtilities.cpp:306
namespace ns_CombatPathUtilities_CreateOrbitPath {
class CombatPath;

// A location in a worldspace.  src: PC_PDB_2019 (layout)
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
};

// The flag sets' common base. It has a destructor of its own: that is what keeps a copy of a flag set in memory
// (the game stores the changed flags to a stack slot before passing them by value); its name is not known.
class CombatFlagsBase
{
public:
    ~CombatFlagsBase() {}
};

// A set of path flags.
template <class T>
class CombatFlagsT : public CombatFlagsBase
{
public:
    void Set(T aiFlags) { iFlags |= aiFlags; }

    T iFlags;
};

// The default destination radius.
extern float CombatPath_DEFAULT_RADIUS;

class BSPathingRequest
{
public:
    // The scalar deleting destructor (vtable slot 0), called with 1 to free the object.
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long iRefCount;   // 0x08
};

// A reference to an object that counts its own references.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// A path request to orbit around the destination.
class CombatPathRequestOrbit
{
public:
    explicit CombatPathRequestOrbit(float afRadius);

    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x00
    float fRadius;                                 // 0x08
};

// Where a path should end: a point in a space and how close counts as arrived.
class CombatPathDestinationLocation
{
public:
    explicit CombatPathDestinationLocation(const BGSWorldLocation& arLocation)
        : kLocation(arLocation.kLocation), pSpace(arLocation.pSpace), fRadius(CombatPath_DEFAULT_RADIUS)
    {
    }

    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
    float fRadius;           // 0x18
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters);

protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const REQUEST& arRequest, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8670
// Builds a path that orbits a world location at a radius.
CombatPath* CombatPathUtilities::CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location(arDestinationWorldLoc);
    CombatPathRequestOrbit orbitRequest(afOrbitRadius);
    CombatFlagsT<__int64> kParameters(aParameters);
    kParameters.Set(0x400);
    return CreateCombatPath(apActor, orbitRequest, location, kParameters);
}
}   // namespace ns_CombatPathUtilities_CreateOrbitPath

// @f4 0x1411f8710  game/ai/combat/CombatPathUtilities.cpp:322
namespace ns_CombatPathUtilities_CreateLandingPath_TESObjectREFR {
class BGSInventoryList;
class CombatPath;


// Path destination holding a world location and goal radius (0x20 bytes).
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Destination;  // 00
    float fRadius;                 // 18
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};



// CombatPath::DEFAULT_RADIUS (-1.0f), unnamed in the shared symbol map.
extern const float CombatPath_DEFAULT_RADIUS;

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);

    ~CombatPathRequestLanding()
    {
        CombatPathingRequest* p = pRequest;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }

    CombatPathingRequest* pRequest;                                               // 00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;   // 08
    float fHeading;                                                               // 0c
    LANDING_TYPE eLandingType;                                                    // 10
    float fSearchRadius;                                                          // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                         CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8710
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                                   CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    float fRadius = CombatPath_DEFAULT_RADIUS;
    // Q14: copy through __restrict pointers in this function so the back end hoists loads ahead of stores and reuses xmm0 for z.
    const BGSWorldLocation* __restrict pWorldLocation = &apLandingRef->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Destination;
    location.fRadius = fRadius;
    pLocation->Point.x = pWorldLocation->Point.x;
    pLocation->Point.y = pWorldLocation->Point.y;
    pLocation->Point.z = pWorldLocation->Point.z;
    pLocation->pSpace = pWorldLocation->pSpace;
    CombatPathRequestLanding landRequest(apLandingRef, apLandingRef->data.Angle.z, aeLandingType, 0.0f);

    return CreateCombatPath<CombatPathRequestLanding, CombatPathDestinationLocation>(apActor, landRequest, location, aParameters | 0x400);
}
}   // namespace ns_CombatPathUtilities_CreateLandingPath_TESObjectREFR

// @f4 0x1411f8920  game/ai/combat/CombatPathUtilities.cpp:370
namespace ns_CombatPathUtilities_CreateFlyingAttackPath {
class CombatPath;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    ~BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};


class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatPathingRequest
{
public:
    virtual void DeleteThis(unsigned int);
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) DeleteThis(1); }
    volatile long uiRefCount;
};


class CombatPathRequestFlyingAttack
{
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget);

    NiPointer<CombatPathingRequest> spData;
    uint64_t data08[2];
};

template <class T>
class CombatFlagsT
{
public:
    struct Value { T v; Value(T a) : v(a) {} };
    CombatFlagsT(T f) : Flags(f) {}
    Value Flags;
};
class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters);
protected:
    template <class Req, class Dest>
    static CombatPath* CreateCombatPath(Actor* apActor, const Req& arRequest, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8920
CombatPath* CombatPathUtilities::CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestFlyingAttack flyingAttackRequest(apTarget->GetHandle());
    return CreateCombatPath<CombatPathRequestFlyingAttack, CombatPathDestinationNone>(apActor, flyingAttackRequest, CombatFlagsT<__int64>(aParameters.Flags.v | 0x400));
}
}   // namespace ns_CombatPathUtilities_CreateFlyingAttackPath

// @f4 0x1411f8e20  game/ai/combat/CombatPathUtilities.cpp:483
namespace ns_CombatPathUtilities_GetChildPath {
extern const char str_CombatCoveredPath[]; // "CombatCoveredPath"
extern unsigned int CombatCoveredPath_GetClassType_uiclassType; // CombatCoveredPath::GetClassType class type
extern unsigned int CombatCoveredPath_GetClassType_local_static_guard; // CombatCoveredPath::GetClassType static guard


// src: PDB 1.10.155
struct BSUntypedPointerHandle
{
    unsigned int uiHandle;
};


// src: PDB 1.10.155
class CombatObjectBase : public NiRefObject
{
public:
    static unsigned int GenerateClassType(const char* apClassName); // 0x14108a550
};

// src: PDB 1.10.155
class CombatObject : public CombatObjectBase
{
};


// src: PDB 1.10.155
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kStateNone = 0
    };
    enum SPEED
    {
        kSpeedNone = 0
    };

    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int auiPoint);
    virtual bool GetPathDestination_2(void* apLocation);
    virtual bool GetPathDistance(float* apfDistance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float afDistance, void* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed_2(SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiPoint);
    virtual void* GetRequest();
    virtual void* GetPathingRequest();
    virtual unsigned int GetPathType() const;

    BSUntypedPointerHandle hActor;         // 0x10
    STATE eState;                          // 0x14
    STATE eLastState;                      // 0x18
    SPEED eSpeed;                          // 0x1c
    AITimer RetryTimer;                    // 0x20
    AITimer WaitTimer;                     // 0x28
    NiPointer<CombatPathController> spPathController; // 0x30
    int iFlags;                            // 0x38
};

// src: PDB 1.10.155
class CombatCoveredPath : public CombatPath
{
public:
    static unsigned int GetClassType()
    {
        unsigned int uiClassType;

        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0)
        {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            uiClassType = CombatObjectBase::GenerateClassType(str_CombatCoveredPath);
            CombatCoveredPath_GetClassType_uiclassType = uiClassType;
        }
        else
        {
            uiClassType = CombatCoveredPath_GetClassType_uiclassType;
        }
        return uiClassType;
    }

    STATE eInternalState;                  // 0x40
    NiPointer<CombatPath> spCoveredPath;   // 0x48
};

// src: PDB 1.10.155
class CombatPathUtilities
{
public:
    static CombatPath* GetChildPath(const CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411f8e20
CombatPath* CombatPathUtilities::GetChildPath(const CombatPath* apPath)
{
    const NiPointer<CombatPath>& rChildPath = static_cast<const CombatCoveredPath*>(apPath)->spCoveredPath;

    return apPath->GetPathType() == CombatCoveredPath::GetClassType() ?
        rChildPath : NiPointer<CombatPath>();
}
}   // namespace ns_CombatPathUtilities_GetChildPath

// @f4 0x1411f9580  game/ai/combat/CombatPathUtilities.cpp:644
namespace ns_CombatPathUtilities_CheckUseCoveredPath {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fCombatRangedDistance_uValue_str;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor;

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : kHandle() {}
    BSPointerHandle(uint32_t auiBits) : kHandle(auiBits) {}

    Handle kHandle;
};

typedef BSPointerHandle<Actor> ActorHandle;


struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

class CombatGroup {
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

class CombatController {
public:
    ActorHandle GetTargetHandle() const { return hTarget; }
    Actor* GetCachedTarget() const { return pCachedTarget; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    uint64_t unk00[8];
    CombatGroup* pCombatGroup;
    uint64_t unk48[4];
    uint32_t hAttacker_iBits;
    ActorHandle hTarget;
    uint64_t unk70[34];
    Actor* pCachedTarget;
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    bool IsCellAttached();
};

class Actor : public TESObjectREFR {
public:
    bool CanEnterCover() const;
    bool CanUseCover() const;
    bool IsFleeing();

    uint64_t unk30[95];
    CombatController* pCombatController;
};

float CombatUtilities_CalculateAttackRange(Actor* apTarget, Actor* apActor);

class CombatHandlePtr {
public:
    CombatHandlePtr(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const ActorHandle*>(&BSUntypedPointerHandle_21_5_hNull) : arHandle)
    {
        spActor.pObject = 0;
        if (hHandle.kHandle.iBits != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hHandle, spActor);
            pActor = spActor.pObject;
        } else {
            pActor = pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
    Actor* pCached;
    ActorHandle hHandle;
};

template <class T>
class CombatFlagsT {
public:
    bool TestAny(T aMask) const { return (Flags & aMask) != 0; }
    bool TestBit(int aBit) const { return ((static_cast<uint64_t>(Flags) >> aBit) & 1) != 0; }

    T Flags;
};

class CombatPathUtilities {
protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters);
};

static inline bool IsBeyondCoverMaxRange(Actor* apTarget, Actor* apActor) {
    const float fMaxRange = fCombatRangedDistance_uValue_str;
    return CombatUtilities_CalculateAttackRange(apTarget, apActor) > fMaxRange;
}

// src: PC_PDB_2019 0x1411f9580
bool CombatPathUtilities::CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters) {
    bool bUseCovered = false;
    if (apActor->CanEnterCover() && apActor->CanUseCover() && apActor->IsCellAttached() && !apActor->IsFleeing()) {
        if (!aParameters.TestAny(0x10400)) {
            if (aParameters.TestBit(11)) {
                bUseCovered = true;
            } else if (apActor->pCombatController) {
                CombatController* pController = apActor->pCombatController;
                CombatHandlePtr sptarget(pController->GetCachedTarget(), pController->GetTargetHandle());
                Actor* pTarget = sptarget.GetPtr();
                if (pTarget) {
                    if (!apActor->pCombatController->GetCombatGroup()->GetTargetObserved(pTarget) ||
                        IsBeyondCoverMaxRange(pTarget, apActor)) {
                        bUseCovered = true;
                    }
                }
            }
        }
    }
    return bUseCovered;
}
}   // namespace ns_CombatPathUtilities_CheckUseCoveredPath

// @f4 0x1411fa100  game/ai/combat/CombatPathUtilities.cpp:866
namespace ns_CombatApproachTargetPathController_SaveGame {
// src: PC_PDB_2019 0x1411fa100 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class CombatObject;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
class CombatPath
{
public:
    enum SPEED
    {
    };
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the inner and outer
// radius and pathing distance, the flags, the speed and the update timer. The speed, an enumeration, goes through
// SaveDataEndian with its own size, as the game's code calls it. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void CombatApproachTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fInnerRadius, sizeof(fInnerRadius), 0);
    apSaveGameBuffer->SaveData(&fOuterRadius, sizeof(fOuterRadius), 0);
    apSaveGameBuffer->SaveData(&fPathingDistance, sizeof(fPathingDistance), 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatApproachTargetPathController_SaveGame

// @f4 0x1411fa3d0  game/ai/combat/CombatPathUtilities.cpp:913
namespace ns_CombatFollowTargetPathController_Start {
class CombatController;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};


class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
    uint8_t referenceData[0x328 - 0x30];

public:
    CombatController* pCombatController;
};


template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);
extern "C" float AITimer_fTimer;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class CombatAimController : public NiRefObject {
public:
    enum PRIORITY { kMatchTargetPriority = 3 };

    bool CanUpdate() const { return bUpdateDisabled == 0; }

    void Start()
    {
        if (AITimer_fTimer - fLastUpdate >= fUpdateInterval && CanUpdate())
            Update();
    }

private:
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual bool CheckAim(float time);
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void Update();

    uint8_t aimData[0x34 - 0x10];
    unsigned int : 1;
    unsigned int bUpdateDisabled : 1;
    float fLastUpdate;
    float fUpdateInterval;
};

class CombatMatchTargetAimController : public CombatAimController {
public:
    CombatMatchTargetAimController(CombatController* apController, BSPointerHandle<Actor> ahTarget,
        PRIORITY aePriority);

    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }
};

template <class T>
class CombatFlagsT {
public:
    bool Test(T mask) const { return (iFlags & mask) != 0; }
    void Set(T mask) { iFlags |= mask; }

private:
    T iFlags;
};

class CombatPath {
    uint8_t pathData[0x10];

public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathController : public NiRefObject {
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);
    virtual void ReservedSlot5();

public:
    virtual void Start(CombatPath* apPath);

private:
    uint8_t pathControllerData[0x8];
};

class CombatFollowTargetPathController : public CombatPathController {
public:
    void Start(CombatPath* apPath) override;

private:
    enum { kSkipAimController = 1, kStartedAimController = 2 };

    BSPointerHandle<Actor> hTarget;
    uint8_t followData[0x28 - 0x1c];
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

template <class T>
class CombatHandlePtrProxy {
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, pointer);
        resolved = pointer.get();
    }

    T* get() const { return resolved; }
    T* operator->() const { return resolved; }

private:
    // The owning pointer keeps the resolved object alive for the proxy's lifetime.
    NiPointer<T> pointer;
    T* resolved;
};

// src: PC_PDB_2019 0x1411fa3d0
void CombatFollowTargetPathController::Start(CombatPath* apPath)
{
    __declspec(align(16)) CombatHandlePtrProxy<Actor> spactor(apPath->hActor);

    if (spactor.get()) {
        if (spactor->pCombatController && !Flags.Test(kSkipAimController)) {
            spAimController = new CombatMatchTargetAimController(spactor->pCombatController, hTarget,
                CombatAimController::kMatchTargetPriority);
            spAimController->Start();
            Flags.Set(kStartedAimController);
        }
    }
}
}   // namespace ns_CombatFollowTargetPathController_Start

// @f4 0x1411fa9c0  game/ai/combat/CombatPathUtilities.cpp:999
namespace ns_CombatFollowTargetPathController_SaveGame {
// src: PC_PDB_2019 0x1411fa9c0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class CombatObject;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatFollowTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
    AITimer UpdateTimer;
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the distance to keep,
// the update timer, the aim controller and the flags. The metadata argument is unused by these writes and the game's
// code shows no value for it: written 0.
void CombatFollowTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatFollowTargetPathController_SaveGame

// @f4 0x1411fbc00  game/ai/combat/CombatPathUtilities.cpp:1264
namespace ns_CombatPathingGoalPolicyFollow_SaveGame {
class CombatPathingGoalPolicyFollow;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

private:
    friend class CombatPathingGoalPolicyFollow;

    long refCountAndHandle;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class CombatPathingGoalPolicyFollow;

    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class CombatPathingGoalPolicyFollow;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

class CombatPathingSolution {
public:
    BSTSmartPointer<BSPathingSolution> spPath;
    float fPathParameter;
};

class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0();
    virtual bool DoWrite(float value);

private:
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();

public:
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>& solution);

private:
    virtual void ReservedSlot14();

public:
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    ~PathingStreamSaveGame() override;

private:
    BGSSaveGameBuffer* pSaveGameBuffer;
};

class CombatPathingGoalPolicyFollow {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t goalPolicyData[0x28];
    BSPointerHandle<Actor> hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    uint8_t goalLocationData[0x20];
    CombatPathingSolution TargetPath;
};

static_assert(offsetof(CombatPathingSolution, fPathParameter) == 0x8, "Path parameter offset");
static_assert(sizeof(CombatPathingGoalPolicyFollow) == 0x68, "Follow policy layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");
static_assert(sizeof(PathingStreamSaveGame) == 0x10, "Save stream layout");

// src: PC_PDB_2019 0x1411fbc00
void CombatPathingGoalPolicyFollow::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<Actor> target = { nullptr };
        BSPointerHandle<Actor> handle = hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, target);
        Actor* actor = target.object;
        apSaveGameBuffer->SaveFormID(actor, 0);
        if (actor) {
            BSHandleRefObject* referencedObject = actor;
            if ((_InterlockedDecrement(&referencedObject->refCountAndHandle) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    {
        const float value = fTargetAimHeading;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fTargetRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fDistance;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    PathingStreamSaveGame saveStream(apSaveGameBuffer);
    BSPathingStreamWrite& stream = saveStream;
    stream.DoWritePathingSolution(TargetPath.spPath);
    stream.DoWrite(TargetPath.fPathParameter);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_SaveGame

// @f4 0x1411fbd40  game/ai/combat/CombatPathUtilities.cpp:1277
namespace ns_CombatPathingGoalPolicyFollow_LoadGame {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};



// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool Unknown20();
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool DoReadPathingRequest();
    virtual bool DoReadPathingSolution(void* apSolution);
};

// A pathing stream over a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> > {
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.DoReadPathingSolution(&arValue);
        }
    };
}

class CombatNavmeshSearch;



// A path an actor follows and how far along it is.  src: PC_PDB_2019 CombatPathingSolution
class CombatPathingSolution {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >::Read(stream, spPath);
        BSPathingStream::Trait<float>::Read(stream, fPosition);
    }

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// A BSTTuple3<unsigned int, float, NiPoint3>.  src: PC_PDB_2019 BSTTuple3
struct Unknown_GoalLocation {
    uint32_t first;
    float second;
    NiPoint3 third;
};

// A BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown_GoalLocationArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};




// A goal policy that follows a target actor.  src: PC_PDB_2019 CombatPathingGoalPolicyFollow
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    Unknown_GoalLocationArray GoalLocationArray;
    uint32_t uiDesiredGoalIndex;
    uint32_t uiCurrentGoalIndex;
    CombatPathingSolution TargetPath;
};

// Reads the target, its heading, radius and distance, then the target's path from a save game.  src: PC_PDB_2019 0x1411fbd40
void CombatPathingGoalPolicyFollow::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fTargetAimHeading, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fTargetRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
    TargetPath.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_LoadGame

// @f4 0x1411fd020  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation_uchar {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

class Unknown_NavmeshArray;

// A position on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& rhs);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation, uint8_t aFlags);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// A BSTArray on BSTSmallArrayHeapAllocator<112>.
template <class T>
class Unknown_Array {
public:
    T* Data()
    {
        T* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<T*>(local);
        } else {
            pData = static_cast<T*>(heap);
        }
        return pData;
    }

    template <class A0, class A1>
    void Construct(uint32_t index, A0 aArg0, A1 aArg1)
    {
        new (Data() + index) T(aArg0, aArg1);
    }

    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1411fd020 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation,unsigned char>)
    uint32_t BSTArray_Add_BSVirtualPathingNode_112_uchar(BSPathingLocation aP0, uint8_t aP1)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Construct(index, aP0, aP1);
        }
        return index;
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[112];
    };
    BSTArrayBase base;
};

template class Unknown_Array<BSVirtualPathingNode>;
}   // namespace ns_BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation_uchar

// @f4 0x1411fdc20  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow {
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
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow

// @f4 0x141208ff0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                  // BSTArrayBase::BSTArrayBase

template <class T>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t eSearchState;   // 1c8
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatPathingGoalPolicyFollow {
public:
    CombatPathingGoalPolicyFollow() : pSearch(0), unk28(0), unk30(0), unk50(0xffffffffffffffffULL), unk58(0), unk60(0) {}
    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSTArray<uint64_t> unk38;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), unk08(0), unk10(0x10000), unk14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00
    uint64_t unk08;
    uint32_t unk10;
    bool unk14;
};

template <class Base>
class CombatPathingSearchPolicyTunnel : public Base {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0), bTunnelFound(false) {}
    void Setup(CombatNavmeshSearch* apSearch) {
        Base::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*Base::pSearch->spRequest);
        bTunnelFound = false;
    }

    float fTunnelCost;   // 18
    bool bTunnelFound;   // 1c
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x141208ff0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest->InitializeSearch(this))
        eSearchState = 2;
    CombatPathingGoalPolicyFollow::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x141209520  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_2 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : fAimHeading(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int fAimHeading;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209520
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_2

// @f4 0x141209720  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_4 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209720
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_4

// @f4 0x141209970  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_6 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209970
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_6

// @f4 0x14120a690  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_16 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : fAimHeading(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int fAimHeading;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120a690
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_16

// @f4 0x14120a890  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatPathUtilities {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120a890
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatPathUtilities

// @f4 0x14120aae0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_CombatPathUtilities {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120aae0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_CombatPathUtilities

// @f4 0x14120b7f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_23 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : fAimHeading(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int fAimHeading;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120b7f0
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_23

// @f4 0x14120b9f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120b9f0
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14120bc40  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;


class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120bc40
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14120c8f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPathUtilities_25 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};



struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : fAimHeading(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int fAimHeading;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120c8f0
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_25

// @f4 0x14120cb10  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cb10
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14120cc40  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cc40
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14120cd80  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cd80
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14120d060  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestLanding {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestLanding {
public:
    CombatPathRequestLanding();
    char data[0x18];
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d060
template <>
CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestLanding

// @f4 0x14120d360  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestOrbit {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestOrbit {
public:
    CombatPathRequestOrbit();
    char data[0x10];
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d360
template <>
CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestOrbit

// @f4 0x14120d9f0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    unsigned int refCount;
};
class CombatObject : public NiRefObject {};
struct AITimer {
    AITimer() : fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
    float fStartTime,fTargetTime;
};
template<class T> struct CombatFlagsT {
    CombatFlagsT() : bits(0) {}
    T bits;
};
template<class T> struct CombatPointer {
    CombatPointer() : pointer(0) {}
    T* pointer;
};
struct ActorHandle { ActorHandle() : value(0) {} unsigned int value; };
class CombatPath : public CombatObject {
public:
    CombatPath() {}
    virtual ~CombatPath();
    ActorHandle hActor;
    int eState,eLastState,eSpeed;
    AITimer RetryTimer,WaitTimer;
    CombatPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal();
    unsigned char requestState[32];
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
class CombatPathDestinationLocations {
public:
    CombatPathDestinationLocations() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
template<class Path,class Request,class Destination> class CombatPathT : public Path,public Request,public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};
// src: PC_PDB_2019 0x14120d9f0
template<> CombatPathT<CombatPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>::CombatPathT() {}

}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14120de50
namespace ns_CombatPathDestinationRefs_ctor_CombatPathUtilities {
// Constructor of a destination reference list: copies the destination data (when a source is
// given), then the extra values, and starts the list part.

struct DestData {
    uint32_t a;       // +0x00
    uint32_t b;       // +0x04
    uint32_t c;       // +0x08
    uint32_t unk0c;
    uint64_t d;       // +0x10
    uint32_t e;       // +0x18
    uint32_t unk1c;
    DestData(const DestData* s) : a(s->a), b(s->b), c(s->c), d(s->d), e(s->e) {}
};


class SubList_BSTArray_ctor_BSTTuple_CombatPathUtilities {
public:
    SubList_BSTArray_ctor_BSTTuple_CombatPathUtilities(const SubList_BSTArray_ctor_BSTTuple_CombatPathUtilities& other);
    uint8_t unk[0x20];
};

class CombatPathDestinationRef : public DestData {
public:
    CombatPathDestinationRef(const CombatPathDestinationRef* src) : DestData(src), value(src->value), ids(src->ids) {}
    virtual ~CombatPathDestinationRef();
    uint32_t value;    // +0x28
    AITimer ids;        // +0x2c
    uint32_t unk34;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    CombatPathDestinationRefs(const CombatPathDestinationRefs* src);
    virtual ~CombatPathDestinationRefs();
    SubList_BSTArray_ctor_BSTTuple_CombatPathUtilities list;  // +0x38
};

// src: RTTI (class names)
CombatPathDestinationRefs::CombatPathDestinationRefs(const CombatPathDestinationRefs* src)
    : CombatPathDestinationRef(src), list(src->list)
{
}
}   // namespace ns_CombatPathDestinationRefs_ctor_CombatPathUtilities

// @f4 0x14120e210  game/ai/combat/CombatPathingRequest.h:197
namespace ns_CombatPathingRequestAdapter_ctor_BSPathingRequest {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline NiPointer& operator=(T* other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        T* old = object;
        if (old != other) {
            object = other;
            other = old;
        }
        if (other) {
            if (_InterlockedDecrement(&other->refCount) == 0) {
                delete other;
            }
        }
        return *this;
    }
    T* object;
};

void BSPathingRequest_CopyTo(NiRefObject* request, void* adapter);

class __declspec(novtable) PathingRequestAdapter {
public:
    __forceinline PathingRequestAdapter() {
        CombatPathingRequest_ctor();
    }
    virtual ~PathingRequestAdapter();
    void CombatPathingRequest_ctor();

    uint8_t unk08[0x160];
};

class CombatPathingRequestAdapter : public PathingRequestAdapter {
public:
    CombatPathingRequestAdapter(NiRefObject* request);
    virtual ~CombatPathingRequestAdapter();

    NiPointer<NiRefObject> request;
};

CombatPathingRequestAdapter::CombatPathingRequestAdapter(NiRefObject* apRequest) {
    this->request = apRequest;
    BSPathingRequest_CopyTo(this->request.object, this);
}
}   // namespace ns_CombatPathingRequestAdapter_ctor_BSPathingRequest

// @f4 0x1412100f0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
// Stand-in for the CombatSharedPathT<CombatCoveredPath> base (src: RTTI); its destructor is CombatSharedPathT_CombatCoveredPath_dtor.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor
{
public:
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor();

    char pad08[0xc];
    uint32_t state;             // 0x14
};



void CombatPath_Fail(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor
{
public:
    virtual ~CombatPathT();

    char pad18[0xd0 - 0x18];
    RefObject* shared;    // 0xd0
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        CombatPath_Fail(this);
    RefObject* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141211320  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
// Stand-in for the CombatPath base (src: RTTI); its destructor is CombatPath_dtor.
class CombatPathBase_CombatPath_dtor
{
public:
    virtual ~CombatPathBase_CombatPath_dtor();

    char pad08[0xc];
    uint32_t state;             // 0x14
};

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    volatile long refCount;     // 0x08
};

class CombatPath;
class CombatPathRequestFlyingAttack;

void CombatPath_Fail(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatPath_dtor
{
public:
    virtual ~CombatPathT();

    char pad18[0x28];
    CombatPathingRequest* shared;   // 0x40
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        CombatPath_Fail(this);
    CombatPathingRequest* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141211ad0
namespace ns_CombatPathRequestWeightedMultiGoal_dtor {
// src: PC_PDB_2019 0x141211ad0
// CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal() (Game/AI/Combat/CombatPathUtilities.cpp):
// frees the goal costs, then the multi-goal request part (releases its goals).

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The goals a request refers to (reduced: reference count at +8, deleted through the virtual destructor).
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (CombatPathRequestMultiGoal, reduced)
class CombatPathRequestMultiGoal
{
public:
    BSTSmartPointer<CombatPathingRequest> spGoals;   // 00
};

// src: PC_PDB_2019 (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    ~CombatPathRequestWeightedMultiGoal();

    BSTArray<float, BSTArrayHeapAllocator> CostArray;   // 08
};

CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal()
{
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_dtor

// @f4 0x14121bf00  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFollow {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class CombatPathingRequest {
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
    SharedRef(CombatPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    CombatPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    CombatPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFollow(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFollow

// @f4 0x14121c070  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct RefPtr {
    Ref* ptr;
    RefPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RefPtr() {
        Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(Ref** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Build

// @f4 0x14121c1e0  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_CombatPathingRequestStandard_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct RefPtr {
    Ref* ptr;
    RefPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RefPtr() {
        Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(Ref** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_Build

// @f4 0x14121c350  game/ai/combat/CombatPath.inl:161
namespace ns_CombatPathRequestAdapter_PathingRequestFly_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct PathingRequestFly {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Owner {
    uint8_t pad00[0x168];
    PathingRequestFly* sub;
};

struct OwnerPtr {
    Owner* ptr;
};

struct RefPtr {
    PathingRequestFly* ptr;
    RefPtr(PathingRequestFly* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        PathingRequestFly* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(OwnerPtr* owner, void* apPath) {
    PathingRequestFly* r = owner->ptr->sub;
    RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_Build

// @f4 0x14121c4f0  game/ai/combat/CombatPath.inl:161
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Build {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class PathingRequestFlyAction {
public:
    virtual ~PathingRequestFlyAction();

    int uiRefCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref(PathingRequestFlyAction* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    Unknown_Ref(const Unknown_Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~Unknown_Ref()
    {
        PathingRequestFlyAction* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount))) {
            delete held;
        }
    }

    PathingRequestFlyAction* object;
};

// A block whose reference count sits at 0x00.
class Unknown_Data {
public:
    int unk00;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

Unknown_Data* BSPathingSolution_ctor(void* memory);
void BSPathingSolution_dtor(Unknown_Data* data);

// Holds a reference to an Unknown_Data.
class Unknown_DataRef {
public:
    explicit Unknown_DataRef(Unknown_Data* data) : data(data)
    {
        if (data) {
            _InterlockedIncrement(reinterpret_cast<long*>(&data->unk00));
        }
    }
    ~Unknown_DataRef()
    {
        Unknown_Data* held = data;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk00))) {
            BSPathingSolution_dtor(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    Unknown_Data* data;
};

class Unknown_Arg;

class Unknown_Source {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    PathingRequestFlyAction* unk168;
};

class LocalUnknown;
extern LocalUnknown* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class UnknownCopy;
extern UnknownCopy* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

void BSPathingRequest_CopyTo(Unknown_Source* source, PathingRequestFlyAction* object);
bool BSPathing_BuildPath(LocalUnknown* manager, const Unknown_Ref& ref, Unknown_DataRef* data);
bool CombatPathManager_SetPath(UnknownCopy* owner, Unknown_Arg* arg, const Unknown_Ref& ref, Unknown_DataRef* data);

class Unknown {
public:
    Unknown_Source* unk00;

    bool CombatPathRequestAdapter_PathingRequestFlyAction_Build(Unknown_Arg* arg);
};

bool Unknown::CombatPathRequestAdapter_PathingRequestFlyAction_Build(Unknown_Arg* apPath)
{
    Unknown_Ref object(unk00->unk168);
    BSPathingRequest_CopyTo(unk00, object.object);
    void* memory = GetMemoryManager().Allocate(0xb0, 0, false);
    Unknown_DataRef sppath(memory ? BSPathingSolution_ctor(memory) : nullptr);
    bool added = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, Unknown_Ref(object), &sppath);
    return added ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, object.object, &sppath) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Build

// @f4 0x14121c690  game/ai/combat/CombatPath.inl:161
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct PathingRequestFlyHover {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Owner {
    uint8_t pad00[0x168];
    PathingRequestFlyHover* sub;
};

struct OwnerPtr {
    Owner* ptr;
};

struct RefPtr {
    PathingRequestFlyHover* ptr;
    RefPtr(PathingRequestFlyHover* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        PathingRequestFlyHover* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(OwnerPtr* owner, void* apPath) {
    PathingRequestFlyHover* r = owner->ptr->sub;
    RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Build

// @f4 0x14121c830  game/ai/combat/CombatPath.inl:161
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct PathingRequestFlyLand {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Owner {
    uint8_t pad00[0x168];
    PathingRequestFlyLand* sub;
};

struct OwnerPtr {
    Owner* ptr;
};

struct RefPtr {
    PathingRequestFlyLand* ptr;
    RefPtr(PathingRequestFlyLand* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        PathingRequestFlyLand* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(OwnerPtr* owner, void* apPath) {
    PathingRequestFlyLand* r = owner->ptr->sub;
    RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Build

// @f4 0x14121c9d0  game/ai/combat/CombatPath.inl:161
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct PathingRequestFlyOrbit {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Owner {
    uint8_t pad00[0x168];
    PathingRequestFlyOrbit* sub;
};

struct OwnerPtr {
    Owner* ptr;
};

struct RefPtr {
    PathingRequestFlyOrbit* ptr;
    RefPtr(PathingRequestFlyOrbit* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        PathingRequestFlyOrbit* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(OwnerPtr* owner, void* apPath) {
    PathingRequestFlyOrbit* r = owner->ptr->sub;
    RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Build

// @f4 0x14121cb70  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFollow {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFollow(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFollow

// @f4 0x14121cc70  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyRetreat {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyRetreat(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyRetreat()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyRetreat

// @f4 0x14121ebe0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;



// A combat path that keeps to cover.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatCoveredPath : public CombatObjectBase {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    uint8_t unknown10[0x68];
};

// The goals of a path request with several goals.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestMultiGoal {
public:
    CombatPathRequestMultiGoal() : actor(0) {}

    CombatPathingRequest* actor;
    BSTArray goals;
};

// A destination of several locations.  src: modding community (Buffout 4 PDB, name)
class CombatPathDestinationLocations {
};



// Allocates and constructs a new CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x98, 0, false);  // sizeof(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>)
    return memory ? new (memory) CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1412206d0  game/ai/combat/CombatPath.h:317
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Allocated{static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
struct Inner_PathingRequestFlyLand_ctor:Allocated{char fields[0x180];Inner_PathingRequestFlyLand_ctor();};
struct CombatPathingRequestAdapter:Allocated{virtual void Destroy(unsigned);long count;char fields[0x164];CombatPathingRequestAdapter(Inner_PathingRequestFlyLand_ctor*);};
struct Owner{CombatPathingRequestAdapter* value;CombatPathingRequestAdapter* CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest();};
CombatPathingRequestAdapter* Owner::CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(){CombatPathingRequestAdapter* created=new CombatPathingRequestAdapter(new Inner_PathingRequestFlyLand_ctor);CombatPathingRequestAdapter* old=value;if(created!=old){if(created)_InterlockedIncrement(&created->count);value=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}return value;}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest

// @f4 0x14122c7e0  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFollow {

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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFollow(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFollow

// @f4 0x14122c880  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_CombatPathingRequestStandard_LoadGame {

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
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_LoadGame

// @f4 0x141234020  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141234150  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141234280  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141234630  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141234760  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x48];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141234970  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141234aa0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141234bd0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141234d00  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141234e30  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141235200  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141235330  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight

// @f4 0x141235460  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141235810  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141235940  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x48];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141235b50  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141235c80  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141235db0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141235ee0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141236010  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412363d0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141236500  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141236630  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412369d0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141236b00  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x48];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141236d00  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141236e30  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141236f60  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141237090  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412371c0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141237690  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    SmartPtr1 ptr40;
    uint8_t sub48[8];

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional flight data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptr40);
    }
    CombatPathDestinationLocation_SaveGame(sub48, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412377b0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141237b40  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141237c60  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x48];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141237e60  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141237f80  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x38];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412380b0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412381d0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412382f0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr1 {
    CombatPathingRequest* ptr;

    SmartPtr1(const SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~SmartPtr1() {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2 {
    volatile long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;

    SmartPtr2() : ptr(NULL) {}

    ~SmartPtr2() {
        RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*WritePtr1Fn)(void* self, const SmartPtr1& ptr);
typedef void (*WritePtr2Fn)(void* self, SmartPtr2* ptr);

struct SaveStream {
    void** vftable;
    void* inner;

    SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const SmartPtr1& p) { ((WritePtr1Fn)vftable[12])(this, SmartPtr1(p)); }
    void WritePtr2(SmartPtr2* p) { ((WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    {
        SaveStream s1(apSaveGameBuffer);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, apSaveGameBuffer);
    if (state == 8) {
        SaveStream stream(apSaveGameBuffer);
        SmartPtr2 sppath;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.WritePtr2(&sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141239820  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFollow {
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

class CombatPathingGoalPolicyFollow;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239820
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFollow

// @f4 0x141239900  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Start {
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

class CombatPathingRequestMultiGoal;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239900
template <>
bool CombatPathRequest<CombatPathingRequestMultiGoal >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Start

// @f4 0x1412399e0  game/ai/combat/CombatPath.inl:132
namespace ns_CombatPathRequestAdapter_PathingRequestFly_Start {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t Start_Location_pNavMesh;           // 20
    uint64_t Start_Location_pNavMeshes;           // 28
    uint64_t Start_Location_spCell_pPtr;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t Goal_Location_pNavMesh;           // 68
    uint64_t Goal_Location_pNavMeshes;           // 70
    uint64_t Goal_Location_spCell_pPtr;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t ActorAttributes_spLockData_pPtr;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t spDefaultParameters_pPtr;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t OptionalStartArray_pBuffer;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t spSearchArea_m_pObject;          // 158
    uint64_t spUpdatingPath_pPtr;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1412399e0
bool CombatPathRequestAdapter<PathingRequestFly>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.spObject.m_pObject || !spactor.spObject.m_pObject->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_Start

// @f4 0x141239b00  game/ai/combat/CombatPath.inl:132
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Start {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239b00 (PathingRequestFlyAction: the request type this adapter is made for)
class PathingRequestFlyAction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t Start_Location_pNavMesh;           // 20
    uint64_t Start_Location_pNavMeshes;           // 28
    uint64_t Start_Location_spCell_pPtr;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t Goal_Location_pNavMesh;           // 68
    uint64_t Goal_Location_pNavMeshes;           // 70
    uint64_t Goal_Location_spCell_pPtr;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t ActorAttributes_spLockData_pPtr;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t spDefaultParameters_pPtr;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t OptionalStartArray_pBuffer;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t spSearchArea_m_pObject;          // 158
    uint64_t spUpdatingPath_pPtr;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239b00
bool CombatPathRequestAdapter<PathingRequestFlyAction>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Start

// @f4 0x141239c20  game/ai/combat/CombatPath.inl:132
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Start {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239c20 (PathingRequestFlyHover: the request type this adapter is made for)
class PathingRequestFlyHover;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t Start_Location_pNavMesh;           // 20
    uint64_t Start_Location_pNavMeshes;           // 28
    uint64_t Start_Location_spCell_pPtr;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t Goal_Location_pNavMesh;           // 68
    uint64_t Goal_Location_pNavMeshes;           // 70
    uint64_t Goal_Location_spCell_pPtr;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t ActorAttributes_spLockData_pPtr;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t spDefaultParameters_pPtr;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t OptionalStartArray_pBuffer;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t spSearchArea_m_pObject;          // 158
    uint64_t spUpdatingPath_pPtr;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239c20
bool CombatPathRequestAdapter<PathingRequestFlyHover>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Start

// @f4 0x141239d40  game/ai/combat/CombatPath.inl:132
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Start {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239d40 (PathingRequestFlyLand: the request type this adapter is made for)
class PathingRequestFlyLand;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t Start_Location_pNavMesh;           // 20
    uint64_t Start_Location_pNavMeshes;           // 28
    uint64_t Start_Location_spCell_pPtr;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t Goal_Location_pNavMesh;           // 68
    uint64_t Goal_Location_pNavMeshes;           // 70
    uint64_t Goal_Location_spCell_pPtr;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t ActorAttributes_spLockData_pPtr;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t spDefaultParameters_pPtr;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t OptionalStartArray_pBuffer;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t spSearchArea_m_pObject;          // 158
    uint64_t spUpdatingPath_pPtr;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239d40
bool CombatPathRequestAdapter<PathingRequestFlyLand>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Start

// @f4 0x141239e60  game/ai/combat/CombatPath.inl:132
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Start {
class Actor;

// src: PC_PDB_2019 0x1424c22b0 (BSPathingRequest layout: vtable, reference count at 8)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apDest) const;

    volatile long uiRefCount;
};

// src: RTTI (PathingRequestFlyOrbit)
class PathingRequestFlyOrbit : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x1424c22b0 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x140dae310 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->uiRefCount);
        T* pOld = pObject;
        pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;
};


// src: PC_PDB_2019 0x140dae310 (Actor; handle reference object at 0x20)
class TESFileArray;
class Actor
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pVtable00;
    TESFileArray* pVtable08;
    void* pVtable10;
    void* pVtable18;
    BSHandleRefObject kHandleRef;
};

// src: PC_PDB_2019 0x140023740 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSUntypedPointerHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandle)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.pObject)
            spObject.pObject->kHandleRef.DecRefCount();
    }
    // src: reasoned name (the looked-up object, or null when the handle no longer resolves)
    T* GetObjectPtr() const { return spObject.pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141220400 (CombatPathingRequestAdapter; request pointer at 0x168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint8_t aData[0x158];
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPath)
class CombatPath
{
public:
    void* pVtable;
    uint64_t uiCombatObject08;
    BSPointerHandle<Actor> hActor;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequest)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequestAdapter)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239e60
bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Start(CombatPath* apPath)
{
    bool bResult = true;
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Q14: the request pointer is default-constructed, then assigned; copy-constructing it in one step
    // keeps the adapter pointer in rbx instead of rax at the first load.
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.pObject);
    if (!spactor.GetObjectPtr() || !spactor.GetObjectPtr()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Start

// @f4 0x142ac0da0  game/ai/combat/CombatPathUtilities.cpp:74
namespace ns_init_bCombatPathSprinting {
// src: PC_PDB_2019 0x142ac0da0: bCombatPathSprinting. One definition, two functions: its dynamic initializer 0x142ac0da0 and its atexit
// destructor 0x142bedbc0.
SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);
}   // namespace ns_init_bCombatPathSprinting

// @f4 0x142bedbc0
// src: PC_PDB_2019 0x142ac0da0: bCombatPathSprinting. One definition, two functions: its dynamic initializer 0x142ac0da0 and its atexit
// destructor 0x142bedbc0.
SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);
