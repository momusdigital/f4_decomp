#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"

// src: PDB 1.10.155 0x1409d0c00 (the target)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, template and parameter names, the captured
// variables' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class ActorCause;
class BGSAnimationSequencer;
class BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BSAnimationUpdateData;
class BSFaceGenNiNode;
class BipedAnim;
class DialogueResponse;
class Explosion;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
class TESActorBase;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class hkVector4f;
class hknpBodyId;
class HitData;
class ActorValueInfo;
class HandleManager;
template <int iSize> class BSStaticStringT;
template <class T, unsigned int uiCount> class BSTSmallArray;
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
namespace MagicSystem
{
    enum CastingSource {};
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (enumeration STAGGER_MAGNITUDE)
enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0,
    STAGGER_SMALL = 1,
    STAGGER_MEDIUM = 2,
    STAGGER_LARGE = 3,
    STAGGER_EXTRA_LARGE = 4,
    STAGGER_MAGNITUDE_COUNT = 5,
    STAGGER_MAGNITUDE_MIN = 0,
    STAGGER_MAGNITUDE_MAX = 4
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerator the function uses)
enum DEFAULT_OBJECT
{
    DO_ACTION_LIMB_CRITICAL = 0x97
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Release and its parameter), with the body of the game's own copy 0x1400124b0
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the destructor and the dereference); the destructor with the body of the game's own copy
// 0x140010c50
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (base)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectARMO: the first base; struct TESObjectARMO::InstanceData: the base)
class TESObjectARMO : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
    };
};

// src: PDB 1.10.155 (base)
class BGSKeyword : public TESForm
{
};

// src: PDB 1.10.155 (base)
class BGSAction : public BGSKeyword
{
};

// src: PDB 1.10.155 (class; GetFormHealth)
class TESHealthForm
{
public:
    // src: PC_PDB_2019 0x14015acb0
    static unsigned int GetFormHealth(const TESForm* apForm, const TBO_InstanceData* apData);
};

// src: PDB 1.10.155 (class; GetInstanceData, GetHealth and IsBroken)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 0x14008a430
    TBO_InstanceData* GetInstanceData() const;
    // src: PC_PDB_2019 0x14008b2b0
    float GetHealth(const TESBoundObject* apObj) const;
    // src: PC_PDB_2019 0x14008b240
    bool IsBroken() const;
};

// src: PDB 1.10.155 (class, the nested class Stack: its virtual destructor, base, members, flag enumeration, QExtra and
// IsEquipped; the nested functor classes: their virtual slots, bases, members and constructors); the bodies of QExtra,
// IsEquipped and the constructors as the game's own copies 0x1401a52e0, 0x1401aa5b0, 0x1401a4bb0, 0x1401a4c50 and
// 0x1409dc240 have them
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

        BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;                // 18
        unsigned int uiCount;                                                                    // 20
        unsigned short usFlags;                                                                  // 24
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const BGSInventoryItem::Stack&) = 0;
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}

        virtual bool CompareData(const BGSInventoryItem::Stack&);

        unsigned int uiTargetIndex;  // 08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}

        virtual void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack) = 0;

        bool bShouldSplitStacks;             // 08
        bool bTransferEquippedToSplitStack;  // 09
    };

    class SetHealthFunctor : public StackDataWriteFunctor
    {
    public:
        SetHealthFunctor(float afHealth) : fHealth(afHealth) { bTransferEquippedToSplitStack = true; }

        virtual void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack);

        float fHealth;  // 10
    };
};

// src: PDB 1.10.155 (members, the constructor from an object and its instance data; the destructor is the compiler's)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (the class template, its base and the constructor from an object and its instance data); the body as
// the game's own copy of the armor instance 0x1401c7230 has it
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PDB 1.10.155 (struct PART_DATA: the members the function reads)
struct PART_DATA
{
    uint8_t unknown00[0x80];
    ActorValueInfo* pActorValue;  // 80
    uint8_t unknown88[0xc];
    unsigned char cFlags;         // 94
    uint8_t unknown95[0x13];
};

// src: PDB 1.10.155 (class BGSBodyPart: the member Data, QActorValue and IsOnCripplePart; the size, 0x150); the bodies as
// the game's own copies have them
class BGSBodyPart
{
public:
    bool IsOnCripplePart() const { return (Data.cFlags & 0x20) ? true : false; }  // the part's on-cripple flag, bit 5
    const ActorValueInfo* QActorValue() const { return Data.pActorValue; }

    uint8_t unknown000[0x80];
    PART_DATA Data;  // 80
    uint8_t unknown128[0x28];
};

// src: PDB 1.10.155 (the class template, its member QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    // src: PC_PDB_2019 0x14006b2a0
    static T& QInstance();
};

// src: PDB 1.10.155 (bases, the member, QDefaultObject and GetDefaultObject); the bodies as the game's own copies
// 0x14006b1d0 and 0x14006acd0 have them
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }
    static TESForm* GetDefaultObject(DEFAULT_OBJECT aeObject) { return QInstance().QDefaultObject(aeObject); }

    TESForm* pObjectArray[394];       // 20
    bool pObjectInitArray[394];       // c70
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

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer, Acquire and Release); the bodies as the game's own copies of the
// reference instance (0x14001ee60, 0x14000a2c0, 0x14000a3b0, 0x14000a860, 0x14000b0e0) have them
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

    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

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

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own copies
// of the 21 / 5 instance (0x14000aec0, 0x14000aff0, 0x14000afb0) have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template and its base)
template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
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

class TESObjectREFR;

// src: PDB 1.10.155 (the class template, GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (the shared map's 0x14000ac90): the handle's entry
// gives the object, kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter); the body as the game's own copy 0x14000a0b0
// has it
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, the virtual slots from Predestroy on, GetHandle and FindAndWriteStackDataForInventoryItem;
// the size, 0x110)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
    virtual BGSLocation * GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation *);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int *, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer * GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage * CheckForCurrentAliasPackage();
    virtual BGSScene * GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene *);
    virtual bool UpdateInDialogue(DialogueResponse *, bool);
    virtual BGSDialogueBranch * GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch *);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause *);
    virtual ActorCause * GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3 &);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > RemoveItem(TESObjectREFR::RemoveItemData &);
    virtual void AddWornOutfitImpl(BGSOutfit *, bool);
    virtual bool AddWornItem(TESBoundObject *, BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>, int, bool, BGSEquipIndex);
    virtual void DoTrap(TrapEntry *, TargetEntry *);
    virtual void DoTrap(TrapData &);
    virtual void SetEquipStateLocked(TESBoundObject *, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR *, const TESObjectREFR *, const TESBoundObject *, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance &, const BGSEquipSlot *);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject &, const BGSInventoryItem::Stack &, float, bool *);
    virtual void AddObjecttoContainer(TESBoundObject *, BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR *, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster * GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget * GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase * GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase *);
    virtual BSFaceGenNiNode * GetFaceNodeSkinned();
    virtual BSFaceGenNiNode * GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject *);
    virtual void InitHavok();
    virtual NiAVObject * Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject *, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY &) const;
    virtual NiAVObject * Get3D() const;
    virtual NiAVObject * Get3D(bool) const;
    virtual NiAVObject * GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject *, BSScrapArray<BSStaticStringT<260> > &) const;
    virtual TESModel * GetTESModel() const;
    virtual TESRace * GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform &) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString &) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData> &) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode &);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode &);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData &);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> & GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> & GetBiped(bool) const;
    virtual const BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> & GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount> &);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer *);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject *);
    virtual void MoveHavok(bool);
    virtual void GetLinearVelocity(NiPoint3 &) const;
    virtual void ApplyMovementDelta(float, const NiPoint3A &, const NiPoint3 &);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool);
    virtual NiAVObject * GetCurrent3D() const;
    virtual Explosion * IsExplosion();
    virtual const Explosion * IsExplosion() const;
    virtual Projectile * IsProjectile();
    virtual const Projectile * IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL &) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL * GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL *);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId, float, float);
    virtual bool ApplyCurrent(float, const hkVector4f &, const hkVector4f &);
    virtual BGSDecalGroup * GetDecalGroup() const;
    virtual void InitDefaultWornImpl(bool, bool);
    virtual bool HasKeywordHelper(const BGSKeyword *, const TBO_InstanceData *) const;

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    // src: PC_PDB_2019 0x1403fb430
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject,
                                               BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
                                               BGSInventoryItem::StackDataWriteFunctor& arWriteFunc,
                                               bool (*apfObjCompFn)(TESBoundObject*, TESBoundObject*),
                                               bool abAlwaysContinue);

    uint8_t unknown0b8[0x58];
};

// src: PDB 1.10.155 (base; CanMove, Stagger and OnCrippleLimb)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d89c60
    bool CanMove() const;
    // src: PC_PDB_2019 0x140da6a40
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHit);
    // src: PC_PDB_2019 0x140db9ce0
    void OnCrippleLimb(BGSBodyPart* apBodyPart);
};

// src: PDB 1.10.155 (class; UnequipObject)
class ActorEquipManager
{
public:
    // src: PC_PDB_2019 0x140e1c0b0
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber,
                       const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip,
                       bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404382a0
    void SendLimbCrippleEvent(const ActorValueInfo& arActorValue, bool abCrippled,
                              NiPointer<TESObjectREFR> ahCrippledActor, bool abSubsegment);
}

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundNameA);
}

// src: PC_PDB_2019 0x14372a870, 0x14372a858, 0x1438068c8
extern SettingT<GameSettingCollection> fPowerArmorPCArmorDamageMultiplier;
extern SettingT<GameSettingCollection> fPowerArmorNPCArmorDamageMultiplier;
extern SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent;

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155).
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// `anonymous namespace'::CompareObjects (src: PDB 1.10.155): the shared map has no name at this address.
bool CompareObjects(TESBoundObject* apObj1, TESBoundObject* apObj2);

namespace
{
    // src: PC_PDB_2019 0x1409d06a0
    float CalculateLimbArmorDamage(Actor& arHitActor, const HitData& arHitData, TESObjectARMO& arArmorObj,
                                   const TESObjectARMO::InstanceData& arArmorInstance);

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
    // because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of `anonymous namespace'::DamageExternalLimb's lambda: its
    // constructor, its captures in their order and its call operator)
    class lambda_f3bea1f7320754c139bffade9fbe4700
    {
    public:
        lambda_f3bea1f7320754c139bffade9fbe4700(Actor& _ArHitActor, const HitData& _ArHitData, TESObjectARMO*& _ParmorObj,
                                                unsigned int& _Uistackcount, BGSBodyPart& _ArExternalBodyPart)
            : arHitActor(_ArHitActor),
              arHitData(_ArHitData),
              parmorObj(_ParmorObj),
              uistackcount(_Uistackcount),
              arExternalBodyPart(_ArExternalBodyPart)
        {
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;

        Actor& arHitActor;
        const HitData& arHitData;
        TESObjectARMO*& parmorObj;
        unsigned int& uistackcount;
        BGSBodyPart& arExternalBodyPart;
    };
}

// src: PDB 1.10.155 0x1409d0c00 (the lambda's call operator)
BSContainer::ForEachResult lambda_f3bea1f7320754c139bffade9fbe4700::operator()(const BGSInventoryItem::Stack& arStack) const
{
    // Q14: the lambda's answer, kept for the bytes (the PDB lists no such local)
    BSContainer::ForEachResult eresult;
    if (arStack.IsEquipped())
    {
        float fdamage = CalculateLimbArmorDamage(
            arHitActor, arHitData, *parmorObj,
            *static_cast<const TESObjectARMO::InstanceData*>(arStack.QExtra().GetInstanceData()));
        fdamage *= (&arHitActor == TESObjectREFR_pPlayerRefr) ? fPowerArmorPCArmorDamageMultiplier.uValue.f
                                                   : fPowerArmorNPCArmorDamageMultiplier.uValue.f;

        const unsigned int uimaxHealth = TESHealthForm::GetFormHealth(parmorObj, arStack.QExtra().GetInstanceData());
        const float fcurrentHealth = arStack.QExtra().GetHealth(parmorObj);
        if (fcurrentHealth < fdamage)
            fdamage = fcurrentHealth;

        const float fnewHealth =
            static_cast<float>(static_cast<unsigned int>(fcurrentHealth - fdamage)) / static_cast<float>(uimaxHealth);

        BGSInventoryItem::CheckStackIDFunctor findStackFunctor(uistackcount);
        BGSInventoryItem::SetHealthFunctor setHealthFunctor(fnewHealth);
        arHitActor.FindAndWriteStackDataForInventoryItem(parmorObj, findStackFunctor, setHealthFunctor, CompareObjects, true);

        if (arStack.QExtra().IsBroken())
        {
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(&arHitActor, BGSObjectInstanceT<TESObjectARMO>(parmorObj, 0), 1, 0, uistackcount, false, true,
                                         false, false, 0);

            if (!arHitActor.IsDead(false))
            {
                if (arHitActor.CanMove())
                    arHitActor.Stagger(STAGGER_EXTRA_LARGE,
                                       static_cast<BGSAction*>(
                                           BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_LIMB_CRITICAL)),
                                       &arHitData);

                if (arExternalBodyPart.IsOnCripplePart())
                    arHitActor.OnCrippleLimb(&arExternalBodyPart);

                TESObjectREFR_Events::SendLimbCrippleEvent(
                    *arExternalBodyPart.QActorValue(), true,
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(
                        arHitActor.GetHandle()),
                    false);
            }

            if (&arHitActor == TESObjectREFR_pPlayerRefr)
                UIUtils::PlayMenuSound("UIPowerArmorPartStatusDestroyed");
        }
        else if (&arHitActor == TESObjectREFR_pPlayerRefr)
        {
            const float fcriticalHealth = fPowerArmorCriticalDamagePercent.uValue.f * 0.01f;
            if (fcurrentHealth / static_cast<float>(uimaxHealth) > fcriticalHealth && fnewHealth < fcriticalHealth)
                UIUtils::PlayMenuSound("UIPowerArmorPartStatusRed");
        }

        if (arExternalBodyPart.QActorValue())
            arHitActor.SetActorValue(*arExternalBodyPart.QActorValue(), fnewHealth * 100.0f);

        eresult = BSContainer::Stop;
    }
    else
    {
        eresult = BSContainer::Continue;
        ++uistackcount;
    }

    return eresult;
}
