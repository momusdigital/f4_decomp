#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "BSSpinLock.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"
#include "shared/BSAutoLockReadLockPolicy.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140411c00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSOutfit;
class BGSEquipSlot;
class TESAmmo;
struct LOADED_REF_DATA;
struct RemoveItemData;
class BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSLocation;
class BGSScene;
class BSAnimationUpdateData;
class BSFaceGenNiNode;
class BGSObjectInstance;
class BipedAnim;
class DialogueResponse;
class Explosion;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiTransform;
class Projectile;
class TargetEntry;
class TESActorBase;
class TESContainer;
class TESObjectREFR;
class TESModel;
class TESObjectCELL;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
template <class T> class BSScrapArray;
template <unsigned int I0> class BSStaticStringT;
template <class T, template <class> class TPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource;
}
enum BIPED_OBJECT;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
class hkVector4f;

// src: PDB 1.10.155 (enum COMBAT_WEAPON_TYPE: the enumerator used)
enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_NONE = 7
};

// src: PDB 1.10.155 (enum WEAPON_TYPE: the enumerators used)
enum WEAPON_TYPE
{
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7
};


// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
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

// src: PDB 1.10.155 (class template, the member, the constructors, the destructor; parameter names are ours)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;  // 00
};

// src: PDB 1.10.155 (class, the base, the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    unsigned char unknown004[0x24];
};



// src: PDB 1.10.155 (class template, the member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end, operator [])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(this->size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(this->size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + this->size); }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (class, the base, the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();

    unsigned char unknown00c[0x4];
};

// src: PC_PDB_2019 0x1403ff8a0 (the return type); src: PDB 1.10.155 (class template, the members, the size, 0x10)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;  // 00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 08
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class, the nested class Stack and its members, the members, the size, 0x10)
// src: PDB 1.10.155 (enum BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

bool HasIndexedStackActivity(const void* apItem, unsigned int auiStackID);

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        unsigned char unknown008[0x8];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;         // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;     // 18
        unsigned int uiCount;                                                         // 20
        unsigned short usFlags;                                                       // 24
        unsigned char unknown026[0x2];
    };

    static BGSInventoryItem& GetScratchItem();
    template <class TFunctor> BSContainer::ForEachResult ForEachStack(const TFunctor& arFunctor) const;
    unsigned int GetEquippedStackID() const
    {
        unsigned int uiStack = 0;
        for (const Stack* pStack = spStackData.pPtr; pStack; pStack = pStack->spNextStack.pPtr)
        {
            if ((pStack->usFlags & Stack::INV_SLOT_MASK) != 0)
                return uiStack;
            ++uiStack;
        }
        return 0xffffffff;
    }

    TESBoundObject* pObject;  // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 08
};

// src: PDB 1.10.155 (class, the members at their offsets, the size, 0x80)
class BGSInventoryList
{
public:
    unsigned char unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;                                      // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    BSReadWriteLock RWLock;                                   // 78
};

// src: PDB 1.10.155 (the thread-local static of BGSSaveLoadGame)
extern __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;  // BGSSaveLoadGame::iThreadSpecificFlags (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, the methods used)
class BGSSaveLoadGame
{
public:
    static bool GetThreadAllowChanges() { return (BGSSaveLoadGame_iThreadSpecificFlags & 1) != 0; }
    static void SetThreadAllowChanges(bool abAllowChanges)
    {
        if (abAllowChanges)
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else
            BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
};

// src: PDB 1.10.155 (the size, 0x300; the nested struct Data and its member used)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct Data
    {
        unsigned char unknown000[0x137];
        char eType;  // 137
    };

    unsigned char unknown068[0x130];
    Data WeaponData;              // 198
    unsigned char unknown2d0[0x30];
};

// src: PDB 1.10.155 (class, the base)
class TESAmmo : public TESBoundObject
{
public:
    unsigned char unknown068[0x18];
};

// src: PDB 1.10.155 (struct NPC_DATA, the member used, the size, 0x8)
struct NPC_DATA
{
    unsigned char unknown000[0x6];
    unsigned char cGearedUpWeapons;  // 06
    unsigned char unknown007;
};

// src: PDB 1.10.155 (class, the base, the members used at their offsets, the size, 0x308)
class TESNPC : public TESBoundObject
{
public:
    unsigned char unknown068[0x1d0];
    NPC_DATA data;                // 238
    unsigned char unknown240[0x70];
    BGSOutfit* pDefOutfit;        // 2b0
    unsigned char unknown2b8[0x50];
};

class TESObjectREFR;


// src: PDB 1.10.155 (class, the first eight bases, the new virtual functions up to InitDefaultWornImpl in slot order (each overload group in descending slot order), the members used at their offsets, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter();
    virtual float GetActorHeightOrRefBound();
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool, BGSEquipIndex);
    virtual void DoTrap(TrapData&);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject*, BSScrapArray<BSStaticStringT<260> >&) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform&) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>&) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode&);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode&);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>&);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer*);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject*);
    virtual void MoveHavok(bool);
    virtual void GetLinearVelocity(NiPoint3&) const;
    virtual void ApplyMovementDelta(float, const NiPoint3A&, const NiPoint3&);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool);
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
    virtual void SetParentCell(TESObjectCELL*);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(unsigned int, float);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;

    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeCombatWeaponType, WEAPON_TYPE aeWeaponType, bool abBestWeapon, float* afValue) const;
    TESAmmo* GetBestAmmo(unsigned int* auiCount) const;

protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual ~TESObjectREFR();

public:
    unsigned char unknown060[0x60];
    OBJ_REFR data;                    // c0
    LOADED_REF_DATA* pLoadedData;     // f0
    BGSInventoryList* pInventoryList; // f8
    unsigned char unknown100[0x10];
};

// the default equip index (BGSEquipIndex::DEFAULT in the PDB; unnamed in the shared map)
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

// src: PDB 1.10.155 (the setting)
extern SettingT<INISettingCollection> bDisableGearedUp;

// src: PDB 1.10.155 (class, the constructor and copy constructor at their 1.10.163 addresses, the members, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);

    TESForm* pObject;                                                                     // 00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 08
};

extern const float real_ff7fffff;
extern const int weaponToBipedObject[12];

// src: PDB 1.10.155 (class, the scoring operator in vtable slot 0, the members at their offsets)
class InventoryScoringFunctor
{
public:
    InventoryScoringFunctor(const TESObjectREFR* apRef) : pRef(apRef), kBestInstance(0, 0), uiBestCount(0), fBestScore(real_ff7fffff) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance) = 0;

    const TESObjectREFR* pRef;         // 08
    BGSObjectInstance kBestInstance;   // 10
    unsigned int uiBestCount;          // 20
    float fBestScore;                  // 24
};

// src: PDB 1.10.155 (class, the base, the members at their offsets)
class GetBestWeaponFunctor : public InventoryScoringFunctor
{
public:
    GetBestWeaponFunctor(const TESObjectREFR* apRef, COMBAT_WEAPON_TYPE aeCombatWeaponType, WEAPON_TYPE aeWeaponType, bool abBestWeapon)
        : InventoryScoringFunctor(apRef), eCombatWeaponType(aeCombatWeaponType), eWeaponType(aeWeaponType), iSkill(-1)
    {
        if (abBestWeapon)
            iSkill = static_cast<unsigned int>(aeWeaponType) <= 11 ? weaponToBipedObject[aeWeaponType] : 0x20;
    }

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);

    COMBAT_WEAPON_TYPE eCombatWeaponType;  // 28
    WEAPON_TYPE eWeaponType;               // 2c
    int iSkill;                            // 30
};

struct InstanceDataList
{
    unsigned int uiCount;
    TBO_InstanceData* pData[8];
};

// src: PDB 1.10.155 (the gatherer of a stack's instance data, used through BGSInventoryItem::ForEachStack)
struct InstanceDataGatherer
{
    InstanceDataList* pList;
};

struct ScratchItemScoring
{
    BGSInventoryItem* pScratchItem;
    InventoryScoringFunctor* pFunctor;
};

void* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiType);           // the form's container component
void TESContainer_ForEachContainerObject_lambda_9b7a32b3(void* apContainer, ScratchItemScoring& arScoring);  // scores the container's entries

// GetBestWeapon (0x1403ff8a0, its own unit matched elsewhere), carried here in reduced form: the game compiled it in this
// unit, and its body tells the compiler that afValue does not escape, which keeps the weapon values in xmm6/xmm7 below.
// @f4-second-body 0x1403ff8a0
BGSObjectInstanceT<TESObjectWEAP> TESObjectREFR::GetBestWeapon(COMBAT_WEAPON_TYPE aeCombatWeaponType, WEAPON_TYPE aeWeaponType, bool abBestWeapon, float* afValue) const
{
    GetBestWeaponFunctor kFunctor(this, aeCombatWeaponType, aeWeaponType, abBestWeapon);

    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(pList->RWLock);
        for (BSTArrayConstIterator<BGSInventoryItem> iter = pList->DataA.begin(), iterEnd = pList->DataA.end(); iter != iterEnd; ++iter)
        {
            const BGSInventoryItem& rItem = *iter;
            InstanceDataList kDataList;
            kDataList.uiCount = 0;
            InstanceDataGatherer kGatherer = { &kDataList };
            rItem.ForEachStack(kGatherer);

            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            for (unsigned int i = 0; i < kDataList.uiCount && eResult == BSContainer::FER_CONTINUE; ++i)
                eResult = kFunctor(rItem, BGSObjectInstance(rItem.pObject, kDataList.pData[i]));
            if (eResult != BSContainer::FER_CONTINUE)
                break;
        }
    }
    else if (void* pContainer = TESForm_GetFormComponent_2(data.pObjectReference, 'CCNT'))
    {
        ScratchItemScoring kScoring = { &BGSInventoryItem::GetScratchItem(), &kFunctor };
        TESContainer_ForEachContainerObject_lambda_9b7a32b3(pContainer, kScoring);
    }

    if (afValue)
        *afValue = kFunctor.fBestScore;

    BGSObjectInstanceT<TESObjectWEAP> kResult = { static_cast<TESObjectWEAP*>(kFunctor.kBestInstance.pObject), kFunctor.kBestInstance.spInstanceData };
    return kResult;
}

// src: PC_PDB_2019 0x140411c00
void TESObjectREFR::InitDefaultWornImpl(bool abWeapon, bool abAllowChanges)
{
    bool bSaved = true;
    if (!abAllowChanges)
    {
        bSaved = !BGSSaveLoadGame::GetThreadAllowChanges();
        BGSSaveLoadGame::SetThreadAllowChanges(true);
    }

    RemoveAllObjectsWorn();

    TESBoundObject* pObject = data.pObjectReference;
    TESNPC* pNPC = pObject->cFormType == 0x2d ? static_cast<TESNPC*>(pObject) : 0;
    if (pNPC)
    {
        if (pNPC->pDefOutfit)
            AddWornOutfitImpl(pNPC->pDefOutfit, false);

        if (abWeapon && !IsDead(true))
        {
            unsigned char ucEquipCount = pNPC->data.cGearedUpWeapons;

            TESObjectWEAP* pbestWeapon[12];
            float fweaponValue[12];
            TESObjectWEAP* psortedBestWeapon[12];
            unsigned int uicount;

            for (int i = 1; i <= 7; ++i)
                pbestWeapon[i] = GetBestWeapon(COMBAT_WEAPON_NONE, static_cast<WEAPON_TYPE>(i), true, &fweaponValue[i]).pObject;

            if (pbestWeapon[5] && pbestWeapon[6])
            {
                if (fweaponValue[5] > fweaponValue[6])
                {
                    fweaponValue[6] = 0.0f;
                    delete pbestWeapon[6];
                    pbestWeapon[6] = 0;
                }
                else
                {
                    fweaponValue[5] = 0.0f;
                    delete pbestWeapon[5];
                    pbestWeapon[5] = 0;
                }
            }

            for (int i = 1; i <= 7; ++i)
            {
                TESObjectWEAP* pBest = pbestWeapon[i];
                int iBest = i;
                float fBest = fweaponValue[i];
                for (int j = 1; j <= 7; ++j)
                {
                    if (fweaponValue[j] > fBest)
                    {
                        iBest = j;
                        fBest = fweaponValue[j];
                        pBest = pbestWeapon[j];
                    }
                }
                psortedBestWeapon[i] = pBest;
                fweaponValue[iBest] = 0.0f;
                pbestWeapon[iBest] = 0;
            }

            if (bDisableGearedUp.uValue.b)
                ucEquipCount = 1;

            for (int i = 1; i <= 7; ++i)
            {
                if (!ucEquipCount)
                    break;

                TESObjectWEAP* pWeapon = psortedBestWeapon[i];
                if (pWeapon)
                {
                    int iEquipped = -1;
                    int iStack = 0;
                    BGSInventoryList* pList = pInventoryList;
                    if (pList)
                    {
                        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(pList->RWLock);
                        for (BSTArrayConstIterator<BGSInventoryItem> iter = pList->DataA.begin(), iterEnd = pList->DataA.end(); iter != iterEnd; ++iter)
                        {
                            const BGSInventoryItem& item = *iter;
                            if (HasIndexedStackActivity(&item, 0) && item.pObject == pWeapon)
                            {
for (const BGSInventoryItem::Stack* pStack = item.spStackData.pPtr; iEquipped == -1 && pStack; pStack = pStack->spNextStack.pPtr) {if (pStack->usFlags & BGSInventoryItem::Stack::INV_SLOT_MASK)
                                        iEquipped = iStack;
                                    else
                                        ++iStack;}
                                break;
                            }
                        }
                    }

                    if (iEquipped == -1)
                    {
                        if (pWeapon->WeaponData.eType == 7)
                        {
                            TESAmmo* pAmmo = GetBestAmmo(&uicount);
                            if (pAmmo)
                                AddWornItem(pAmmo, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), uicount, false, BGSEquipIndex_DEFAULT);
                        }
                        AddWornItem(pWeapon, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), 1, false, BGSEquipIndex_DEFAULT);
                        --ucEquipCount;
                    }
                }
            }
        }
    }

    if (!abAllowChanges)
        BGSSaveLoadGame::SetThreadAllowChanges(!bSaved);
}
