#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSFootstepSet.h"
#include "types/ActorCause.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140c7c490 (function name, parameter and the sptarget local)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, parameter and layout names of the
// stand-in types; template parameter names (T0, I0, ...) are ours; bytes no member names are gaps
// named by their offset; TESObjectREFR and Actor are private stand-ins (flag-only) because the kit
// headers carry no virtual list)

class BGSArtObject;
class BSFadeNode;
class BGSTextureSet;
class TESPackage;
class TrapEntry;
template <class T> class BSScrapArray;
template <int V0> class BSStaticStringT;
namespace MagicSystem { enum CastingSource; }
// src: PDB 1.10.155 (class BGSInventoryItem and its nested class Stack, declared only)
class BGSInventoryItem { public: class Stack; };
class BGSLoadGameBuffer;
class BipedAnim;
class BSTempEffect;
class ExtraDataList;
class HandleManager;
class ModelReferenceEffect;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class ReferenceEffectController;
class TESObjectCELL;
class TESObjectREFR;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSKeyword;
class BGSListForm;
struct BSModelDB;
class BSEventNotifyControl;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class BSMultiBoundNode;
class BSGeometry;
class BSLines;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSDynamicTriShape;
class BSTriShape;
class BGSLocation;
class BGSScene;
class CombatController;
class DialogueResponse;
class Explosion;
class MagicCaster;
class MagicTarget;
class MovementControllerNPC;
class Projectile;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESModel;
class TESObjectWEAP;
class TESTopicInfo;
class TESRace;
class TBO_InstanceData;
class TrapData;
class TargetEntry;
// src: PDB 1.10.155 (the nested struct BGSInventoryListEvent::Event, declared only)
struct BGSInventoryListEvent { struct Event; };
namespace ActorValueEvents { struct ActorValueChangedEvent; }
enum BIPED_OBJECT;
enum RESET_3D_FLAGS;
enum ITEM_REMOVE_REASON;
enum IO_TASK_PRIORITY;
class NiTransform;
class NiPoint3A;
struct BSAnimationUpdateData;

// src: PDB 1.10.155 (enumeration TEMP_EFFECT_TYPE)
enum TEMP_EFFECT_TYPE
{
    TEMP_EFFECT_TERRAIN = 0,
    TEMP_EFFECT_WEAPON_BLOOD = 1,
    TEMP_EFFECT_DECAL = 2,
    TEMP_EFFECT_GEOMETRY_DECAL = 3,
    TEMP_EFFECT_PARTICLE = 4,
    TEMP_EFFECT_DEBRIS = 5,
    TEMP_EFFECT_SPG = 6,
    TEMP_EFFECT_DEFAULT = 7,
    REFERENCE_EFFECT_DEFAULT = 8,
    REFERENCE_EFFECT_MODEL = 9,
    REFERENCE_EFFECT_SHADER = 10,
    MAGIC_SUMMON_EFFECT = 11,
    TEMP_EFFECT_TYPE_COUNT = 12
};

// src: PDB 1.10.155 (enumeration BIPED_OBJECT: the enumerators the code uses)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_EDITOR_COUNT = 0x20,
    BO_WEAPON_HAND = 0x20,
    BO_WEAPON_SWORD = 0x21,
    BO_WEAPON_DAGGER = 0x22,
    BO_WEAPON_AXE = 0x23,
    BO_WEAPON_MACE = 0x24,
    BO_WEAPON_TWO_HAND_MELEE = 0x25,
    BO_WEAPON_BOW = 0x26,
    BO_WEAPON_STAFF = 0x27,
    BO_QUIVER = 0x28,
    BO_WEAPON_GUN = 0x29,
    BO_WEAPON_GRENADE = 0x2a,
    BO_WEAPON_MINE = 0x2b,
    BIPED_OBJECT_COUNT = 0x2c
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the copy constructor with its parameter, the destructor,
// the dereference and the pointee member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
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

// src: PDB 1.10.155 (class template BSUntypedPointerHandle: its member, IsBitwiseNull, QIndex and QAge)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandleManager, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        uint8_t unknown004[0x4];
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template BSPointerHandle: its base, the copy constructor with its parameter,
// the other constructors; the copy constructor is the game's header inline)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle();
    BSPointerHandle(const BSPointerHandle& ahHandle) : Handle(ahHandle) {}
    BSPointerHandle(const Handle& ahHandle);
    BSPointerHandle(unsigned int aiBits);

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle);
    BSPointerHandle& operator=(unsigned int aiBits) { iBits = aiBits; return *this; }
};

// src: PDB 1.10.155 (base, virtual slots 2 to 39 (overload groups in descending slot order))
// src: PDB 1.10.155 (base, virtual slots 40 to 57, members, the size 0x30)
class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSSaveGameBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool);
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect*) const;
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();

    static const NiRTTI ms_RTTI;
    static unsigned int uiNextID;

    float fLifetime;        // 0x10
    uint8_t unknown014[0x4];
    TESObjectCELL* pCell;   // 0x18
    float fAge;             // 0x20
    bool bInitialized;      // 0x24
    uint8_t unknown025[0x3];
    unsigned int uiEffectID; // 0x28
};

// src: PDB 1.10.155 (base, virtual slots 58 to 67 and the overrides declared, members, the size 0x48)
class ReferenceEffect : public BSTempEffect
{
public:
    virtual ~ReferenceEffect();
    virtual bool Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject* apRoot);
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();
    virtual bool GetAttached() const;
    virtual void DetachImpl();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSSaveGameBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void HandleDeferredDeleteImpl();

    static const NiRTTI ms_RTTI;
    static bool bUpdating;

    ReferenceEffectController* pController;                                     // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // 0x38
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget; // 0x3c
    bool bFinished;                                                              // 0x40
    bool bOwnController;                                                         // 0x41
};

// src: PDB 1.10.155 (base, the size 0xd8)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    uint8_t unknown048[0x90];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, the non-const handle overload); the body
// as the game's own copy of this instance (0x14000ab60) has it: the handle's entry gives the object, kept only while
// the entry is in use, of the handle's age, and still names that entry (a stale handle is cleared)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, virtual slots 74 to 163 (overload groups in descending slot order), the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    struct RemoveItemData;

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

    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base, the size 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (member pArtObject, the size 0x228)
class TESObjectARMA
{
public:
    uint8_t unknown000[0x210];
    BGSArtObject* pArtObject;
    uint8_t unknown218[0x10];
};

// src: PDB 1.10.155 (struct BIPOBJECT: members, the size 0x58)
struct BIPOBJECT
{
    uint8_t unknown000[0x10];
    BGSObjectInstanceExtra* pModExtra;   // 0x10
    TESObjectARMA* pArmorAddon;          // 0x18
    TESModel* pPart;                     // 0x20
    BGSTextureSet* pSkinTexture;         // 0x28
    NiPointer<NiAVObject> spPartClone;   // 0x30
    uint8_t unknown038[0x8];
    uint8_t unknown040[0x8];
    NiPointer<ModelReferenceEffect> spHitEffect; // 0x48
    bool bSkinned;                        // 0x50
    uint8_t unknown051[0x7];
};

// src: PDB 1.10.155 (base, members, the destructor, the size 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    BIPOBJECT* GetBipObject(BIPED_OBJECT aeBipedObject) { return &object[aeBipedObject]; }

    NiNode* pRoot;              // 0x08
    BIPOBJECT object[44];       // 0x10
    BIPOBJECT bufferedObjects[44];
    uint8_t unknown1e50[0x8];
};

// src: PDB 1.10.155 (class ProcessLists: the size 0x218, FindBipedAnimHitEffect and its parameters)
class ProcessLists
{
public:
    BSTempEffect* FindBipedAnimHitEffect(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, BGSArtObject* apArtObj);

    uint8_t unknown000[0x218];
};

// ProcessLists' singleton pointer (src: PDB 1.10.155), read at its use through its placeholder.
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 0x140c7c490
void ReferenceEffect::FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTempEffect::FinishLoadGame(apLoadGameBuffer);

    float fSavedAge = fAge;
    bool bSavedFinished = bFinished;
    Init();
    fAge = fSavedAge;
    bFinished = bSavedFinished;

    Update(0.0f);

    if (GetType() == REFERENCE_EFFECT_MODEL)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
        if (sptarget)
        {
            Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(sptarget.getPtr()) : 0;
            BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
            if (pActor)
            {
                spBiped = pActor->GetBiped();
                if (spBiped)
                {
                    for (unsigned int uiIndex = 0; uiIndex < BIPED_OBJECT_COUNT; ++uiIndex)
                    {
                        BIPOBJECT* pBipObject = spBiped->GetBipObject(static_cast<BIPED_OBJECT>(uiIndex));
                        if (pBipObject && pBipObject->pArmorAddon && pBipObject->pArmorAddon->pArtObject)
                            pBipObject->spHitEffect = static_cast<ModelReferenceEffect*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->FindBipedAnimHitEffect(hTarget, pBipObject->pArmorAddon->pArtObject));
                    }
                }
            }
        }
    }
}
