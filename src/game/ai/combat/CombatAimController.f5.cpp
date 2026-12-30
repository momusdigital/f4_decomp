// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "OBJ_REFR.h"
#include <float.h>
#include "AITimer.h"
#include "Actor.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/CombatTargetPtrProxy.h"
#include "shared/CombatRange.h"

// @f4 0x140fef2d0  game/ai/combat/CombatAimController.cpp:167
namespace ns_CombatAimController_CheckAim_float {
class HandleManager;


// Only the members this function needs. No virtual function of TESForm is called here.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectCELL;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // +00 name guessed
    NiPoint3A Location;  // +10 name guessed
};

// Only the members this function needs; the other bases of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t uiUnknown30;  // other bases, not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    TESObjectCELL* pParentCell;  // +B8
    OBJ_REFR data;               // +C0
};

class Actor : public TESObjectREFR
{
public:
    float GetAimHeading() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;


class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder (SaveGame), not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual bool CheckAim(float afMaxAngle);
    virtual void UnknownVirtual58();  // placeholder (CheckExactAim), not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();  // slot 0x68, name from the subclass overrides

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    virtual bool CheckAim(float afMaxAngle);

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

extern float AITimer_fTimer;  // current AI time (guess)
extern const float DEG_1_CombatAimController;  // DEG_1

float GetAngleDelta(float afAngle1, float afAngle2);

// src: PC_PDB_2019 0x140fef2d0
bool CombatAimController::CheckAim(float afMaxAngle)
{
    if (AITimer_fTimer > UpdateTimer.fStartTime)
        Update();

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    float fHeading = spattacker.pPointer->GetAimHeading();
    NiPoint3 vec;
    vec = AimLocation - spattacker.pPointer->data.Location;
    float fDelta = GetAngleDelta(vec.GetUnclampedZAngleFromVector(), fHeading);
    return fabsf(fDelta) < afMaxAngle * 0.5f * DEG_1_CombatAimController;
}
}   // namespace ns_CombatAimController_CheckAim_float

// @f4 0x140ff3930  game/ai/combat/CombatAimController.cpp:1064
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CalculateAimLocation_CombatAimController {
// src: PC_PDB_2019 0x140ff3930 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, layouts and virtual slots of the
// stand-in types; untouched ranges are gaps named by their offset)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class BGSProjectile;
class CombatController;

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21,5>::hNull
extern float AITimer_fTimer;                                // AITimer::fTimer

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ACTOR_LOS_LOCATION : int
{
    ACTOR_LOS_LOCATION_NONE = 0,
    ACTOR_LOS_LOCATION_EYE = 1,
    ACTOR_LOS_LOCATION_HEAD = 2,
    ACTOR_LOS_LOCATION_TORSO = 3,
    ACTOR_LOS_LOCATION_FEET = 4,
    ACTOR_LOS_LOCATION_COUNT = 5,
};

// src: PDB 1.10.155 (class template, member, constructors, destructor, conversions, the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject);
    NiPointer(const NiPointer<T>& arPtr);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer<T>& operator=(T* apObject);
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};



// src: PDB 1.10.155 (class template, base, constructors, the size, 0x4)
template <class T, class T1>
class BSPointerHandle : public T1
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const T1& arHandle) : T1(arHandle) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : T1(arHandle) {}
    BSPointerHandle(unsigned int aiBits);
    const BSPointerHandle& operator=(const T1& arHandle);
    const BSPointerHandle& operator=(const BSPointerHandle& arHandle);
    const BSPointerHandle& operator=(unsigned int aiBits);
};

// src: PDB 1.10.155 (class template, GetSmartPointer from its PDB prototype)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >&, NiPointer<T>&);
};

// src: PDB 1.10.155 (class template, members, constructors, the size, 0x10)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pObject(0) {}
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arHandle)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {
    }
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arHandle) : pObject(0), hObject(arHandle) {}
    CombatHandlePtrProxy(T* apObject);

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (class template, members, the constructor from the proxy, conversions, the size, 0x10)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >);
    CombatHandlePtr();
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    NiPointer<T> spObject;
    T* pObject;
};


// src: PDB 1.10.155 (base, member, constructor from the proxy, the size, 0x18)
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR>
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);
    Actor* pActor;
};



// src: PDB 1.10.155 (class template, member, Set with its parameters, the size, 0x4)
template <class T>
class CombatFlagsT
{
public:
    void Set(int aiMask, bool abSet)
    {
        if (abSet)
            Flags |= aiMask;
        else
            Flags &= ~aiMask;
    }

    int Flags;
};

// src: PDB 1.10.155 (class, members at their offsets, GetTargetLastSuspectedLocation from its PDB prototype, the size, 0xc0)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;

    uint8_t unknown000[0x20];
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    uint8_t unknown029[0x3];
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    uint8_t unknown030[0x90];
};

// src: PDB 1.10.155 (base, members at their offsets, GetAttacker and GetTarget from their PDB prototypes, the size, 0x190)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, hTarget);
    }

    uint8_t unknown000[0x48];
    CombatState* pCombatState;
    uint8_t unknown050[0x18];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (bases, member pCombatController at 0x328, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x218];
    CombatController* pCombatController;
    uint8_t unknown330[0x160];
};


// src: PDB 1.10.155 (base, the nested enumeration FLAGS with its enumerators, members at their offsets, QFlag with its
// parameter, SetFlag, GetAttacker, GetTarget; the size, 0x40)
class CombatAimController
{
public:
    enum FLAGS
    {
        ACTIVE = 1,
        DISABLED = 2,
        OFFENSIVE = 4,
        LONG_RANGE = 8,
        DISABLE_AIM = 0x10,
        BLOCKED = 0x20,
        FIRING = 0x40,
        AIMED = 0x80,
        READY = 0x100,
        IGNORE_AIM = 0x200,
        CONTINUOUS = 0x400,
        CHECK_AIM = 0x800,
        USE_SUPPRESSIVE_FIRE = 0x1000,
        FORCE_SUPPRESSIVE_FIRE = 0x2000,
        INACTIVE = 0x4000,
        FAILED = 0x8000
    };

    bool QFlag(int aFlags) const { return (Flags.Flags & aFlags) != 0; }
    void SetFlag(int aiFlag, bool abSet) { Flags.Set(aiFlag, abSet); }
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker.m_pObject, pCombatController->hAttacker) : CombatHandlePtrProxy<Actor>();
    }
    CombatTargetPtrProxy GetTarget() const;

    virtual ~CombatAimController();

    uint8_t unknown008[0x8];
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    uint8_t unknown024[0x10];
    CombatFlagsT<int> Flags;
    AITimer UpdateTimer;
};

// src: PDB 1.10.155 (class, statics from their PDB prototypes)
class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationAndAim(Actor* apActor, float afTime, NiPoint3& arLocation,
                                                   NiPoint3& arRotation, NiPoint2& arAimAngles);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0xd0)
class CombatProjectileAimController : public CombatAimController
{
protected:
    void CalculateAimLocation();
    void CalculateFireLocation(Actor* apActor, const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                               const NiPoint2& arAimAngles, NiPoint3& arFireLocation) const;
    void CalculateAimLocation(const NiPoint3& arFireLocation, TESObjectREFR& arTarget,
                              const NiPoint3& arTargetLocationOffset, bool abAnticipateTargetLocation,
                              NiPoint3& arTargetLocation, NiPoint3& arAimLocation, float& arfImpactTime);
    void CalculateAimOffset(Actor* apActor, const NiPoint3& arTargetLocationOffset, ACTOR_LOS_LOCATION aeLOSLocation);

public:
    BGSProjectile* pProjectile;
    float fProjectileSpeed;
    float fProjectileRadius;
    float fProjectileDelay;
    NiPoint3 AnticipatedLocation;
    NiPoint3 AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 TargetLocationOffset;
    NiPoint3 AimOffset;
    float fImpactTime;
    float fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiPointer<NiAVObject> spFireNode;
    AITimeStamp fBlockedTimeStamp;
    uint8_t unknown0c4[0xc];
};

// the value of the fCombatAimProjectileGroundMinRadius setting (src: PDB 1.10.155), which the shared map does not name
extern float fCombatAimProjectileGroundMinRadius_uValue_str;

// the value of the fCombatAimProjectileBlockedPartialTime setting (src: PDB 1.10.155), which the shared map does not name
extern float fCombatAimProjectileBlockedPartialTime_uValue_str;

// src: PC_PDB_2019 0x140ff3930
void CombatProjectileAimController::CalculateAimLocation()
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    Actor* pAttacker = spattacker.pObject;  // read again after the calls below; without it the text is twenty bytes longer
    CombatTargetPtr sptarget(GetTarget());
    CombatUtilities::CalculateAnticipatedLocationAndAim(pAttacker, fFireTime, AnticipatedLocation, AnticipatedRotation,
                                                        AnticipatedAimAngles);
    CalculateFireLocation(pAttacker, AnticipatedLocation, AnticipatedRotation, AnticipatedAimAngles,
                          AnticipatedFireLocation);
    CombatController* const* ppCC = &pAttacker->pCombatController;
    CombatController* pCombatController = *ppCC;
    TargetLocation = sptarget.pObject->data.Location;
    bool bAnticipateTargetLocation = true;
    ACTOR_LOS_LOCATION aeLOSLocation = ACTOR_LOS_LOCATION_HEAD;
    ACTOR_LOS_LOCATION eDefaultLOSLocation = aeLOSLocation;
    if (pCombatController && CombatHandlePtr<Actor>(pCombatController->GetTarget()).pObject == sptarget.pActor)
    {
        CombatState* pCombatState = pAttacker->pCombatController->pCombatState;
        aeLOSLocation = pCombatState->bTarget360LOS ? pCombatState->eTargetLOSLocation : eDefaultLOSLocation;
        bAnticipateTargetLocation = pCombatState->bTargetKnown;
        pCombatState->GetTargetLastSuspectedLocation(TargetLocation);
    }
    ACTOR_LOS_LOCATION aeOriginalLOSLocation = aeLOSLocation;
    if (fCombatAimProjectileGroundMinRadius_uValue_str < fProjectileRadius && fBlockedTimeStamp.fTimeStamp == -FLT_MAX)
        aeLOSLocation = ACTOR_LOS_LOCATION_FEET;
    else if (aeLOSLocation == ACTOR_LOS_LOCATION_TORSO && fBlockedTimeStamp.fTimeStamp > -FLT_MAX &&
             AITimer_fTimer - fBlockedTimeStamp.fTimeStamp >= fCombatAimProjectileBlockedPartialTime_uValue_str)
        aeLOSLocation = eDefaultLOSLocation;
    NiPoint3 aimLocation = NiPoint3::ZERO;
    TargetLocationOffset = CombatUtilities::GetTargetAttackOffset(sptarget.pObject, aeLOSLocation);
    CalculateAimLocation(AnticipatedFireLocation, *sptarget.pObject, TargetLocationOffset, bAnticipateTargetLocation,
                         TargetLocation, aimLocation, fImpactTime);
    AimLocation = QFlag(FIRING) ? NiPoint3(aimLocation.x + AimOffset.x, aimLocation.y + AimOffset.y,
                                           aimLocation.z + AimOffset.z)
                                : NiPoint3(aimLocation.x, aimLocation.y, aimLocation.z);
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = 0.0f;
    SetFlag(ACTIVE, true);
    CalculateAimOffset(sptarget.pActor, TargetLocationOffset,
                       aeLOSLocation == aeOriginalLOSLocation ? aeLOSLocation : ACTOR_LOS_LOCATION_NONE);
}
}   // namespace ns_CombatProjectileAimController_CalculateAimLocation_CombatAimController
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ff3d40  game/ai/combat/CombatAimController.cpp:1102
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CalculateSuppressiveFireLocation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource() : direct(0) { handle.iBits = 0; }
    ActorSource(const ActorSource &o) : direct(o.direct), handle(o.handle) {}
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    char combatData[0x68];
    ActorHandle hAttacker;
    char targetData[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;
};
// GetHeight takes the actor as receiver. The shared class omits this member.
extern float Actor_GetHeight(const Actor *self);
class CombatTargetPtr {
public:
    NiPointer<TESObjectREFR> held;
    TESObjectREFR *ref;
    Actor *pActor;
    CombatTargetPtr(const CombatTargetPtrProxy &);
};
struct CombatFlags {
    unsigned bits;
    void Set(unsigned bit) { bits |= (1u << bit); }
    bool Test(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
};
enum ACTOR_LOS_LOCATION { LOS_DEFAULT = 2, LOS_ALTERNATE = 4 };
class CombatUtilities {
public:
    static void CalculateAnticipatedLocationAndAim(Actor *apActor, float afTime, NiPoint3 &arLocation,
                                                   NiPoint3 &arRotation, NiPoint2 &arAimAngles);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};
class CombatAimController {
public:
    char combatObject[0x10];
    CombatController *pCombatController;
    NiPoint3 AimLocation;
    ReferenceHandle hTarget;
    unsigned ePriority, eCurrentPriority, uiOwnerID;
    CombatFlags Flags;
    AITimer UpdateTimer;
    bool GetTargetLastSeenLocation(NiPoint3 &) const;
    bool GetTargetLastAttackLocation(NiPoint3 &) const;
    bool GetTargetLastKnownLocation(NiPoint3 &) const;
    bool GetTargetLastVisibleLocation(NiPoint3 &) const;
    bool IsTargetSeen() const;
    CombatTargetPtrProxy GetTarget() const;
    ActorSource GetAttacker() const {
        return pCombatController
                   ? ActorSource(pCombatController->spCachedAttacker.ptr, pCombatController->hAttacker)
                   : ActorSource();
    }
};

extern float AITimer_fTimer;
class CombatProjectileAimController : public CombatAimController {
public:
    class BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius, fProjectileDelay;
    NiPoint3 AnticipatedLocation, AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset, AimOffset;
    float fImpactTime, fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiPointer<class NiAVObject> spFireNode;
    AITimeStamp fBlockedTimeStamp;

protected:
    void CalculateFireLocation(Actor *apActor, const NiPoint3 &arActorLocation, const NiPoint3 &arActorRotation,
                               const NiPoint2 &arAimAngles, NiPoint3 &arFireLocation) const;
    void CalculateAimLocation(const NiPoint3 &arFireLocation, TESObjectREFR &arTarget,
                              const NiPoint3 &arTargetLocationOffset, bool abAnticipateTargetLocation,
                              NiPoint3 &arTargetLocation, NiPoint3 &arAimLocation, float &arfImpactTime);
    void CalculateSuppressiveFireLocation();
};

extern const float real_ff7fffff, fCombatAimProjectileGroundMinRadius_uValue_str;
extern const float fCombatAimProjectileSuppressiveFirePullbackDistance_uValue_str, fCombatAimProjectileSuppressiveFireLastVisibleHeightMult_uValue_str;
static inline float HeightOffset(Actor *actor) {
    float scale = fCombatAimProjectileSuppressiveFireLastVisibleHeightMult_uValue_str;
    return scale * Actor_GetHeight(actor);
}
static inline float NonnegativeHeight(float height) {
    return height < 0.0f ? 0.0f : height;
}
// src: PC_PDB_2019 0x140ff3d40
void CombatProjectileAimController::CalculateSuppressiveFireLocation() {
    if (!GetTargetLastSeenLocation(TargetLocation) && !GetTargetLastAttackLocation(TargetLocation))
        return;
    NiPoint3 targetLastKnownLocation;
    NiPoint3 aimLocation;
    ActorRef spattacker(GetAttacker());
    Actor *attacker = spattacker.actor;
    CombatTargetPtr sptarget(GetTarget());
    CombatUtilities::CalculateAnticipatedLocationAndAim(attacker, fFireTime, AnticipatedLocation,
                                                        AnticipatedRotation, AnticipatedAimAngles);
    CalculateFireLocation(attacker, AnticipatedLocation, AnticipatedRotation, AnticipatedAimAngles,
                          AnticipatedFireLocation);
    ACTOR_LOS_LOCATION location;
    if (fCombatAimProjectileGroundMinRadius_uValue_str < fProjectileRadius && fBlockedTimeStamp.fTimeStamp <= real_ff7fffff)
        location = LOS_ALTERNATE;
    else
        location = LOS_DEFAULT;
    TargetLocationOffset =
        location == LOS_DEFAULT && GetTargetLastVisibleLocation(TargetLocationOffset)
            ? (TargetLocationOffset - TargetLocation) +
                  NiPoint3(0.0f, 0.0f,
                           NonnegativeHeight(HeightOffset(attacker) + TargetLocation.z - TargetLocationOffset.z))
            : NiPoint3(0.0f, 0.0f, CombatUtilities::GetTargetAttackOffset(sptarget.ref, location).z);
    if (!IsTargetSeen() && GetTargetLastKnownLocation(targetLastKnownLocation)) {
        NiPoint3 direction(targetLastKnownLocation.x - TargetLocation.x,
                           targetLastKnownLocation.y - TargetLocation.y, 0.0f);
        direction.Unitize();
        TargetLocation -= direction * fCombatAimProjectileSuppressiveFirePullbackDistance_uValue_str;
    }
    CalculateAimLocation(AnticipatedFireLocation, *sptarget.ref, TargetLocationOffset, false, TargetLocation,
                         aimLocation, fImpactTime);
    AimLocation = Flags.Test(6) ? aimLocation + AimOffset : NiPoint3(aimLocation);
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = 0.0f;
    Flags.Set(0);
    AimOffset = NiPoint3::ZERO;
}
}   // namespace ns_CombatProjectileAimController_CalculateSuppressiveFireLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
