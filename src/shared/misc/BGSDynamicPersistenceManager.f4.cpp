// Functions of shared/misc/BGSDynamicPersistenceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "types/ScrapHeap.h"

// @f4 0x14018beb0  shared/misc/BGSDynamicPersistenceManager.cpp:321
namespace ns_BGSDynamicPersistenceManager_DemoteReferences {

// src: reasoned name (the memory context of the current thread; 100 is the context of reference persistence)
extern __declspec(thread) int32_t etMemContextS;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager; 0x28 bytes, only the functions used here)
class BGSDynamicPersistenceManager
{
public:
    // src: PC_PDB_2019 0x14018c160
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abForce);
    void DemoteReferences(const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apPromotedRefArray,
        TESForm* apOwner);
};

// src: PC_PDB_2019 0x14018beb0
// Demotes every reference of the array that still exists, under the persistence memory context.
void BGSDynamicPersistenceManager::DemoteReferences(
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apPromotedRefArray, TESForm* apOwner)
{
    ScopedMemoryContext context(100);
    for (uint32_t i = 0; i < apPromotedRefArray->size; ++i)
    {
        // Look the reference up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the pointer on the stack and gives other registers their roles.
        BSPointerHandle<TESObjectREFR> href = (*apPromotedRefArray)[i];
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(href));
        if (spref)
        {
            // Demote it; the holder drops the reference afterwards.
            DemoteReference(spref, apOwner, false);
        }
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_DemoteReferences

// @f4 0x14018bf80  shared/misc/BGSDynamicPersistenceManager.cpp:358
namespace ns_BGSDynamicPersistenceManager_PromoteReference {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;
typedef BSPointerHandle<Actor> ActorHandle;

class ExtraDataList;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual005();
    virtual void Virtual006();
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Virtual050();
    virtual void Virtual051();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Virtual076();
    virtual void Virtual077();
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
    virtual bool CanBePromoted();

    uint8_t unk08[0x10 - 0x08];
    uint32_t uiFormFlags;  // 10
    uint32_t uiFormID;     // 14
    uint8_t unk18[0x1A - 0x18];
    uint8_t ucFormType;    // 1A
};

enum {
    kFormType_ACHR = 0x41,
    kFormType_QUST = 0x3F
};

// src: PC_PDB_2019 (class and member names).  Layout from the 2019 symbols.
class TESObjectREFR : public TESForm {
public:
    void SetRefPersists(bool abPersists);
    bool GetPermanentlyPersistent() const;
    void EnsureStartingPosition();

    uint8_t unk20[0x100 - 0x20];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddPromotedRefOwner(TESForm* apOwner);
};

// src: PC_PDB_2019 (class and member names)
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm);
};

// src: PC_PDB_2019 (class and member names)
class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class and member names)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void RemoveAt(unsigned int auiIndex)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager
extern BSSpinLock PromoteLock;         // guards the promoted references
extern BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator> QueuedActorDemoteA;  // promoted actors and owners

// Whether a reference already persists (unnamed in the shared symbol map)
bool TESObjectREFR_GetPersistFlagValue(TESObjectREFR* apRef);
void NotifyRegisteredManager(void* apRef, unsigned int auiFlags);

// src: PC_PDB_2019 (class and member names)
class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

// src: PC_PDB_2019 0x14018bf80
bool BGSDynamicPersistenceManager::PromoteReference(TESObjectREFR* apRef, TESForm* apOwner)
{
    ScopedMemoryContext context(100);
    bool bPromoted = false;
    if (apRef->CanBePromoted()) {
        BSAutoLock<BSSpinLock> kLocker(PromoteLock);
        if (!TESObjectREFR_GetPersistFlagValue(apRef)) {
            apRef->SetRefPersists(true);
        }
        apRef->pExtraList->AddPromotedRefOwner(apOwner);
        if (!apRef->GetPermanentlyPersistent() && !pSaveLoadGame->LoadForm(apRef)) {
            apRef->uiFormFlags &= ~0x200000u;
        }
        if (!BGSLargeRefData::IsLargeRef(apRef) || (apOwner && apOwner->ucFormType != kFormType_QUST)) {
            NotifyRegisteredManager(apRef, 0x2000000);
            apRef->EnsureStartingPosition();
        }
        Actor* pActor = apRef->ucFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : nullptr;
        if (pActor) {
            const ActorHandle haref = pActor->GetActorHandle();
            int iCount = static_cast<int>(QueuedActorDemoteA.size);
            for (int i = 0; i < iCount; ++i) {
                if (QueuedActorDemoteA[i].second == apOwner && QueuedActorDemoteA[i].first == haref) {
                    QueuedActorDemoteA.RemoveAt(i);
                    --i;
                    --iCount;
                }
            }
        }
        bPromoted = true;
    }
    return bPromoted;
}
}   // namespace ns_BGSDynamicPersistenceManager_PromoteReference

// @f4 0x14018c160  shared/misc/BGSDynamicPersistenceManager.cpp:413
namespace ns_BGSDynamicPersistenceManager_DemoteReference {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;
typedef BSPointerHandle<Actor> ActorHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);

    uint8_t unk00[0x44];
    uint8_t cCellState;  // 44
};

namespace DeferredDeleter {
    void Add(const ObjectRefHandle& ahRef);
}

class ExtraDataList;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange(uint32_t auiChangeFlags);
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Virtual050();
    virtual void Virtual051();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Virtual076();
    virtual void Virtual077();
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
    virtual bool CanBePromoted();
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
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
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
    virtual void Virtual139();
    virtual void* Get3D() const;

    uint8_t unk08[0x10 - 0x08];
    uint32_t uiFormFlags;  // 10
    uint32_t uiFormID;     // 14
    uint16_t usInGameFormFlags;  // 18
    uint8_t ucFormType;    // 1A

    bool IsCreated() const { return usInGameFormFlags & 1; }
};

enum {
    kFormType_ACHR = 0x41,
    kFormType_QUST = 0x3F
};

// src: PC_PDB_2019 (class and member names).  Layout from the 2019 symbols.
class TESObjectREFR : public TESForm {
public:
    void SetRefPersists(bool abPersists);
    bool GetPermanentlyPersistent() const;
    void EnsureStartingPosition();

    ObjectRefHandle GetHandle();

    uint8_t unk20[0xB8 - 0x20];
    TESObjectCELL* pParentCell;  // B8
    uint8_t unkC0[0x100 - 0xC0];
    ExtraDataList* pExtraList;   // 100
    uint8_t unk108[0x10A - 0x108];
    uint8_t eModelState;         // 10A
};

// src: PC_PDB_2019 (class and member names)
class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void AddPromotedRefOwner(TESForm* apOwner);
    bool RemovePromotedRefOwner(TESForm* apOwner);
};

// src: PC_PDB_2019 (class and member names)
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm);
    void UnloadForm(TESForm* apForm, bool abForce);

    bool GetBit1() const { return (uiGlobalFlags >> 1) & 1; }
    bool GetBit3() const { return (uiGlobalFlags >> 3) & 1; }

    uint8_t unk000[0x360];
    uint32_t uiGlobalFlags;  // 360
};

// src: PC_PDB_2019 (class and member names)
class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class and member names)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};


extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager
extern BSSpinLock PromoteLock;         // guards the promoted references
extern BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator> QueuedActorDemoteA;  // promoted actors and owners

// Records an actor's owner in the promoted-actor list (unnamed in the shared symbol map)
void BSTArray_Add_QueuedDemote(BSTArray<BSTTuple<ActorHandle, TESForm*>, BSTArrayHeapAllocator>* apList, const ActorHandle& ahActor,
                   TESForm* apOwner);

// src: PC_PDB_2019 (class and member names)
class BGSDynamicPersistenceManager {
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abAllowActors);
};

// src: PC_PDB_2019 0x14018c160
bool BGSDynamicPersistenceManager::DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abAllowActors)
{
    bool bStillPromoted = true;
    if (apRef && apRef->CanBePromoted()) {
        ScopedMemoryContext context(100);
        BSAutoLock<BSSpinLock> kLocker(PromoteLock);
        Actor* pActor = apRef->ucFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : nullptr;
        if (pActor && !abAllowActors && (!pSaveLoadGame->GetBit1() || pSaveLoadGame->GetBit3())) {
            BSTArray_Add_QueuedDemote(&QueuedActorDemoteA, pActor->GetActorHandle(), apOwner);
        } else if (apRef->pExtraList->RemovePromotedRefOwner(apOwner)) {
            apRef->RemoveChange(0x2000000);
            bool bDelete = false;
            if (!apRef->GetPermanentlyPersistent()) {
                if (apRef->IsCreated() && !apRef->Get3D()) {
                    if (apRef->eModelState != 1) {
                        bDelete = true;
                    }
                }
                TESObjectCELL* pCell = apRef->pParentCell;
                if (!pCell || pCell->cCellState == 0) {
                    pSaveLoadGame->UnloadForm(apRef, false);
                    bDelete = true;
                }
                apRef->SetRefPersists(false);
                if (bDelete) {
                    if (apRef->pParentCell) {
                        apRef->pParentCell->RemoveReference(apRef);
                    }
                    DeferredDeleter::Add(apRef->GetHandle());
                }
                bStillPromoted = false;
            }
        }
    }
    return !bStillPromoted;
}
}   // namespace ns_BGSDynamicPersistenceManager_DemoteReference

// @f4 0x14018c340  shared/misc/BGSDynamicPersistenceManager.cpp:477
namespace ns_BGSDynamicPersistenceManager_DemoteQueuedActors {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
    void clear()
    {
        if (data)
            size = 0;
    }
};

// src: reasoned name (an actor queued for demotion and the form that owns its persistence)
struct QueuedActorDemote
{
    BSPointerHandle<Actor> hActor;  // 00
    TESForm* pOwner;                // 08
};

// src: PC_PDB_2019 (PromoteLock)
extern BSSpinLock PromoteLock;
// src: PC_PDB_2019 (QueuedActorDemoteA)
extern BSTArray<QueuedActorDemote> QueuedActorDemoteA;

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager; 0x28 bytes, only the functions used here)
class BGSDynamicPersistenceManager
{
public:
    // src: PC_PDB_2019 0x14018c160
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apOwner, bool abForce);
    void DemoteQueuedActors();
};

// src: PC_PDB_2019 0x14018c340
// Demotes every queued actor that still exists, then empties the queue.
void BGSDynamicPersistenceManager::DemoteQueuedActors()
{
    if (QueuedActorDemoteA.size)
    {
        // Hold the promotion lock while the queue is processed.
        BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(PromoteLock);
        for (uint32_t i = 0; i < QueuedActorDemoteA.size; ++i)
        {
            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer compiles to different code (16 bytes shorter).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(QueuedActorDemoteA[i].hActor));
            // Demote it with the form that owns it; the holder drops the reference afterwards.
            if (spactor)
                DemoteReference(spactor, QueuedActorDemoteA[i].pOwner, true);
        }
        // Empty the queue.
        QueuedActorDemoteA.clear();
    }
}
}   // namespace ns_BGSDynamicPersistenceManager_DemoteQueuedActors

// @f4 0x14018c5b0  shared/misc/BGSDynamicPersistenceManager.cpp:519
namespace ns_BGSDynamicPersistenceManager_Pause {
class IOManager;
extern IOManager *pIOManager_2;
enum BS_TASK_STATE : long { TASK_QUEUED = 0, TASK_FINISHED = 5 };
class IOTask {
public:
  virtual ~IOTask();
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile long iRefCount;
  BS_TASK_STATE eState;
  const bool bPausable;
  void DecRef() {
    unsigned count = _InterlockedDecrement(&iRefCount);
    if (count == 0)
      delete this;
  }
};
extern bool IOManager_TryCancelTask(IOManager *, IOTask *, void *);
extern void IOManager_WaitForTask(IOManager *, IOTask *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
class QueuedPromoteReferencesTask : public IOTask {};
struct TaskPtr {
  QueuedPromoteReferencesTask *ptr;
  TaskPtr(const TaskPtr &other) : ptr(other.ptr) {
    QueuedPromoteReferencesTask *task = other.ptr;
    if (task)
      _InterlockedIncrement(&task->iRefCount);
    ptr = task;
  }
  ~TaskPtr() {
    QueuedPromoteReferencesTask *task = ptr;
    if (task)
      task->DecRef();
  }
};
struct HeapTasks : BSTArrayHeapAllocator, BSTArrayBase {};
extern unsigned BSTArray_NiPointer_QueuedPromoteReferencesTask_BSTArrayHeapAllocator_Add(HeapTasks *, const TaskPtr &);
struct BSScrapArrayAllocator {
  ScrapHeap* heap;
  TaskPtr *data;
  unsigned capacity;
  void Deallocate();
};

struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
template <class T> struct ArrayIterator : ArrayIteratorBase {
  T *p;
  ArrayIterator(T *p) : p(p) {}
  T &operator*() const { return *p; }
  T *operator->() const { return p; }
  bool operator!=(T *other) const { return p != other; }
  ArrayIterator &operator++() {
    ++p;
    return *this;
  }
};
struct ScrapTasks;
extern void BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(ScrapTasks *, const HeapTasks &);
struct ScrapTasks : BSScrapArrayAllocator, BSTArrayBase {
  struct Functor {
    const void *table;
    BSScrapArrayAllocator *alloc;
  };
  ScrapTasks(unsigned n) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &f, n, 8);
  }
  ScrapTasks(const HeapTasks &array) { BSTArray_ctor_NiPointer_QueuedPromoteReferencesTask_BSScrapArrayAllocator(this, array); }
  ~ScrapTasks() {
    if (data) {
      TaskPtr *p = data;
      if (size) {
        size_t n = size;
        do {
          p->~TaskPtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  ArrayIterator<TaskPtr> begin() const {
    TaskPtr *start = data;
    if (!size)
      start = 0;
    return start;
  }
  TaskPtr *end() const {
    if (!size)
      return 0;
    return data + size;
  }
  void add(const TaskPtr &value) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned i =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f), capacity, 8);
    f.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u)
      new (data + i) TaskPtr(value);
  }
};
class BGSDynamicPersistenceManager {
public:
  HeapTasks TaskArray;
  BSSpinLock TaskArrayLock;
  volatile long iPauseCount;
  void Pause();
};
// src: PC_PDB_2019 0x14018c5b0
void BGSDynamicPersistenceManager::Pause() {
  if (_InterlockedIncrement(&iPauseCount) != 1)
    return;
  ScrapTasks runningTaskArray(TaskArray.size);
  {
    TaskArrayLock.Lock();
    ScrapTasks currentTaskArray(TaskArray);
    TaskArrayLock.Unlock();
    auto it = currentTaskArray.begin();
    TaskPtr *end = currentTaskArray.end();
    for (; it != end; ++it) {
      TaskPtr &task = *it;
      if (IOManager_TryCancelTask(pIOManager_2, task.ptr, 0)) {
        IOTask *current = task.ptr;
        BS_TASK_STATE state = current->eState;
        if (state != TASK_FINISHED) {
          _InterlockedCompareExchange(
              reinterpret_cast<long *>(&current->eState), TASK_QUEUED, state);
          BSAutoLock<BSSpinLock> guard(TaskArrayLock);
          BSTArray_NiPointer_QueuedPromoteReferencesTask_BSTArrayHeapAllocator_Add(&TaskArray, task);
          continue;
        }
      }
      runningTaskArray.add(task);
    }
  }
  auto wait = runningTaskArray.begin();
  TaskPtr *last = runningTaskArray.end();
  for (; wait != last; ++wait)
    IOManager_WaitForTask(pIOManager_2, wait->ptr);
}
}   // namespace ns_BGSDynamicPersistenceManager_Pause
