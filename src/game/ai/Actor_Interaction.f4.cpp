// Functions of game/ai/Actor_Interaction in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "IMovementInterface.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BaseExtraList.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESRace.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140e0eaa0  game/ai/Actor_Interaction.cpp:225
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_Actor_StopInteractingQuick {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e0eaa0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names and the layouts of the stand-in
// types; our template parameter names; bytes no member names are gaps named by their offset)

enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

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
    SIT_SLEEP_COUNT = 9,
    SIT_SLEEP_RIDING_MOUNT = 3
};

enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL = 0,
    INTERACTION_EXIT_QUICK = 1,
    INTERACTION_EXIT_INSTANT = 2,
    INTERACTION_EXIT_COUNT = 3
};

enum EXTRA_DATA_TYPE
{
    EXTRA_ACTOR_INTERACTION = 0xa9,
    EXTRA_POWER_ARMOR = 0xbb
};

class ActionQueue;
class ActiveEffect;
class EffectItem;
class AIProcess;
class BGSAction;
class TESIdleForm;
class TESRace;
class TESActionData;
struct BSExtraData;


enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class Actor;
struct ActorCPMEvent;
class ActorCause;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSOutfit;
class BGSPreviewTransform;

class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundTagComponent;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
class BSFaceGenNiNode;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BaseFormComponent;
class BipedAnim;
enum CHUNK_ID;
class CombatGroup;
class DialogueResponse;
enum ENUM_FORM_ID;
class Explosion;
class ExtraDataList;
struct FORM;
struct FORM_GROUP;
class HandleManager;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessageUpdateRequestImmediate;
class NiAVObject;
class NiNode;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class PerkEntryVisitor;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFaction;
class TESFile;
class TESForm;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem   // the PDB's BGSInventoryItem is a class: this namespace scope only names the nested type (decorated names are the same)
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace BGSMod { namespace Template
{
    class Items;
}}
namespace MagicSystem
{
    enum CannotCastReason;
    enum CastingSource;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template <class TReferredObject, class TPointerHandle> class BSPointerHandle;
template <class TObjectType, class TManagerType> class BSPointerHandleManagerInterface;
template <class TManagerInterface> class BSPointerHandleSmartPointer;
template <class TElement> class BSScrapArray;
template <int IStringLength> class BSStaticStringT;
template <class TTableKey, class TTableValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class, class> class TMapAllocator> class BSTHashMap;
template <class TElementType, int ICapacity> class BSTSmallArray;
template <class TPointerTarget, template <class> class TRefPolicy> class BSTSmartPointer;
template <class TRefTarget> struct BSTSmartPointerIntrusiveRefCount;
template <int IIndexBits, int IAgeBits> class BSUntypedPointerHandle;
template <class TCollection> class SettingT;

// src: PDB 1.10.155 (struct, members, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;  // 00
};

// src: PDB 1.10.155 (struct, Acquire and Release with their parameter)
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
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the destructor and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;  // 00
};


// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 0x140080710 (HasExtra); src: PDB 1.10.155 (class, members)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const;

    BSExtraData* pHead;       // 00
    BSExtraData** ppTail;     // 08
    unsigned char* pFlags;    // 10
};

// src: PC_PDB_2019 0x140043ea0 (RemoveExtra), 0x140099c90 (GetPowerArmorState); src: PDB 1.10.155 (base, members,
// HasExtra with its parameter)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool HasExtra(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    bool RemoveExtra(unsigned char acType);
    char GetPowerArmorState() const;

    BaseExtraList ExtraData;                // 08
    mutable BSReadWriteLock ExtraRWLock;    // 20
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because
// the shared header declares no QHandleEntryIndex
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

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the
// game's own copies have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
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

    TObject* m_pObject;  // 00
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own
// copies of the 21 / 5 instance have them; a private stand-in because the shared header declares none of the three
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;  // 00
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment from a handle value); a private stand-in because
// the shared header declares neither
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies
// as the game's own copies of the 21 / 5 instance have them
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (the interface: GetSmartPointer and its
// parameters); GetSmartPointer as the engine's header defines it, with the body of the game's own copy of this
// instance: the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and still
// naming that entry; a stale handle is cleared before the smart pointer is emptied
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arSmartPointer)
    {
        if (!arHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = arHandle.QIndex();
            const unsigned int uiEntryAge = arHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arSmartPointer = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || arSmartPointer->QHandleEntryIndex() != uiEntryIndex)
            {
                arHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template <class TManager>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (class template specialization, the base)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
};

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (class, members, virtual slots 0 to 12, the nested structs, the size, 0x18); a private stand-in
// because the shared header's handle base is the private stand-in above
class MagicTarget
{
public:
    struct AddTargetData;
    struct SpellDispelData
    {
        const MagicItem* pSpell;   // 00
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;   // 08
        BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> spActiveEffect;   // 10
        MagicTarget::SpellDispelData* pNext;   // 18
    };

    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData&);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual void CanAddActiveEffect();
    virtual void GetActiveEffectList();
    virtual float CheckResistance(const MagicItem*, EffectItem*, TESBoundObject*) const;

protected:
    virtual void EffectActiveStatusChanged(ActiveEffect*);
    virtual void EffectRemoved(ActiveEffect*);
    virtual bool CheckAbsorb(Actor*, MagicItem*, const EffectItem*);

public:
    virtual void unknown060();

    MagicTarget::SpellDispelData* pPostUpdateDispelList;   // 08
    unsigned char ucFlags;   // 10
    unsigned char unknown011[0x7];
};

// src: PDB 1.10.155 (enum SyncQueueObj::SYNC_STATUS, class, base, virtual slots 0 to 1)
class SyncQueueObj : public BSIntrusiveRefCounted
{
public:
    enum SYNC_STATUS
    {
        SYNC_OK = 0,
        SYNC_WAIT = 1,
        SYNC_FAIL = 2
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

// src: PC_PDB_2019 0x140f1ce20 (the static EndInteraction); src: PDB 1.10.155 (class, base, virtual slots 0 to 18,
// // the static member; the size, 0x20)
class RefrInteraction : public SyncQueueObj
{
public:
    enum INTERACT_METHOD
    {
        MOUNT = 0,
        PASSENGER_MOUNT = 1,
        COUNT = 2
    };

    virtual ~RefrInteraction();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual INTERACT_METHOD QInteractMethod() const = 0;
    virtual bool CanInteractionTeleport() const = 0;
    virtual void InitHavok();
    virtual unsigned int GetFurnMarkerIndex() const;
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool CanBeginInteractionImpl(Actor*) const;
    virtual SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool);
    virtual void SaveGameImpl(BGSSaveFormBuffer*) const;
    virtual bool LoadGameImpl(BGSSaveFormBuffer*);
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const = 0;
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData&, bool) = 0;
    virtual bool EndInteractionImpl(TESActionData&, bool);

    static bool EndInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction, INTERACTION_EXIT aeExit);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;            // 10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;  // 14
    bool bSynced;                                                            // 18
    unsigned char unknown019[0x7];
};


// src: PDB 1.10.155 (class, the destructor, virtual slots 1 to 2, the size, 0x8)

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 2 (overload groups in descending slot order), the size, 0x8)
class IKeywordFormBase
{
public:
    IKeywordFormBase(const IKeywordFormBase&);
    IKeywordFormBase();
    IKeywordFormBase& operator=(const IKeywordFormBase&);

    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>&, const TBO_InstanceData*) const = 0;
};


class BSPathingLocation;
class BSPathingRequest;
class IMovementParameters;
struct IMovementState;
enum WEAPON_STATE;
namespace Movement
{
    struct MaxSpeeds;
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 32 (overload groups in descending slot order), parameter names, the size, 0x8)
struct IMovementState : public IMovementInterface
{
    enum CHARACTER_STATE;

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual const IMovementParameters& DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual void DoGetFaceTargetSource(NiPoint3&, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;
};

// src: PDB 1.10.155 (base, the constructor, virtual slots 33 to 38 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x10, gaps named by their offset)
class ActorState : public IMovementState
{
protected:
    ActorState();

public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE) = 0;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;
    virtual bool SetInIronSightsImpl(bool) = 0;
    virtual void SetReloadingImpl(bool);
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    virtual bool DoGetSprinting() const;

    static const unsigned int uiAttackStateBits;
    static const unsigned int uiGunStateBits;

    unsigned char unknown008[0x8];
};


// src: PDB 1.10.155 (the destructor, virtual slots 1 to 6 (overload groups in descending slot order), the size, 0x8)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x20, gaps named by their offset)
class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable>* pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID* pAllFormsByEditorID;
    static unsigned int iTotalFormCount;
    static const unsigned int uiTypeID;
    static void* pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;

    unsigned char unknown008[0x18];
};


// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
protected:
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;

    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspOut) const;
    void ReenableInputForPlayer();

    unsigned char unknown0b8[0x48];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    unsigned char unknown108[0x8];
};


// src: PDB 1.10.155 (bases, the destructor, the constructors, virtual slots 198 to 306 (overload groups in descending slot order), parameter names, static members, the size, 0x490, gaps named by their offset)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);

    SEX GetSex() const;
    void SetChaseBip(bool abTF);
    void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
    virtual ~Actor();
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController& arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const;
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void GoToPrison(TESFaction*, bool, bool);
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction*, bool, bool);
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag);
    virtual bool GetCannibal();
    virtual void SetCannibal(bool);
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void InitiateCannibalPackage(Actor* apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const;
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    virtual void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup* GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup* apGroup);
    virtual bool CheckValidTarget(TESObjectREFR& arRef) const;
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor* SetUpTalkingActivatorActor(Actor* apTarget, Actor*& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR* apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL* apcell, TESObjectREFR* apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents();
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE);
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo*, float, TESForm*);
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction* apFaction) const;
    virtual bool HasPerkEntries(unsigned char acEntryPoint) const;
    virtual void ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor& arVisitor) const;
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual bool IsPowerAttackCoolingDown() const;
    virtual void HandleHealthDamage(Actor* apAttacker, float afDamage);
    virtual bool QSpeakingDone() const;
    virtual void SetSpeakingDone(bool abDone);
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    virtual void CreateMovementController();
    virtual bool ShouldPivotToFaceCamera() const;
    virtual BGSKeyword* GetSpeakingAnimArchType();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant);
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
public:
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason);
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLastRiddenMount() const;
    virtual bool CalculateCachedOwnerIsUndead() const;
    virtual bool CalculateCachedOwnerIsNPC() const;
    virtual bool SetSneaking(bool abSneaking);
    virtual void ResetHavokPhysics();
    virtual bool ShouldDoCharacterUpdate() const;
    virtual bool GetAnimationCanBeInterpolated() const;
    virtual const BSFixedString& GetResponseString() const;
protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);
public:
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(bhkCharacterController* apCharController);
    virtual bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData& arData, float afDelta, ActorMotionFeedbackOutput& arRetData);
    virtual bool UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput& arData);
protected:
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
public:
    virtual void WornArmorChanged(const BGSObjectInstance& arObject);
protected:
    virtual void ProcessTracking(float afDelta, NiAVObject* ap3d);
    virtual void CreateActorMover();
    virtual void DestroyActorMover();
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const;
protected:
    virtual float CheckClampDamageModifier(const ActorValueInfo& arInfo, float afDelta);
public:
    virtual void ValidateNewPath(const MovementMessageNewPath&);

    static bool bAllPointsVisible;
    static const unsigned int uiTypeID;

    unsigned char unknown2d0[0x30];
    AIProcess* pCurrentProcess;  // 300
    unsigned char unknown308[0x134];
    unsigned int uiFlags;  // 43c
    unsigned char unknown440[0x50];
};

// src: PC_PDB_2019 0x140e749c0 (SetSitSleepState), 0x140e46050 (SetCurrentProcessIdle), 0x140e72c50
// (ClearRunOncePackage), 0x140e6fbc0 (ClearFurniture); src: PDB 1.10.155 (class, the size, 0xE8)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture (PDB name; no shared-map name at this address)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const;
    // AIProcess::GetOccupiedFurnitureMarkerID (PDB name; no shared-map name at this address)
    unsigned int GetOccupiedFurnitureMarkerID() const;
    void ClearRunOncePackage(Actor&);
    void SetSitSleepState(Actor*, SIT_SLEEP_STATE);
    void SetCurrentProcessIdle(TESIdleForm*);
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);

    unsigned char unknown000[0xe8];
};

// src: PC_PDB_2019 0x1403152e0 (IsFirstOnly); src: PDB 1.10.155 (class, the static member)
class TESFurniture
{
public:
    static bool IsFirstOnly(const TESObjectREFR&);
};

// src: PC_PDB_2019 0x14019b7b0 (GetNearestUnobstructedFurnitureExitPosition)
namespace InteractionUtils
{
    bool GetNearestUnobstructedFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex,
                                                     bool abForPlayer, TESObjectREFR& arInteractionRef, unsigned int aiOccupiedFurnitureMarkerIndex,
                                                     NiPoint3& arPositionOUT);
}

// src: PC_PDB_2019 0x140f925f0 (InitializeActorInstant)
namespace BGSAnimationSystemUtils
{
    bool InitializeActorInstant(Actor& arActor, bool abUpdate3d);
}

// PowerArmor::GetFurnitureKeyword (PDB name; no shared-map name at this address)
namespace PowerArmor
{
    BGSKeyword* GetFurnitureKeyword();
}

// AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState (PDB name; no shared-map name at this address)
namespace AnimationSystemUtils
{
    BGSAction* GetDefaultObjectForActionInitializeToBaseState();
}

// src: PC_PDB_2019 0x1412c0e20 (ShowCraftingMenu)
namespace UIUtils
{
    void ShowCraftingMenu(TESObjectREFR* apRef);
}

// src: PC_PDB_2019 0x1412b02c0 (OnExitFurniture)
class SitWaitMenu
{
public:
    static void OnExitFurniture();
};

class TESCameraState;

// src: PC_PDB_2019 0x14082e930 (SetState); src: PDB 1.10.155 (class, the member)
class TESCamera
{
public:
    friend class Actor;

protected:
    void SetState(TESCameraState*);
};

// src: PC_PDB_2019 0x14124e930 (PopState), 0x14124b320 (StopFurnitureMode); src: PDB 1.10.155 (class, the members)
class PlayerCamera : public TESCamera
{
private:
    TESCameraState* PopState();
    friend class Actor;

public:
    void StopFurnitureMode(bool);
};

// src: PC_PDB_2019 0x140eb32b0 (GetAIControlledFromPosition), 0x140eb32c0 (SetAIControlledFromPosition),
// 0x140eb3220 (GetAIControlledToPosition), 0x140eb3240 (SetAIControlledToPosition), 0x140eb1dc0 (SetAIControlledPackage);
// src: PDB 1.10.155 (base, the members)
class PlayerCharacter : public Actor
{
public:
    bool GetAIControlledFromPosition();
    void SetAIControlledFromPosition(bool);
    bool GetAIControlledToPosition();
    void SetAIControlledToPosition(bool);
    void SetAIControlledPackage(bool);
};

// a .data global with no name in the shared map: the player camera singleton's instance pointer, read at its use
// through its placeholder (the singleton base's pinstanceS, PDB name in this comment), where the code calls QInstance
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// a .data global with no name in the shared map: pPlayer (PDB name in this comment)
extern NiPointer<PlayerCharacter> pPlayer_2;

// a .data global with no name in the shared map: TESObjectREFR::pPlayerRefr (PDB name in this comment)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (class BGSKeyword, base, the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    unsigned char IsInvulnerable[0x8];
};

// src: PDB 1.10.155 (class BGSAction, base, member uiIndex, the size, 0x30)
class BGSAction : public BGSKeyword
{
public:
    unsigned int uiIndex;  // 28
    unsigned char unknown02c[0x4];
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT, the one enumerator used)
enum DEFAULT_OBJECT
{
    DO_ACTION_INTERACTION_EXIT_QUICK = 0x8d
};

// src: PDB 1.10.155 (class, base TESForm, members, QDefaultObject)
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }

    TESForm* pObjectArray[394];  // 20
};

// src: PC_PDB_2019 0x14016a990 (the constructor), 0x14016a880 (the destructor); src: PDB 1.10.155 (class, the nested
// enum and struct, members, virtual slots 0 to 3)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };

    struct Data
    {
        Data(int aiData) : iData(aiData) {}
        Data(unsigned int auiData) : uiData(auiData) {}
        Data(float afData) : fData(afData) {}
        Data(bool abData) : iData(abData ? 1 : 0) {}

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;

    NiPointer<TESObjectREFR> spRef;         // 08
    NiPointer<TESObjectREFR> spTargetRef;   // 10
    BGSAction* pAction;                     // 18
    ACTIONPRIORITY ePriority;               // 20
    Data ActionData;                        // 24
};

// src: PDB 1.10.155 (class, members)
class ActionOutput
{
public:
    ActionOutput()
    {
        iResult = 0;
        pSequence = 0;
        pAnimObjIdle = 0;
        uiSequenceIndex = 0;
    }

    BSFixedString AnimEvent;              // 00
    BSFixedString TargetAnimEvent;        // 08
    int iResult;                          // 10
    unsigned char unknown014[0x4];
    TESIdleForm* pSequence;               // 18
    const TESIdleForm* pAnimObjIdle;      // 20
    unsigned int uiSequenceIndex;         // 28
    unsigned char unknown02c[0x4];
};

// src: PDB 1.10.155 (class, bases, members, virtual slots 0 to 5)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData);
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    unsigned int uiFlags;  // 58
};

BGSActionData::BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
    : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData)
{
    uiFlags = 0;
}

// src: PDB 1.10.155 (class, base, virtual slots 0 to 5, the constructor, DoIt)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();
};

// src: PC_PDB_2019 0x140e0eaa0 (function name, parameters and locals)
void Actor::StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d)
{
    uiFlags |= 0x100;
    if (!pCurrentProcess) return;

    ExtraDataList* pExtraList = spExtraList;  // Q14: read again after the lock call, kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1278 B without it
    bool bHasInteraction = false;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(pExtraList->ExtraRWLock);
        bHasInteraction = pExtraList->ExtraData.HasExtra(EXTRA_ACTOR_INTERACTION);
    }
    if (bHasInteraction)
    {
        INTERACTION_EXIT eExit = INTERACTION_EXIT_QUICK;
        if (abInstant) eExit = INTERACTION_EXIT_INSTANT;
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
        if (GetInteraction(spinteraction))
            RefrInteraction::EndInteraction(spinteraction, eExit);
        return;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > htarget = pCurrentProcess->GetOccupiedFurniture();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(htarget);
    if (sptarget)
    {
        if (abInstant && abMoveActor)
        {
            unsigned int uiMarkerIndex = pCurrentProcess ? pCurrentProcess->GetOccupiedFurnitureMarkerID() : 0xffffffff;
            if (GetVisualsRace())
            {
                bool bForPlayer = this == TESObjectREFR_pPlayerRefr;
                SEX eSex = GetSex();
                NiPoint3 exitPosition;
                if (InteractionUtils::GetNearestUnobstructedFurnitureExitPosition(*this, *GetVisualsRace(), eSex, bForPlayer, *sptarget, uiMarkerIndex, exitPosition))
                    SetPosition(exitPosition, true);
            }
        }

        SIT_SLEEP_STATE eSitSleepState = GetSitSleepState();
        if (abInstant || (eSitSleepState != SIT_SLEEP_NORMAL && eSitSleepState != SIT_SLEEP_WANT_TO_STAND && eSitSleepState != SIT_SLEEP_WANT_TO_WAKE))
        {
            if (this == TESObjectREFR_pPlayerRefr)
            {
                sptarget->ReenableInputForPlayer();
                if (TESFurniture::IsFirstOnly(*sptarget))
                {
                    PlayerCamera* pCamera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;  // Q14: the camera is read again after the pop, kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1272 B without it
                    TESCameraState* pState = pCamera->PopState();
                    pCamera->SetState(pState);
                }
                BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopFurnitureMode(false);
                if (pPlayer_2->GetAIControlledFromPosition())
                {
                    pPlayer_2->SetAIControlledFromPosition(false);
                    pCurrentProcess->ClearRunOncePackage(*this);
                }
                else if (pPlayer_2->GetAIControlledToPosition())
                {
                    pCurrentProcess->ClearRunOncePackage(*this);
                    pPlayer_2->SetAIControlledToPosition(false);
                }
                pPlayer_2->SetAIControlledPackage(false);
                UIUtils::ShowCraftingMenu(0);
            }

            if (sptarget->HasKeyword(PowerArmor::GetFurnitureKeyword(), 0) && spExtraList->GetPowerArmorState() != 2)
                spExtraList->RemoveExtra(EXTRA_POWER_ARMOR);

            if (abInstant)
            {
                pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
                pCurrentProcess->SetCurrentProcessIdle(0);
                BGSAnimationSystemUtils::InitializeActorInstant(*this, abUpdate3d);
                SetChaseBip(false);
            }
            else
            {
                switch (eSitSleepState)
                {
                case SIT_SLEEP_WANT_TO_SIT:
                case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
                case SIT_SLEEP_IS_SITTING:
                case SIT_SLEEP_WANT_TO_STAND:
                    eSitSleepState = SIT_SLEEP_WANT_TO_STAND;
                    break;
                case SIT_SLEEP_WANT_TO_SLEEP:
                case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
                case SIT_SLEEP_IS_SLEEPING:
                case SIT_SLEEP_WANT_TO_WAKE:
                    eSitSleepState = SIT_SLEEP_WANT_TO_WAKE;
                    break;
                }
                pCurrentProcess->SetSitSleepState(this, eSitSleepState);
                BGSAction* pExitAction = static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().QDefaultObject(DO_ACTION_INTERACTION_EXIT_QUICK));  // Q14: kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1271 B without it, not exact (the construction's region differs)
                TESActionData actionData(ActionInput::AP_TRY, this, pExitAction, sptarget, 0.0f);
                if (!actionData.DoIt())
                {
                    pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
                    BGSAction* pInitAction = AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState();  // Q14: kept for the bytes (the PDB lists no such local); 1271 B with it (exact), 1271 B without it, not exact (the construction's region differs)
                    TESActionData initializeActionData(ActionInput::AP_TRY, this, pInitAction, sptarget, 0.0f);
                    initializeActionData.DoIt();
                }
            }
        }

        if (this == TESObjectREFR_pPlayerRefr && eSitSleepState != SIT_SLEEP_NORMAL)
            SitWaitMenu::OnExitFurniture();
        if (abInstant || eSitSleepState == SIT_SLEEP_NORMAL)
            pCurrentProcess->ClearFurniture(*this, SIT_SLEEP_COUNT);
    }
    else
    {
        pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_NORMAL);
    }
}
}   // namespace ns_Actor_StopInteractingQuick
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140e0efa0  game/ai/Actor_Interaction.cpp:424
namespace ns_Actor_CanInteractionTeleport {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct RefrInteraction {
    virtual void Release(int a);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool vfn20();
    volatile long refCount;
};

struct ObjE0efa0 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern bool BaseExtraList_HasExtra(void* sub, uint8_t key);
extern bool TESObjectREFR_GetInteraction(ObjE0efa0* self, RefrInteraction** out);

struct RefPtrE0efa0 {
    RefrInteraction* p;
    RefPtrE0efa0() : p(0) {}
    ~RefPtrE0efa0() {
        RefrInteraction* cur = p;
        if (cur && _InterlockedDecrement(&cur->refCount) == 0) {
            cur->Release(1);
        }
    }
};

// src: PC_PDB_2019 0x140e0efa0
bool LocalFn(ObjE0efa0* self) {
    RefPtrE0efa0 ptr;
    Inner100* inner = self->inner100;
    bool b;
    {
        ScopedReadLock guard(&inner->lock20);
        b = BaseExtraList_HasExtra(inner->sub8, 0xa9);
    }
    return b && TESObjectREFR_GetInteraction(self, &ptr.p) && ptr.p->vfn20();
}
}   // namespace ns_Actor_CanInteractionTeleport

// @f4 0x140e0f050  game/ai/Actor_Interaction.cpp:200
namespace ns_Actor_PutActorOnMountQuick {


// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
            RefManager::Release(pOld);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

class Actor;

// src: PC_PDB_2019 (RefrInteraction: reference counted at 0x08)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const;

    long iRefCount;   // 0x08
};

class TESObjectREFR;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char cData08[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor: its process at 0x300)
class Actor : public TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    bool IsOnMount() const;
    bool Mount(Actor* apMount, bool abQuick);
    virtual bool PutActorOnMountQuick();

    char cData30[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};

// Seats the actor on the mount it is riding at once (after a load, for example).
// src: PC_PDB_2019 0x140e0f050
bool Actor::PutActorOnMountQuick()
{
    NiPointer<Actor> spmountActor;
    if (IsOnMount())
    {
        BSTSmartPointer<RefrInteraction> spinteraction;
        if (GetInteraction(spinteraction) && spinteraction->GetTargetAsActor(spmountActor))
        {
            AIProcess* pProcess = pCurrentProcess;
            pProcess->SetFurniture(*this, spmountActor->GetHandle());
        }
    }
    bool bMounted = false;
    if (spmountActor)
        bMounted = Mount(spmountActor, true);
    return bMounted;
}
}   // namespace ns_Actor_PutActorOnMountQuick

// @f4 0x140e0f130  game/ai/Actor_Interaction.cpp:149
namespace ns_Actor_GetMountHandle {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;      // BSUntypedPointerHandle null handle value

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
};

class Actor;


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};


class ExtraDataList
{
public:
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseExtraList_.HasExtra(aucType);
    }

    volatile long uiRefCount;               // 0x00
    BaseExtraList BaseExtraList_;           // 0x08
    mutable BSReadWriteLock ExtraRWLock;    // 0x20
};

class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    virtual void QueuedSync();
    virtual BSPointerHandle<Actor> GetTargetActorHandle() const;   // slot 2: the interaction's actor handle (name unknown)

    volatile long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) const;

    char pad000[0x100];
    BSTSmartPointer<ExtraDataList> spExtraList;     // 0x100
    char pad108[0x110 - 0x108];
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;

    bool TestFlag1() const { return (uiFlags >> 1) & 1; }   // uiFlags bit 1 (name unknown)

    char pad110[0x43c - 0x110];
    uint32_t uiFlags;           // 0x43c
};

// src: PC_PDB_2019 0x140e0f130
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor::GetMountHandle() const
{
    BSPointerHandle<Actor> hMount;
    BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
    if (!TestFlag1() && spExtraList->HasType(0xa9) && GetInteraction(spinteraction))
        hMount = spinteraction->GetTargetActorHandle();
    return hMount;
}
}   // namespace ns_Actor_GetMountHandle

// @f4 0x140e0f200  game/ai/Actor_Interaction.cpp:160
namespace ns_Actor_GetRiderHandle {
class NiRefObject {
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct HandleSource : NiRefObject {
    uint32_t handle;
};

template <class T>
struct NiPointer {
    T* object;

    NiPointer() : object(0) {}
    ~NiPointer() { Release(); }
    void Release()
    {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->Destroy(1);
        }
    }
};

class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;


struct ExtraDataList {
    bool BaseExtraList_HasExtra(uint8_t type);
};

struct ExtraData {
    void* unk00;
    ExtraDataList list;
    void* unk10;
    void* unk18;
    BSReadWriteLock lock;
};

struct ReadLockScope {
    BSReadWriteLock* lock;

    ReadLockScope(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    ~ReadLockScope()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }
};

struct Actor {
    bool TESObjectREFR_GetInteraction(NiPointer<HandleSource>& out);
    bool IsLinked() const { return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x43c) >> 1) & 1; }
    ExtraData* GetExtra() const { return *reinterpret_cast<ExtraData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    ObjectRefHandle Actor_GetRiderHandle();
};

// Returns the handle held by the reference's linked source, or the invalid handle.
ObjectRefHandle Actor::Actor_GetRiderHandle()
{
    ObjectRefHandle result(BSUntypedPointerHandle_21_5_hNull);
    NiPointer<HandleSource> spinteraction;
    if (IsLinked()) {
        bool hasLink;
        {
            ExtraData* extra = GetExtra();
            ReadLockScope scope(&extra->lock);
            hasLink = extra->list.BaseExtraList_HasExtra(0xa9);
        }
        if (hasLink && TESObjectREFR_GetInteraction(spinteraction)) {
            result.handle = spinteraction.object->handle;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetRiderHandle

// @f4 0x140e0f2c0  game/ai/Actor_Interaction.cpp:173
namespace ns_Actor_GetMount {


class ExtraDataList {
public:
    bool HasType(unsigned char aeType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;               // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer() {
        T* pOld = pObject;
        if (pOld) {
            RefCountPolicy::Release(pOld);
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};


class RefrInteraction;

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& arspInteraction) const;

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    BSTSmartPointer<ExtraDataList> extraList;    // +0x100
    void* pUnknown108;
};

class Actor;

class RefrInteraction {
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const;

    long iRefCount;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// The extra data type TESObjectREFR::GetInteraction looks up.
enum EXTRA_DATA_TYPE {
    EXTRA_INTERACTION = 0xA9
};

class Actor : public TESObjectREFR {
public:
    bool GetMount(NiPointer<Actor>& arspMount) const;

    bool IsAMount() const { return (uiFlags & 2) != 0; }

    UnknownBlock100 Unknown110[3];
    TESForm* pUnknown410;
    TESRace* pUnknown418;
    Perks* pUnknown420;
    BipedAnim* pUnknown428;
    uint32_t AddingToOrRemovingFromScene;    // +0x430
    BSReadWriteLock PerkArrayLock;           // +0x434
    uint32_t uiFlags;                        // +0x43c
    uint32_t uiMoreFlags;                    // +0x440
};

// src: PC_PDB_2019 0x140e0f2c0
bool Actor::GetMount(NiPointer<Actor>& arspMount) const
{
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (!IsAMount() && extraList->HasType(EXTRA_INTERACTION)) {
        if (GetInteraction(spinteraction) && spinteraction->GetTargetAsActor(arspMount) && !arspMount->IsAMount()) {
            arspMount = nullptr;
        }
    }
    return arspMount != nullptr;
}
}   // namespace ns_Actor_GetMount

// @f4 0x140e0f3d0  game/ai/Actor_Interaction.cpp:192
namespace ns_Actor_GetRider {

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;
};

class ExtraDataList {
public:
    uint8_t _pad0[0x8];
    BaseExtraList baseExtraList;
    uint8_t _pad1[0x17];
    BSReadWriteLock lock;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_pObject(nullptr) {}
    ~BSTSmartPointer() {
        RefCount::Release(m_pObject);
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;


class RefrInteraction {
public:
    virtual ~RefrInteraction();
    volatile long uiRefCount;

    bool GetActor(NiPointer<Actor>& outActor) const;
};

class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& outInteraction) const;

    uint8_t _pad[0x100];
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
public:
    bool GetRider(NiPointer<Actor>& arspRider) const;

    uint8_t _padActor[0x43C - 0x108];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140e0f3d0
bool Actor::GetRider(NiPointer<Actor>& arspRider) const {
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (((uint8_t)(uiFlags >> 1) & 1) != 0) {
        ExtraDataList* list = extraList;
        bool hasExtra;
        {
            BSAutoReadLock readLock(list->lock);
            hasExtra = list->baseExtraList.HasExtra(0xA9);
        }
        if (hasExtra && GetInteraction(spinteraction) && spinteraction->GetActor(arspRider)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_GetRider

// @f4 0x140e0f4a0  game/ai/Actor_Interaction.cpp:44
namespace ns_Actor_Mount {
class Actor;
class RefrInteraction;
class TESObjectREFR;

enum SIT_SLEEP_STATE { kWantToSit = 1 };
enum MEM_CONTEXT { kInteractionMemory = 0x65 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class BSIntrusiveRefCounted {
protected:
    long DecRefCount() const { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

private:
    mutable volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }

private:
    T* pointer;
};

class RefrInteraction : public BSIntrusiveRefCounted {
public:
    virtual ~RefrInteraction();
    static bool BeginInteraction(Actor*, BSTSmartPointer<RefrInteraction>&, bool instant);

private:
    friend struct BSTSmartPointerIntrusiveRefCount;
};

class TESWorldSpace {
public:
    void AddToSky(TESObjectREFR*);
};

class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const;
    TESWorldSpace* GetWorldspace();
};

// The shared name identifies the actor's mount/dismount flag setter.
class LocalActor : public TESObjectREFR {
public:
    void SetFlag8(bool);
};

class AIProcess {
public:
    void SetSitSleepState(Actor*, SIT_SLEEP_STATE);
};

class Actor : public LocalActor {
public:
    bool Mount(Actor* mount, bool instant);

    bool SeatAvailableOnMount(const Actor*) const;
    void CreateAndAssignInteraction(Actor&, BSTSmartPointer<RefrInteraction>&);

private:
    bool HasFlyingState() const { return (stateFlags & (7u << 14)) != 0; }

    char beforeActorState[0x130];
    uint32_t stateFlags;
    char beforeProcess[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140e0f4a0
bool Actor::Mount(Actor* mount, bool abQuick)
{
    bool success = false;
    bool seatUnavailable = false;
    if (mount) {
        BSTSmartPointer<RefrInteraction> interaction;
        if (!abQuick && !SeatAvailableOnMount(mount)) {
            success = true;
            seatUnavailable = true;
        } else {
            AutoMemContext context(kInteractionMemory);
            if (pCurrentProcess)
                pCurrentProcess->SetSitSleepState(this, kWantToSit);
            if (!abQuick)
                CreateAndAssignInteraction(*mount, interaction);
            else
                GetInteraction(interaction);
            success = RefrInteraction::BeginInteraction(this, interaction, abQuick);
            if (abQuick && mount->HasFlyingState()) {
                TESWorldSpace* world = GetWorldspace();
                if (world)
                    world->AddToSky(this);
            }
        }
    }
    if (!success || seatUnavailable) {
        SetFlag8(false);
        mount->SetFlag8(false);
    }
    return success;
}
}   // namespace ns_Actor_Mount

// @f4 0x140e0f600  game/ai/Actor_Interaction.cpp:125
namespace ns_Actor_Dismount {
// The thread's memory context (a thread-local; bound in the shared symbol map).
extern "C" __declspec(thread) unsigned int etMemContextS;

// Sets the thread's memory context for a scope.  src: PC_PDB_2019 (class name)
class MemoryContext {
public:
    MemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContext() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    bool operator==(const BSUntypedPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (class name)
class RefrInteraction;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0) {
            delete pOld;
        }
    }

    T* pObject;
};

enum INTERACTION_EXIT {
    INTERACTION_EXIT_NORMAL = 0
};

// src: PC_PDB_2019 (class name and EndInteraction)
class RefrInteraction {
public:
    virtual ~RefrInteraction();

    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction, INTERACTION_EXIT aeExitType);

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0) {
            delete this;
        }
    }

    volatile long iRefCount;   // +0x08
};

class Actor;

// src: PC_PDB_2019 (class name and SetCameraTarget)
class PlayerCamera {
public:
    void SetCameraTarget(Actor* apTarget);

    char Unknown00[0x64];
    BSPointerHandle<Actor> hCameraTarget;   // +0x64.  Reasoned name.
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera::pinstanceS
extern Actor* TESObjectREFR_pPlayerRefr;          // the player

// src: PC_PDB_2019 (class name and GetInteraction)
class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& arspInteraction) const;
};

// src: PC_PDB_2019 (class name and the bound members)
class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor> GetMountHandle() const;
    bool Dismount(INTERACTION_EXIT aeExitType);
};

// src: PC_PDB_2019 0x140e0f600
bool Actor::Dismount(INTERACTION_EXIT aeExitType)
{
    MemoryContext kContext(0x65);
    bool bDismounted = false;
    if (IsOnMount()) {
        if (this == TESObjectREFR_pPlayerRefr && GetMountHandle() == BSTSingletonSDMBase_pinstanceS_PlayerCamera->hCameraTarget) {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetCameraTarget(this);
        }
        BSTSmartPointer<RefrInteraction> spinteraction;
        if (GetInteraction(spinteraction)) {
            bDismounted = RefrInteraction::EndInteraction(spinteraction, aeExitType);
        }
    }
    return bDismounted;
}
}   // namespace ns_Actor_Dismount

// @f4 0x140e0f810  game/ai/Actor_Interaction.cpp:375

// Game/Actor.cpp

class RefrInteraction;


// an interaction between two references (stand-in: reference count and the tested virtual)
class RefrInteraction
{
public:
    virtual ~RefrInteraction() {}
    virtual void QSlot1() = 0;
    virtual void QSlot2() = 0;
    virtual int QInteractionKind() const = 0;
    virtual void QSlot4() = 0;
    virtual void QSlot5() = 0;

    bool GetTargetAsActor(NiPointer<Actor>& arActor) const;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) delete this; }

    unsigned int m_uiRefCount;   // 0x08
};

// BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> (stand-in)
class BSTSmartPointerRefrInteraction
{
public:
    BSTSmartPointerRefrInteraction() : pPtr(0) {}
    ~BSTSmartPointerRefrInteraction() { RefrInteraction* pObject = pPtr; if (pObject) pObject->DecRefCount(); }

    RefrInteraction* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    RefrInteraction* pPtr;   // 0x00
};

// src: PC_PDB_2019 0x1403f74a0
namespace TESObjectREFR_GetInteraction
{
    // TESObjectREFR::GetInteraction
    bool QGetInteraction(const TESObjectREFR* apThis, BSTSmartPointerRefrInteraction& arInteraction);
}

// src: PC_PDB_2019 0x140e0f810
// Actor::GetControllingActor
bool Actor::GetControllingActor(NiPointer<Actor>& arspActor)
{
    BSTSmartPointerRefrInteraction spInteraction;
    if (!TESObjectREFR_GetInteraction::QGetInteraction(this, spInteraction))
        arspActor = this;
    else if (!spInteraction || spInteraction->QInteractionKind() == 1)
        arspActor = this;
    else
        spInteraction->GetTargetAsActor(arspActor);
    return arspActor != 0;
}


// @f4 0x140e0faa0  game/ai/Actor_Interaction.cpp:449
namespace ns_Actor_HandleFailedInteractionPackage {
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
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class Actor;

class TESQuest;
class AITargetContext
{
public:
    AITargetContext(Actor* apActor) : pActor(apActor), pData(0) {}

    Actor* pActor;
    TESQuest* pData;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;
};

class TESPackage
{
public:
    // The package type (offset 0x24) and target (offset 0x40) are not in the shared headers yet.
    unsigned char QPackageType() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x24); }
    PackageTarget* QTarget() const { return *reinterpret_cast<PackageTarget* const*>(reinterpret_cast<const char*>(this) + 0x40); }
};

class AIProcess
{
public:
    TESPackage* GetRunOncePackage() const; // AIProcess::GetRunOncePackage
};

class Actor : public TESObjectREFR
{
public:
    void HandleFailedInteractionPackage();
    void SetMountDismount(bool abSet);

    // pCurrentProcess (offset 0x300) and uiFlags (offset 0x43c) are not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    bool QFlag1() const { return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x43c) >> 1) & 1) != 0; }
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// When an interaction package (mount or dismount, types 0x29 and 0x2a) fails, both the actor and its target stop the
// mount or dismount.
// src: PC_PDB_2019 0x140e0faa0
void Actor::HandleFailedInteractionPackage()
{
    if (QCurrentProcess())
    {
        TESPackage* pPackage = QCurrentProcess()->GetRunOncePackage();
        if (pPackage && (pPackage->QPackageType() == 0x29 || pPackage->QPackageType() == 0x2a))
        {
            PackageTarget* pTarget = pPackage->QTarget();
            AITargetContext context(this);
            const BSPointerHandle<TESObjectREFR> hTarget = pTarget ? BSPointerHandle<TESObjectREFR>(pTarget->GetRef(context))
                                                                   : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
            NiPointer<TESObjectREFR> sptarget = GetReference(hTarget);
            if (sptarget)
            {
                Actor* pTargetActor = AsActor(sptarget);
                if (pTargetActor && pTargetActor->QFlag1())
                {
                    SetMountDismount(false);
                    pTargetActor->SetMountDismount(false);
                }
            }
        }
    }
}
}   // namespace ns_Actor_HandleFailedInteractionPackage

// @f4 0x140e0fbb0  game/ai/Actor_Interaction.cpp:472
namespace ns_Actor_CreateAndAssignInteraction {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual ~TESForm();
    char formData[0x50 - 8];
};

class TESObjectREFR : public TESForm, public IKeywordFormBase
{
};

class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    void reset() throw()
    {
        T* pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    BSTSmartPointer& operator=(T* apNew) throw()
    {
        T* pOld = pObject;
        if (apNew != pOld) {
            if (apNew)
                _InterlockedIncrement(&apNew->uiRefCount);
            pObject = apNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pObject;
};

class RefrInteraction
{
public:
    virtual ~RefrInteraction() throw();
    static void Assign(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
    static void operator delete(void* ptr) throw();

    volatile long uiRefCount;
    char interactionData[0x20 - 0x0c];
};

class PassengerInteraction : public RefrInteraction
{
public:
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount) throw();
    static BGSKeyword* GetFirstUnoccupiedSeatKeyword(const TESObjectREFR& arMount) throw();

    BGSKeyword* pSeatKeyword;
};

class Actor;
extern PassengerInteraction* PassengerInteraction_ctor(void* apMemory, Actor* apRider, Actor* apMount) throw();

class MountInteraction : public RefrInteraction
{
public:
    MountInteraction(Actor& arRider, TESObjectREFR& arMount) throw();

    char mountData[0x38 - 0x20];
};

namespace InteractionUtils
{
    const BGSKeyword* GetPassengerSeatKeyword() throw();
}

class Actor : public TESObjectREFR
{
public:
    void CreateAndAssignInteraction(Actor& arMount, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteractionOut);
};

// src: PC_PDB_2019 0x140e0fbb0
void Actor::CreateAndAssignInteraction(Actor& arMount, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteractionOut)
{
    ScopedMemoryContext scope(0x65);
    arspInteractionOut.reset();
    const BGSKeyword* pPassengerKeyword = InteractionUtils::GetPassengerSeatKeyword();
    if (arMount.HasKeyword(pPassengerKeyword, 0)) {
        void* pMemory = MemoryManagerAllocate(sizeof(PassengerInteraction));
        PassengerInteraction* pPassenger = pMemory ? PassengerInteraction_ctor(pMemory, this, &arMount) : 0;
        BGSKeyword* pSeat = PassengerInteraction::DetermineSeatKeyword(*this, arMount);
        if (!pSeat)
            pSeat = PassengerInteraction::GetFirstUnoccupiedSeatKeyword(arMount);
        pPassenger->pSeatKeyword = pSeat;
        arspInteractionOut = pPassenger;
    } else {
        arspInteractionOut = new MountInteraction(*this, arMount);
    }
    RefrInteraction::Assign(arspInteractionOut);
}
}   // namespace ns_Actor_CreateAndAssignInteraction

// @f4 0x140e0fe20  game/ai/Actor_Interaction.cpp:537
namespace ns_Actor_IsPassengerOnMount {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetInteraction)
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& aspInteraction) const;
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    bool IsPassengerOnMount() const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


// An object queued for syncing.  src: PC_PDB_2019 SyncQueueObj (vtable, BSIntrusiveRefCounted at 8)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj();
    virtual int QueuedSync() = 0;
};

// An interaction between an actor and a reference.  src: PC_PDB_2019 RefrInteraction
class RefrInteraction : public SyncQueueObj {
public:
    // How an actor interacts with a reference.  src: PC_PDB_2019 RefrInteraction::INTERACT_METHOD;
    // 1 is what PassengerInteraction::QInteractMethod returns (the other names are not known).
    enum INTERACT_METHOD {
        INTERACT_METHOD_PASSENGER = 1
    };

    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual INTERACT_METHOD QInteractMethod() const = 0;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};

// Releases an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
            delete pOld;
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// True when this actor rides as the passenger of its interaction.
// src: PC_PDB_2019 0x140e0fe20
bool Actor::IsPassengerOnMount() const
{
    bool bResult = false;
    BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
    if (GetInteraction(spinteraction)) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(spinteraction->hActor);
        bResult = spactor == this && spinteraction->QInteractMethod() == RefrInteraction::INTERACT_METHOD_PASSENGER;
    }
    return bResult;
}
}   // namespace ns_Actor_IsPassengerOnMount

// @f4 0x140e103f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_7d285814 {
// src: PC_PDB_2019 0x140e103f0
// BSTArray<BSTSmartPointer<RefrInteraction, BSTArrayHeapAllocator>::ForEach<lambda> (Game/AI/Actor_Interaction.cpp):
// walks the interactions of a reference and hands every passenger interaction to the caller's inner check; its result
// decides whether the walk goes on. The lambda's own name cannot be spelled in source, so its closure is a struct
// of that name.


// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, template <class> class RefCount>
class BSTSmartPointer;

// src: PC_PDB_2019 (SyncQueueObj: the queued object of the interaction sync queue; intrusive count at +0x08)
class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        kError = -1   // the status the base class answers by default; the enumerator names are not known
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync();

protected:
    template <class T, template <class> class RefCount>
    friend class BSTSmartPointer;

    volatile long uiRefCount;          // 0x08
};

// src: PC_PDB_2019 (RefrInteraction, reduced: the interaction of one reference, keyed by INTERACT_METHOD)
class RefrInteraction : public SyncQueueObj
{
public:
    enum INTERACT_METHOD
    {
        kPassenger = 1
    };

    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;   // +0x10
    virtual INTERACT_METHOD GetInteractMethod() const;                                               // +0x18
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the reference policy of the smart pointer below; only its
// name is needed, as the template argument of the array's element type)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// The caller's inner check (a lambda of the caller, kept out of line): decides for one interaction whether the
// walk goes on.
struct PassengerCheckFunctor;

BSContainer::ForEachResult Actor_Interaction_lambda_1947092a_operator_call(PassengerCheckFunctor* apCheck, RefrInteraction* apInteraction);

// The functor of this ForEach: captures the caller's inner check by reference and runs it on every passenger interaction.
struct lambda_7d2858143696d6319ecb06ce2ba626af
{
    __forceinline BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spInteraction) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (spInteraction) {
            if (spInteraction->GetInteractMethod() == RefrInteraction::kPassenger)
                result = Actor_Interaction_lambda_1947092a_operator_call(pCheck, spInteraction.pObject);
        }
        return result;
    }

    PassengerCheckFunctor* pCheck;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    // Q14: the walk takes its iterator by value, which keeps it in its stack slot (reloaded after every call) as the game has it
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, const F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPointer;
typedef BSTArray<InteractionPointer, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 0x140e103f0
template <>
template <>
BSContainer::ForEachResult InteractionArray::ForEach<lambda_7d2858143696d6319ecb06ce2ba626af>(
    const lambda_7d2858143696d6319ecb06ce2ba626af& functor) const
{
    return ForEachIn(begin(), functor);
}
}   // namespace ns_BSTArray_ForEach_lambda_7d285814
