#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "IMovementInterface.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include <float.h>
#include "MagicTarget.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <math.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "BSTEventSource.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141012550 (function name and the parameter and local names); src: PDB 1.10.155 (class, struct, member,
// method, parameter and enumeration names, bases, layouts, virtual slots and template arguments of the stand-in types;
// template parameter names are ours; bytes no member names are gaps named by their offset)

class Actor;
class CombatAimController;
class CombatController;
class CombatObjectSaveLoadManager;
class HandleManager;
class IMovementSetSprinting;
class MovementControllerAI;
class MovementControllerNPC;
class NiAVObject;
class CombatCoverLocation;
class CombatCoverSearchData;
class CombatPath;
class CombatPathingTweener;
template <class TObject, class TManager> class BSPointerHandleManagerInterface;
template <class TObject> class CombatHandlePtr;

// src: PDB 1.10.155 (enumeration COVER_TYPE, the enumerators used)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6
};

// src: PDB 1.10.155 (enumeration ACTOR_STANCE, the enumerators used)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};


// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (base, the destructor, virtual slot 2, the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const = 0;
};

// src: PDB 1.10.155 (the class template, from its instance CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> (the parameter names are ours), base, virtual slots 3 to 4 (overload groups in descending slot order), the size, 0x10)
template <class TObject, class TObjectSaveLoadManager, class TSaveGameBuffer, class TLoadGameBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(TSaveGameBuffer*) const = 0;
    virtual void LoadGame(TLoadGameBuffer*) = 0;
};

// src: PDB 1.10.155 (base, the size, 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};


// src: PDB 1.10.155 (Check, Set, the class template, from its instances
// CombatFlagsT<int> and CombatFlagsT<short> (the parameter names are ours), the constructor, parameter names, members at their offsets)
template <class TFlagsValue>
class CombatFlagsT
{
public:
    CombatFlagsT(TFlagsValue aFlags) : Flags(aFlags) {}
    CombatFlagsT() : Flags(0) {}

    operator TFlagsValue() { return Flags; }
    bool Check(TFlagsValue aFlags) const { return (Flags & aFlags) != 0; }
    bool CheckAll(TFlagsValue aFlags) const { return (Flags & aFlags) == aFlags; }
    TFlagsValue GetMasked(TFlagsValue aFlags) const { return Flags & aFlags; }
    TFlagsValue GetValue(unsigned int auiPos, TFlagsValue aMask) const { return (Flags >> auiPos) & aMask; }
    TFlagsValue QFlags() const { return Flags; }
    void Set(TFlagsValue aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetValue(unsigned int auiPos, TFlagsValue aValue, TFlagsValue aMask) { Flags = (Flags & ~(aMask << auiPos)) | ((aValue & aMask) << auiPos); }
    void Clear() { Flags = 0; }

    TFlagsValue Flags;
};





// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x58)
class CombatCoverEdge
{
public:
    CombatCoverEdge(const BSNavmeshEdgeHandle& arEdge, unsigned short ausCoverEdgeStartIndex, unsigned short ausCoverEdgeEndIndex, const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex);
    CombatCoverEdge();

    bool operator==(const CombatCoverEdge& arOther) const;
    bool operator!=(const CombatCoverEdge& arOther) const;
    const BSNavmeshInfo* QNavmesh() const;
    const BSNavmeshEdgeHandle& QEdge() const;
    unsigned int QCoverKey() const;
    const NiPoint3& QVertex(unsigned int auiIndex) const;
    const NiPoint3& QNormal() const;
    const NiPoint3& QEdgeVector() const;
    float QLength() const;
    unsigned short QCoverEdgeIndex(unsigned int auiIndex) const;
    float GetOffset(const NiPoint3& arLocation) const;
    float GetOffset(float afOffset) const;
    float GetClampedOffset(const NiPoint3& arLocation) const;
    NiPoint3 GetLocation(float afOffset) const;
    float GetHeading() const;
    float GetHeadingDelta(const NiPoint3& arStart, const NiPoint3& arEnd) const;
    unsigned int GetDirection(float afOffset, const NiPoint3& arLocation) const;
    bool IsDynamic() const;

    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};


// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x8)
class CombatCoverData
{
public:
    CombatCoverData(const CombatCoverData& arCoverData, CombatFlagsT<short> aFlags);
    CombatCoverData(COVER_TYPE aeCoverType, unsigned char aucMinCoverHeight, unsigned char aucMaxCoverHeight, CombatFlagsT<short> aFlags);
    CombatCoverData();

    bool QFlag(short aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(short aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(short aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    COVER_TYPE QCoverType() const { return eCoverType; }
    unsigned char QMinCoverHeight() const { return ucMinCoverHeight; }
    unsigned char QMaxCoverHeight() const { return ucMaxCoverHeight; }
    bool QLedgeCover() const;
    bool QLeftEdgeOpen() const;
    bool QRightEdgeOpen() const;
    bool QEdgeOpen(unsigned int auiSide) const;
    bool QBothEdgesOpen() const;
    bool QExtendEdge(unsigned int auiSide) const;
    void SetEdgesOpen(bool abLeftOpen, bool abRightOpen);
    bool QNarrowCover() const;
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    CombatFlagsT<short> Flags;
};


// src: PDB 1.10.155 (base, the constructors, parameter names, members at their offsets, the size, 0x18)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    CombatCoverEdgeSegment(const CombatCoverData& arCoverData, float afLeftOffset, float afRightOffset, float afLeftLOSOffset, float afRightLOSOffset);
    CombatCoverEdgeSegment();

    bool operator==(const CombatCoverEdgeSegment& arOther) const;
    bool operator!=(const CombatCoverEdgeSegment& arOther) const;
    float QOffset(unsigned int auiIndex) const;
    float QLOSOffset(unsigned int auiIndex) const;
    float QCenter() const;
    float QLength() const;

    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};




// src: PDB 1.10.155 (base, the destructor, the constructors, the overrides and the flag accessors declared, parameters, members at their offsets, the size, 0xc0)
class CombatCoverLocation : public CombatObject
{
public:
    // src: PC_PDB_2019 0x14100b7f0
    CombatCoverLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearchData& arSearchData, float afCoverOffset);
    CombatCoverLocation();

    virtual ~CombatCoverLocation();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    const CombatCoverEdge& QCoverEdge() const;
    const CombatCoverEdgeSegment& QCoverEdgeSegment() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const;
    const NiPoint3& QCoverLocation() const;
    const NiPoint3& QAttackLocation() const;
    const NiPoint3& QCurrentCoverLocation() const { return HasCoverStance() ? AttackLocation : CoverLocation; }
    const NiPoint3& QThreatLocation() const;
    NiPoint3 GetCoverEdgeLocation(float afOffset) const;
    float GetCoverEdgeOffset(const NiPoint3& arLocation) const;
    unsigned int QCoverKey() const;
    float QCoverOffset() const;
    float QAttackOffset() const;
    ACTOR_STANCE QActorStance() const;
    bool QActive() const;
    bool HasCoverStance() const
    {
        switch (eActorStance)
        {
        case STANCE_COVER_VERY_LOW:
        case STANCE_COVER_LOW:
        case STANCE_COVER_MID:
        case STANCE_COVER_HIGH:
            return true;
        default:
            return false;
        }
    }
    bool QHasAttackLocation() const;
    bool QNarrowCover() const;
    bool QPartialCover() const;
    bool QPartialNarrowCover() const;
    bool QPartialExposedCover() const;
    COVER_TYPE QCoverType() const;
    unsigned char QMinHeight() const;
    unsigned char QMaxHeight() const;
    unsigned char GetCoverHeight() const;
    float GetCoverWorldHeight() const;
    float GetHeadingDelta(const NiPoint3& arLocation) const;
    void Initialize(const CombatCoverSearchData& arSearchData, const NiPoint3& arCoverLocation, const NiPoint3& arAttackLocation, float afCoverOffset, ACTOR_STANCE aeActorStance);
    void SetCoverLocation(const NiPoint3& arLocation, float afOffset);
    void SetAttackLocation(const NiPoint3& arLocation, float afOffset);
    void SetCoverEdge(const CombatCoverEdge& arCoverEdge);
    bool CheckValid() const;
    bool ReserveCoverLocation();
    void UnreserveCoverLocation();

    CombatCoverEdge CoverEdge;
    CombatCoverEdgeSegment CoverEdgeSegment;
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    ACTOR_STANCE eActorStance;
    CombatFlagsT<int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;
};


class TESBoundObject;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}


// src: PDB 1.10.155 (class with its bases and the distance method with its parameters; its virtual slots 74 to 191
// by their offset, the Get3D overload pair in descending slot order, and IsDead at its slot; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    ExtraDataList& QExtra() { return *spExtraList; }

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
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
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
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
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
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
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
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();

    TESObjectCELL* pParentCell;                                          // b8
    OBJ_REFR data;                                                       // c0
    LOADED_REF_DATA* pLoadedData;                                        // f0
    BGSInventoryList* pInventoryList;                                    // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, virtual slots 1 to 7 by their offsets, DoGetCurrentSpeed at slot 7): a private stand-in because
// the shared header leaves the slots unresolved
struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed() const = 0;
};

// src: PDB 1.10.155 (base, the virtual slots, the getters and the bit-field members at their offsets, the size, 0x10): a private stand-in because
// the shared header declares no stance accessor
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();

    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }

    unsigned int nMoveMode : 14;       // 08
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;     // 0c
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

// src: PDB 1.10.155 (class with its bases, the IsDead override and the next virtual slots, GetHeading at its slot and the
// DoGetCurrentSpeed override, the declared movement and aim accessors, members at their offsets; the size, 0x490): a private
// stand-in because the shared header declares no virtual list
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool IsMovementAnimationDriven() const;

    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual float DoGetCurrentSpeed() const;

    uint8_t unknown2d0[0x48];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;  // 318
    uint8_t unknown320[0x8];
    CombatController* pCombatController;  // 328
    uint8_t unknown330[0x160];
};

// src: PC_PDB_2019 0x140ffa0d0 (Execute); src: PDB 1.10.155 (struct ActionInput::Data with its union and constructors, class CombatAimController)
// the action data is one word read as its float, int and unsigned views
namespace ActionInput
{
    // src: PDB 1.10.155 (the action data: its constructors and union members)
    struct Data
    {
        Data(float afData) { fData = afData; }
        Data(int aiData) { iData = aiData; }
        Data(unsigned int auiData) { uiData = auiData; }
        Data(bool abData) { iData = abData ? 1 : 0; }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
}

// src: PDB 1.10.155 (class, the nested enumeration with the enumerator used, the static member with its parameters)
class CombatAnimation
{
public:
    enum ANIM
    {
        COVER_SPRINT_START = 0x17
    };

    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

// src: PDB 1.10.155 (class, the nested enumeration PRIORITY with its enumerators used, members at their offsets, the size, 0x40)
class CombatAimController : public CombatObject
{
public:
    enum PRIORITY
    {
        NONE = 0,
        VERY_LOW = 1,
        LOW = 2,
        MEDIUM = 3,
        HIGH = 4,
        VERY_HIGH = 5,
        CRITICAL = 6
    };

    virtual ~CombatAimController();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatController* pCombatController;  // 10
    NiPoint3 AimLocation;                 // 18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 24
    PRIORITY ePriority;                   // 28
    PRIORITY eCurrentPriority;            // 2c
    unsigned int uiOwnerID;               // 30
    CombatFlagsT<int> Flags;              // 34
    uint8_t unknown038[0x8];
};

// src: PC_PDB_2019 0x140ff4bc0 (the constructor with its parameters); src: PDB 1.10.155 (base, the size, 0x40)
class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(CombatController* apCombatController, CombatAimController::PRIORITY aePriority, CombatFlagsT<int> aFlags);

    virtual ~CombatDisableAimController();
    virtual unsigned int GetObjectType() const;
};

// src: PC_PDB_2019 0x1411fbe80 (Update); src: PDB 1.10.155 (base, members at their offsets, the size, 0x30)
class CombatPathingTweener : public CombatObject
{
public:
    void Update();

    uint8_t DoGetPathingLocation[0x4];
    NiPoint3 TargetLocation;  // 14
    float fTargetAngle;       // 20
    float fStartTime;         // 24
    float fEndTime;           // 28
    float fCurrentTime;       // 2c
};

// src: PDB 1.10.155 (base, virtual slots 5 to 10, the size, 0x18, the gap named by its offset)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void Init(CombatPath* apPath);
    virtual void Start(CombatPath* apPath);
    virtual void Update(CombatPath* apPath) = 0;
    virtual void Finish(CombatPath* apPath);
    virtual void Fail(CombatPath* apPath);
    virtual void Shutdown(CombatPath* apPath);

    uint8_t DoGetPathingLocation[0x8];
};

// src: PC_PDB_2019 0x141012c60 (EnterCoverLocation), 0x141012550 (Update); src: PDB 1.10.155 (base, overrides, members at their offsets, the size, 0x40)
class CombatEnterCoverPathController : public CombatPathController
{
public:
    virtual void Update(CombatPath* apPath);

    NiPointer<CombatCoverLocation> spCoverLocation;                    // 18
    NiPointer<CombatAimController> spDisableAimController;             // 20
    NiPointer<CombatPathingTweener> spTweener;                         // 28
    float fEnterCoverDistance;                                         // 30
    float fEnterCoverTweenTime;                                        // 34
    float fCoverSprintDistanceMin;                                     // 38
    float fCoverSprintDistanceMax;                                     // 3c

protected:
    bool EnterCoverLocation(Actor* apActor, CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411d9300 (Stop); src: PDB 1.10.155 (base, virtual slots 5 to 11 with the GetPathDestination overload pair in descending
// slot order, the actor accessor, members at their offsets, the size, 0x40)
class CombatPath : public CombatObject
{
public:
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual void* GetPathDestination(unsigned int auiIndex);
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }
    void Stop();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 10
    uint8_t unknown014[0x2c];
};

// src: PC_PDB_2019 0x140023740 (the non-const-reference overload), 0x140023870 (the const-reference overload); src: PDB 1.10.155 (class template, the two GetSmartPointer overloads, the entry members)
// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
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

// BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::HandleEntries (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: the two GetSmartPointer overloads and their parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rEntry.spPointer.getPtr();
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle.iBits = 0;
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

// src: PDB 1.10.155 (the constructor from a handle, the conversion to the object pointer, class template, members at their offsets, the size, 0x10)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > aHandle) : spObject()
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(aHandle, spObject);
        pObject = spObject;
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;  // 00
    TObject* pObject;             // 08
};

// src: PC_PDB_2019 0x1410b6b10 (CalculateDistanceSquared); src: PDB 1.10.155 (class with its static members)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x1406c7d90 (GetAngleDelta, with its parameter names)
float GetAngleDelta(float afStartAngle, float afTargetAngle);

// src: PDB 1.10.155 (base, virtual slots 1 to 4, CanSprint at slot 4)
class IMovementSetSprinting : public IMovementInterface
{
public:
    virtual ~IMovementSetSprinting();
    virtual void SetSprinting(bool abSprinting) = 0;
    virtual bool GetWantSprinting() const = 0;
    virtual void SetCrippled(bool abCrippled) = 0;
    virtual bool CanSprint() const = 0;
};

// src: PC_PDB_2019 0x140f2c570 (GetInterface<IMovementSetSprinting>); src: PDB 1.10.155 (class, the member template)
class MovementControllerAI
{
public:
    template <class TInterface>
    TInterface* GetInterface();
};

// src: PDB 1.10.155 (base; the size, 0x1a8)
class MovementControllerNPC : public MovementControllerAI
{
    uint8_t DoGetNumericID[0x1a0];
};

// settings' values with no name in the shared map, read at their objects' value members (src: PDB 1.10.155)
extern const float fCombatCoverEnterDistanceSpeedMultMin_uValue_str;  // fCombatCoverEnterDistanceSpeedMultMin's value
extern const float fCombatCoverEnterDistanceSpeedMultMax_uValue_str;  // fCombatCoverEnterDistanceSpeedMultMax's value
extern const float fCombatCoverEnterDistanceMin_uValue_str;  // fCombatCoverEnterDistanceMin's value
extern const float DEG_30_CombatCoverUtilities;  // DEG_30

// src: PC_PDB_2019 0x141012550
void CombatEnterCoverPathController::Update(CombatPath* apPath)
{
    CombatHandlePtr<Actor> spactor(apPath->QActor());
    NiPoint3 coverLocationVector;
    if (spactor)
    {
        if (fEnterCoverDistance < 0.0f || !apPath->CheckFinalPathSegment())
        {
            if (spTweener)
            {
                spTweener->Update();
                if (!(spTweener->fCurrentTime < spTweener->fEndTime) && !spactor->IsMovementAnimationDriven())
                    apPath->Stop();
            }
        }
        else
        {
            float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(spactor, spCoverLocation->QCurrentCoverLocation());
            if (fDistanceSquared < fEnterCoverDistance * fEnterCoverDistance)
            {
                ActorState* pActorState = spactor; // Q14: the actor's state, kept for the bytes (the PDB lists no such local); 805 B with it (exact), 808 B without it with 618 bytes differing
                float fSpeedFactor = pActorState->GetStance() >= STANCE_COVER_VERY_LOW && pActorState->GetStance() <= STANCE_COVER_HIGH ? fCombatCoverEnterDistanceSpeedMultMax_uValue_str : fCombatCoverEnterDistanceSpeedMultMin_uValue_str;
                float fMinEnterDistance = fCombatCoverEnterDistanceMin_uValue_str;
                float fEnterSpeed = pActorState->DoGetCurrentSpeed() * fSpeedFactor;
                if (fEnterSpeed <= fMinEnterDistance)
                    fEnterSpeed = fMinEnterDistance;
                if (fDistanceSquared < fEnterSpeed * fEnterSpeed)
                {
                    if (spDisableAimController)
                        spDisableAimController = 0;
                    EnterCoverLocation(spactor, apPath);
                }
            }
            else if (spCoverLocation->HasCoverStance() && !(spactor->GetStance() >= STANCE_COVER_VERY_LOW && spactor->GetStance() <= STANCE_COVER_HIGH) &&
                fDistanceSquared > fCoverSprintDistanceMin * fCoverSprintDistanceMin && fDistanceSquared < fCoverSprintDistanceMax * fCoverSprintDistanceMax)
            {
                IMovementSetSprinting* pSprintInterface = spactor->QMovementControllerNPC()->GetInterface<IMovementSetSprinting>();
                if (pSprintInterface && pSprintInterface->CanSprint())
                {
                    coverLocationVector = spCoverLocation->QCurrentCoverLocation() - spactor->data.Location;
                    if (fabsf(GetAngleDelta(coverLocationVector.GetUnclampedZAngleFromVector(), spactor->GetHeading())) < DEG_30_CombatCoverUtilities &&
                        CombatAnimation::Execute(spactor, CombatAnimation::COVER_SPRINT_START, 0.0f))
                    {
                        fCoverSprintDistanceMin = -FLT_MAX;
                        fCoverSprintDistanceMax = -FLT_MAX;
                        if (!spDisableAimController)
                            spDisableAimController = new CombatDisableAimController(spactor->pCombatController, CombatAimController::CRITICAL, 0x80000000);
                    }
                }
            }
        }
    }
}
