// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSScene.h"

// @f4 0x1406d5e50  shared/ai/BGSProcedureFlee.cpp:711
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSProcedureFleeExecState_GetClosestAvoidedRef {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1406d5e50 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BGSInventoryList;
class BSPathingRequest;
class ExtraDataList;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
struct FORM;
struct FORM_GROUP;
struct LOADED_REF_DATA;
struct TBO_InstanceData;
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}
template <class TMapKey, class TMapValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class, class> class TMapPolicy> class BSTHashMap;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own copies of the reference instance (0x14001ee60, 0x14000a2c0, 0x14000a3b0, 0x14000a860, 0x14000b0e0) have them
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

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    unsigned int QRefCount() const;
    bool IsHandleValid() const;
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int);
};

// src: PDB 1.10.155 (base, virtual slots 0 to 73, members, GetDisabled with its body as the game's own copy at
// 0x140023460 has it); a private stand-in of the flag-only shared header because that header declares no GetDisabled
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void unknown080();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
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
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(char const*);
    virtual bool IsParentFormTree();
    virtual void unknown1e8();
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
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void unknown248();

    bool GetDisabled() const { return (iFormFlags >> 11) & 1; }

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char pad_001b[0x5];
};

// src: PDB 1.10.155 (the class template and its constructors and assignments with their parameter ahThat); a private
// stand-in of the flag-only shared header, whose implicit copy operations would pass the handle by register
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int auiBits) { this->iBits = auiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}
    BSTArrayConstIterator& operator=(const BSTArrayConstIterator& arOther)
    {
        pCurrent = arOther.pCurrent;
        return *this;
    }

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    BSTArrayConstIterator& operator--()
    {
        --pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayConstIterator<T>& arOther) : BSTArrayConstIterator<T>(arOther) {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[], Add and RemoveAt with its
// parameter, GetIndex, and MoveItems declared)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int Add(const T& arItem);

    unsigned int GetIndex(const BSTArrayIterator<T>& arIterator) const
    {
        return static_cast<unsigned int>(arIterator.pCurrent - this->QBuffer());
    }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        unsigned int uiIndex = GetIndex(aWhere);
        if (size == 1)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(this->QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(this->QBuffer() + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    void MoveItems(unsigned int, unsigned int, unsigned int);
};

// src: PDB 1.10.155 (member)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                   // 0x00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;     // 0x08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA; // 0x20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                                           // 0x50
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (base, size 0x10)
class NiPoint3A : public NiPoint3
{
public:
    unsigned char pad_000c[0x4];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;              // 0x0
    NiPoint3A Location;           // 0x10
    TESBoundObject* pObjectReference; // 0x20
};

class BSFaceGenNiNode;
class BipedAnim;
class DialogueResponse;
class Explosion;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiTransform;
class Projectile;
class TESActorBase;
class TESContainer;
class TESModel;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct hknpBodyId;
class hkVector4f;
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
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
    enum CastingSource {};
}
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;

// src: PDB 1.10.155 (bases, members, virtual slots 74 to 192 in the PDB's order with overload groups in descending
// slot order, GetDistanceSqFromReference with its parameters; the size, 0x110); a private stand-in of the
// flag-only shared header, which declares no virtuals past TESForm's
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
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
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
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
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

    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;

    TESObjectCELL* pParentCell;  // 0xb8
    OBJ_REFR data;               // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
    unsigned char pad_010c[0x4];
};

class HandleManager;

// src: the game's handle lookup (the entry fields as its copy reads them: the flags at 0x0 and the handle-counted object at 0x8, entries of 16 bytes)
struct QHandleEntry
{
    unsigned int uiFlags;
    unsigned char pad_0004[0x4];
    BSHandleRefObject* pHandleObject;
};
extern QHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // 0x1438cd030

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, the two overloads the PDB declares; the non-constant-reference overload's body as the game's own copy at 0x14000ab60 has it)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            QHandleEntry& arEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            T* pRef = arEntry.pHandleObject ? static_cast<T*>(arEntry.pHandleObject) : 0;
            arSmartPointer = pRef;
            if ((arEntry.uiFlags & (1 << 26)) == 0 || (arEntry.uiFlags & 0x3e00000) != uiAge || arSmartPointer->QHandleEntryIndex() != uiIndex)
            {
                arHandle = 0;
                arSmartPointer = (T*)0;
            }
        }
        else
        {
            arSmartPointer = (T*)0;
        }
        return arSmartPointer.getPtr() != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, static_cast<NiPointer<TESObjectREFR>&>(*this));
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, static_cast<NiPointer<TESObjectREFR>&>(*this));
    }
};

class IAIWorldLocation;
struct IProcedureTreeExecState;

template <class TItem, class TPayload>
class BGSTypedItem
{
public:
    virtual ~BGSTypedItem();
};

// src: PDB 1.10.155 (base, members; the size, 0x68)
class BGSProcedureFleeExecState : public BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>
{
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

public:
    const IAIWorldLocation* pLocation;                                       // 0x8
    BGSProcedureTravelExecState* pTravelExecState;                           // 0x10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest; // 0x18
    NiPoint3 pFleePoint;                                                     // 0x20
    float fFleeDist;                                                         // 0x2c
    float fFleeDestinationRadius;                                            // 0x30
    float fAvoidNodeRadius;                                                  // 0x34
    float fDialogueTimer;                                                    // 0x38
    float fMaxDistRemaining;                                                 // 0x3c
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA; // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor; // 0x58
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;    // 0x5c
    bool bFleeSucceeded;                                                     // 0x60
    bool bUseDynamicGoalLocation;                                            // 0x61
    bool bForgetDeadThreats;                                                 // 0x62
    bool bQuiet;                                                             // 0x63
    bool bFaceFleeTarget;                                                    // 0x64
    unsigned char pad_0065[0x3];
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: a static member the shared map does not name, read through its placeholder
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern const float real_7f7fffff; // the initial closest distance, the largest finite float read from read-only data

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSProcedureFleeExecState::GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfromref(ahRef);
    if (!bUseDynamicGoalLocation)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNull;
        hNull.iBits = BSUntypedPointerHandle_21_5_hNull;
        return hNull;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hClosest;
    hClosest.iBits = BSUntypedPointerHandle_21_5_hNull;
    float fClosestDistSq = real_7f7fffff;
    unsigned int uiIndex = 0;
    for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : AvoidRefsA)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
        if (!spref || spref->GetDisabled() || (bForgetDeadThreats && spref->IsDead(false)))
        {
            AvoidRefsA.Remove(uiIndex, 1);
            break;
        }
        float fDistSq = spref->GetDistanceSqFromReference(spfromref.getPtr(), false, false, true);
        if (fClosestDistSq > fDistSq)
        {
            hClosest = href;
            fClosestDistSq = fDistSq;
        }
        ++uiIndex;
    }
    return hClosest;
}
}   // namespace ns_BGSProcedureFleeExecState_GetClosestAvoidedRef
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1406d6240  shared/ai/BGSProcedureFlee.cpp:765
namespace ns_BGSProcedureFleeExecState_CreateAvoidNodeArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct AvoidFunctor {
    AvoidFunctor(BSTArrayHeapAllocator* allocator) : allocator(allocator) { vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable; }
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const AvoidFunctor& arFunctor, unsigned auiAllocSize, unsigned auiNewAllocSize, unsigned auiElemSize);


struct BSPathingAvoidNodeArray {
    static void* operator new(size_t) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPathingAvoidNodeArray), 0, false);
    }
    BSPathingAvoidNodeArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        m_uiRefCount = 0;
    }
    void Reserve(unsigned count) {
        BSTArrayBase_SetAllocSize(&base, AvoidFunctor(&allocator), allocator.capacity, count, sizeof(BSPathingAvoidNode));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned unk14;
    unsigned m_uiRefCount;
};

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x70; }
    ~MemoryContext() { etMemContextS = previous; }
};

class Actor {
public:
    char pad[0xd0];
    char field;
};

typedef BSTArray<unsigned, BSTArrayHeapAllocator> AvoidRefs;

struct AvoidIterator {
    AvoidIterator(AvoidRefs& refs, bool atEnd) {
        pointer = refs.size == 0 ? 0 : static_cast<unsigned*>(refs.data) + (atEnd ? refs.size : 0);
    }
    AvoidIterator(const AvoidIterator& other) : pointer(other.pointer) {}
    ~AvoidIterator() {}
    bool operator!=(const AvoidIterator& other) const { return pointer != other.pointer; }
    void Erase(AvoidRefs& refs) {
        unsigned* data = static_cast<unsigned*>(refs.data);
        unsigned index = static_cast<unsigned>(pointer - data);
        if (refs.size == 1) {
            if (data)
                refs.size = 0;
        } else {
            unsigned remaining = refs.size - index - 1;
            refs.MoveItems(data, index, index + 1, remaining, sizeof(unsigned));
            --refs.size;
        }
        pointer = !refs.size ? 0 : static_cast<unsigned*>(refs.data) + index;
    }
    unsigned* pointer;
};

class BGSProcedureFleeExecState {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray(const Actor& arActor);

    char pad[0x40];
    AvoidRefs AvoidRefsA;
};

struct AvoidVisitor {
    BGSProcedureFleeExecState* self;
    const char* field;
    const Actor* actor;
    BSPathingAvoidNodeArray** out;
    AvoidVisitor(BGSProcedureFleeExecState* self, const Actor& actor, BSPathingAvoidNodeArray** out)
        : self(self), field(&actor.field), actor(&actor), out(out) {}
};
enum VisitAction { Stop, Continue };
extern VisitAction BGSProcedureFlee_lambda_fd6042d7_operator_call(AvoidVisitor* visitor, unsigned* handle, bool* remove);

// src: PC_PDB_2019 0x1406d6240
BSPathingAvoidNodeArray* BGSProcedureFleeExecState::CreateAvoidNodeArray(const Actor& arActor)
{
    MemoryContext context;
    BSPathingAvoidNodeArray* pavoidNodeArray = new BSPathingAvoidNodeArray;
    pavoidNodeArray->Reserve(AvoidRefsA.size);
    {
        AvoidVisitor visitor(this, arActor, &pavoidNodeArray);
        AvoidIterator it(AvoidRefsA, false);
        VisitAction action = Continue;
        while (it != AvoidIterator(AvoidRefsA, true) && action == Continue) {
            bool remove = false;
            action = BGSProcedureFlee_lambda_fd6042d7_operator_call(&visitor, it.pointer, &remove);
            if (remove) {
                it.Erase(AvoidRefsA);
            } else {
                ++it.pointer;
            }
        }
    }
    return pavoidNodeArray;
}
}   // namespace ns_BGSProcedureFleeExecState_CreateAvoidNodeArray

// @f4 0x1406d7ae0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_a3b4bc66 {
// ForEachResult, the iterator members and IteratorAt are reasoned names (ConditionalRemove, GetSmartPointer, Remove,
// RemoveAt, RemoveFast, begin, end and the class names are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count base of objects that handles point to; the low 10 bits of refCount are the count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }

    uint32_t uiRefCount;
};

class TESFileArray;
class TESForm
{
public:
    // Virtual slots 0x00-0xBF are not used here (placeholders).
    virtual void Unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05(); virtual void Unk06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk32(); virtual void Unk33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Unk4A(); virtual void Unk4B(); virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual void Unk58(); virtual void Unk59(); virtual void Unk5A(); virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64(); virtual void Unk65(); virtual void Unk66(); virtual void Unk67();
    virtual void Unk68(); virtual void Unk69(); virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E(); virtual void Unk6F();
    virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73(); virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77();
    virtual void Unk78(); virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D(); virtual void Unk7E(); virtual void Unk7F();
    virtual void Unk80(); virtual void Unk81(); virtual void Unk82(); virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C(); virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F();
    virtual void Unk90(); virtual void Unk91(); virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96(); virtual void Unk97();
    virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B(); virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F();
    virtual void UnkA0(); virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5(); virtual void UnkA6(); virtual void UnkA7();
    virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA(); virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4(); virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7();
    virtual void UnkB8(); virtual void UnkB9(); virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE(); virtual void UnkBF();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Slot 0xC0 of the TESForm vtable.
    virtual bool IsDead(bool abNotEssential) const;
};


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = arHandle.kHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arSmartPointer->uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // BSTArrayIterator in the symbols; it has a copy constructor (the game's out-of-line copies take it by reference).
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs)
        {
            if (this != &aRhs)
                pEntry = aRhs.pEntry;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex)
    {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + auiIndex);
    }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// The object the flee procedure's lambda reads; only the flag at +0x62 is used here. Its name and the field names
// are guesses; the earlier fields are not known.
struct FleeData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint16_t unk60;
    bool bRemoveDead;
};

// Stands in for the caller's lambda (it captures one object by reference): it marks every handle whose reference
// is gone, disabled, deleted or (when the flag is set) dead for removal, and never stops the walk.
struct RemoveInvalidRefs
{
    const FleeData& rData;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& arHandle, bool& abRemove) const
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
        TESObjectREFR* pRef = spRef;
        abRemove = !pRef || pRef->IsDisabled() || (rData.bRemoveDead && pRef->IsDead(false)) || pRef->IsDeleted();
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1406d7ae0
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*curr, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>::ConditionalRemove<RemoveInvalidRefs>(const RemoveInvalidRefs& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_a3b4bc66

// @f4 0x1406d8430  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureFlee_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406d8430
{
    UnkArray_1406d8430()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray_1406d8430 ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureFlee : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFlee();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureFlee_IProcedure_Create()
{
    return new BGSProcedureFlee();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlee_IProcedure_Create
