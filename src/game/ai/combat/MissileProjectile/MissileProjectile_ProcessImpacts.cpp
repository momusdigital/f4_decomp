#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <new>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstanceT.h"

// src: PC_PDB_2019 0x140fc4110 (function name and the local hdesiredTarget)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class Actor;
class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class BGSExplosion;
class BGSMaterialType;
class BSMagicShaderParticles;
class ProjectileLaunchData;
class EffectSetting;
class MagicItem;
class NiLight;
class NiNode;
class QueuedFile;
class TESAmmo;
enum COL_LAYER
{
};
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
    };
}
class MagicCaster;
class MagicTarget;
class MissileProjectile;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class NiPoint3A;
class NiPoint4;
class NiTransform;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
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
class bhkNPCollisionObject;
class hkVector4f;
class hknpAllHitsCollector;
struct hknpBodyId;
class hknpShape;
class hknpSphereShape;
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
namespace CELLJobs
{
    struct AnimatedRefJobData;
}
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0> class BSTEventSource;
template <class T0, template <class> class TRefCountPolicy> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;
template <class T0> class hkRefPtr;

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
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
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvtC, BSTEventSource<BGSInventoryListEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEvtC, BSTEventSource<BSAnimationGraphEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent&, BSTEventSource<BSActiveGraphIfInactiveEvent>*);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    unsigned char unknown060[0xb0];
};

// src: PDB 1.10.155 (enumeration ImpactResult, the enumerators)
enum ImpactResult
{
    IR_NONE = 0,
    IR_DESTROY = 1,
    IR_BOUNCE = 2,
    IR_IMPALE = 3,
    IR_STICK = 4,
    IR_COUNT = 5
};


// src: PDB 1.10.155 (class, members, the size, 0x10)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (class, member, the size, 0x30)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class, members, the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the comparison and the dereference)
template <class T0>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T0* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    bool operator==(T0* apObject) const { return m_pObject == apObject; }
    T0* operator->() const { return m_pObject; }

    T0* m_pObject;
};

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

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T0>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T0& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T0* apItem) : pCurrent(apItem) {}

    const T0* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator)
template <class T0>
class BSTArrayIterator : public BSTArrayConstIterator<T0>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T0& operator*() const { return *const_cast<T0*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T0* apItem) : BSTArrayConstIterator<T0>(apItem) {}
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the destructor, begin, end, operator[], ForEach and Clear;
// the destructor, Clear, operator[] and the const ForEach are declared only)
template <class T0, class TArrayAllocator>
class BSTArray : protected TArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray();

    BSTArrayIterator<T0> begin() { return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer())); }
    BSTArrayIterator<T0> end() { return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T0> begin() const { return BSTArrayConstIterator<T0>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T0> end() const
    {
        return BSTArrayConstIterator<T0>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T0& operator[](unsigned int auiIndex);

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T0> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    void Clear(bool abFreeMemory);
};


// src: PDB 1.10.155 (struct, member, the size, 0x8)
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 ullData;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 198 to 233 (overload groups in descending slot order), parameter names, static members, the size, 0x270, gaps named by their offset)
class Projectile : public TESObjectREFR
{
public:
    struct ImpactCreation;

    // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x60)
    struct ImpactData
    {
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        ImpactResult eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        uint8_t unknown05c[4];
    };

    Projectile(const ProjectileLaunchData& arData);
    Projectile();

    virtual ~Projectile();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* ap3D);
    virtual void UpdateImpl(float) = 0;
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool TurnOff(Actor* apActionActor, bool abSilent);
    virtual bool IsPermanent();
    virtual float GetGravity() const;
    virtual void CleanUpPointersOnDisable();
    virtual bool RunTargetPick();
    virtual bool GetKillOnCollision() const;
    virtual bool ShouldBeLimited() const;
    virtual bool TargetsWholeBody() const;
    virtual bool GetAllowMovement() const;
    virtual unsigned int GetCollisionGroup() const;
    virtual hknpShape* GetCollisionShape();
    virtual void InitializeImpl();
    virtual void Relaunch();
protected:
    virtual unsigned int AddImpact(const Projectile::ImpactCreation& arCData);
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);
public:
    virtual void OnEnterTrigger();
    virtual void AddInitialVelocity();
    virtual void Handle3DLoaded();
    virtual bool ShouldUseDesiredTarget();

    void Kill();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDesiredTarget() const;
    bool IsFlagSet(unsigned __int64 aeFlag) const;
    void SetFlag(unsigned __int64 aeFlag, bool abValue);
    bool GetImpactProcessed() const;

    static const unsigned __int64 HITSCAN_MODE;
    static const unsigned __int64 NO_3D;
    static const unsigned __int64 NO_CHARCONTROLLER;
    static const unsigned __int64 NO_COLLISION;
    static const unsigned __int64 TRACER;
    static const unsigned __int64 FADING;
    static const unsigned __int64 REORIENT;
    static const unsigned __int64 POST_PROCESS;
    static const unsigned __int64 GRAPHICS_LOADED;
    static const unsigned __int64 TURNED_OFF;
    static const unsigned __int64 ACTIVE_IN_INVENTORY;
    static const unsigned __int64 INVENTORY_FREAKOUT;
    static const unsigned __int64 ALWAYS_HIT_TARGET;
    static const unsigned __int64 SPAWN_EXPLOSION_AT_IMPACT;
    static const unsigned __int64 NO_PLAYER_PROXIMITY;
    static const unsigned __int64 KILL_ON_EXPLOSION;
    static const unsigned __int64 PROJECTILE_INITIALIZED;
    static const unsigned __int64 FAKE_SHOT;
    static const unsigned __int64 ADDONS_PENDING;
    static const unsigned __int64 SHOOTER_IN_COMBAT;
    static const unsigned __int64 USE_NO_AMMO;
    static const unsigned __int64 AUTO_AIM;
    static const unsigned __int64 IMPACT_PROCESSED = 1ULL << 22;
    static const unsigned __int64 SUBCLASS_HANDLES_IMPACTS;
    static const unsigned __int64 CRITICAL_HIT;
    static const unsigned __int64 KILLED;
    static const unsigned __int64 TURN_OFF_SFX_IN_VATS;
    static const unsigned __int64 IS_BLOCK_CANDIDATE;
    static const unsigned __int64 DUAL_CAST;
    static const unsigned __int64 USE_ORIGIN;
    static const unsigned __int64 FORCE_EXPLODE;
    static const unsigned __int64 NEAR_TARGET = 1ULL << 31;
    static const unsigned __int64 FIRST_MOVE_COMPLETE;
    static const unsigned __int64 NO_DAMAGE_OUTSIDE_COMBAT;
    static const unsigned __int64 FORCED_MISS;
    static const unsigned __int64 IGNORE_NON_TARGET_ACTORS;
    static const unsigned __int64 RICOCHET;
    static const unsigned __int64 HIT_BY_PROJECTILE;
    static const unsigned __int64 PENETRATES = 1ULL << 38;
    static const unsigned __int64 RESET_IMPACTS;
    static const unsigned __int64 IMPACTED_WATER;
    static const unsigned __int64 IGNORE_NEAR_COLLISIONS;
    static const unsigned __int64 PROJECTILE_INIT_QUEUED;
    static const unsigned int MAX_PENETRATION_IMPACTS = 3;
    static hkRefPtr<hknpSphereShape> spPreCachedShape1S;
    static hkRefPtr<hknpSphereShape> spPreCachedShape2S;
    static hkRefPtr<hknpSphereShape> spPreCachedShape3S;
    static hkRefPtr<hknpSphereShape> spAtLargeCachedShapeS;
    static SettingT<INISettingCollection> fMostCommonRadius1S;
    static SettingT<INISettingCollection> fMostCommonRadius2S;
    static SettingT<INISettingCollection> fMostCommonRadius3S;

    BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator> ImpactsA;  // 110
    uint8_t unknown128[0x8];
    NiTransform kFollowOffset;                                       // 130
    NiPointer<bhkNPCollisionObject> spCollisionObject;               // 170
    NiPointer<TESObjectREFR> spDroppedRefr;                          // 178
    NiPoint3 MovementDirection;                                      // 180
    NiPoint3 Velocity;                                               // 18c
    NiPointer<NiLight> spLight;                                      // 198
    NiPointer<ActorCause> spActorCause;                              // 1a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 1ac
    BSSoundHandle hSndHandle;                                        // 1b0
    BSSoundHandle hSndCountdown;                                     // 1b8
    BGSExplosion* pExplosion;                                        // 1c0
    MagicItem* pSpell;                                               // 1c8
    MagicSystem::CastingSource eCastingSource;                       // 1d0
    uint8_t unknown1d4[0x4];
    EffectSetting* pAVEffect;                                        // 1d8
    NiPointer<QueuedFile> spProjectileDBFiles;                       // 1e0
    uint8_t unknown1e8[0x8];
    NiPointer<NiNode> spMuzzleFlashArt;                              // 1f0
    BSMagicShaderParticles* pParticles;                              // 1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;                          // 200
    uint8_t unknown204[0x4];
    NiPointer<NiAVObject> spTargetLimbObj;                           // 208
    NiAVObject* pClonePoolKey;                                       // 210
    float fPower;                                                    // 218
    float fSpeedMult;                                                // 21c
    float fRange;                                                    // 220
    float fAge;                                                      // 224
    float fDamage;                                                   // 228
    float fAlpha;                                                    // 22c
    float fExplosionTimer;                                           // 230
    float fBlinkTimer;                                               // 234
    uint8_t unknown238[0x10];
    TESAmmo* pAmmoSource;                                            // 248
    BGSEquipIndex EquipIndex;                                        // 250
    float fDistanceMoved;                                            // 254
    float fMovementDelta;                                            // 258
    float fScale;                                                    // 25c
    unsigned __int64 uiFlags;                                        // 260
    bool bArtRequested;                                              // 268
    bool bAnimationsLoaded;                                          // 269
    uint8_t unknown26a[0x6];
};

// src: PDB 1.10.155 (Projectile's GetDesiredTarget, IsFlagSet, SetFlag and GetImpactProcessed, defined inline: the game inlines them into the target)
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Projectile::GetDesiredTarget() const { return hDesiredTarget; }
inline bool Projectile::IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }
inline void Projectile::SetFlag(unsigned __int64 aeFlag, bool abValue)
{
    if (abValue)
        uiFlags |= aeFlag;
    else
        uiFlags &= ~aeFlag;
}
inline bool Projectile::GetImpactProcessed() const { return IsFlagSet(IMPACT_PROCESSED) ? true : false; }

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slot 234, the overrides declared, methods ProcessBounce, ProcessStick, parameter names, members at their offsets, the size, 0x2c0)
class MissileProjectile : public Projectile
{
public:
    MissileProjectile(const ProjectileLaunchData& arLaunchData);
    MissileProjectile();

    virtual ~MissileProjectile();
    virtual bool ShouldReorient() const;
protected:
    virtual bool ProcessImpacts();
    virtual void UpdateImpl(float afDelta);

    bool ProcessBounce();
    void ProcessStick();

public:
    NiMatrix3 DismemberedLimbRotation;
    NiPoint3 DismemberedLimbOffset;
    NiPointer<bhkNPCollisionObject> spModelCollision;
    ImpactResult eImpactResult;
    bool bWaitingToInitialize3D;
    bool bDeferProcessImpale;
    uint8_t unknown2be[0x2];
};

// src: PDB 1.10.155 (class, members spFirstProjectile and spLastProjectile at their offsets, SetFirstProjectile and
// SetLastProjectile with their parameter, the size, 0xd8; untouched ranges are gaps named by their offset)
class VATS
{
public:
    void SetFirstProjectile(const NiPointer<Projectile>& aspProjectile);
    void SetLastProjectile(const NiPointer<Projectile>& aspProjectile);

    uint8_t unknown000[0x58];
    NiPointer<Projectile> spFirstProjectile;  // 58
    NiPointer<Projectile> spLastProjectile;   // 60
    uint8_t unknown068[0x70];
};

// The VATS singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base's QInstancePtr for VATS (src: PDB 1.10.155).
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

// The invalid handle BSUntypedPointerHandle<21, 5>::hNull, read through its address: its bits (src: PDB 1.10.155).
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140fc4110
bool MissileProjectile::ProcessImpacts()
{
    BSContainer::ForEachResult eResult = ImpactsA.ForEach([](Projectile::ImpactData& arImpact) {
        return arImpact.bProcessed ? BSContainer::Continue : BSContainer::Stop;
    });

    Projectile::ProcessImpacts();
    if (!eResult)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hdesiredTarget = GetDesiredTarget();
        if (!IsFlagSet(NEAR_TARGET) && hdesiredTarget.iBits != BSUntypedPointerHandle_21_5_hNull)
        {
            ImpactsA.ForEach([&](const Projectile::ImpactData& arImpact) {
                BSContainer::ForEachResult eResult = (arImpact.hCollidee.iBits != hdesiredTarget.iBits) ? BSContainer::Continue : BSContainer::Stop;
                if (eResult == BSContainer::Stop) SetFlag(NEAR_TARGET, true);
                return eResult;
            });
        }

        if (!IsFlagSet(PENETRATES) || ImpactsA.size >= MAX_PENETRATION_IMPACTS)
        {
            switch (eImpactResult)
            {
            case IR_DESTROY:
                Kill();
                break;
            case IR_BOUNCE:
                ProcessBounce();
                break;
            case IR_IMPALE:
                bDeferProcessImpale = true;
                break;
            case IR_STICK:
                ProcessStick();
                break;
            }
        }

        if (eImpactResult == IR_IMPALE) return GetImpactProcessed();

        if (BSTSingletonSDMBase_pinstanceS_VATS->spFirstProjectile == this) BSTSingletonSDMBase_pinstanceS_VATS->SetFirstProjectile(NiPointer<Projectile>());
        if (BSTSingletonSDMBase_pinstanceS_VATS->spLastProjectile == this) BSTSingletonSDMBase_pinstanceS_VATS->SetLastProjectile(NiPointer<Projectile>());
    }

    return GetImpactProcessed();
}
