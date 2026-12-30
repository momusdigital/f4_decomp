// Functions of game/ai/RefrInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/SyncQueueObj.h"
#include "NiPoint3A.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"
#include "types/LOADED_REF_DATA.h"
#include "OBJ_REFR.h"

// @f4 0x140f1c740  game/ai/RefrInteraction.cpp:427
namespace ns_RefrInteraction_IsInteractionTarget {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};



// An actor's interaction with a reference.  src: PC_PDB_2019 RefrInteraction
class RefrInteraction : public SyncQueueObj {
public:
    bool IsInteractionTarget(const TESObjectREFR* apTargetRefr) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};

// Tells whether the reference is this interaction's target.
// src: PC_PDB_2019 0x140f1c740
bool RefrInteraction::IsInteractionTarget(const TESObjectREFR* apTargetRefr) const
{
    return apTargetRefr && apTargetRefr == BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hTargetRefr);
}
}   // namespace ns_RefrInteraction_IsInteractionTarget

// @f4 0x140f1c960  game/ai/RefrInteraction.cpp:240
namespace ns_RefrInteraction_GetTargetAsActor {

class Actor;
class TESObjectREFR
{
public:
    virtual void vf00();
    char pad08[0x12];
    unsigned char cFormType;            // +0x1a
    char pad1b[0x5];
    BSHandleRefObject handleRefObject;  // +0x20
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->handleRefObject.IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->handleRefObject.DecRefCount(); }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            if (rhs.m_pObject)
                rhs.m_pObject->handleRefObject.IncRefCount();
            m_pObject = rhs.m_pObject;
            if (pOld)
                pOld->handleRefObject.DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspPointer) throw();
};


class RefrInteraction : public SyncQueueObj
{
public:
    BSPointerHandle<Actor> hActor;          // +0x10
    BSPointerHandle<TESObjectREFR> hTarget; // +0x14
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
};

bool RefrInteraction::GetTargetAsActor(NiPointer<Actor>& arspActor) const
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    arspActor = NiPointer<Actor>(sptarget ? sptarget->AsActor() : 0);
    return arspActor != 0;
}
}   // namespace ns_RefrInteraction_GetTargetAsActor

// @f4 0x140f1d170  game/ai/RefrInteraction.cpp:414
namespace ns_RefrInteraction_EndInteractionFinalize {
struct BSReadLock;
void BSReadWriteLock_LockForRead(BSReadLock* lock);
void BSReadWriteLock_UnlockRead(BSReadLock* lock);

struct ReadGuard {
    __forceinline explicit ReadGuard(BSReadLock* lock) : lock(lock) {
        BSReadWriteLock_LockForRead(lock);
    }
    __forceinline ~ReadGuard() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadLock* lock;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);
    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual void QInteractMethod();
    virtual void CanInteractionTeleport();
    virtual void InitHavok();
    virtual void GetFurnMarkerIndex();
    virtual void AssignInteractionImpl();
    virtual void CanBeginInteractionImpl();
    virtual void SyncImpl();
    virtual void DesyncImpl();
    virtual void SaveGameImpl();
    virtual void LoadGameImpl();
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void Update();

    volatile long refCount;
};

struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline ~NiPointer() {
        NiRefObject* current = object;
        if (current && !_InterlockedDecrement(&current->refCount)) {
            current->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct BaseExtraList {
    bool BaseExtraList_HasExtra(uint8_t keyword);
};

struct ExtraDataList {
    uint8_t unk00[8];
    BaseExtraList ExtraData;
    uint8_t unk09[0x17];
    BSReadLock* ExtraRWLock;
};

struct TESObjectREFR {
    bool TESObjectREFR_GetInteraction(NiPointer* out);
    void RefrInteraction_EndInteractionFinalize();

    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

// Updates the linked object when the record has keyword 0xa9.
void TESObjectREFR::RefrInteraction_EndInteractionFinalize() {
    ExtraDataList* current = spExtraList;
    bool hasKeyword;
    {
        ReadGuard guard(reinterpret_cast<BSReadLock*>(reinterpret_cast<uint8_t*>(current) + 0x20));
        hasKeyword = current->ExtraData.BaseExtraList_HasExtra(0xa9);
    }
    if (hasKeyword) {
        NiPointer linked;
        if (TESObjectREFR_GetInteraction(&linked)) {
            linked.object->Update();
        }
    }
}
}   // namespace ns_RefrInteraction_EndInteractionFinalize

// @f4 0x140f1d730  game/ai/RefrInteraction.cpp:217
namespace ns_RefrInteraction_GetTargetHas3D {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x458 are not used here
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    // src: PC_PDB_2019 (TESObjectREFR::Get3D, vtable slot 0x460)
    virtual class NiAVObject* Get3D() const;

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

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

class TESBoundObject;
class BGSInventoryList;



// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140f1d730Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140f1d730SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140f1d730Array<void*> actorValueSinks;
    Unknown140f1d730Array<void*> actorValuePendingRegisters;
    Unknown140f1d730Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140f1d730SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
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
// src: PC_PDB_2019 0x14000ac90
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



// An actor's interaction with a reference.  src: PC_PDB_2019 RefrInteraction
class RefrInteraction : public SyncQueueObj {
protected:
    bool GetTargetHas3D() const;

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};

// Whether the target reference exists and has its 3D loaded.
// src: PC_PDB_2019 0x140f1d730
bool RefrInteraction::GetTargetHas3D() const
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTargetRefr, sptarget);
    return sptarget && sptarget->Get3D();
}
}   // namespace ns_RefrInteraction_GetTargetHas3D

// @f4 0x140f1d7b0  game/ai/RefrInteraction.cpp:91
namespace ns_RefrInteraction_ClearHelper {
class ExtraDataList;
class RefrInteraction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the reference policy of BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; none of its virtual functions is used here)
class TESFileArray;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    // src: PC_PDB_2019 (TESObjectREFR: the extra data list, a BSTSmartPointer<ExtraDataList>, at 100)
    BSTSmartPointer<ExtraDataList> spExtraList;    // 100
    uint64_t unk108;                        // 108
};



// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }
    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;     // 00

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks an actor up by handle; a pointer that is not null carries one added reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x1400995b0
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& aspInteraction);
};

// src: PC_PDB_2019 (SyncQueueObj, the base of RefrInteraction at 0)
class SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 0: the scalar deleting destructor; 1 frees the memory)
    virtual void DeleteThis(unsigned int auiFlags);   // 00
    virtual void QueuedSync(); virtual void GetTargetActorHandle(); virtual void QInteractMethod(); virtual void CanInteractionTeleport(); virtual void InitHavok();
    virtual void GetFurnMarkerIndex();

    // src: reasoned name (drops one reference and deletes the object with the last one)
    // Q14: the deleting destructor is called through its slot; delete this adds a null test the game does not have.
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (RefrInteraction; 0x20 bytes)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 7: hands back the interaction this one is assigned to)
    virtual void AssignInteractionImpl(BSTSmartPointer<RefrInteraction>& arspInteraction);   // 07
    virtual void CanBeginInteractionImpl(); virtual void SyncImpl();
    // src: reasoned name (virtual slot 0a: ends the synchronised part of the interaction)
    virtual void DesyncImpl(bool abEventSent, bool abClear);   // 0a

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;                  // 10
    BSPointerHandle<TESObjectREFR> hTargetRefr;     // 14
    bool bSynced;                                   // 18

private:
    void ClearHelper(bool abEventSent);
};

// The handle that refers to nothing.
extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140f1d7b0
void RefrInteraction::ClearHelper(bool abEventSent)
{
    // End the synchronised part first.
    DesyncImpl(abEventSent, true);

    // The actor no longer takes part in an interaction.
    // Q14: the looked-up pointer is copied into a holder that keeps it as a member and owns the release; a holder
    // with a destructor handed straight to the lookup keeps the actor in another register.
    // Q14: the handle is read through a getter that returns a copy; passing the member itself by reference
    // compiles to a smaller function without the copy on the stack.
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(GetActorHandle()));
    if (spactor)
        spactor->spExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>());

    // Drop the interaction this one is assigned to.
    {
        BSTSmartPointer<RefrInteraction> spInteraction;
        AssignInteractionImpl(spInteraction);
    }

    // Forget the actor and the target.
    hActor.m_handle = BSUntypedPointerHandle_21_5_hNull;
    hTargetRefr.m_handle = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_RefrInteraction_ClearHelper

// @f4 0x140f1dc80  game/ai/RefrInteraction.cpp:161
namespace ns_RefrInteraction_lambda_e333792d_operator_call {
class TESWorldSpace;
struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<T,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; none of its virtual functions is used here)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (TESObjectCELL, a TESForm)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (form flag 0x2000 of a cell: the cell that holds the actors of a worldspace that fly
    // far from the loaded area)
    bool IsSkyCell() const { return (formFlags >> 13) & 1; }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldSpace() const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};


// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    // src: modding-community layout (the fly state sits in bits 14 to 16 of the first flag word)
    uint32_t GetFlyState() const { return (uiFlags08 >> 14) & 7; }

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: reasoned name (the player character as a reference)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (SyncQueueObj, the base of RefrInteraction at 0)
class SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 0: the scalar deleting destructor)
    virtual void DeleteThis(unsigned int auiFlags);   // 00

    // src: reasoned name (adds one reference)
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (RefrInteraction; 0x20 bytes)
class RefrInteraction : public SyncQueueObj
{
    friend struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5;

public:
    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }
    // src: reasoned name (the handle of the reference the actor interacts with)
    BSPointerHandle<TESObjectREFR> GetTargetHandle() const { return hTargetRefr; }

    BSPointerHandle<Actor> hActor;                  // 10
    BSPointerHandle<TESObjectREFR> hTargetRefr;     // 14
    bool bSynced;                                   // 18

private:
    // src: PC_PDB_2019 0x140f1d7b0
    void ClearHelper(bool abEventSent);
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (TaskQueueInterface; its members are not used here)
class TaskQueueInterface
{
public:
    // src: PC_PDB_2019 0x140d5fdd0
    void QueueRemoveFromSkyCell(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: reasoned name (the task queue the game hands its deferred jobs to)
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// src: PC_PDB_2019 (NiPointer<T>)
// Owns one reference: it is dropped when the pointer goes out of scope.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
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

    T* m_pObject;
};

// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
// src: modding-community layout (the handle bits at 0, the object at 8)
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (the Actor instance) and 0x14000ac90 (the TESObjectREFR instance)
    // Looks the object up by handle; the handle is left alone. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/RefrInteraction.cpp: one reference captured by value)
struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5
{
    TESObjectREFR* apRef;

    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> aspInteraction) const;
};

// src: PC_PDB_2019 0x140f1dc80
BSContainer::ForEachResult lambda_e333792d86dc21fcea4eec1ed8ab9cd5::operator()(
    BSTSmartPointer<RefrInteraction> aspInteraction) const
{
    // The actor's reference lives until the end of the function.
    NiPointer<Actor> spactor;
    if (aspInteraction)
    {
        // Look up the actor and the target of the interaction.
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aspInteraction->GetActorHandle(), spactor);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspInteraction->GetTargetHandle(),
            sptarget);

        // The other party: the target, or else the captured reference when it is not the actor itself.
        Actor* pOtherActor = 0;
        TESObjectREFR* pOther = sptarget;
        if (spactor && !sptarget && apRef->formID != spactor->formID)
            pOther = apRef;
        if (pOther)
        {
            if (pOther->formType == 0x41)
                pOtherActor = static_cast<Actor*>(pOther);
        }
        // An actor other than the player that leaves an interaction with a flying actor while it is in the sky
        // cell of its worldspace is taken out of the sky cell.
        if (spactor && spactor != TESObjectREFR_pPlayerRefr && pOtherActor && pOtherActor->GetFlyState() != 0 &&
            spactor->GetWorldSpace() && spactor->parentCell && spactor->parentCell->IsSkyCell())
            TaskQueueInterface_pInstance->QueueRemoveFromSkyCell(aspInteraction->GetActorHandle());

        // End the interaction.
        aspInteraction->ClearHelper(false);
    }
    // Go on with the next interaction.
    return BSContainer::kContinue;
}
}   // namespace ns_RefrInteraction_lambda_e333792d_operator_call
