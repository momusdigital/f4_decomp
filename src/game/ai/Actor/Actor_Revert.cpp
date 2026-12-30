#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "shared/BGSEquipIndex.h"

class TESObjectREFR;

// src: PDB 1.10.155 (the handle of a reference declares its own constructors and copy assignment, so it is
// returned and passed by value through an address)
template <> class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& aRhs) { iBits = aRhs.iBits; }
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }
};

#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "BSNonReentrantSpinLock.h"
#include "BSReadWriteLock.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSSimpleList.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "OBJ_REFR.h"
#include <intrin.h>

class Actor;
class BSFixedString;
class BSAnimationGraphManager;
class BGSEquipSlot;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class RagDollData;
class TESObjectWEAP;
class TESFaction;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <class T0> class BSScrapArray;

// src: PDB 1.10.155 (bases, virtual slots, the members at their offsets); slots 4 and 5 named from Actor's overrides
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
private:
    virtual void ModifyInitialAnimationStateImpl(bool __formal);
public:
    virtual bool HasAnimationGraphManagerImpl() const;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager);
private:
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& __formal);
public:
    virtual void DestroyAnimationGraphManagerImpl();
private:
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& __formal) const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >& __formal);
    virtual void DoFailedToLoadGraph() const;
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& __formal);
    virtual bool ShouldUpdateAnimation() const;
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual unsigned int GetGraphVariableCacheSize() const;
public:
    bool RevertAnimationGraphManager(bool abPreserveVariables);
};

// src: PDB 1.10.155 (the load buffer of one form: the game buffer, then the form's load data with its change flags)
class BGSLoadGameBuffer
{
public:
    uint64_t unk00;
    uint64_t Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t unk18;
    uint64_t unk20;
};

class BGSLoadFormData
{
public:
    unsigned int iFormID;
    TESForm* pForm;
    uint64_t unk10;
    unsigned int iChangeFlags;
    unsigned int iLoadedChangeFlags;
    unsigned short ucLoadFlags;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (the actor base form's components up to its actor value owner, at their offsets)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESActorBaseData : public BaseFormComponent
{
public:
    unsigned int iActorBaseFlags;
    unsigned int unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk58;
    uint64_t unk60;
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t pContainerObjectsA;
    uint64_t unk10;
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t pSpellData;
};

class TESAIForm : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t strFullName_StringData_pData;
};

// Q14: the health read is an inline member of the actor value owner part, so the call adjusts the
// pointer to that part before the singleton lookup; the shared ActorValueOwner has no such member
class ActorValueOwnerHealth : public ActorValueOwner
{
public:
    float GetHealth() const
    {
        const ActorValueInfo* phealth = ActorValue::QInstance().pHEALTH;
        return GetActorValue(*phealth);
    }
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList, public TESAIForm, public TESFullName, public ActorValueOwnerHealth
{
};


namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_RESULT_STOP = 0,
        FOR_EACH_RESULT_CONTINUE = 1
    };
}

enum RESET_3D_FLAGS
{
    RESET_3D_FLAG_SKIN = 0x20,
    RESET_3D_FLAG_HEAD = 0x100,
    RESET_3D_FLAG_WEAPON = 0x400,
    RESET_3D_FLAGS_POWER_ARMOR = 0x520
};

// src: PDB 1.10.155 (the members at their offsets, Revert)
struct Modifiers
{
    void Revert();

    float fModifiers[3];
};

class bhkCharacterController;
class TBO_InstanceData;
class BipedAnim;
class MovementControllerNPC;
class BSAnimationGraphManager;
class CombatController;
class ExtraDataList;
class BSExtraData;
class EquippedItemArray;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_RESTRAINED = 6
};

// src: PDB layout of ActorState (size 0x10); slots 35 to 37 named from Actor's overrides
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual bool SetInIronSightsImpl(bool abSighted);
    virtual void SetReloadingImpl(bool __formal);
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }
    // Q14: the head-tracking flag and the life state written through their own inline setters
    void SetHeadTracking(bool abHeadTracking) { bHeadTracking = abHeadTracking; }
    void SetLifeStateValue(ACTOR_LIFE_STATE aeState) { nLifeState = aeState; }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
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

// src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
class BGSWorldLocation
{
public:
    BGSWorldLocation(const BGSWorldLocation& aLocation) : Point(aLocation.Point), pSpace(aLocation.pSpace) {}

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155 (Clear, DestructItems of the scrap-allocated array; its destructor frees the buffer)
template <class TElement, class TAllocator> class BSTArray;

template <class TElement> class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = QBuffer() + auiStartIndex;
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

    TElement& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
};

template <class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (the heap-allocated array: begin and end)
template <class TElement> class BSTArray<TElement, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(TElement* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        TElement* operator->() const { return pCurrent; }

        TElement* pCurrent;
    };
    iterator begin() { TElement* p = 0; if (size) p = static_cast<TElement*>(QBuffer()); return iterator(p); }
    iterator end() { TElement* p = 0; if (size) p = static_cast<TElement*>(QBuffer()) + size; return iterator(p); }
};

// src: PDB 1.10.155 (the small-array allocator core: the allocation size with the local-buffer flag in its top bit,
// then the heap pointer, whose bytes are the local buffer when the flag is set; Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? &pHeapBuffer : pHeapBuffer; }

    unsigned int uiAllocSize;
    void* pHeapBuffer;
};

// src: PDB 1.10.155 (the small array of one local element: Clear)
template <class TElement, int COUNT> class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase
{
public:
    void Clear()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the members at their offsets, Revert)
template <class T0, class T1> struct BSTTuple
{
    T0 first;
    T1 second;
};

class ActorValueStorage
{
public:
    void Revert();

    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> ModifiersA;
    BSReadWriteLock AVLock;
};

enum COMBAT_WEAPON_TYPE;
enum WEAPON_TYPE;
enum DEFAULT_OBJECT;
struct LOADED_REF_DATA;
class BGSInventoryList;
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, T2, T3) are ours; bytes no
// member names are gaps named by their offset)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSNavmeshInfo;
class BSPathingLocation;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatNavmeshSearch;
class CombatObject;
class CombatObjectBase;
class CombatObjectSaveLoadManager;
class CombatPathController;
class CombatSuppressiveFireBehavior;
class HandleManager;
template <class T0> class CombatFlagsT;
template <class T0, class T1> class BSTArray;

#include "NiPointer.h"
// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the class template, the constructors, the destructor, the assignment, the dereference, the
// member at its offset, the size, 0x8)
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) : pPtr(aRhs.pPtr) { T1<T0>::Acquire(aRhs.pPtr); }
    BSTSmartPointer(T0* apRhs) : pPtr(apRhs) { T1<T0>::Acquire(apRhs); }
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs)
    {
        T0* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            T1<T0>::Acquire(aRhs.pPtr);
            pPtr = aRhs.pPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer<T0, T1>& operator=(T0* apPtr)
    {
        T0* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            T1<T0>::Acquire(apPtr);
            pPtr = apPtr;
            T1<T0>::Release(pOldPtr);
        }
        return *this;
    }

    T0* operator->() const { return pPtr; }
    operator T0*() const { return pPtr; }

    T0* pPtr;
};
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class AIProcess;
class ActiveEffectList;
class Actor;
struct ActorCPMEvent;
class ActorCause;
class ActorMagicCaster;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorMover;
class ActorValueInfo;
class AlchemyItem;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BSFixedString;
struct BSMovementDataChangedEvent;
class BSPathingLocation;
class BSPathingRequest;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class CombatGroup;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class HandleManager;
class IMovementParameters;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MovementControllerNPC;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessageUpdateRequestImmediate;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class PerkEntryVisitor;
class Perks;
class Projectile;
enum RESET_3D_FLAGS;
enum SIT_SLEEP_STATE;
class SpellItem;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFaction;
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
namespace MagicSystem
{
    enum CannotCastReason;
    enum CastingSource;
}
namespace Movement
{
    struct MaxSpeeds;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template <class T0> class BGSObjectInstanceT;
template <class T0, class T1> class BSPointerHandle;
template <class T0, class T1> class BSPointerHandleManagerInterface;
template <class T0> class BSPointerHandleSmartPointer;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0> class BSTEventSource;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

    BGSWorldLocation GetWorldLocation() const;

    virtual ~TESObjectREFR();
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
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
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
private:
    friend class Actor;
    static TESObjectREFR* pPlayerRefr;
public:

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool GetEditorDead() const;
    void RestoreRagDollData(RagDollData* apRagDollData);
    void RemoveAmmo(BGSEquipIndex aEquipIndex);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned int, Actor> (the parameter names are ours), the constructors, members at their offsets, the size, 0x4)
template <class T0, class T1>
class NiTFlags
{
public:
    NiTFlags();
    NiTFlags(const T0&);
    void SetBit(bool abVal, T0 auMask)
    {
        if (abVal)
            Flags |= auMask;
        else
            Flags &= ~auMask;
    }

    NiTFlags& operator=(T0 auVal) { Flags = auVal; return *this; }
    T0 Flags;
};


class BGSListForm;
class CachedValues;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectstoAcquire;
class ActorKnowledge;
enum FIGHT_REACTION { FIGHT_REACTION_NEUTRAL, FIGHT_REACTION_ENEMY, FIGHT_REACTION_ALLY, FIGHT_REACTION_FRIEND, FIGHT_REACTION_COUNT };

// src: PDB 1.10.155 (the members at their offsets, the size, 0xe8; GetCommandingActor, GetEndAlarm and
// CreateActorKnowledge with their parameters); a private copy because the shared header declares no methods
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

class AIProcess
{
public:
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void OpenEyes(Actor* apActor);   // CloseEyes
    BSSpinLock* GetEquippedItemArrayLock();   // the equipped item array's lock
    EquippedItemArray* GetEquippedItemArray();   // GetEquippedItemArray
    template <class T> BSContainer::ForEachResult ForEachEquippedItem(unsigned char acFormType, const T& arFunctor) const;
    bhkCharacterController* GetCharController();
    void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
    void ClearMountDismountTimer();
    void ResetFaceData(Actor& arActor, float afBlend);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

// src: PDB 1.10.155 (bases, the destructor, the constructors, virtual slots 198 to 306 (overload groups in descending slot order), the overrides declared, parameter names, members at their offsets, static members, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);
    Actor(bool abAddToProcessList);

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
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList* GetActiveEffectList();
protected:
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterStateChangeEvent& arEventC, BSTEventSource<bhkCharacterStateChangeEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const bhkNonSupportContactEvent& arEventC, BSTEventSource<bhkNonSupportContactEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent& arEventC, BSTEventSource<bhkCharacterMoveFinishEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent& arEventC, BSTEventSource<BSTransformDeltaEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSSubGraphActivationUpdate& arEventC, BSTEventSource<BSSubGraphActivationUpdate>*);
    virtual BSEventNotifyControl ProcessEvent(const BSMovementDataChangedEvent&, BSTEventSource<BSMovementDataChangedEvent>*);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
protected:
    virtual bool SetInIronSightsImpl(bool abSighted);
public:
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arRetLocation) const;
    virtual void DoGetLocation(NiPoint3& arRetLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arRetAngles) const;
    virtual void DoGetMovementRotation(NiPoint3& arRetMovementRotation) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;
    virtual float DoGetMovementHeight() const;
public:
    virtual float DoGetMovementPitch() const;
    virtual void DoGetLookingLocation(NiPoint3& arLocation) const;
protected:
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& aspParameters) const;
public:
    virtual const IMovementParameters& DoGetDefaultMovementParameters() const;
protected:
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
public:
    virtual int DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;
    virtual unsigned int DoGetCollisionFilter() const;
protected:
    virtual bool DoCanRotate() const;
public:
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) const;
protected:
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;
public:
    virtual bool DoGetFaceTargetAllowRoll() const;
protected:
    virtual bool DoShouldDecelerateToStop(const float afCurrentSpeedC, float& arfNonDecelerateStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arMaxAngles) const;
public:
    virtual bool DoIsHovering() const;
    virtual void DoPostAnimationChannelUpdate();


    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    void DropDogItems();
    void InterruptCast(bool abRefund);
    void DispelPermanentMagic(bool, bool, bool, bool, bool);
    void ClearMagicCasters();
    void RemoveFarSkinObject();
    void ClearDismemberedLimbs();
    void SetProcessMe(bool, bool);
    void ClearDeathState();
    void ForceUpdateCachedMovementType();
    void CalculateMount();
    TESFaction* GetCrimeTrackingFaction() const;
    void SetCommandState(bool, bool);
protected:
    void RemoveTorch(BGSEquipIndex aEquipIndex);
    void DeleteCastPowers();
    void DeletePerks();
public:
    TESActorBase* GetActorBase() const { return static_cast<TESActorBase*>(data.pObjectReference); }
    // Q14: the process level read through an inline accessor that answers NONE without a process
    PROCESS_TYPE GetProcessLevel() const { return pCurrentProcess ? static_cast<PROCESS_TYPE>(pCurrentProcess->ucProcessLevel) : PROCESS_TYPE_NONE; }

    static bool bAllPointsVisible;
    static const unsigned int uiTypeID;

    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    AITimeStamp fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    float fLastUpdate;
    unsigned int iLastSeenTime;
    float fArmorRating;
    float fArmorBaseFactorSum;
    unsigned int nVisFlags : 4;
    bool bRaceSwitchPending : 1;
    char cSoundCallBackSet;
    bool bTrespassing;
};


// the null handle (BSUntypedPointerHandle<21,5>::hNull)
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (the reference count at the start, the destructor, Revert; allocated through the memory manager)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    void Revert();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PDB 1.10.155 (a reference-counted object with a virtual destructor)
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
};

class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (the destructor; allocated through the memory manager)
class CombatController
{
public:
    ~CombatController();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PDB 1.10.155 (an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESBoundObject
{
};

class EquippedItemData;

// src: PDB 1.10.155 (one equipped item: the object instance, the slot, the equip index, the item data)
struct EquippedItem
{
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    BSTSmartPointer<EquippedItemData, BSTSmartPointerIntrusiveRefCount> spData;
};

class EquippedItemArray : public BSTArray<EquippedItem, BSTArrayHeapAllocator>
{
};

// src: PDB 1.10.155 (the base extra list and the lock of an extra data list)
class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aeType);

    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);
bool RemoveDismemberedLimbsExtraData(ExtraDataList* apList);
bool RemoveBadPositionExtraData(ExtraDataList* apList);

// src: PDB 1.10.155 (the functor that reverts the selected spell of each casting source)
class RevertSelectedSpellFunctor
{
public:
    RevertSelectedSpellFunctor(Actor* apActor) : pActor(apActor), bReverted(false) {}
    virtual ~RevertSelectedSpellFunctor() {}
    virtual bool operator()(unsigned int aeSource);

    Actor* pActor;
    bool bReverted;
};

// the functor the game passes to the equipped item walk (its lambda type is named by the shared map)
struct Unknown_Lambda
{
    Unknown_Lambda(Actor*& arpActor) : rpActor(arpActor) {}

    Actor*& rpActor;
};

class AnimationFileManagerSingleton
{
public:
    void CancelAllLoadingIdlesForGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager);
};
extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace TESHavokUtilities
{
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D);
}

class BGSZoneTargetListener
{
public:
    void RemoveTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
};

class TESTrapListener : public BGSZoneTargetListener
{
public:
    static TESTrapListener* GetListener(TESObjectREFR* apRef);
};

class BGSDefaultObjectManager
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESFaction* pPlayerFaction;
};

class bhkCharacterController
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    unsigned int uiFlags;
};

enum
{
    FORM_TYPE_LIGH = 0x22,
    FORM_TYPE_WEAP = 0x2b
};

// Q14: a flag bit read through an inline bit-number helper
template <class T> inline bool TestBit(T aFlags, unsigned int auiBit)
{
    return ((aFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 0x140da19f0
void Actor::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    bool bremovedDismemberedLimbs = false;
    if (Get3D() && GetDismemberedLimbsExtraData(spExtraList))
    {
        RemoveDismemberedLimbsExtraData(spExtraList);
        bremovedDismemberedLimbs = true;
    }

    DropDogItems();
    InterruptCast(false);
    DispelPermanentMagic(true, true, true, true, false);

    RevertSelectedSpellFunctor setSelectedSpellnullptr(this);
    bool bcontinue = true;
    for (int i = 0; i < 4 && bcontinue; ++i)
        bcontinue = setSelectedSpellnullptr(i);

    delete pCombatController;
    pCombatController = 0;
    ClearMagicCasters();

    {
        ExtraDataList* pextraList = spExtraList;
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(pextraList->ExtraRWLock);
        pextraList->ExtraData.RemoveExtra(0x98);
    }
    RemoveFarSkinObject();

    if (pCurrentProcess)
    {
        pCurrentProcess->OpenEyes(this);
        Actor* pactor = this;
        pCurrentProcess->ForEachEquippedItem(FORM_TYPE_WEAP, Unknown_Lambda(pactor));

        if ((apLoadGameBuffer->iChangeFlags & 0x8000020) || (apLoadGameBuffer->iLoadedChangeFlags & 0x8000020))
        {
            AIProcess* pprocess = pCurrentProcess;
            BSAutoLock<BSSpinLock> locker(pprocess->GetEquippedItemArrayLock());
            EquippedItemArray* pitems = pprocess->GetEquippedItemArray();
            if (pitems)
            {
                for (EquippedItemArray::iterator pitem = pitems->begin(), pend = pitems->end(); pitem != pend; ++pitem)
                {
                    TESForm* pobject = pitem->Item.pObject;
                    const ENUM_FORM_ID eformType = static_cast<ENUM_FORM_ID>(pobject->cFormType);
                    switch (eformType)
                    {
                    case FORM_TYPE_LIGH:
                        RemoveTorch(pitem->EquipIndex);
                        break;
                    case FORM_TYPE_WEAP:
                        RemoveWeapon(BGSObjectInstanceT<TESObjectWEAP>(static_cast<TESObjectWEAP*>(pobject), pitem->Item.spInstanceData), pitem->EquipIndex, true);
                        RemoveAmmo(pitem->EquipIndex);
                        break;
                    }
                }
            }
        }

        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManagerImpl(spmanager))
            BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton->CancelAllLoadingIdlesForGraphManager(spmanager);
        if (GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH && PowerArmor::QActorInPowerArmor(*this))
            pCurrentProcess->Set3DUpdateFlag(RESET_3D_FLAGS_POWER_ARMOR);
    }

    if (TestBit(apLoadGameBuffer->iLoadedChangeFlags, 17) && !TestBit(apLoadGameBuffer->iChangeFlags, 17))
        ClearDismemberedLimbs();

    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spbiped(GetBiped());
    if (spbiped)
        spbiped->Revert();

    TESObjectREFR::Revert(apLoadGameBuffer);
    if (pCurrentProcess)
        pCurrentProcess->Revert(apLoadGameBuffer);
    if (pCurrentProcess)
    {
        bhkCharacterController* pcharController = pCurrentProcess->GetCharController();
        if (pcharController)
            pcharController->uiFlags &= ~0x800;
    }

    m_uFlags = 0;
    uiFlags = 0;
    uiMoreFlags = 0;
    SetProcessMe(true, false);
    m_uFlags.SetBit(true, 0x10602180);
    SetSpeakingDone(true);
    m_uFlags.SetBit(true, 0x20000000);
    uiFlags &= ~0xa;
    if (GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH && GetProcessLevel() >= PROCESS_TYPE_HIGH)
        pCurrentProcess->ClearMountDismountTimer();
    uiFlags &= ~1;
    uiFlags |= 0x104;
    cSoundCallBackSet = -1;
    fUpdateTargetTimer = 0.0f;
    fVoiceTimer = -1.0f;
    fLastUpdate = 0.0f;
    fCheckMyDeadBodyTimer = 0.0f;
    iActionValue = 0;
    fTimeronAction = 0.0f;
    pSpeakingAnimArchType = 0;
    hMyKiller = BSUntypedPointerHandle_21_5_hNull;
    hDialogueItemTarget = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
    bRaceSwitchPending = false;
    uiMoreFlags &= ~0x40;
    iThiefCrimeStamp = 0;
    pSelectedPower = 0;
    pExclusiveBranch = 0;

    bool bclearedDeathState = false;
    if (TestBit(apLoadGameBuffer->iLoadedChangeFlags, 10) && GetLifeState() != ACTOR_LIFE_STATE_ALIVE)
    {
        ClearDeathState();
        bclearedDeathState = true;
    }
    if (bremovedDismemberedLimbs)
        Set3D(0, true);

    eCriticalStage = ACS_NONE;
    ActorState::Revert(apLoadGameBuffer);
    SetHeadTracking(true);
    TESActorBase* pactorBase = GetActorBase();
    if (pactorBase->GetHealth() > 0.0f && !GetEditorDead())
        m_uFlags.Flags &= ~0x800;
    else
        SetLifeStateValue(ACTOR_LIFE_STATE_DEAD);

    if (Get3D() && TESHavokUtilities::Should3DRagDoll(this, Get3D()))
        RestoreRagDollData(0);

    HealthModifiers.Revert();
    ActionPointsModifiers.Revert();
    StaminaModifiers.Revert();
    RadsModifiers.Revert();
    AVStorage.Revert();
    fEquippedWeight = -1.0f;
    AddedSpellsA.Clear();

    if (spMovementController)
    {
        spMovementController = 0;
        CreateMovementController();
    }
    ForceUpdateCachedMovementType();
    DeleteCastPowers();
    RemoveBadPositionExtraData(spExtraList);
    if (pCurrentProcess)
        pCurrentProcess->ResetFaceData(*this, 0.0f);
    ucFlags &= ~2;

    TESFaction* pcrimeFaction = GetCrimeTrackingFaction();
    TESFaction* pplayerFaction = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pPlayerFaction;
    if (pplayerFaction && IsInFaction(pplayerFaction) && pcrimeFaction)
        m_uFlags.Flags |= 0x40000000;

    CalculateMount();
    if (TestBit(GetActorBase()->iActorBaseFlags, 6))
        uiFlags |= 0x4000000;

    TESTrapListener* plistener = TESTrapListener::GetListener(this);
    if (plistener)
        plistener->RemoveTarget(GetHandle());

    DeletePerks();
    uiMoreFlags &= ~2;
    SetCommandState(false, false);
    fVoiceTimer = 0.0f;
    iLastSeenTime = 0;

    if (TestBit(apLoadGameBuffer->ucLoadFlags, 2) && bclearedDeathState && ShouldPerformRevert())
        RevertAnimationGraphManager(true);
}
