#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "MagicTarget.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "shared/TESModel.h"
#include "shared/TESObjectWEAP.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSPointerHandle.h"
#include "shared/BSStaticStringT.h"
#include "AIProcess.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/FACTION_RANK.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSScene.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSAnimationUpdateData.h"

class BGSInventoryList;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class NiNode;
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESNPC;
class TESObjectCELL;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct LOADED_REF_DATA;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BSScrapArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMem);
};

extern const unsigned int uiCRCTable[256];

namespace BSCRC32
{
    // Q14: the CRC of one 64-bit value, eight table steps, the body of the engine's out-of-line copy
    void GenerateCRC(unsigned int& arCRC, uint64_t auiData, unsigned int auiStart)
    {
        uint64_t uiCRC = auiStart;
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ auiData)] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 8))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 16))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 24))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 32))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 40))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 48))] ^ (uiCRC >> 8);
        uiCRC = uiCRCTable[static_cast<unsigned char>(uiCRC ^ (auiData >> 56))] ^ (uiCRC >> 8);
        arCRC = static_cast<unsigned int>(uiCRC);
    }
}

// Q14: stand-in for the scope that files the thread's allocations under one memory context
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

// The scrap-heap array: its destructor destroys the items and frees the buffer.
template <class T> class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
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

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiInitialSize)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialSize, sizeof(T));
    }
};


// Which object mods an instance gets.
struct INSTANCE_FILTER
{
    INSTANCE_FILTER() : uiLevel(0), bLegendary(false), bForced(false), bPlayerCreated(false) {}

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arFilter);

    bool IsEmpty() const { return uiLevel == 0 && !bLegendary && !bForced && keywordsA.size == 0; }

    uint32_t uiLevel;
    bool bLegendary;
    bool bForced;
    bool bPlayerCreated;
    BSScrapArray<BGSKeyword*> keywordsA;
};

class TESForm;
class ContainerItemExtra
{
public:
    ~ContainerItemExtra();

    TESForm* pOwner;
    void* pHealth;
    void* pInstanceData;
};

// One object a leveled list picked.
struct CALCED_OBJECT
{
    TESForm* pForm;
    uint32_t uiCount;
    uint16_t usLevel;
    uint16_t usPad;
    void* pInstanceData;
    ContainerItemExtra containerData;
    INSTANCE_FILTER instanceFilter;
};

class TESLeveledList
{
public:
    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arCalcedA, bool abLegendary);

    uint64_t unk00;
};

class TESBoundObject : public TESForm
{
};

class TESActorBase : public TESBoundObject
{
};

// Stand-in: TESLevCharacter up to its leveled list.
class TESLevCharacter : public TESBoundObject
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    TESLeveledList leveledList;   // 068
};

class BSExtraData;
class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aeType);

    BSExtraData* pHead;
    void* pTail;
    void* pFlags;
};

// Q14: stand-in for the scoped write lock
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aeType)
    {
        BSAutoWriteLock kLock(&extraRWLock);
        return extraData.RemoveExtra(aeType);
    }

    uint32_t uiRefCount;
    uint32_t unk04;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};

// src: PC_PDB_2019 (bases and fields of the shared layout; virtual slots 74 to 192 in the game's order)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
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
    virtual void RemoveItem(void* apData);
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
    virtual bool IsDead(bool abNotEssential) const;

    bool HasLeveledCreatureCalced() const;
    void SetLeveledCreature(TESActorBase* apBase, TESActorBase** appTemplates);
    void RemoveNonAliasInventoryItems();
    void InitScripts();
    bool InitInventoryIfRequired(bool abIgnoreAliases);

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// Stand-in: Actor up to its process.
class Actor : public TESObjectREFR
{
public:
    bool MovetoLow(bool abFromUnload);
    TESNPC* GetNPC() const;
    void SetNotShowOnStealthMeter(bool abNotShow);
    void CalculateGuard();
    void CalculateMount();
    void SwitchRace(TESRace* apRace, bool abPlayerRace, bool abUpdateAllActors);
    void ClearCachedActorValues(bool abAll);

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    AIProcess* pCurrentProcess;   // 300
};

// Q14: the reference as an actor, or null when it is not one
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Template
    {
        class Items
        {
        public:
            static bool CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apFilter, bool abEmpty);
        };
    }
}

template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int N> struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Hash hash_type;
};

extern char BSTScatterTableKernel_deadbeef_TESLevCharacter[];

// Q14: the scatter table with its scrap-heap entries, as the hash map builds it for a requested size
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    __forceinline explicit BSTScatterTableKernel(unsigned int auiCount)
    {
        unsigned int uiNewSize = 1;
        unsigned int uiBits = 31;
        while (uiNewSize < auiCount && uiBits-- != 0)
            uiNewSize += uiNewSize;
        uiSize = uiNewSize;
        pSentinel = reinterpret_cast<entry_type*>(BSTScatterTableKernel_deadbeef_TESLevCharacter);
        uiFree = uiNewSize;
        uiLastFree = uiNewSize;
        pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        pEntries = static_cast<entry_type*>(pHeap->Allocate(static_cast<uint64_t>(uiNewSize) * sizeof(entry_type), 16));
        if (pEntries)
        {
            entry_type* pCur = pEntries;
            for (unsigned int i = uiNewSize; i; --i)
            {
                pCur->pNext = 0;
                ++pCur;
            }
        }
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFree;
            return true;
        }
        entry_type* pCur = pBucket;
        while (pCur != pSentinel)
        {
            if (pCur->key == arKey)
            {
                pCur->value = arValue;
                return true;
            }
            pCur = pCur->pNext;
        }
        if (!uiFree)
            return false;
        unsigned int uiIdx = uiLastFree;
        entry_type* pFree = 0;
        for (unsigned int i = 0; i < uiSize; ++i)
        {
            if (uiIdx == 0) uiIdx = uiSize;
            --uiIdx;
            if (!apEntries[uiIdx].pNext)
            {
                uiLastFree = uiIdx;
                pFree = &apEntries[uiIdx];
                break;
            }
        }
        if (!pFree)
            return false;
        unsigned int uiOtherHash = typename Traits::hash_type()(pBucket->key);
        entry_type* pOtherBucket = &apEntries[uiOtherHash & (uiSize - 1)];
        if (pOtherBucket == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pOtherBucket->pNext != pBucket)
                pOtherBucket = pOtherBucket->pNext;
            pOtherBucket->pNext = pFree;
            pFree->key = pBucket->key;
            pFree->value = pBucket->value;
            pFree->pNext = pBucket->pNext;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }
        --uiFree;
        return true;
    }

    entry_type* Find(const key_type& arKey) const
    {
        const unsigned int uiHash = typename Traits::hash_type()(arKey);
        if (!pEntries)
            return 0;
        entry_type* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        do
        {
            if (pEntry->key == arKey)
                return pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return 0;
    }

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    ScrapHeap* pHeap;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    __forceinline explicit BSTScatterTableBase(unsigned int auiCount) : BSTScatterTableKernel<Traits>(auiCount) {}

    void Insert(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue)
    {
        const unsigned int uiHash = typename Traits::hash_type()(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

protected:
    ~BSTScatterTableBase()
    {
        if (this->pEntries)
        {
            for (unsigned int i = 0; i < this->uiSize; ++i)
            {
                if (this->pEntries[i].pNext)
                {
                    this->pEntries[i].key = 0;
                    this->pEntries[i].value = 0;
                    this->pEntries[i].pNext = 0;
                }
            }
            this->pHeap->Deallocate(this->pEntries);
            if (this->uiFree > this->uiSize)
                this->pHeap->Deallocate(0);
            if (this->uiLastFree > this->uiSize)
                this->pHeap->Deallocate(0);
            if (this->uiSize > 0x10000000u)
                this->pHeap->Deallocate(0);
        }
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pEntries = 0;
    }

private:
    void Rehash()
    {
        unsigned int uiOldSize = this->uiSize;
        typename Traits::entry_type* pOld = this->pEntries;
        unsigned int uiNewSize = uiOldSize ? (uiOldSize * 2) : 8;
        typename Traits::entry_type* pNew = static_cast<typename Traits::entry_type*>(this->pHeap->Allocate(uiNewSize * sizeof(typename Traits::entry_type), 16));
        this->uiSize = uiNewSize;
        this->uiFree = uiNewSize;
        this->uiLastFree = uiNewSize;
        this->pEntries = pNew;
        if (pNew)
        {
            for (unsigned int i = 0; i < uiNewSize; ++i)
                pNew[i].pNext = 0;
        }
        if (pOld)
        {
            typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOld[i].pNext)
                {
                    unsigned int uiHash = typename Traits::hash_type()(pOld[i].key);
                    this->SetAt(this->pEntries, uiHash, pOld[i].key, pOld[i].value, kFunctor);
                }
            }
            this->pHeap->Deallocate(pOld);
        }
    }
};

struct BSTHashMapPad
{
    uint64_t unk00;
};

// Q14: stand-in for the leveled-character pick map (a scratch-pad hash map)
class ListPickMap : public BSTHashMapPad, public BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter*, TESForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESLevCharacter*>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter*, TESForm*, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    __forceinline explicit ListPickMap(unsigned int auiCount) : BSTScatterTableBase(auiCount) {}
};

class BGSVoiceType;
class TESGlobal;
class TESLevItem;

struct ACTOR_BASE_DATA
{
    unsigned int iActorFlags;
    short sXPValueOffset;
    unsigned short usLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usDispositionBase;
    unsigned short usTemplateUseFlags;
    unsigned short usBleedoutOverride;
    unsigned short usPad;
};

// TESForm::ReserveUnloadedFormID (a static member the shared TESForm header does not declare)
void TESForm_ReserveUnloadedFormID(unsigned int auiFormID);

extern void* pSaveLoadGame;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;
extern TESActorBase* FallBackLeveledActorBase_pForm;

class TESActorBaseData : public BaseFormComponent
{
public:
    void CalcTemplateForRef(TESObjectREFR* apRef, bool abSkipInit);
    bool ShouldCalcLegendary() const;
    static TESActorBase* CreateTemplateActorBase(TESActorBase* apBase, TESActorBase** appTemplates);

    bool GetNotShownOnStealthMeter() const { return (actorData.iActorFlags >> 6) & 1; }
    bool GetCalcForEachTemplate() const { return (actorData.iActorFlags >> 9) & 1; }
    bool UsesTemplate(int aiIndex) const { return (actorData.usTemplateUseFlags & static_cast<unsigned short>(1 << aiIndex)) != 0; }

    TESForm* GetTemplateForm(int aiIndex) const
    {
        TESForm* pForm = 0;
        bool bUse = (aiIndex < 0) ? true : UsesTemplate(aiIndex);
        if (bUse)
        {
            TESForm** ppArr = ppTemplateFormA; if (ppArr) pForm = ppArr[aiIndex];
            if (!pForm) pForm = pBaseTemplateForm;
        }
        return pForm;
    }

    ACTOR_BASE_DATA actorData;   // 08
    int iChangeFlags;   // 1c
    TESLevItem* pDeathItem;   // 20
    BGSVoiceType* pVoiceType;   // 28
    TESForm* pBaseTemplateForm;   // 30
    TESForm** ppTemplateFormA;   // 38
    TESGlobal* pLegendChance;   // 40
    TESForm* pLegendTemplate;   // 48
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;   // 50
};

// Stand-in: TESNPC with the PDB's field offsets for the members used here.
class TESNPC : public TESActorBase
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    TESActorBaseData kActorBaseData;   // 068
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    TESRace* pFormRace;   // 1b8
};

// src: PC_PDB_2019 0x140148c40
void TESActorBaseData::CalcTemplateForRef(TESObjectREFR* apRef, bool abSkipInit)
{
    ScopedMemoryContext kContext(100);
    if (!apRef || !actorData.usTemplateUseFlags)
        return;
    if (!pBaseTemplateForm || pBaseTemplateForm->cFormType != 0x2e)
    {
        bool bFound = false;
        TESForm** ppTemplates = ppTemplateFormA;
        if (!ppTemplates)
            return;
        unsigned int i = 0;
        for (unsigned int uiMask = 1; i < 13 && !bFound; ++i)
        {
            bFound = uiMask && ppTemplates[i] && ppTemplates[i]->cFormType == 0x2e;
            uiMask = (uiMask << 1) | (uiMask >> 31);
        }
        if (!bFound)
            return;
    }
    if (apRef->HasLeveledCreatureCalced())
        return;

    TESForm* plegend = 0;
    if (!apRef->IsDead(false) && !apRef->IsDeleted() && ShouldCalcLegendary())
        plegend = pLegendTemplate;

    ListPickMap listpickmap(13);
    INSTANCE_FILTER traitfilter;
    TESActorBase* ptemplateA[13];
    memset(ptemplateA, 0, sizeof(ptemplateA));

    for (unsigned int i = 0; i < 13; ++i)
    {
        TESForm* ptemplate = 0;
        if (plegend)
            ptemplate = plegend;
        else
            ptemplate = GetTemplateForm(i);
        if (ptemplate && ptemplate->cFormType == 0x2e)
        {
            TESLevCharacter* plevc = static_cast<TESLevCharacter*>(ptemplate);
            ListPickMap::entry_type* pEntry = 0;
            if (!GetCalcForEachTemplate() || plegend)
                (&pEntry)[0] = listpickmap.Find(plevc);
            if (!pEntry || (ptemplate = pEntry->value) == 0)
            {
                BSScrapArray<CALCED_OBJECT> calcobjA(16);
                plevc->leveledList.CalculateCurrentFormListForRef(apRef, calcobjA, plegend != 0);
                TESForm* pfirst = calcobjA.size ? calcobjA[0].pForm : 0;
                ptemplate = (pfirst && pfirst->cFormType == 0x2d) ? pfirst : FallBackLeveledActorBase_pForm;
                if (!GetCalcForEachTemplate())
                    listpickmap.Insert(plevc, ptemplate);
                if (i == 0 && calcobjA.size)
                    traitfilter = calcobjA[0].instanceFilter;
            }
        }
        ptemplateA[i] = static_cast<TESActorBase*>(ptemplate);
    }
    if (!pSaveLoadGame || !(static_cast<unsigned char>(BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1))
    {
        if (apRef->Get3D())
        {
            if (AsActor(apRef) && static_cast<Actor*>(apRef)->pCurrentProcess)
                static_cast<Actor*>(apRef)->MovetoLow(false);
            apRef->Set3D(0, true);
        }
    }

    TESActorBase* pbase = static_cast<TESActorBase*>(apRef->data.pObjectReference);
    TESActorBase* pnewbase = CreateTemplateActorBase(pbase, ptemplateA);
    TESForm_ReserveUnloadedFormID(pnewbase->GetFormID());
    apRef->SetLeveledCreature(pbase, ptemplateA);
    apRef->SetObjectReference(pnewbase);
    Actor* pactor = AsActor(apRef);
    apRef->spExtraList.pPtr->RemoveExtra(0x35);
    apRef->spExtraList.pPtr->RemoveExtra(0xba);
    BGSMod::Template::Items::CreateInstanceDataForReference(apRef, &traitfilter, traitfilter.IsEmpty());
    if (!abSkipInit)
    {
        apRef->RemoveNonAliasInventoryItems();
        apRef->InitScripts();
        if (pactor)
        {
            pactor->CalculateGuard();
            pactor->CalculateMount();
            pactor->SetNotShowOnStealthMeter(pactor->GetNPC() && pactor->GetNPC()->kActorBaseData.GetNotShownOnStealthMeter());
        }
        apRef->InitInventoryIfRequired(false);
    }
    if (pactor)
    {
        pactor->SwitchRace(pactor->GetNPC()->pFormRace, false, true);
        pactor->ClearCachedActorValues(true);
    }
}
