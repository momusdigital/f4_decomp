#include <xmmintrin.h>
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/TESPackageData.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "types/BGSEquipSlot.h"
#include "types/LOADED_REF_DATA.h"
#include "types/MiddleLowProcessData.h"
#include "types/ObjectstoAcquire.h"
// src: PC_PDB_2019 SetTarget 0x140e2a2a0 passes a separate handle copy to SetTarget_MiddleHigh.
// The shared layout lacks the nontrivial copy operation.
template<class T> class BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() : BSUntypedPointerHandle<21, 5>() {}
    BSPointerHandle(const BSPointerHandle& aHandle) : BSUntypedPointerHandle<21, 5>(aHandle) {}
};
#include "ActorPackage.h"
#include "AITimer.h"
#include <intrin.h>
#include <math.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e57110 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TManager, TUntyped, Manager,
// TElement, TAllocator) are ours; bytes no member names are gaps named by their offset)

class Actor;
class PackageLocation;
class PackageTarget;
class TESPackage;
class TESFurniture;
class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;
class ExtraDataList;
struct MiddleHighProcessData;
struct HighProcessData;
class TBO_InstanceData;

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PDB 1.10.155 (enumeration PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0,
    POTYPE_ACTI = 1,
    POTYPE_ARMO = 2,
    POTYPE_BOOK = 3,
    POTYPE_CONT = 4,
    POTYPE_DOOR = 5,
    POTYPE_INGR = 6,
    POTYPE_LIGH = 7,
    POTYPE_MISC = 8,
    POTYPE_FLOR = 9,
    POTYPE_FURN = 10,
    POTYPE_WEAP = 11,
    POTYPE_AMMO = 12,
    POTYPE_KEYM = 13,
    POTYPE_ALCH = 14,
    POTYPE_FOOD = 15,
    POTYPE_CLOT = 0x10,
    POTYPE_WEAR = 0x11,
    POTYPE_WEAP_NONE = 0x12,
    POTYPE_WEAP_MELEE = 0x13,
    POTYPE_WEAP_RANGED = 0x14,
    POTYPE_SPELL = 0x15,
    POTYPE_SPELL_RANGED = 0x16,
    POTYPE_SPELL_TOUCH = 0x17,
    POTYPE_SPELL_SELF = 0x18,
    POTYPE_ACTOR = 0x19,
    POTYPE_FURN_BED = 0x1a,
    POTYPE_FURN_CHAIR = 0x1b,
    POTYPE_SHOUT = 0x1c,
    POTYPE_HEADTRACK = 0x1d,
    POTYPE_COUNT = 0x1e
};

// src: PDB 1.10.155 (enumeration PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
    PTT_NONE = -1,
    PTT_REFERENCE = 0,
    PTT_OBJECT = 1,
    PTT_TYPE = 2,
    PTT_LINKEDREF = 3,
    PTT_REF_ALIAS = 4,
    PTT_INTERRUPT_DATA = 5,
    PTT_SELF = 6,
    PTT_KEYWORD = 7,
    PTT_REF_COLLECTION = 8
};

// src: PDB 1.10.155 (enumeration PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
    PLT_NONE = -1,
    PLT_REFERENCE = 0,
    PLT_CELL = 1,
    PLT_CURRLOC = 2,
    PLT_EDITORLOC = 3,
    PLT_OBJECT = 4,
    PLT_TYPE = 5,
    PLT_LINKEDREF = 6,
    PLT_FIRSTLOC = 7,
    PLT_REF_ALIAS = 8,
    PLT_LOC_ALIAS = 9,
    PLT_INTERRUPT_DATA = 10,
    PLT_PACK_DATA_TARGET = 11,
    PLT_SELF = 12,
    PLT_EDITOR_CELL = 13,
    PLT_REF_COLLECTION = 14
};

// src: PDB 1.10.155 (enumeration SIT_SLEEP_STATE, the enumerator the code compares against)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount, QHandleEntryIndex and QRefCount): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in
// because the shared header declares no QHandleEntryIndex or QRefCount
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    // Q14: stand-in body of the handle object reference release (private type; shared header is flag-only).
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // Q14: stand-in body of the intrusive reference-count policy.
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle the shared map does not name, read through its placeholder
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (the interface: GetHandle and CreateHandle with their parameters, GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static H CreateHandle(T* apPtr);
    // Q14: stand-in body of the handle getter (returns an existing handle or creates one through CreateHandle).
    static H GetHandle(T* apPtr)
    {
        if (apPtr && !apPtr->QRefCount())
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apPtr);
    }

    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the default constructor and the constructors from a handle and their parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer() {}
    // Q14: stand-in constructor of the handle smart pointer: a NiPointer filled by the handle look-up.
    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};


// src: PDB 1.10.155 (base; the size, 0x68); bytes no member here names are a gap named by their offset
class TESBoundObject : public TESForm
{
public:
    uint8_t DoGetEulerAngles[0x48];
};


// src: PDB 1.10.155 (the destructor in slot 0, DoGetSitSleepState in slot 36, GetSitSleepState, the bit-field
// members; the size, 0x10); the other slots by their offset
class ActorState
{
public:
    virtual ~ActorState();
        virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;   // 0xc
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (bases, GetStartingAngle in slot 105, IsDead in slot 192,
// GetDistanceSqFromReference, InitDefaultWorn, HasFreeMarker, GetOwner and SetLocationOnReference with their
// parameters, the members at their offsets; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    void InitDefaultWorn(bool abInitialWorn, bool abIdentical);
    bool HasFreeMarker(bool abIgnoreReservations);
    TESForm* GetOwner() const;
    void SetLocationOnReference(const NiPoint3& arPoint);

        virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
        virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual NiPoint3 GetStartingAngle();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
        virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    uint8_t DoGetAnimationSpeed[0x88];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (bases, GetHeading in slot 199, InitiateDialogue in slot 245, EndDialogue in slot 246 and
// InitiateGetUpPackage in slot 249, the non-virtual methods with their parameters; the size, 0x490); its other
// slots in the primary vtable by their offset, the other bytes gaps named by their offset
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // Actor::DidPathingFail (src: PDB 1.10.155): the shared map has no name at this address.
    bool DidPathingFail() const;
    bool RequestRotate(float afTargetAngle, float afAngleTolerance);
    void StopMoving(float afDecelerationMult);
    void SetHeading(float afAngle);

        virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual bool InitiateDialogue(Actor* apTalker, PackageLocation* apLocation, PackageLocation* apSecondLocation);
    virtual void EndDialogue();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    uint8_t unknown138[0x490 - 0x138];
};

// src: PDB 1.10.155 (class, GetTargType, GetTargObject and GetTargObjectType; the size, 0x18); bytes no member
// here names are gaps named by their offset
class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    // PackageTarget::GetTargObject (src: PDB 1.10.155): the shared map has no name at this address.
    TESForm* GetTargObject() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;

    unsigned char eTargType;
    uint8_t unknown001[0x7];
    uint8_t DoGetNumericID[0x8];
    int iValue; // 0x10
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (class, GetLocType and GetLocReference; the size, 0x20); bytes no member here names are
// gaps named by their offset
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;

    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};


// src: PDB 1.10.155 (enumeration PACKAGE_PROCEDURE_TYPE)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_NONE = -1,
    PACKAGE_PROCEDURE_EXPLORE_TRAVEL = 0,
    PACKAGE_PROCEDURE_EXPLORE_WANDER = 1,
    PACKAGE_PROCEDURE_EXPLORE_ACTIVATE = 2,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE = 3,
    PACKAGE_PROCEDURE_SLEEP = 4,
    PACKAGE_PROCEDURE_EAT = 5,
    PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT = 6,
    PACKAGE_PROCEDURE_AMBUSH_FOLLOW = 7,
    PACKAGE_PROCEDURE_ESCORT_ACTOR = 8,
    PACKAGE_PROCEDURE_ESCORT_OBJECT = 9,
    PACKAGE_PROCEDURE_DIALOGUE = 10,
    PACKAGE_PROCEDURE_ALARM = 11,
    PACKAGE_PROCEDURE_ACTIVATE = 12,
    PACKAGE_PROCEDURE_GREET = 13,
    PACKAGE_PROCEDURE_OBSERVE_COMBAT = 14,
    PACKAGE_PROCEDURE_OBSERVE_DIALOGUE = 15,
    PACKAGE_PROCEDURE_TALK_TO_DEAD = 0x10,
    PACKAGE_PROCEDURE_FLEE = 0x11,
    PACKAGE_PROCEDURE_TRESPASS = 0x12,
    PACKAGE_PROCEDURE_GET_UP = 0x13,
    PACKAGE_PROCEDURE_EXPLORE_NPC = 0x14,
    PACKAGE_PROCEDURE_MOUNT = 0x15,
    PACKAGE_PROCEDURE_DISMOUNT = 0x16,
    PACKAGE_PROCEDURE_DO_NOTHING = 0x17,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC = 0x18,
    PACKAGE_PROCEDURE_ACCOMPANY = 0x19,
    PACKAGE_PROCEDURE_USEITEMAT = 0x1a,
    PACKAGE_PROCEDURE_VAMPIRE_FEED = 0x1b,
    PACKAGE_PROCEDURE_AMBUSH = 0x1c,
    PACKAGE_PROCEDURE_SURFACE = 0x1d,
    PACKAGE_PROCEDURE_FLEE_NON_COMBAT = 0x1e,
    PACKAGE_PROCEDURE_SEARCH = 0x1f,
    PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION = 0x20,
    PACKAGE_PROCEDURE_WAIT_FOR_DIALOGUE = 0x21,
    PACKAGE_PROCEDURE_AVOID_REFERENCE = 0x22,
    PACKAGE_PROCEDURE_SANDBOX = 0x23,
    PACKAGE_PROCEDURE_PATROL = 0x24,
    PACKAGE_PROCEDURE_BUMP_REACTION = 0x25,
    PACKAGE_PROCEDURE_GRENADE_MINE_REACTION = 0x26,
    PACKAGE_PROCEDURE_GUARD = 0x27,
    PACKAGE_PROCEDURE_STEAL_WARN = 0x28,
    PACKAGE_PROCEDURE_PICKPOCKET_WARN = 0x29,
    PACKAGE_PROCEDURE_USEWEAPON = 0x2a,
    PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT = 0x2b,
    PACKAGE_PROCEDURE_MOVEMENT_BLOCKED = 0x2c,
    PACKAGE_PROCEDURE_CANNIBAL = 0x2d,
    PACKAGE_PROCEDURE_CUSTOM = 0x2e,
    PACKAGE_PROCEDURE_LANDING = 0x2f,
    PACKAGE_PROCEDURE_KEEP_AN_EYE_ON = 0x30,
    PACKAGE_PROCEDURE_WARN_TO_LEAVE = 0x31,
    PACKAGE_PROCEDURE_CUSTOM_FLEE = 0x32,
    PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT = 0x33,
    PACKAGE_PROCEDURE_COUNT = 0x34
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACK_SCHED_DATA
{
    char eMonth;
    char eDayOfWeek;
    char cDate;
    char cHour;
    char cMin;
    uint8_t unknown005[0x3];
    int iDuration; // 0x8
};

// src: PDB 1.10.155 (class, the member; the size, 0xc)
class PackageSchedule
{
public:
    PACK_SCHED_DATA PSData; // 0x0
};

// src: PDB 1.10.155 (base, GetOncePerDay, GetObjectTypeFromForm and IsActorAtLocation in slot 74 with their
// parameters, the members at their offsets; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    bool GetOncePerDay();
    bool UseFurniture() const { return (PackData.iPackageSpecificFlags >> 1) & 1; }
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);

    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);

    PACKAGE_DATA PackData;          // 0x20
    uint8_t unknown02c[0x4];
    TESPackageData* pPackData;      // 0x30
    PackageLocation* pPackLoc;      // 0x38
    PackageTarget* pPackTarg;       // 0x40
    uint8_t DoGetMovementRotation[0x8];
    PackageSchedule packSched;      // 0x50
    uint8_t unknown05c[0xc0 - 0x5c];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // 0xc0
    unsigned int uiRefCount;        // 0xc4
};

// src: PDB 1.10.155 (class template, the members, Remove and RemoveAll with their parameters; the size, 0x10);
// a private stand-in because the shared header carries only the node layout. RemoveAll below is the body of the
// game's copy (src: PC_PDB_2019 0x1400b4b70).
template <class T>
class BSSimpleList
{
public:
    void Remove(const T& item, void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg);
    // Q14: stand-in body of the list clear, inlined in the game.
    void RemoveAll(void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg)
    {
        while (m_pkNext)
        {
            BSSimpleList<T>* pNext = m_pkNext->m_pkNext;
            m_pkNext->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(m_pkNext, apArg);
            else
            {
                BSSimpleList<T>* pNode = m_pkNext;
                if (pNode)
                {
                    pNode->RemoveAll(0, 0);
                    delete pNode;
                }
            }
            m_pkNext = pNext;
        }
        m_item = 0;
    }

    T m_item;                    // 0x0
    BSSimpleList<T>* m_pkNext;   // 0x8
};

// src: PDB 1.10.155 (struct, the members at their offsets; the size, 0x5a0); bytes no member here names are
// gaps named by their offset
struct HighProcessData
{
    uint8_t unknown000[0x344];
    float fDistanceSqFromPlayer;   // 0x344
    uint8_t unknown348[0x3e4 - 0x348];
    float fIdleTimer;              // 0x3e4
    uint8_t unknown3e8[0x589 - 0x3e8];
    bool bForceRotate;             // 0x589
    uint8_t unknown58a[0x5a0 - 0x58a];
};

// src: PDB 1.10.155 (struct, the members at their offsets; the size, 0x4c0); bytes no member here names are
// gaps named by their offset
struct MiddleHighProcessData
{
    uint8_t unknown000[0xa8];
    BSSimpleList<TESObjectREFR*> RefListChairBed;   // 0xa8
    uint8_t unknown0b8[0x3a4 - 0xb8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;   // 0x3a4
    uint8_t unknown3a8[0x490 - 0x3a8];
    PACKAGE_OBJECT_TYPE eUseItem;   // 0x490
    uint8_t unknown494[0x49b - 0x494];
    bool bAimingTarget;             // 0x49b
    uint8_t unknown49c[0x4c0 - 0x49c];
};

// src: PDB 1.10.155 (base, CanSitOn; the size, 0x1a0)
class TESFurniture : public TESBoundObject
{
public:
    bool CanSitOn();

    uint8_t DoGetMovementLength[0x1a0 - 0x68];
};

// src: PDB 1.10.155 (class, the destructor in slot 0, the base at its offset; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();

    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (class, the constructor with its parameters and the members; the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PDB 1.10.155 (class, EquipObject with its parameters)
class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};

namespace MiddleHighUtil
{
    void ClearShootingAction(MiddleHighProcessData& arData, Actor& arActor);
}

// src: PDB 1.10.155 (class, methods with their parameters, the members at their offsets; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetPackageThatIsRunning();
    // AIProcess::GetRunOncePackage (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetRunOncePackage();
    void AddToProcedureIndexRunning(Actor* apActor, int ainumb);
    void SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abHoldDefault);
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void ClearTarget();
    void SetItemBeingUsed(TESBoundObject* apobject);

private:
    bool ProcessUseItemAt_High(Actor* apActor);
    bool CheckIfHasObject_High(Actor* apActor, int ainumb);
    void FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apRefLoc);
    bool ProcessActivate_High(Actor* apActor, bool abInterateindex);

public:

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh; // 0x8
    HighProcessData* pHigh;             // 0x10
    ActorPackage CurrentPackage;        // 0x18
    float fHourLastProcessed;           // 0x48
    float fTimeAdjustmentsMade;         // 0x4c
    unsigned int iDateLastProcessed;    // 0x50
    CachedValues* pCachedValues;        // 0x58
    int iNumberItemsActivate;           // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;          // 0x98
    float fDeathTime;                   // 0x9c
    float fTrackedDamage;               // 0xa0
    TESBoundObject* pItemBeingUsed;     // 0xa8
    AITimer fCombatDelayTimer;          // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation; // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation; // 0xc4
    BGSListForm* pTargetFormList;       // 0xc8
    unsigned int CurrentSpeakingTopicID; // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation; // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;     // 0xd8
    short sFormListNumb;                // 0xdc
    unsigned char ucLowProcessFlags;    // 0xde
    unsigned char ucProcessLevel;       // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;               // 0xe1
    bool bEndAlarmOnActor;              // 0xe2
    bool bEscortingPlayer;              // 0xe3
    bool bUpdateEditorDeadModel;        // 0xe4
    bool bEditorDeadActive;             // 0xe5
    bool InitializingPosition;          // 0xe6
    uint8_t unknown0e7;
};

// the float values of the fAIIdleAnimationDistance and fIdleMarkerAngleTolerance settings (src: PDB 1.10.155), read through their placeholders
extern float fAIIdleAnimationDistance_uValue_str;
extern float fIdleMarkerAngleTolerance_uValue_str;
// TWOPI (src: PDB 1.10.155), a .data float with no name in the shared map, read through its placeholder
extern const float TWOPI_AIProcess_High;
// DEG_TO_RAD (src: PDB 1.10.155), a .data float with no name in the shared map, read through its placeholder
extern const float DEG_TO_RAD_AIProcess_High;
// ActorEquipManager's singleton instance pointer, read through its placeholder (src: PDB 1.10.155)
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// src: PC_PDB_2019 0x140e57110
bool AIProcess::ProcessUseItemAt_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (!(fAIIdleAnimationDistance_uValue_str * fAIIdleAnimationDistance_uValue_str >= pHigh->fDistanceSqFromPlayer))
        return true;

    TESForm* pTargetForm = 0;
    TESObjectREFR* pLocRef = 0;
    PackageLocation* pPackLoc = pPackage->pPackLoc;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spgeneric(hGenericLocation);
    PackageTarget* pPackTarg = pPackage->pPackTarg;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > originalTarget = hTarget;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    SIT_SLEEP_STATE eSitSleepState = apActor->GetSitSleepState();
    if (pPackLoc && pPackLoc->GetLocReference())
        pLocRef = pPackLoc->GetLocReference();
    if (!pLocRef && !GetRunOncePackage())
        pLocRef = spgeneric;

    if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false))
    {
        AddToProcedureIndexRunning(apActor, -1);
        return false;
    }

    if (pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker() && !pMiddleHigh->bAimingTarget)
    {
        float fLocHeading = pLocRef->data.Angle.z;
        float fDiff = fLocHeading - apActor->GetHeading();
        if (fDiff != 0.0f)
        {
            if (fDiff < 0.0f)
            {
                static const float kNegPi = -3.1415927f; // Q14: block-local static float constant hoists the compiler sign and magnitude masks into xmm10/xmm11
                if (fDiff > kNegPi)
                    fDiff = -fDiff;
                else
                    fDiff += TWOPI_AIProcess_High;
            }
            else if (fDiff > 3.1415927f)
                fDiff = TWOPI_AIProcess_High - fDiff;
        }
        float fTolerance = DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str;
        if (fabsf(fDiff) > fTolerance)
        {
            apActor->RequestRotate(fLocHeading, fTolerance);
            SetActionHeadTrackTarget(0, apActor);
            return false;
        }
        apActor->StopMoving(1.0f);
        ClearActionHeadTrackTarget(apActor, true);
        apActor->SetLocationOnReference(pLocRef->data.Location);
        apActor->SetHeading(pLocRef->data.Angle.z);
    }

    if (pPackTarg)
    {
        if (pPackLoc && pPackLoc->GetLocReference())
            pLocRef = pPackLoc->GetLocReference();
        if (!pLocRef && !GetRunOncePackage())
            pLocRef = spgeneric;
        if (!sptarget)
        {
            SetTarget(apActor, hGenericLocation);
        }
        if (sptarget && (pPackTarg->GetTargType() == PTT_REFERENCE || pPackTarg->GetTargType() == PTT_LINKEDREF))
        {
            pTargetForm = sptarget->data.pObjectReference;
            pMiddleHigh->eUseItem = TESPackage::GetObjectTypeFromForm(pTargetForm);
        }
        else if (pPackTarg->GetTargType() == PTT_OBJECT)
        {
            pTargetForm = pPackTarg->GetTargObject();
            pMiddleHigh->eUseItem = TESPackage::GetObjectTypeFromForm(pTargetForm);
        }
        else if (pPackTarg->GetTargType() == PTT_TYPE)
        {
            pMiddleHigh->eUseItem = pPackTarg->GetTargObjectType();
        }

        if (sptarget && pMiddleHigh->eUseItem == POTYPE_NONE)
        {
            pTargetForm = sptarget->data.pObjectReference;
            pMiddleHigh->eUseItem = TESPackage::GetObjectTypeFromForm(pTargetForm);
            if (spgeneric)
            {
                SetTarget(apActor, hGenericLocation);
                pTargetForm = spgeneric->data.pObjectReference;
                pMiddleHigh->eUseItem = TESPackage::GetObjectTypeFromForm(pTargetForm);
            }
            else
                pMiddleHigh->eUseItem = POTYPE_NONE;
        }
    }
    else
        pMiddleHigh->eUseItem = POTYPE_NONE;

    if (!sptarget && !CheckIfHasObject_High(apActor, 1))
    {
        AddToProcedureIndexRunning(apActor, 1);
        return false;
    }

    if (pPackage->UseFurniture() && eSitSleepState != SIT_SLEEP_IS_SITTING)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentFurniture(pMiddleHigh->hCurrentFurniture);
        if (!spcurrentFurniture || !static_cast<TESFurniture*>(spcurrentFurniture->data.pObjectReference)->CanSitOn() || !spcurrentFurniture->HasFreeMarker(false))
        {
            FindBedChairs(apActor, true, 0);
            unsigned int uiCount = 0;
            for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->m_item)
                    ++uiCount;
            }
            if (uiCount != 0)
            {
                pMiddleHigh->hCurrentFurniture = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pMiddleHigh->RefListChairBed.m_item);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                while (spcurrentFurniture && !spcurrentFurniture->HasFreeMarker(false))
                {
                    TESObjectREFR* pItem = spcurrentFurniture;
                    pMiddleHigh->RefListChairBed.Remove(pItem, 0, 0);
                    pMiddleHigh->hCurrentFurniture = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pMiddleHigh->RefListChairBed.m_item);
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                }
                if (spcurrentFurniture && !spcurrentFurniture->GetOwner())
                {
                    int iCountItems = 0;
                    for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext)
                    {
                        if (pNode->m_item)
                            ++iCountItems;
                    }
                    int iIndex = static_cast<int>(BSRandom::UnsignedInt(-1) % iCountItems);
                    if (iIndex >= iCountItems)
                        iIndex = iCountItems;
                    BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed;
                    for (int i = 0; i < iIndex; ++i)
                        pNode = pNode->m_pkNext;
                    pMiddleHigh->hCurrentFurniture = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pNode->m_item);
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                }
            }
            pMiddleHigh->RefListChairBed.RemoveAll(0, 0);
        }
        if (spcurrentFurniture)
        {
            SetTarget(apActor, pMiddleHigh->hCurrentFurniture);
            ProcessActivate_High(apActor, false);
            ClearTarget();
        }
        if (apActor->DidPathingFail())
        {
            pMiddleHigh->hCurrentFurniture = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
            if (pHigh)
                pHigh->fIdleTimer = 0.0f;
        }
        if (pMiddleHigh->hCurrentFurniture.iBits != 0)
            return false;
        SetTarget(apActor, originalTarget);
    }

    switch (pMiddleHigh->eUseItem)
    {
    case POTYPE_WEAR:
        if (!CheckIfHasObject_High(apActor, 1))
        {
            AddToProcedureIndexRunning(apActor, 2);
            break;
        }
    case POTYPE_ACTI:
        if ((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) || (pPackage->pPackLoc && pPackage->pPackLoc->GetLocType() == PLT_EDITORLOC))
        {
            if (!apActor->DidPathingFail() && eSitSleepState == SIT_SLEEP_NORMAL && (!pHigh || !pHigh->bForceRotate))
            {
                if (pLocRef)
                    apActor->RequestRotate(pLocRef->data.Angle.z, DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str);
                else
                    apActor->RequestRotate(apActor->GetStartingAngle().z, FLT_MIN);
            }
        }
        {
            float fTargetHeading;
            if (pLocRef)
                fTargetHeading = pLocRef->data.Angle.z;
            else
                fTargetHeading = apActor->GetStartingAngle().z;
            float fDiff = fTargetHeading - apActor->GetHeading();
            if (fDiff != 0.0f)
            {
                if (fDiff < 0.0f)
                {
                    if (fDiff > -3.1415927f)
                        fDiff = -fDiff;
                    else
                        fDiff += TWOPI_AIProcess_High;
                }
                else if (fDiff > 3.1415927f)
                    fDiff = TWOPI_AIProcess_High - fDiff;
            }
            float fTolerance = DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str;
            if (fabsf(fDiff) > fTolerance)
            {
                SetActionHeadTrackTarget(0, apActor);
                apActor->RequestRotate(fTargetHeading, fTolerance);
                break;
            }
            apActor->StopMoving(1.0f);
            if (pPackage->GetOncePerDay() && pPackage->packSched.PSData.iDuration == 0)
            {
                ClearActionHeadTrackTarget(apActor, true);
                AddToProcedureIndexRunning(apActor, 2);
            }
            if (pPackage->GetOncePerDay() && pPackage->packSched.PSData.iDuration == 0)
            {
                AddToProcedureIndexRunning(apActor, 2);
                MiddleHighUtil::ClearShootingAction(*pMiddleHigh, *apActor);
            }
            break;
        }
    case POTYPE_WEAP:
    case POTYPE_AMMO:
    case POTYPE_WEAP_NONE:
    case POTYPE_WEAP_MELEE:
    case POTYPE_WEAP_RANGED:
    case POTYPE_ACTOR:
        break;
    default:
        if (pTargetForm)
            SetItemBeingUsed(static_cast<TESBoundObject*>(pTargetForm));
        if ((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) || (pPackage->pPackLoc && pPackage->pPackLoc->GetLocType() == PLT_EDITORLOC))
        {
            float fTargetHeading;
            if (pLocRef)
                fTargetHeading = pLocRef->data.Angle.z;
            else
                fTargetHeading = apActor->GetStartingAngle().z;
            float fDiff = fTargetHeading - apActor->GetHeading();
            if (fDiff != 0.0f)
            {
                if (fDiff < 0.0f)
                {
                    if (fDiff > -3.1415927f)
                        fDiff = -fDiff;
                    else
                        fDiff += TWOPI_AIProcess_High;
                }
                else if (fDiff > 3.1415927f)
                    fDiff = TWOPI_AIProcess_High - fDiff;
            }
            float fTolerance = DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str;
            if (fabsf(fDiff) > fTolerance)
            {
                apActor->RequestRotate(fTargetHeading, fTolerance);
                SetActionHeadTrackTarget(0, apActor);
                break;
            }
            apActor->StopMoving(1.0f);
            ClearActionHeadTrackTarget(apActor, true);
        }
        if (!pItemBeingUsed && pMiddleHigh->eUseItem != POTYPE_NONE)
        {
            AddToProcedureIndexRunning(apActor, -2);
            break;
        }
        if (pItemBeingUsed)
        {
            BGSObjectInstance objectInstance(pItemBeingUsed, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(apActor, objectInstance, 0, 1, 0, true, false, true, false, false);
        }
        if (pPackage->GetOncePerDay() && pPackage->packSched.PSData.iDuration == 0)
        {
            AddToProcedureIndexRunning(apActor, 2);
            MiddleHighUtil::ClearShootingAction(*pMiddleHigh, *apActor);
        }
        break;
    }
    return false;
}

