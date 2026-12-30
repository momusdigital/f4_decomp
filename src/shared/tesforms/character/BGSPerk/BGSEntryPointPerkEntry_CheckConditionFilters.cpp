// BGSEntryPointPerkEntry::CheckConditionFilters  // src: PDB 1.10.155 0x14056fb10 (BGSPerk.obj)
// Params and the extraInstanceDataA local from the PDB facts (mathisto 2026-11-23); globals ConditionLock and
// spTempConditionsRefG from the same PDB facts (BGSPerk.obj statics at 0x1459da650 and 0x1459da658).

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSEntryPointFunctionData.h"
#include "types/BaseExtraList.h"
#include "types/BGSStoryEvent.h"

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

class TESBoundObject;
class TESObjectREFR;
class ExtraDataList;
class TBO_InstanceData;

// A TBO_InstanceData owns its intrusive count at +0x8 (BSIntrusiveRefCounted subobject there).  src: PC_PDB_2019 layout
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&intrusiveRef.uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&intrusiveRef.uiRefCount)); }
    BSIntrusiveRefCounted intrusiveRef; // 0x8
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pPtr) { pPtr->IncRef(); }
    static void Release(T* pPtr) { if (pPtr->DecRef() == 0) delete pPtr; }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        T* pOld = pPtr;
        if (arPtr.pPtr != pOld)
        {
            T* pNew = arPtr.pPtr;
            if (pNew)
                RefCountPolicy<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr; // 0x0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    NiPointer& operator=(T* apObject)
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject; // 0x0
};




// src: PC_PDB_2019 (ExtraDataList, size 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList ExtraData;     // 0x8
    BSReadWriteLock ExtraRWLock; // 0x20
};

// src: PC_PDB_2019 (TESForm size 0x20, slots 7-73; SetTemporary at 0x140153f00, IsBoundObject slot 46, IsReference slots 50-51)
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsBoundObject() const; // slot 46
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual TESObjectREFR* IsReference();             // slot 51
    virtual const TESObjectREFR* IsReference() const; // slot 50
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    void SetTemporary(); // 0x140153f00

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char pad_001b[0x5];
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESObjectREFR size 0x110; vtable slots 74-170, SetObjectReference at slot 170 (0x14040bd40))
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR(); // 0x1403eb590

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void GetEditorLocation() const;
    virtual void GetEditorLocation(void*);
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void DoTrap();
    virtual void DoTrap(void*);
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjectToContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Get3D() const;
    virtual void Get3D(bool) const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void GetBiped() const;
    virtual void GetBiped(bool) const;
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference(TESBoundObject* apObject); // slot 170

    unsigned char pad_0030[0x88];
    TESObjectCELL* pParentCell; // 0xb8 (TESObjectCELL*)
    OBJ_REFR data;     // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
    unsigned char pad_010c[0x4];
};

// src: PC_PDB_2019 (ExtraInstanceData, size 0x28)
class ExtraInstanceData : public BSExtraData
{
public:
    const TESBoundObject* pBase;                    // 0x18
    BSTSmartPointer<TBO_InstanceData> spData;       // 0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int aiStart, unsigned int aiCount)
    {
        if (aiCount)
        {
            T* pItems = static_cast<T*>(this->QBuffer()) + aiStart;
            for (size_t uiRemaining = aiCount; uiRemaining; --uiRemaining, ++pItems)
                pItems->~T();
        }
    }
};

class Script
{
public:
    static void ClearCachedValues(); // 0x1404da5c0
};

class TESQuest;
class Actor;
namespace BGSMod { namespace Template { class Item; } }

// src: PC_PDB_2019 (ConditionCheckParams, size 0x68)
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;                    // 0x0
    TESObjectREFR* pTargetRef;                    // 0x8
    const TESQuest* pScopeQuest;                  // 0x10
    const BGSStoryEvent* pScopeEvent;             // 0x18
    Actor* pScopeActor;                           // 0x20
    const BGSPackageDataList* pRunningPackageData; // 0x28
    BGSMod::Template::Item* pObjectTemplateItem;  // 0x30
    const TESForm* pExtraForms[5];                // 0x38
    unsigned int uiExtraFormCount;                // 0x60
    bool bOutDispFailure;                         // 0x64
};

class TESConditionItem;

// src: PC_PDB_2019 (TESCondition, size 0x8)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arConditionParams) const; // 0x14072afe0

    TESConditionItem* pHead; // 0x0
};

// src: PC_PDB_2019 (BGSObjectInstance, size 0x10)
class BGSObjectInstance
{
public:
    TESForm* pObject;                          // 0x0
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // 0x8
};

extern BSSpinLock ConditionLock;               // ConditionLock
extern NiPointer<TESObjectREFR> spTempConditionsRefG; // spTempConditionsRefG

class BGSPerk;

// src: PC_PDB_2019 (BGSPerkEntry size 0x10; BGSEntryPointPerkEntry size 0x30, EntryPointPerkEntryData at 0x10)
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance** apFilterForms, ConditionCheckParams& arConditionParams);

    unsigned char cRank;     // 0x8
    unsigned char cPriority; // 0x9
    unsigned char pad_000a[0x6];
};

class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    struct EntryPointPerkEntryData
    {
        unsigned char cEntryPoint;   // 0x0
        unsigned char cFunction;     // 0x1
        unsigned char cNumConditions; // 0x2
    };

    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance** apFilterForms, ConditionCheckParams& arConditionParams);

    EntryPointPerkEntryData Data;              // 0x10
    unsigned char pad_0013[0x5];
    BGSEntryPointFunctionData* pFunctionData;  // 0x18
    TESCondition* pConditionsArray;            // 0x20
    BGSPerk* pParent;                          // 0x28
};

bool BGSEntryPointPerkEntry::CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance** apFilterForms, ConditionCheckParams& arConditionParams)
{
    if (aiNumFilterForms != Data.cNumConditions)
        return false;

    bool bResult = true;
    BSTArray<ExtraInstanceData, BSScrapArrayAllocator> extraInstanceDataA;
    extraInstanceDataA.SetSize(aiNumFilterForms);
    unsigned int uiExtraIndex = 0;
    {
        BSAutoLock<BSSpinLock> autoLock(ConditionLock);
        for (unsigned int i = 0; i < aiNumFilterForms && bResult; ++i)
        {
            TESForm* pForm = apFilterForms[i] ? apFilterForms[i]->pObject : 0;
            TESObjectREFR* pReference = 0;
            if (pForm)
            {
                if (pForm->IsBoundObject())
                {
                    if (!spTempConditionsRefG)
                    {
                        void* pStorage = MemoryManager::Instance().Allocate(sizeof(TESObjectREFR), 16, true);
                        spTempConditionsRefG = pStorage ? ::new (pStorage) TESObjectREFR : 0;
                        spTempConditionsRefG->SetTemporary();
                    }
                    spTempConditionsRefG->SetObjectReference(static_cast<TESBoundObject*>(pForm));
                    extraInstanceDataA[uiExtraIndex].spData = apFilterForms[i]->spInstanceData;
                    extraInstanceDataA[uiExtraIndex].pBase = static_cast<const TESBoundObject*>(pForm);
                    ExtraInstanceData* pExtraData = static_cast<ExtraInstanceData*>(extraInstanceDataA.QBuffer());
                    {
                        ExtraDataList* pExtraList = spTempConditionsRefG->spExtraList.pPtr;
                        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoExtraLock(pExtraList->ExtraRWLock);
                        pExtraList->ExtraData.AddExtra(&pExtraData[uiExtraIndex]);
                    }
                    ++uiExtraIndex;
                    pReference = spTempConditionsRefG;
                }
                else
                    pReference = pForm->IsReference();
            }
            Script::ClearCachedValues();
            arConditionParams.pActionRef = pReference;
            bResult = pConditionsArray[i].IsTrue(arConditionParams);
            if (spTempConditionsRefG)
            {
                ExtraDataList* pExtraList = spTempConditionsRefG->spExtraList.pPtr;
                BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoExtraLock(pExtraList->ExtraRWLock);
                pExtraList->ExtraData.RemoveAll(false);
            }
        }
    }
    return bResult;
}
