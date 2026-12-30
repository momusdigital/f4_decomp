// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "NiBound.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "ENUM_FORM_ID.h"
#include <float.h>
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "TESObjectREFR.h"
#include <type_traits>
#include <utility>
#include "BSTArray_inst.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiTObjectArray.h"
#include "NiExtraData.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/ArrayEqualFunctor.h"
#include "shared/BSTArrayIterator.h"
#include "SEX.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "NiPoint3A.h"
#include "shared/TESObjectWEAP.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/TESDataHandler.h"
#include "NiObjectNET.h"
#include "BSTSingletonImplicit.h"
#include "hknpCollisionTypes.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ContainerItemExtra.h"
#include "types/BaseExtraList.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/TESRace.h"
#include "types/BipedAnim.h"
#include "types/BGSOutfit.h"
#include "types/BGSInventoryItem.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESContainer.h"
#include "types/BGSKeywordForm.h"
#include "types/TESObjectCELL.h"
#include "types/BSLight.h"
#include "types/NiCollisionObject.h"
#include "types/MagicCaster.h"
#include "types/BGSPrimitive.h"
#include "types/NiCamera.h"
#include "types/ExtraLock.h"
#include "types/TeleportPath.h"
#include "types/BGSLocation.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESObject.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/ScrapHeap.h"
#include "types/NiControllerManager.h"
#include "types/NiExtraDataContainer.h"
#include "types/BGSBaseAlias.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BGSEquipSlot.h"
#include "types/NiNode.h"
#include "types/REF_ACTIVATE_DATA.h"
#include "enums/BSContainer.h"
#include "enums/COL_LAYER.h"
#include "enums/FLY_STATE.h"

// @f4 0x1403eb950  shared/tesforms/world/TESObjectREFR.cpp:634
namespace ns_TESObjectREFR_Predestroy {
class TESActorBase;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class ExtraDataList;
class TESObjectREFR;
class ProcessLists {
public:
  void ReferDestructorNullOut(TESObjectREFR*);
  void NullOutTargetRef(TESObjectREFR*, bool);
  void NullOutActorInCrimeList(TESObjectREFR*);
  void RemoveReferenceMuzzleFlash(TESObjectREFR*);
};
class NavMeshObstacleManager {
public:
  void RemoveObstacleForReference(TESObjectREFR*);
  void OnDoorRemove(TESObjectREFR*);
};
class PlayerCharacter { public: void RemoveAllActionsForObject(TESObjectREFR*); };
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
struct REF_ACTIVATE_DATA { Handle hRef; float fDelay; };
typedef BSSimpleList<REF_ACTIVATE_DATA*> ActivateList;
class ExtraDataList {
public:
  ActivateList* GetActivateParentList() const;
  ActivateList* GetActivateRefChildren();
  void CleanUpLinkedRefs(TESObjectREFR*, bool);
  void RemoveActivateRefChild(TESObjectREFR*);
  void RemoveActivateParent(TESObjectREFR*);
  TESActorBase* GetLevCreaOriginalBase() const;
  TESObjectCELL* GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL*);
};
class BSDoorHavokController { public: static void ReleaseDoor(TESObjectREFR*); };
class Script { public: static void RemoveDelayedScriptActionReference(TESObjectREFR*); };
class BGSDestructibleObjectForm { public: static void RemoveDestructibleObject(TESObjectREFR*); };
class RefrInteraction { public: static void ClearAllInteractions(TESObjectREFR&); };
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern PlayerCharacter* pPlayer_2;
class TESDataHandler {
public:
  char handlerState[0x100d];
  bool bClearingData;
  bool IsFormIDCreated(unsigned);
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TES *tes_2;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;
  bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
protected:
  void UpdateDynamicNavmesh(bool);
  void FreeLoadedData();
public:
  virtual void SetDelete(bool);
  virtual void Predestroy();
};
static inline bool IsReverting() { return ((BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) != 0; }
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }

};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;


// src: PC_PDB_2019 0x1403eb950
void TESObjectREFR::Predestroy() {
  if (bPredestroyed) return;
  if (!Flag(14)) {
    BSDoorHavokController::ReleaseDoor(this);
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData) {
      Script::RemoveDelayedScriptActionReference(this);
      if ((iFormFlags & 0x40000) && cFormType != 0x41) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ReferDestructorNullOut(this);
        pPlayer_2->RemoveAllActionsForObject(this);
        BSTSingletonSDMBase_pinstanceS_ProcessLists->NullOutTargetRef(this, true);
        BSTSingletonSDMBase_pinstanceS_ProcessLists->NullOutActorInCrimeList(this);
        BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveReferenceMuzzleFlash(this);
      }
    }
    if (Flag(24)) BGSDestructibleObjectForm::RemoveDestructibleObject(this);
  }
  if (Flag(3)) {
    spExtraList->CleanUpLinkedRefs(this, true);
    ActivateList* parent = spExtraList->GetActivateParentList();
    while (parent && (parent->m_pkNext || parent->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(parent->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateRefChild(this);
      parent = parent->m_pkNext;
    }
    ActivateList* child = spExtraList->GetActivateRefChildren();
    while (child && (child->m_pkNext || child->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(child->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateParent(this);
      child = child->m_pkNext;
    }
  }
  RefrInteraction::ClearAllInteractions(*this);
  TESObjectREFR::SetDelete(true);
  if (data.pObjectReference && BSTSingletonSDMBase_pinstanceS_TESDataHandler &&
      BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(data.pObjectReference->iFormID) && IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && TESDataHandler_bHotLoading && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) && tes_2->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting()) RemoveLight(false);
  TESObjectCELL* persistentCell = spExtraList->GetPersistentCell();
  if (persistentCell) spExtraList->SetPersistentCell(persistentCell);
  methods()->Set3D(this, 0, true);
  methods()->DestroyInventoryList(this);
  if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager && data.pObjectReference) {
    if (GetObstacle()) BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->RemoveObstacleForReference(this);
    if (data.pObjectReference->cFormType == 0x20) BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorRemove(this);
  }
  UpdateDynamicNavmesh(false);
  data.pObjectReference = 0;
  pParentCell = 0;
  FreeLoadedData();
  bPredestroyed = true;
}
}   // namespace ns_TESObjectREFR_Predestroy

// @f4 0x1403edd80  shared/tesforms/world/TESObjectREFR.cpp:2327
namespace ns_TESObjectREFR_GetEditorLocation_NiPoint3 {

struct ExtraDataList
{
    void* unk00;
    uint8_t lookup[0x18];
    BSReadWriteLock ExtraRWLock;
};

struct Record
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Object
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x25];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* related;
};

struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct TESObjectREFR
{
    void** vtbl;
    uint8_t unk08[0xb0];
    Object* pParentCell;
    uint32_t data_Angle_x;
    uint32_t data_Angle_y;
    uint32_t data_Angle_z;
    uint32_t unkCC;
    uint32_t data_Location_x;
    uint32_t data_Location_y;
    uint32_t data_Location_z;
    uint8_t unkDC[0x24];
    ExtraDataList* spExtraList;
};

typedef Object* (*GetObjectFn)(TESObjectREFR*);

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
Object* ExtraDataList_GetStartingWorldOrCell(ExtraDataList* manager);
void* BaseExtraList_GetExtraData(void* lookup, uint8_t kind);

struct ScopeLock
{
    explicit ScopeLock(BSReadWriteLock* lock) : ptr(lock) { BSReadWriteLock_LockForRead(ptr); }
    ~ScopeLock() { if (ptr) BSReadWriteLock_UnlockRead(ptr); }

    BSReadWriteLock* ptr;
};

bool TESObjectREFR_GetEditorLocation(TESObjectREFR* self, NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, Object** arpLocationForm, Object* apLocationForm)
{
    Object* found = ExtraDataList_GetStartingWorldOrCell(self->spExtraList);
    *arpLocationForm = found;
    if (found != 0)
        goto LocalFound;

    Object* candidate = 0;
    Object* parent = self->pParentCell;
    if (parent == 0)
        parent = ((GetObjectFn)self->vtbl[0xbe])(self);

    if (parent != 0 && (parent->flags & 1) == 0)
        candidate = (Object*)parent->related;

    *arpLocationForm = candidate;
    if (candidate != 0)
        goto LocalFound;

    Object* value = self->pParentCell;
    if (value == 0)
    {
        value = apLocationForm;
        if (value == 0)
            goto check;
        if (value->kind == 0x3f && (value->flags & 1) == 0)
            value = (Object*)value->related;
    }
    *arpLocationForm = value;

check:
    if (*arpLocationForm != 0)
        goto LocalFound;
    return false;

LocalFound:
    ExtraDataList* manager = self->spExtraList;
    BSReadWriteLock* lock = &manager->ExtraRWLock;
    Record* record;
    {
        ScopeLock guard(lock);
        record = (Record*)BaseExtraList_GetExtraData(&manager->lookup, 0xe);
    }

    if (record != 0)
    {
        arOriginalLocation.x = record->unk18;
        arOriginalLocation.y = record->unk1c;
        arOriginalLocation.z = record->unk20;
        arOriginalAngle.x = record->unk24;
        arOriginalAngle.y = record->unk28;
        arOriginalAngle.z = record->unk2c;
    }
    else
    {
        arOriginalLocation.x = self->data_Location_x;
        arOriginalLocation.y = self->data_Location_y;
        arOriginalLocation.z = self->data_Location_z;
        arOriginalAngle.x = self->data_Angle_x;
        arOriginalAngle.y = self->data_Angle_y;
        arOriginalAngle.z = self->data_Angle_z;
    }

    return true;
}
}   // namespace ns_TESObjectREFR_GetEditorLocation_NiPoint3

// @f4 0x1403edf30  shared/tesforms/world/TESObjectREFR.cpp:2078
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_UpdateCachedAttractFormFlag {
// Source: disassembly of 0x1403edf30 + shared headers BSTArray.h, BSScrapArray.h, BaseFormComponent.h,
// TESFileContainer.h, BSHandleRefObject.h, BSTEventSink.h, IAnimationGraphManagerHolder.h; layouts of TESForm,
// IKeywordFormBase and TESObjectREFR copied from TESForm.h, IKeywordFormBase.h and TESObjectREFR.h (flag-only, Q5 debt);
// IKeywordFormBase slot 2 named from the map's CollectAllKeywords overrides (TESObjectREFR's vftable slot 2 = 0x1403f6e40).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::BSTArray(unsigned int) (map); body from the disassembly
    BSTArray(uint32_t auiReserve) {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    // src: PC_PDB_2019 BSTArray<...,BSScrapArrayAllocator>::~BSTArray (map); body from the disassembly
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()); }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    T* end() { return size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size; }
};

// src: PC_PDB_2019 BSScrapArray<T>::BSScrapArray(unsigned int) (map)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};



// shared/formcomponents/ikeywordformbase.h:20 (flag-only copy of IKeywordFormBase.h)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8), as IKeywordFormBase.h
    // slot 2 (+0x10): src: PC_PDB_2019 ?CollectAllKeywords@TESObjectREFR@@UEBAXAEAV?$BSScrapArray@PEBVBGSKeyword@@@@PEBVTBO_InstanceData@@@Z (map)
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h, bases up to the last one used)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase {
public:
    void UpdateCachedAttractFormFlag();
};

// src: reasoned (keyword attract-flag test inlined into 0x1403edf30)
inline bool IsAttractKeyword(const BGSKeyword* apKeyword) {
    return apKeyword && ((unsigned char)(apKeyword->sInGameFormFlags >> 5) & 1);   // Q14: byte-truncated shift, as the disassembly reads it
}

// src: PC_PDB_2019 0x1403edf30
void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool bAttract = false;
    BSScrapArray<const BGSKeyword*> keywordA(32);
    CollectAllKeywords(keywordA, 0);
    for (const BGSKeyword* pKeyword : keywordA) {
        bAttract |= IsAttractKeyword(pKeyword);   // Q14: |= accumulate chosen for the bytes (sets the game's loop shape)
        if (bAttract)
            break;
    }
    bool bCached = (sInGameFormFlags >> 5) & 1;   // Q14: separate local chosen for the bytes (the game's compare order)
    if (bCached != bAttract)
        SetInGameFormFlags(0x20, bAttract);
}
}   // namespace ns_TESObjectREFR_UpdateCachedAttractFormFlag
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ef8a0  shared/tesforms/world/TESObjectREFR.cpp:2681
namespace ns_TESObjectREFR_InitLoadGame {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR;
class BGSScene;
class BGSInventoryList;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The object a handle points to, or null.
template <class T>
inline NiPointer<T> GetSmartPointer(const BSPointerHandle<T>& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

// src: PC_PDB_2019 (BGSLoadFormBuffer: the form's change flags at 0x40)
class BGSLoadFormBuffer
{
public:
    char cData00[0x40];
    unsigned int uiChangeFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSScene: its flags at 0x28)
class BGSScene
{
public:
    bool QIsPlaying() const { return (cSceneFlags & 1) != 0; }   // name assumed

    char cData00[0x28];
    unsigned char cSceneFlags;   // 0x28
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
    BGSScene* GetSceneExtra() const throw();
    void SetSceneExtra(BGSScene* apScene) throw();
};

// src: PC_PDB_2019 (TESForm: form flags at 0x10, form type at 0x1a)
class TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    void SetDisabled(bool abDisabled) throw();

    char cData08[8];
    unsigned int iFormFlags;              // 0x10
    char cData14[6];
    unsigned char cFormType;              // 0x1a
    char cData1b[5];
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the inventory at 0xf8 and the extra data at 0x100)
class TESObjectREFR : public TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    void DecRefCount() { kHandleRefObject.DecRefCount(); }
    void TESForm_InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();   // TESForm::InitLoadGame
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const throw();
    bool GetEnableStateInverse() const throw();   // whether the reference is enabled opposite to its enable parent
    void UpdateEnableStateChildrenFlagsRecursive() throw();

    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf8 - 0x30];
    BGSInventoryList* pInventoryList;     // 0xf8
    ExtraDataList* pExtraList;            // 0x100
};

// Finishes loading the reference from a save: its enable state from its enable parent, the extra data and inventory
// when they changed, and a stale scene.
// src: PC_PDB_2019 0x1403ef8a0
void TESObjectREFR::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_InitLoadGame(apLoadGameBuffer);
    NiPointer<TESObjectREFR> spenableParent = GetSmartPointer(GetEnableStateParent());
    if (spenableParent)
    {
        if (GetEnableStateInverse())
            SetDisabled(!spenableParent->IsDisabled());
        else
            SetDisabled(spenableParent->IsDisabled());
    }
    UpdateEnableStateChildrenFlagsRecursive();
    const TESObjectREFR* pAsActor = cFormType == 0x41 ? this : 0;   // an actor (ACHR) has more extra-data change flags
    if (apLoadGameBuffer->uiChangeFlags & (pAsActor ? 0xa6061b40 : 0xa6021f40))
        pExtraList->InitLoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x8000020) && pInventoryList)
        pInventoryList->InitLoadGame(apLoadGameBuffer);
    BGSScene* pScene = pExtraList->GetSceneExtra();
    if (pScene && !pScene->QIsPlaying())
        pExtraList->SetSceneExtra(0);
}
}   // namespace ns_TESObjectREFR_InitLoadGame

// @f4 0x1403f5d70  shared/tesforms/world/TESObjectREFR.cpp:19864
namespace ns_TESObjectREFR_HasQuestObject {
// Tests whether a reference's inventory holds a quest object: the inventory list's items are visited under its read
// lock; a reference without an inventory list has none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).



void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::lock_read (src: CommonLibF4 BSLock.h, id 1573164)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& mutex) : lock(&mutex)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

private:
    BSReadWriteLock* lock;
};

// src: PDB 1.10.155 (type, member and method names)
class HasQuestObjectFunctor
{
public:
    HasQuestObjectFunctor() : bFound(false)
    {
    }

    bool QFound() const
    {
        return bFound;
    }

    bool bFound;  // 00
};

// The inventory list's item array (CommonLibF4: BSTArray<BGSInventoryItem>).
struct InventoryItemArray
{
    uint32_t BSTArray_ForEach_HasQuestObjectFunctor(HasQuestObjectFunctor& functor) const;

    uint8_t unknown000[0x18];
};

class BGSInventoryList
{
public:
    uint8_t unknown000[0x58];
    InventoryItemArray data;  // 58
    uint8_t unknown070[0x8];
    BSReadWriteLock rwLock;   // 78
};

// src: RTTI (TESObjectREFR); the member after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    bool HasQuestObject() const;

    uint8_t unknown000[0xF8];
    BGSInventoryList* inventoryList;  // F8
};

// src: PDB 1.10.155 (function name)
bool TESObjectREFR::HasQuestObject() const
{
    HasQuestObjectFunctor hasQuestObject;
    BGSInventoryList* list = inventoryList;
    if (list) {
        {
            BSAutoReadLock locker(list->rwLock);
            list->data.BSTArray_ForEach_HasQuestObjectFunctor(hasQuestObject);
        }
        return hasQuestObject.QFound();
    }
    return false;
}
}   // namespace ns_TESObjectREFR_HasQuestObject

// @f4 0x1403f5de0  shared/tesforms/world/TESObjectREFR.cpp:19898
namespace ns_TESObjectREFR_HasAliasedObject {
// Source: disassembly of 0x1403f5de0 (and the kept loops 0x1404dc380, 0x1401afab0, 0x1401ab280) + PC_PDB_2019 layouts
// (pdb_class BGSInventoryList, BGSInventoryItem) + shared headers TESForm.h, BSTEventSource.h, BSTArray.h,
// BSReadWriteLock.h, TESObjectREFR.h base list

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;
class TESBoundObject;
namespace BGSInventoryListEvent {
    struct Event;
}

// BSTSmartPointer: the shared headers hold only some specialisations; every one has the PDB field pPtr
template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x0
};

namespace BSContainer {
    enum ForEachResult {
        FOR_EACH_STOP = 0,       // src: reasoned (0x1401ab280 returns 0 once it found its item)
        FOR_EACH_CONTINUE = 1    // src: reasoned (0x1401afab0 goes on while the functor returns 1)
    };
}

enum EXTRA_DATA_TYPE {
    EXTRA_ALIAS_INSTANCE_ARRAY = 0x88   // src: reasoned (the extra this function looks for: an aliased object)
};


class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;   // 0x0
};

// shared/misc/bgsinventoryitem.h (PDB size 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    bool HasExtra(EXTRA_DATA_TYPE eType) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};


class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template<class Functor> void ForEach(Functor& aFunctor) const
    {
        BSAutoReadLock kLock(&RWLock);
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::FOR_EACH_CONTINUE) {
                break;
            }
        }
    }

    typedef BSTArrayIterator<const BGSInventoryItem> const_iterator;
    const_iterator begin() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data)); }
    const_iterator end() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data) + DataA.size); }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    mutable BSReadWriteLock RWLock;   // 0x78
};

class TESContainer;

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; private in TESForm, not declared in TESForm.h, no map name)
BaseFormComponent* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiComponentType);

// the captures of the lambda ForEachInventoryItem hands to TESContainer::ForEachContainerObject (0x140420e50 stores them
// at +0x20 / +0x28: the scratch item, then the functor)
template<class Functor> struct ContainerObjectClosure   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;   // 0x0
    Functor& rFunctor;   // 0x8
};

class HasAliasedObjectFunctor;
// TESContainer::ForEachContainerObject<lambda in ForEachInventoryItem<HasAliasedObjectFunctor>> (named in the map; its
// lambda type cannot be spelled, so it is called through its address with the capture block)
BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_674b5da7(TESContainer* apContainer, const ContainerObjectClosure<HasAliasedObjectFunctor>& arClosure);

// TESObjectREFR.h layout, plus the member this file defines (Q5 debt: TESObjectREFR.h is flag-only)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool HasAliasedObject() const;

    // PC_PDB_2019 0x140420e50 (kept copy of the same template); body as its disassembly shows it
    template<class Functor> void ForEachInventoryItem(Functor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList) {
            pInventoryList->ForEach(arFunctor);
        } else if (!abSkipIfOriginalContainer && data.pObjectReference) {
            TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent_2(reinterpret_cast<TESForm*>(data.pObjectReference), 'CNTN'));   // Q14: TESBoundObject and TESContainer are not declared here
            if (pContainer) {
                ContainerObjectClosure<Functor> kClosure = { BGSInventoryItem::GetScratchItem(), arFunctor };
                TESContainer_ForEachContainerObject_lambda_674b5da7(pContainer, kClosure);
            }
        }
    }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "DataA");
static_assert(offsetof(BGSInventoryList, RWLock) == 0x78, "RWLock");
static_assert(sizeof(BGSInventoryItem) == 0x10, "BGSInventoryItem");

// tesobjectrefr.cpp (PC_PDB_2019 class HasAliasedObjectFunctor, size 1: bFound at 0x0; operator() is 0x140428640)
class HasAliasedObjectFunctor
{
public:
    HasAliasedObjectFunctor() : bFound(false) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
            bFound = true;
            eResult = BSContainer::FOR_EACH_STOP;
        }
        return eResult;
    }

    bool bFound;   // 0x0
};

// src: PC_PDB_2019 0x1403f5de0
bool TESObjectREFR::HasAliasedObject() const
{
    HasAliasedObjectFunctor hasAliasedObject;
    const bool bSkipIfOriginalContainer = true;   // src: reasoned
    ForEachInventoryItem(hasAliasedObject, bSkipIfOriginalContainer);
    return hasAliasedObject.bFound;
}
}   // namespace ns_TESObjectREFR_HasAliasedObject

// @f4 0x1403f5fa0  shared/tesforms/world/TESObjectREFR.cpp:13420
namespace ns_TESObjectREFR_AddAddonNodes {
struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
class NiNode;
class NiLight;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual NiNode* IsNode();                // 0x20
    virtual const NiNode* IsNode() const;    // 0x18
};

class NiTimeController;
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                 // 0x28
    unsigned char pad_0030[0xd8];
    unsigned __int64 m_uFlags;        // 0x108
    unsigned __int64 uiUserData;
    float fFadeAmount;
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSValueNode : public NiNode
{
public:
    unsigned char pad_0140[4];
    int iValue;   // 0x144
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
    virtual const char* GetModel();   // 0x38
    BSFixedString cModel;   // 0x08
};

class TESObjectLIGH
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0x154 - 0x78];
    unsigned int uiFlags;     // 0x154
    bool IsPortalStrict() const { return ((uiFlags >> 5) & 1) != 0; }
};

class BGSAddonNode
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0xb8 - 0x78];
    TESObjectLIGH* pLight;    // 0xb8
    unsigned char pad_00c0[2];
    unsigned char ucFlags;    // 0xc2
};

namespace BSModelDB { namespace DBTraits {
struct ArgsType
{
    ArgsType() : pTexSub(0)
    {
        b0 = 0; b1 = 0; b2 = 1; b3 = 1; b4 = 0; b5 = 1;
    }
    void* pTexSub;
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
};
} }

extern const NiRTTI BSValueNode_ms_RTTI;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

BGSAddonNode* TESDataHandler_GetAddonNode(TESDataHandler* apThis, unsigned int auiIndex);
NiLight* TESObjectLIGH_GenDynamic(TESObjectLIGH* apThis, void* apRef, NiAVObject* apNode, bool a, bool b, bool c, void* p, float f, bool d);
struct AddonLightVisitor { BGSAddonNode** ppaddonNode; };
void BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d(NiAVObject* apRoot, AddonLightVisitor& arFunc);
const char* BSFixedString_QString(const BSFixedString* apThis);
unsigned int BSFixedString_QLength(const BSFixedString* apThis);
NiObject* NiObject_Clone(NiObject* apThis);
NiControllerManager* NiControllerManager_GetNiControllerManager(const NiObjectNET* apObject);
int BSModelDB_Demand(const char* apPath, NiPointer<NiNode>& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);

inline bool IsKindOf(const NiObject* apObj, const NiRTTI* apRTTI)
{
    const NiRTTI* pRTTI = apObj->GetRTTI();
    while (pRTTI)
    {
        if (pRTTI == apRTTI)
            return true;
        pRTTI = pRTTI->m_pkBaseRTTI;
    }
    return false;
}

class TESObjectREFR
{
public:
    static bool AddAddonNodes(NiNode* apNode);
};

// vtable helpers
class NiNodeCalls : public NiNode
{
public:
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers();
    virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled);   // 0x168
    virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // 0x1d0
    virtual void InsertChildAt(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0();
    virtual void DetachChildAt(unsigned int auiIndex);   // 0x1f8
};

// src: PC_PDB_2019 0x1403f5fa0
bool TESObjectREFR::AddAddonNodes(NiNode* apNode)
{
    if (!apNode)
        return false;
    NiNodeCalls* pNode = static_cast<NiNodeCalls*>(apNode);
    bool bAdded = false;
    if (IsKindOf(apNode, &BSValueNode_ms_RTTI))
    {
        BGSAddonNode* paddonNode = TESDataHandler_GetAddonNode(BSTSingletonSDMBase_pinstanceS_TESDataHandler, static_cast<BSValueNode*>(apNode)->iValue);
        if (paddonNode)
        {
            for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild && (!NiControllerManager_GetNiControllerManager(pChild) || !paddonNode->pLight))
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && BSFixedString_QString(&pChildNode->m_kName) && !strncmp(BSFixedString_QString(&pChildNode->m_kName), "BASE", 4))
                        static_cast<NiNodeCalls*>(pChildNode)->DetachChildAt(i);
                }
            }
            if (BSFixedString_QLength(&paddonNode->kModel.cModel) && !(paddonNode->ucFlags & 1))
            {
                BSModelDB::DBTraits::ArgsType argstype;
                NiPointer<NiNode> spnode;
                if (BSModelDB_Demand(paddonNode->kModel.GetModel(), spnode, argstype) == 0)
                {
                    NiAVObject* pClone = static_cast<NiAVObject*>(NiObject_Clone(spnode.m_pObject));
                    pNode->AttachChild(pClone, true);
                    bAdded = true;
                }
            }
            TESObjectLIGH* pLight = paddonNode->pLight;
            if (pLight)
            {
                if (pLight->IsPortalStrict())
                {
                    if (bAdded)
                        pNode->SetAppCulled(true);
                }
                else
                {
                    if (BSFixedString_QLength(&pLight->kModel.cModel))
                    {
                        BSModelDB::DBTraits::ArgsType argstype;
                        NiPointer<NiNode> spnode;
                        BSModelDB_Demand(pLight->kModel.GetModel(), spnode, argstype);
                        NiAVObject* pClone = static_cast<NiAVObject*>(NiObject_Clone(spnode.m_pObject));
                        pNode->AttachChild(pClone, true);
                    }
                    NiLight* pkLight = TESObjectLIGH_GenDynamic(pLight, 0, apNode, false, false, false, 0, 0.0f, false);
                    AddonLightVisitor kVisitor = { &paddonNode };
                    BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d((NiAVObject*)pkLight, kVisitor);
                }
            }
        }
    }
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiNode* pChildNode = pChild->IsNode();
            if (pChildNode)
                bAdded |= AddAddonNodes(pChildNode);
        }
    }
    if (bAdded)
    {
        apNode->m_uFlags |= 2;
        apNode->m_uFlags &= ~0x10ULL;
    }
    return bAdded;
}
}   // namespace ns_TESObjectREFR_AddAddonNodes

// @f4 0x1403f6b80  shared/tesforms/world/TESObjectREFR.cpp:13996
namespace ns_TESObjectREFR_GetMapNameForLocation {
extern __declspec(thread) uint32_t etMemContextS;

struct TLSScope
{
    TLSScope(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~TLSScope() { etMemContextS = saved; }
    uint32_t saved;
};


class BGSLocalizedString
{
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
    void* pData;
};

class TESWorldSpace
{
public:
    const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& arPos) const;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x28];
    BGSLocalizedString kFullName;
    char pad30[0x10];
    unsigned short cCellFlags;
    char pad42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern unsigned int BGSLocalizedString_QEmptyString_local_static_guard;
extern BGSLocalizedString BGSLocalizedString_QEmptyString_empty;
extern "C" void __cdecl atexit_BGSLocalizedString_QEmptyString_empty();

static const BGSLocalizedString& EmptyMapName()
{
    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1))
    {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        ::new (&BGSLocalizedString_QEmptyString_empty) BGSLocalizedString("");
        atexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    return BGSLocalizedString_QEmptyString_empty;
}

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf032();
    virtual void vf033();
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
    virtual void vf04c();
    virtual void vf04d();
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
    virtual void vf070();
    virtual void vf071();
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
    virtual void vf08b();
    virtual void vf08c();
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
    virtual void vf0a1();
    virtual void vf0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf0b3();
    virtual void vf0b4();
    virtual void vf0b5();
    virtual void vf0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;

    const BGSLocalizedString& GetMapNameForLocation() const;

    char pad08[0xb8 - 8];
    TESObjectCELL* pParentCell;
    char padc0[0x10];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 0x1403f6b80
const BGSLocalizedString& TESObjectREFR::GetMapNameForLocation() const
{
    TLSScope kScope(0x42);
    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->kFullName;
    TESObjectCELL* pCell = pParentCell;
    if (!pCell)
        pCell = GetSaveParentCell();
    const BGSLocalizedString* pName;
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
        pName = &pCell->pWorldSpace->GetMapNameForLocation(kLocation);
    else
        pName = &EmptyMapName();
    return *pName;
}
}   // namespace ns_TESObjectREFR_GetMapNameForLocation

// @f4 0x1403f6c70  shared/tesforms/world/TESObjectREFR.cpp:16602
namespace ns_TESObjectREFR_GetActorBone {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

void* BSUtilities_GetObjectByName(void* node, const BSFixedString& name, bool a, bool b);

struct TESObjectREFR
{
    void* TESObjectREFR_GetActorBone(NiAVObject* node, const char* name);
};

// Looks the name up under the node.
void* TESObjectREFR::TESObjectREFR_GetActorBone(NiAVObject* apRoot, const char* apSearch)
{
    return BSUtilities_GetObjectByName(apRoot, BSFixedString(apSearch), true, true);
}
}   // namespace ns_TESObjectREFR_GetActorBone

// @f4 0x1403f6e40  shared/tesforms/world/TESObjectREFR.cpp:9453
namespace ns_TESObjectREFR_CollectAllKeywords {
// TESObjectREFR::CollectAllKeywords (0x1403f6e40): gathers every keyword of the reference: its instance data's or base
// object's keywords, the keywords of the aliases that hold it, then the keyword overrides of its extra data.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class TESBoundObject;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(const T& arItem);    // AddUnique
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V28();
    virtual void V30();
    virtual BGSKeyword* GetDefaultKeyword() const;      // 38

    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    // Adds this form's keywords and its default keyword.
    __forceinline void CollectKeywords(BSScrapArray<const BGSKeyword*>& arKeywords) const
    {
        const BGSKeyword* pKeyword;
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            pKeyword = ppKeywords[i];
            if (pKeyword)
                arKeywords.AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(pKeyword);
        }
        if (BGSKeyword* pDefault = GetDefaultKeyword())
        {
            pKeyword = pDefault;
            arKeywords.AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(pKeyword);
        }
    }

    char cPad08[0x10 - 0x08];
    BGSKeyword** ppKeywords;    // 10
    uint32_t uiNumKeywords;     // 18
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;     // 08
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};



// The aliases that hold a reference.  type 0x88
class ExtraAliasInstanceArray
{
public:
    struct ALIAS_INSTANCE
    {
        void* pQuest;                       // 00
        const BGSBaseAlias* pAlias;         // 08
        void* pInstancedPackages;           // 10
    };

    char cPad00[0x18];
    BSTArray<ALIAS_INSTANCE> Aliases;       // 18
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kExtraRWLock));
        return kExtraList.GetExtraData(aucType);
    }
    void ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arKeywords) const;

    char cPad00[0x08];
    BaseExtraList kExtraList;               // 08
    BSReadWriteLock kExtraRWLock;           // 20
};

// Alias keywords hash the alias pointer itself.
template <>
struct BSTScatterTableDefaultHashPolicy<const BGSBaseAlias*>
{
    unsigned int operator()(const BGSBaseAlias* const& kKey) const { return (unsigned int)((unsigned __int64)kKey >> 3); }
};

extern BSTHashMap<const BGSBaseAlias*, BGSKeywordForm*, BSTDefaultScatterTable> BGSRefAlias_AllKeywordDataMap;     // the keywords of each alias

class TESObjectREFR
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;

    char cPad08[0x90 - 0x08];
    TESBoundObject* pObjectReference;       // 90
    char cPad98[0xb0 - 0x98];
    ExtraDataList* pExtraList;              // b0
};

// src: PC_PDB_2019 0x1403f6e40
void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    const TBO_InstanceData* pInstanceData = apData ? apData : pExtraList->GetInstanceData();
    BGSKeywordForm* pKeywordForm = pInstanceData ? pInstanceData->GetKeywordData() : 0;
    if (!pKeywordForm)
        pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm((TESForm*)pObjectReference);
    if (pKeywordForm)
        pKeywordForm->CollectKeywords(arOutKeywordA);

    const ExtraAliasInstanceArray* pAliasArray = (const ExtraAliasInstanceArray*)pExtraList->GetByType(0x88);
    if (pAliasArray)
    {
        const uint32_t uiCount = pAliasArray->Aliases.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            const BGSBaseAlias* pAlias = pAliasArray->Aliases[i].pAlias;
            if (pAlias)
            {
                const BSTScatterTableEntry<const BGSBaseAlias*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>* pEntry = BGSRefAlias_AllKeywordDataMap.GetEntry(pAlias);
                if (pEntry && pEntry->kValue)
                    pEntry->kValue->CollectKeywords(arOutKeywordA);
            }
        }
    }
    pExtraList->ApplyKeywordOverrides(arOutKeywordA);
}
}   // namespace ns_TESObjectREFR_CollectAllKeywords

// @f4 0x1403f72a0  shared/tesforms/world/TESObjectREFR.cpp:9612
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_CheckKeywordAttraction {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (IKeywordFormBase: CollectAllKeywords in vtable slot 2)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;          // slot 1
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apData) const = 0;   // slot 2
};

// src: PC_PDB_2019 (the form part of a reference up to its IKeywordFormBase base at 0x50: in-game form flags at 0x18)
class TESObjectREFRFormPart
{
public:
    virtual ~TESObjectREFRFormPart();

    // In-game form flag 5: the reference takes part in keyword attraction.
    bool QKeywordAttraction() const { return (sInGameFormFlags >> 5) & 1; }

    char cForm[0x10];
    unsigned short sInGameFormFlags;
    char cBases[0x50 - 0x1a];
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes)
class TESObjectREFR : public TESObjectREFRFormPart, public IKeywordFormBase
{
public:
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const;
};

// The lambda of CheckKeywordAttraction: finds a keyword of the reference that attracts the other reference.
struct KeywordAttractionLambda
{
    const TESObjectREFR* pThis;
    const TESObjectREFR& rCheckRef;
    const BGSKeyword*& rpAttractKeyword;
};

void BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e(const BSScrapArray<const BGSKeyword*>& arKeywords, const KeywordAttractionLambda& arLambda);   // BSTArray<const BGSKeyword*,BSScrapArrayAllocator>::ForEach<lambda>

// The keyword of this reference that attracts the other reference, or null.
// src: PC_PDB_2019 0x1403f72a0
const BGSKeyword* TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR& arCheckRef) const
{
    const BGSKeyword* pattractKeyword = 0;
    if (QKeywordAttraction() && arCheckRef.QKeywordAttraction())
    {
        BSScrapArray<const BGSKeyword*> keywordA;
        CollectAllKeywords(keywordA, 0);
        const KeywordAttractionLambda kLambda = { this, arCheckRef, pattractKeyword };
        BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e(keywordA, kLambda);
    }
    return pattractKeyword;
}
}   // namespace ns_TESObjectREFR_CheckKeywordAttraction
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403f7410  shared/tesforms/world/TESObjectREFR.cpp:23660
namespace ns_TESObjectREFR_GetWorldLocationMarkerRef {
// Handle, smart-pointer and GetSmartPointer classes follow library claim L0582's probe source.

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetWorldLocationMarkerRef() const;

    uint8_t pad30[0x88];
    TESObjectCELL* pParentCell;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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


// src: PC_PDB_2019 BGSLocation (layout to +0x74)
class BGSLocation : public TESForm {
public:
    bool IsLoaded() const { return (formFlags >> 11) & 1; }

    uint8_t pad20[0x50];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    BGSLocation* GetLocation();
};

// The world location marker of the location this reference's cell belongs to.
// src: PC_PDB_2019 0x1403f7410 TESObjectREFR::GetWorldLocationMarkerRef
// Q14: GetSmartPointer template body written in the file (library claim L0582).
TESObjectREFR* TESObjectREFR::GetWorldLocationMarkerRef() const
{
    TESObjectREFR* pResult = 0;
    if (pParentCell) {
        BGSLocation* pLocation = pParentCell->GetLocation();
        if (pLocation && pLocation->IsLoaded()) {
            NiPointer<TESObjectREFR> spworldlocMarkerRef;
            const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarker = pLocation->hWorldLocMarker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hMarker, spworldlocMarkerRef);
            pResult = spworldlocMarkerRef;
        }
    }
    return pResult;
}
}   // namespace ns_TESObjectREFR_GetWorldLocationMarkerRef

// @f4 0x1403f7650  shared/tesforms/world/TESObjectREFR.cpp:23726
namespace ns_TESObjectREFR_ReenableInputForPlayer {
// src: PC_PDB_2019 0x1403f7650
// TESObjectREFR::ReenableInputForPlayer (Shared/TESForms/World/TESObjectREFR.cpp): drops the reference's input enable
// layer (marking the reference changed) so the player's input is no longer blocked by it.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitFence) throw();
};

extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager init fence
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSInputEnableLayer, reduced)
class BSInputEnableLayer
{
public:
    unsigned int DecRef() throw();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer) const throw();
    void SetInputEnableLayer(const BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    enum
    {
        CHANGE_REFR_INPUT_ENABLE_LAYER = 0x80000000
    };

    virtual ~TESObjectREFR();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(unsigned int auiChangeFlags);   // 13 (TESForm)

    void ReenableInputForPlayer();

    char unk08[0x100 - 0x08];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 100
};

void TESObjectREFR::ReenableInputForPlayer()
{
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> penableLayer;
    spExtraList.get()->GetInputEnableLayer(penableLayer);
    if (penableLayer.get())
    {
        AddChange(CHANGE_REFR_INPUT_ENABLE_LAYER);
        spExtraList.get()->SetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>());
    }
}
}   // namespace ns_TESObjectREFR_ReenableInputForPlayer

// @f4 0x1403fa580  shared/tesforms/world/TESObjectREFR.cpp:19482
namespace ns_TESObjectREFR_DropItemIntoWorld {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
};
struct __declspec(align(16)) NiMatrix3 {
    float m_pEntry[3][4];
    NiPoint3 operator*(const NiPoint3& p) const {
        return NiPoint3(m_pEntry[0][0]*p.x + m_pEntry[1][0]*p.y + m_pEntry[2][0]*p.z,
                        m_pEntry[0][1]*p.x + m_pEntry[1][1]*p.y + m_pEntry[2][1]*p.z,
                        m_pEntry[0][2]*p.x + m_pEntry[1][2]*p.y + m_pEntry[2][2]*p.z);
    }
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*);
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
class TESObjectREFR;
class PlayerCharacter;
struct TESWorldSpace;
struct TESObjectCELL {
    char form[64];
    unsigned short sCellFlags;
    char cellData[134];
    TESWorldSpace* pWorldSpace;
};
struct NiRefObject {
    virtual void destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
    void release() {
        long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
struct ReferenceMethods {
    void* formOperations[13];
    void (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char form[24];
    NiRefObject references;
    char services[136];
    TESObjectCELL* pParentCell;
    struct Placement { NiPoint3 angle; float angleW; NiPoint3 location; } data;
    char loadedData[36];
    ExtraDataList* spExtraList;
    TESWorldSpace* GetWorldSpace() {
        TESWorldSpace* world = 0;
        TESObjectCELL* cell = pParentCell;
        if (!cell) cell = methods->GetSaveParentCell(this);
        if (cell && !(cell->sCellFlags & 1)) world = cell->pWorldSpace;
        return world;
    }
    ObjectRefHandle DropItemIntoWorld(TESBoundObject*, int, TESObjectREFR*, const NiPoint3*, const NiPoint3*, ExtraDataList*);
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    BGSPrimitive* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    INSTANCE_FILTER* instanceFilter;
    BGSObjectInstanceExtra* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;

};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern bool PlayerCharacter_GetDropPoint(PlayerCharacter*, TESBoundObject*, NiPoint3&, bool, bool);
extern void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3*, float, float, float);
class TESDataHandler { public: ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&); };
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
extern void ExtraDataList_SetCount(ExtraDataList*, short);

// src: PC_PDB_2019 0x1403fa580
ObjectRefHandle TESObjectREFR::DropItemIntoWorld(TESBoundObject* apObject, int ainumber, TESObjectREFR* apCreatedRef,
                                        const NiPoint3* apPoint, const NiPoint3* apRotate, ExtraDataList* apExtra) {
    NiPoint3 point;
    if (apPoint) point = *apPoint;
    else {
        point = data.location;
        if (this != TESObjectREFR_pPlayerRefr || !PlayerCharacter_GetDropPoint(pPlayer_2, apObject, point, true, true)) {
            NiMatrix3 rotation;
            NiMatrix3_FromEulerAnglesXYZ(&rotation, data.angle.x, data.angle.y, data.angle.z);
            point += rotation * NiPoint3(0.0f, 50.0f, 30.0f);
        }
    }
    NiPoint3 rot = apRotate ? *apRotate : data.angle;
    TESWorldSpace* world = GetWorldSpace();
    NEW_REFR_DATA refData;
    refData.location = point;
    refData.direction = rot;
    refData.object = apObject;
    refData.interior = pParentCell;
    refData.world = world;
    refData.reference = apCreatedRef;
    refData.addPrimitive = 0;
    refData.additionalData = 0;
    refData.extra.ptr = apExtra;
    if (apExtra) _InterlockedIncrement(&apExtra->refCount);
    refData.instanceFilter = 0;
    refData.modExtra = 0;
    refData.maxLevel = 0;
    refData.forcePersist = false;
    refData.clearStillLoadingFlag = true;
    refData.initializeScripts = true;
    refData.initiallyDisabled = false;
    ObjectRefHandle result = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
    TESObjectREFR* retained = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&result, &retained);
    TESObjectREFR* spref = retained;
    if (spref) {
        if (ainumber > 1) ExtraDataList_SetCount(spref->spExtraList, static_cast<short>(ainumber));
        spref->methods->AddChange(spref, 0x400);
        spref->references.release();
    }
    return result;
}
}   // namespace ns_TESObjectREFR_DropItemIntoWorld

// @f4 0x1403fa8d0  shared/tesforms/world/TESObjectREFR.cpp:23487
namespace ns_TESObjectREFR_GetGoldAmount {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};


enum
{
    FORM_COMPONENT_CONTAINER = 0x544e4343,   // the container component's type, 'CCNT'
};

TESContainer* TESForm_GetFormComponent_2(const TESBoundObject* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent

// The lambda in TESObjectREFR.cpp that finds the gold item: what it captures, in order.
struct GoldAmountFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (TESContainer::IsGold(reinterpret_cast<const TESObject*>(arItem.pObject)))
        {
            ruiAmount = arItem.SumStackCounts();
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int& ruiAmount;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const GoldAmountFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_e6a68d6b(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetGoldAmount() const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// The number of gold coins in the reference's inventory (or its base container).
// src: PC_PDB_2019 0x1403fa8d0
unsigned int TESObjectREFR::GetGoldAmount() const
{
    unsigned int uiamount = 0;
    const GoldAmountFunctor func = { uiamount };
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? TESForm_GetFormComponent_2(pObjectReference, FORM_COMPONENT_CONTAINER) : 0;
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_e6a68d6b(pContainer, kVisitor);
        }
    }
    return uiamount;
}
}   // namespace ns_TESObjectREFR_GetGoldAmount

// @f4 0x1403fac60  shared/tesforms/world/TESObjectREFR.cpp:18979
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_RemoveAllOutfitItems {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (TESBoundObject, a TESForm)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;   // 0x58
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;            // 0x78
};

// src: PC_PDB_2019 (ITEM_REMOVE_REASON)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
};

class TESObjectREFR;

// The lambda RemoveAllOutfitItems passes to the inventory's ForEach: collects the objects that came from the outfit
// (its body is the ForEach instance BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a).
struct lambda_3fa7211a206cbe8713fa76b8db17b899
{
    explicit lambda_3fa7211a206cbe8713fa76b8db17b899(BSScrapArray<TESBoundObject*>& arOutfitItems) : rOutfitItems(arOutfitItems) {}

    BSScrapArray<TESBoundObject*>& rOutfitItems;
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(BSTArray<BGSInventoryItem>& arItems, const lambda_3fa7211a206cbe8713fa76b8db17b899& arFunctor);   // BSTArray<BGSInventoryItem>::ForEach<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8; RemoveItem is virtual slot 109, +0x368)
class TESObjectREFR : public TESForm
{
public:
    // What to remove, and where it goes.  src: PC_PDB_2019 (TESObjectREFR::RemoveItemData)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) : pObject(apObject), iNumber(aiNumber), eReason(IRR_NONE), pOtherContainer(0), pDropLoc(0), pRotate(0) {}

        BSTSmallArray<ExtraDataList*, 2> stackData;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)

    void RemoveAllOutfitItems();

    // Visits the inventory's items under its read lock.
    template <class F>
    void ForEachInventoryItem(const F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(&pList->rwLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(pList->data, arFunctor);
        }
    }

    char cOBJ_REFR[0xd8];
    BGSInventoryList* pInventoryList;   // 0xf8
};

// Removes every item of the reference's inventory that came from its outfit.
// src: PC_PDB_2019 0x1403fac60
void TESObjectREFR::RemoveAllOutfitItems()
{
    BSScrapArray<TESBoundObject*> removeItemsA;
    ForEachInventoryItem(lambda_3fa7211a206cbe8713fa76b8db17b899(removeItemsA));
    for (BSScrapArray<TESBoundObject*>::iterator it = removeItemsA.begin(), itEnd = removeItemsA.end(); it != itEnd; ++it)
    {
        RemoveItemData kData(*it, 1);
        RemoveItem(kData);
    }
}
}   // namespace ns_TESObjectREFR_RemoveAllOutfitItems
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403fadc0  shared/tesforms/world/TESObjectREFR.cpp:19004
namespace ns_TESObjectREFR_HasOutfitItems {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> __forceinline void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class TESBoundObject : public TESForm {};
class BGSOutfit : public TESForm {};

class BaseExtraList {
public:
  bool HasExtra(unsigned char acType) const;
};
class ExtraOutfitItem {
public:
  char pad00[0x18];
  unsigned uiOutfitID;
};
class ExtraDataList {
public:
  void *vtable;
  BaseExtraList kExtraData;
  char pad10[0x20 - 0x8 - sizeof(BaseExtraList)];
  BSReadWriteLock kExtraRWLock;
};
extern ExtraOutfitItem *ExtraDataList_GetOutfitItem(const ExtraDataList *self);

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    unsigned refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackDataHead;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *self, unsigned auiComponentType);

static inline bool IsOutfitItemOf(const ExtraDataList &arList, unsigned auiOutfitID) {
  return ExtraDataList_GetOutfitItem(&arList)->uiOutfitID == auiOutfitID;
}

struct FindOutfitFunctor {
  BGSOutfit *pOutfit;
  TESBoundObject *pObject;
  bool bFound;
  FindOutfitFunctor(BGSOutfit *apOutfit) : pOutfit(apOutfit), pObject(0), bFound(false) {}
  __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem &arItem) {
    if (!pObject || pObject == arItem.pObject) {
      BGSInventoryItem::Stack *stack = arItem.pStackDataHead;
      do {
        if (!stack)
          break;
        ExtraDataList *extra = stack->spExtra;
        bool hasOutfit;
        {
          BSAutoReadLock lock(&extra->kExtraRWLock);
          hasOutfit = extra->kExtraData.HasExtra(0x8e);
        }
        bFound = hasOutfit && IsOutfitItemOf(*extra, pOutfit->formID);
        stack = stack->spNextStack;
      } while (!bFound);
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
  }
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  FindOutfitFunctor &rFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_78193e8b(TESContainer *apContainer, ContainerVisitor &arVisitor);

class TESObjectREFR : public TESForm {
public:
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  bool HasOutfitItems(BGSOutfit *apOutfit);
};

// src: PC_PDB_2019 0x1403fadc0
bool TESObjectREFR::HasOutfitItems(BGSOutfit *apOutfit) {
  if (!apOutfit)
    return false;
  FindOutfitFunctor findOutfit(apOutfit);
  BGSInventoryList *list = pInventoryList;
  if (list) {
    BSAutoReadLock lock(&list->Lock);
    list->Data.ForEach(findOutfit);
  } else if (pObjectReference) {
    TESContainer *container = (TESContainer *)TESForm_GetFormComponent_2(pObjectReference, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), findOutfit};
      TESContainer_ForEachContainerObject_lambda_78193e8b(container, visitor);
    }
  }
  return findOutfit.bFound;
}
}   // namespace ns_TESObjectREFR_HasOutfitItems

// @f4 0x1403fb740  shared/tesforms/world/TESObjectREFR.cpp:18569
namespace ns_TESObjectREFR_FindNextUniqueID {
struct UniqueIDEntry
{
    uint16_t key;
    UniqueIDEntry* next;
};

extern "C" UniqueIDEntry BSTScatterTableKernel_deadbeef_ushort_bool[];

struct UniqueIDTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t goodCount;
    UniqueIDEntry* sentinel;
    uint64_t allocatorPad;
    UniqueIDEntry* entries;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}



namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

void BSTScatterTableBase_dtor_ushort_bool(void* table);

class CollectUsedUniqueIDsVisitor
{
public:
    CollectUsedUniqueIDsVisitor()
    {
        table.capacity = 0;
        table.freeCount = 0;
        table.goodCount = 0;
        table.sentinel = BSTScatterTableKernel_deadbeef_ushort_bool;
        table.entries = 0;
    }

    ~CollectUsedUniqueIDsVisitor()
    {
        BSTScatterTableBase_dtor_ushort_bool(&table);
    }

    bool Contains(uint16_t uniqueID) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, uniqueID, 0);
        if (table.entries)
        {
            UniqueIDEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uniqueID)
                        return true;
                    entry = entry->next;
                } while (entry && entry != table.sentinel);
            }
        }
        return false;
    }

    uint64_t pad00;
    UniqueIDTable table;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& visitor) const;

    uint64_t form;
    uint64_t stack;
};

template <class T>
struct InventoryItemArray
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    iterator begin() const { return iterator(size == 0 ? 0 : data); }
    iterator end() const { return iterator(size == 0 ? 0 : data + size); }
};

struct BGSInventoryList
{
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray<BGSInventoryItem> items;
    uint64_t unk70;
    BSReadWriteLock rwLock;
};

struct ContainerCollector
{
    BGSInventoryItem* scratchItem;
    CollectUsedUniqueIDsVisitor* visitor;
};

struct TESBoundObject;
void* TESForm_GetFormComponent_2(TESBoundObject* form, uint32_t componentTag);
void TESContainer_ForEachContainerObject_lambda_3b7d2ebb(void* container, ContainerCollector* collector);

class TESObjectREFR
{
public:
    unsigned short FindNextUniqueID() const; // src: PC_PDB_2019 0x1403fb740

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESBoundObject* baseObject;
    uint64_t unke8;
    uint64_t pLoadedData;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fb740
unsigned short TESObjectREFR::FindNextUniqueID() const
{
    uint16_t result = 0;
    CollectUsedUniqueIDsVisitor visitor;
    BGSInventoryList* list = pInventoryList;
    if (list)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->rwLock);
        for (InventoryItemArray<BGSInventoryItem>::iterator it = list->items.begin(), end = list->items.end(); it != end; ++it)
        {
            it->ForEachExtraList(visitor);
        }
    }
    else if (baseObject)
    {
        void* container = TESForm_GetFormComponent_2(baseObject, 0x544e4343);
        if (container)
        {
            ContainerCollector collector;
            collector.scratchItem = &BGSInventoryItem::GetScratchItem();
            collector.visitor = &visitor;
            TESContainer_ForEachContainerObject_lambda_3b7d2ebb(container, &collector);
        }
    }

    uint16_t candidate = result;
    do
    {
        if (candidate >= 0xffff)
            break;
        ++candidate;
        if (!visitor.Contains(candidate))
            result = candidate;
    } while (result == 0);

    return result;
}
}   // namespace ns_TESObjectREFR_FindNextUniqueID

// @f4 0x1403fbb00  shared/tesforms/world/TESObjectREFR.cpp:18652
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace ns_TESObjectREFR_AddInventoryItem {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class Actor;
class ActorEquipManager;
class BGSInventoryList;
class ExtraDataList;
class TESAmmo;
class TESContainer;
class TESObjectREFR;
class UI;

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned int etMemContextS;
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

class TESBoundObject : public TESForm {
public:
    // form flag bit 22, read at two sites here (name by its use: such objects get a unique ID and never stack)
    bool IsUniqueItem() const { return (iFormFlags >> 22) & 1; }
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self); // BSReadWriteLock::LockForWrite (the kit class has no members)
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self); // BSReadWriteLock::UnlockWrite
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
extern ObjectRefHandle hPlayer_2; // the player's handle


class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

extern void ExtraDataList_dtor(ExtraDataList* self); // the body of ExtraDataList's destructor (not in the PDB mapping)
extern bool ExtraDataList_RemoveOwnership(ExtraDataList* self); // ExtraDataList::RemoveOwnership
// ExtraDataList::SetContainerReferenceHandle. The PDB passes the handle by value; the listing passes the address of a
// temporary, which the kit handle (no copy constructor) gives only through a reference.
extern void ExtraDataList_SetContainerReferenceHandle(ExtraDataList* self, const ObjectRefHandle& ahContRef);

class ExtraDataList {
public:
    ExtraDataList();
    ~ExtraDataList() { ExtraDataList_dtor(this); }
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    void GetUniqueID(unsigned short& ausOutUniqueID, unsigned int& auiOutBaseID) const;
    void SetUniqueID(unsigned short ausUniqueID, unsigned int auiBaseID);
    void CopyList(const ExtraDataList* apCopy);
    TESForm* GetOwner() const;
    ObjectRefHandle GetOriginalReferenceHandle() const;
    TBO_InstanceData* GetInstanceData() const;
    bool RemoveExtra(unsigned char acType)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return ExtraData.RemoveExtra(acType);
    }
    mutable long uiRefCount; // mutable: a pointer to a const list still counts its references
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
    // out of line in the game (0x1401251b0 for ExtraDataList)
    const BSTSmartPointer& operator=(T* apRhs);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                _InterlockedIncrement(&arRhs.pPtr->uiRefCount);
            pPtr = arRhs.pPtr;
            Release(pOld);
        }
        return *this;
    }
    // sets an empty pointer (no old object to release)
    void Assign(T* apRhs)
    {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->uiRefCount);
            pPtr = apRhs;
        }
    }
    void Reset()
    {
        T* pOld = pPtr;
        pPtr = 0;
        Release(pOld);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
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
    T* m_pObject;
};
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer and CreateHandle
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apPtr);
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle& aHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spResult);
    return spResult;
}

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
    // The iterator is a one-member class, as in the engine's containers (the listing keeps it in the first
    // callee-saved register, which cl gives a class-typed value before any integer).
    struct iterator {
        T* pItem;
    };
    T* begin()
    {
        T* pItem = static_cast<T*>(data);
        if (!size)
            pItem = 0;
        return pItem;
    }
    T* end()
    {
        T* pItem;
        if (!size)
            pItem = 0;
        else
            pItem = static_cast<T*>(data) + size;
        return pItem;
    }
    template <class Functor> void ForEach(Functor& arFunctor)
    {
        iterator kIter;
        kIter.pItem = begin();
        T* pEnd = end();
        for (; kIter.pItem != pEnd; ++kIter.pItem) {
            if (arFunctor(*kIter.pItem) != BSContainer::Continue)
                break;
        }
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();
    TESForm* pOwner;
    void* pConditional;
    float fHealthMult;
};
struct KeywordChance {
    BGSKeyword* pKeyword;
    unsigned int uiChance;
};
struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<KeywordChance> KeywordChances;
};
struct CALCED_OBJECT {
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

class TESLeveledList {
public:
    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arOutCont, bool abLegendary);
};
class TESLevItem : public TESBoundObject {
public:
    char pad_0020[0x48];
    TESLeveledList LeveledList; // 0x68
};
class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad_0010[0x50];
        TESLevItem* pNPCAddAmmoList; // 0x60
        TESAmmo* pAmmo;              // 0x68
    };
    char pad_0020[0x178];
    InstanceData WeaponData; // 0x198
};
class TESObjectBOOK : public TESBoundObject {
public:
    bool Read(TESObjectREFR* apActionRef);
    char pad_0020[0x150];
    unsigned char cFlags; // 0x170
};
// The layout of a heap BSTArray (the kit splits it into an allocator and a count; only the count is read here)
struct ComponentArray {
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize; // 0x10
};
class TESObjectMISC : public TESBoundObject {
public:
    char pad_0020[0x138];
    ComponentArray* pComponents; // 0x158
};

namespace BGSMod {
namespace Template {
    class Items {
    public:
        static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra,
                                                        const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
    };
}
}

// IKeywordFormBase with its second slot typed: the kit header has slot 1 as an unresolved void(); the listing passes a
// keyword and an instance and tests a bool result.
class KeywordFormBaseSlots {
public:
    virtual ~KeywordFormBaseSlots();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};
class BGSKeywordForm : public BaseFormComponent, public KeywordFormBaseSlots {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

namespace InventoryInterface {
struct Handle;
}
extern InventoryInterface::Handle* InventoryInterface_Handle_ctor_TESBoundObject(InventoryInterface::Handle* self, const ObjectRefHandle& ahOwner, TESBoundObject* apObj);
extern void InventoryInterface_Handle_dtor(InventoryInterface::Handle* self);
namespace InventoryInterface {
// Constructor and destructor are not in the PDB mapping; the owner handle is by value in the map's name and passed as the
// address of a copy in the listing (the kit handle has no copy constructor, so a reference parameter and a named copy).
struct Handle {
    Handle(const ObjectRefHandle& ahOwner, TESBoundObject* apObj) { InventoryInterface_Handle_ctor_TESBoundObject(this, ahOwner, apObj); }
    ~Handle() { InventoryInterface_Handle_dtor(this); }
    unsigned int uiID;
};
struct CountChangedEvent {
    unsigned int uiInventoryOwnerID;
    unsigned int uiItemID;
    unsigned int uiNewCount;
    unsigned int uiOldCount;
};
}
extern void BSTEventSource_InventoryInterface_CountChangedEvent_Notify(void* self, const InventoryInterface::CountChangedEvent& arEvent); // BSTEventSource<CountChangedEvent>::Notify
class BGSInventoryInterface {
public:
    unsigned int FindFeaturedItemStack(const unsigned int& arHandleID);
    unsigned int FindStackPlayerHasNotTaken(const unsigned int& arHandleID, unsigned int& arStackCount);
    static bool IsValidHandle(const unsigned int& arHandleID);
    void* pSingletonBase;
    char CountChangedSource[0x58]; // 0x8, BSTEventSource<InventoryInterface::CountChangedEvent>
};
extern void BGSInventoryInterface_SetPlayerHasTakenStack(BGSInventoryInterface* self, const unsigned int& arHandleID, unsigned int aStackID); // SetPlayerHasTakenStack
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class BGSInventoryItem {
public:
    class Stack;
};
// BGSInventoryItem::Stack's constructor and destructor (not in the PDB mapping; argument types from the call site)
extern void BGSInventoryItem_Stack_ctor_ExtraDataList(BGSInventoryItem::Stack* self, ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags);
extern void BGSInventoryItem_Stack_dtor(BGSInventoryItem::Stack* self);
class BGSInventoryItem::Stack {
public:
    Stack(ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags) { BGSInventoryItem_Stack_ctor_ExtraDataList(this, apExtra, auiCount, ausFlags); }
    ~Stack() { BGSInventoryItem_Stack_dtor(this); }
    void* pVtbl;
    void* pRefCount;
    void* spNextStack;
    void* spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    void* pPad; // the frame gives the object 0x30 bytes
};
class BGSInventoryList {
public:
    void AddItem(TESBoundObject* apObj, const BGSInventoryItem::Stack& arStack, unsigned int* apuiOldCount, unsigned int* apuiNewCount);
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

// A private TESObjectREFR: the kit header declares BSTSmartPointer<ExtraDataList> as a plain pointer (by value it would
// travel in a register; the listing receives the address of the caller's copy and releases it at exit) and has no virtual
// list. Only the bases and fields this function touches are laid out.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79)
    VPAD10(8) VPAD10(9) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13) VPAD10(14) VPAD10(15)
    VPAD(160) VPAD(161) VPAD(162) VPAD(163) VPAD(164) VPAD(165) VPAD(166)
    virtual void CreateInventoryList(const TESContainer* apContainer); // slot 167 (+0x538)
    VPAD(168) VPAD(169) VPAD10(17) VPAD10(18) VPAD(190) VPAD(191)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)

    void AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter, const TESObjectREFR* apOverrideRef);
    unsigned short FindNextUniqueID() const;
    void SendContainerChangedEvent(const ExtraDataList* apExtra, TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer,
                                   TESBoundObject* apBaseObject, int aiCount) const;
    ObjectRefHandle GetHandle();
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    char pad_0030[0xb0];
    TESBoundObject* pObjectReference;            // 0xe0
    char pad_00e8[0x10];
    BGSInventoryList* pInventoryList;            // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 0x100
    char pad_0108[0x8];
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};
// Actor::GetCurrentAmmo, by address: the map's name for it spells the index type with the struct key and the one for
// GetCurrentWeapon with the class key, so only one of the two can be declared by name.
extern TESAmmo* Actor_GetCurrentAmmo(const Actor* self, BGSEquipIndex aEquipIndex);
extern BaseFormComponent* TESForm_GetFormComponent_2(TESForm* self, unsigned int auiComponentType); // TESForm::GetFormComponent (private)

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
// The handle of a reference that still has handle references (inline at three sites here; GetHandle itself is a call).
inline ObjectRefHandle MakeHandle(TESObjectREFR* apRef)
{
    if ((apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The game keeps the resolved reference in a callee-saved register up to its release without reloading the smart
// pointer slot, which cl does only with the resolver body visible. The body is EQUAL at its own address. Its PDB name is
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class AddCalcedObjectToInventoryFunctor {
public:
    TESObjectREFR& rRef;
    TESForm* pLevItemSource;
    bool bSilent;
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& arObject);
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};
class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
};
namespace InterfaceStrings {
const BSFixedString& QBarterMenu();
const BSFixedString& QContainerMenu();
}
namespace TESObjectREFR_Events {
void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID,
                        unsigned int auiNewBaseID, unsigned int auiObjectID);
void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
}
namespace SendUIMessage {
void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj);
}
namespace BobbleheadCollected {
void NotifyOfBobbleheadCollected();
}
namespace JunkItemFound {
void NotifyOfJunkItemFound(unsigned int aAmount);
}
namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
void HandleAddInventoryItem(Actor& arWearer, TESBoundObject* apObj, BSTSmartPointer<const ExtraDataList> aspExtra);
}
class HUDInventoryChangeMessageEvent {
public:
    static void HandlePlayerItemAdded(TESBoundObject* apBoundObject, const ExtraDataList& arExtra, unsigned int aNumAdded);
};
// ExamineMenu::ShowInspectMenu; the owner handle is by value in the PDB (see ExtraDataList_SetContainerReferenceHandle above)
extern void ExamineMenu_ShowInspectMenu(const ObjectRefHandle& ahOwner, const InventoryInterface::Handle& ahItem, unsigned int aStackID,
                          bool aSingleItemOnly, bool aForFeaturedItem, bool aShowFeaturedItemMessage);

extern Actor* pPlayer_2;              // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;      // the player again (a second global the listing compares this with)
extern bool gbInitializing;                // set while container events are suppressed
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BGSKeyword* FeaturedItem_DO_pForm;         // the featured item keyword
extern BGSKeyword* BobbleheadKeyword_DO_pForm;         // the bobblehead keyword
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// Singleton accessors (names by use). At the sites that use them the listing loads the global before it evaluates the
// other arguments' calls, which cl does for an inline accessor's result and not for a direct read of the global.
inline Actor* GetPlayer() { return pPlayer_2; }
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
inline ActorEquipManager* GetEquipManager() { return BSTSingletonSDMBase_pinstanceS_ActorEquipManager; }
inline BGSKeyword* GetFeaturedItemKeyword() { return FeaturedItem_DO_pForm; }

// src: PC_PDB_2019 0x1403fbb00
void TESObjectREFR::AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                                     TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter,
                                     const TESObjectREFR* apOverrideRef)
{
    // The PDB local list has the frame-resident locals only (usoldID, uioldBaseID, inewcount, ioldcount, count,
    // newItemData, spextraRef, hitem, hnewItem, addammo, usuniqueID, uibaseID, sporiginalRef, weapon). Every other local
    // below lives in a register or is a temporary in the listing and is named here by its use.
    BSMemoryContextScope kMemoryContext(0x5f);
    if (auiCount) {
        if (!pInventoryList) {
            TESBoundObject* pBase = pObjectReference;
            if (pBase) {
                TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent_2(pBase, 0x544e4343));
                if (pContainer)
                    CreateInventoryList(pContainer);
            }
        }
        if (pInventoryList) {
            // uiRemaining and spNextExtra are not in the PDB local list; the listing keeps a running count beside the
            // per-pass count and a list pointer that one pass fills for the next.
            unsigned int uiRemaining = auiCount;
            AddChange(0x20);
            BSTSmartPointer<ExtraDataList> spNextExtra;
            do {
                unsigned int inewcount = 0;
                unsigned int ioldcount = 0;
                unsigned int count = uiRemaining;
                if (spNextExtra.pPtr) {
                    aspExtra = spNextExtra;
                    spNextExtra.Reset();
                } else if (!aspExtra.pPtr) {
                    aspExtra = new ExtraDataList;
                }
                bool bInstanced = false;
                bool bSplit = false;
                if (BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(*apObj, *aspExtra.pPtr, apInstanceFilter, false)) {
                    count = 1;
                    bInstanced = true;
                    if (uiRemaining > 1)
                        bSplit = true;
                }
                unsigned int uiFlags = apOverrideRef ? apOverrideRef->iFormFlags : apObj->iFormFlags;
                bool bUnique = (uiFlags >> 22) & 1;
                unsigned short usoldID = 0;
                unsigned int uioldBaseID = 0;
                aspExtra->GetUniqueID(usoldID, uioldBaseID);
                if (usoldID == 0 && apOverrideRef)
                    uioldBaseID = apOverrideRef->iFormID;
                bool bNewID = false;
                if (bUnique || usoldID != 0) {
                    bNewID = true;
                    if (apObj->IsUniqueItem() && uiRemaining > 1) {
                        count = 1;
                        bSplit = true;
                    }
                }
                if (bSplit) {
                    spNextExtra.Assign(new ExtraDataList);
                    spNextExtra->CopyList(aspExtra.pPtr);
                    spNextExtra->RemoveExtra(0x35);
                    spNextExtra->RemoveExtra(0xba);
                }
                if (bNewID) {
                    unsigned short usuniqueID = FindNextUniqueID();
                    unsigned int uibaseID = iFormID;
                    aspExtra->SetUniqueID(usuniqueID, uibaseID);
                    TESObjectREFR_Events::SendUniqueIDChange(usoldID, uioldBaseID, usuniqueID, uibaseID, apObj->iFormID);
                }
                if (aspExtra->GetOwner() == GetPlayer() && this == TESObjectREFR_pPlayerRefr)
                    ExtraDataList_RemoveOwnership(aspExtra.pPtr);
                NiPointer<TESObjectREFR> spextraRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                if (spextraRef.m_pObject)
                    ExtraDataList_SetContainerReferenceHandle(spextraRef.m_pObject->spExtraList.pPtr, MakeHandle(this));
                BGSInventoryItem::Stack newItemData(aspExtra.pPtr, static_cast<unsigned short>(count), 0);
                pInventoryList->AddItem(apObj, newItemData, &ioldcount, &inewcount);
                if (!gbInitializing) {
                    SendContainerChangedEvent(aspExtra.pPtr, apOldContainer, this, apObj, auiCount);
                    InventoryInterface::Handle hitem(MakeHandle(this), apObj);
                    InventoryInterface::CountChangedEvent kEvent = {iFormID, hitem.uiID, inewcount, ioldcount};
                    BSTEventSource_InventoryInterface_CountChangedEvent_Notify(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->CountChangedSource, kEvent);
                    SendUIMessage::SendInventoryUpdateMessage(MakeHandle(this), apObj);
                }
                if (bInstanced) {
                    Actor* pActor = AsActor(this);
                    if ((!pActor || !IsDead(false)) && apObj->cFormType == 0x2b) {
                        TESObjectWEAP::InstanceData* pData = static_cast<TESObjectWEAP::InstanceData*>(aspExtra->GetInstanceData());
                        TESLevItem* pAmmoList = pData ? pData->pNPCAddAmmoList : static_cast<TESObjectWEAP*>(apObj)->WeaponData.pNPCAddAmmoList;
                        if (pAmmoList) {
                            BSScrapArray<CALCED_OBJECT> kObjects;
                            pAmmoList->LeveledList.CalculateCurrentFormListForRef(this, kObjects, false);
                            AddCalcedObjectToInventoryFunctor addammo = {*this, pAmmoList, true};
                            kObjects.ForEach(addammo);
                        }
                    }
                }
                uiRemaining -= count;
            } while (uiRemaining);
            if (this == TESObjectREFR_pPlayerRefr && apObj) {
                BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(apObj);
                bool bFeatured = pKeywordForm && pKeywordForm->HasKeyword(GetFeaturedItemKeyword(), aspExtra->GetInstanceData());
                bool bBook = apObj->cFormType == 0x1e;
                unsigned int uiStackID = 0xffffffffu;
                if (bFeatured) {
                    ObjectRefHandle hPlayer = hPlayer_2;
                    InventoryInterface::Handle hnewItem(hPlayer, apObj);
                    uiStackID = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->FindFeaturedItemStack(hnewItem.uiID);
                    bool bBarter = GetUI()->GetMenuOpen(InterfaceStrings::QBarterMenu());
                    if (!GetUI()->GetMenuOpen(InterfaceStrings::QContainerMenu()) && !bBarter) {
                        if (BGSInventoryInterface::IsValidHandle(hnewItem.uiID) && uiStackID < 0xffffffffu) {
                            ExamineMenu_ShowInspectMenu(pPlayer_2->GetHandle(), hnewItem, uiStackID, true, true, true);
                            if (pKeywordForm && pKeywordForm->HasKeyword(BobbleheadKeyword_DO_pForm, 0))
                                BobbleheadCollected::NotifyOfBobbleheadCollected();
                        }
                    } else if (bBarter) {
                        BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hnewItem.uiID, uiStackID);
                    }
                    if (bBook && !(static_cast<TESObjectBOOK*>(apObj)->cFlags & 8)) {
                        unsigned short usuniqueID = 0;
                        unsigned int uibaseID = 0;
                        const TESObjectREFR* pRef = apOverrideRef;
                        if (aspExtra.pPtr) {
                            aspExtra->GetUniqueID(usuniqueID, uibaseID);
                            if (!pRef) {
                                NiPointer<TESObjectREFR> sporiginalRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                                pRef = sporiginalRef.m_pObject;
                            }
                        }
                        if (pRef || usuniqueID != 0)
                            TESObjectREFR_Events::SendBookRead(NiPointer<TESObjectREFR>(const_cast<TESObjectREFR*>(pRef)), usuniqueID, uibaseID);
                        static_cast<TESObjectBOOK*>(apObj)->Read(pPlayer_2);
                    }
                }
                if (uiStackID == 0xffffffffu) {
                    if (apObj->cFormType == 0x23) {
                        ComponentArray* pComponents = static_cast<TESObjectMISC*>(apObj)->pComponents;
                        if (pComponents && pComponents->uiSize != 0) {
                            ObjectRefHandle hPlayer = hPlayer_2;
                            InventoryInterface::Handle hitem(hPlayer, apObj);
                            unsigned int uiCount = 0;
                            for (unsigned int uiID = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->FindStackPlayerHasNotTaken(hitem.uiID, uiCount); uiID < 0xffffffffu;
                                 uiID = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->FindStackPlayerHasNotTaken(hitem.uiID, uiCount)) {
                                JunkItemFound::NotifyOfJunkItemFound(uiCount);
                                BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.uiID, uiID);
                            }
                        }
                    }
                }
            }
            Actor* pThisActor = AsActor(this);
            if (pThisActor && PowerArmor::QActorInPowerArmor(*pThisActor))
                PowerArmor::HandleAddInventoryItem(*pThisActor, apObj, aspExtra);
            if (this == TESObjectREFR_pPlayerRefr) {
                HUDInventoryChangeMessageEvent::HandlePlayerItemAdded(apObj, *aspExtra.pPtr, auiCount);
                if (apObj->cFormType == 0x2c) {
                    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    if (weapon.pObject) {
                        TESObjectWEAP::InstanceData* pWeaponData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
                        TESAmmo* pAmmo = pWeaponData ? pWeaponData->pAmmo : static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData.pAmmo;
                        if (pAmmo && pAmmo == static_cast<void*>(apObj)) {
                            if (Actor_GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT) != pAmmo) {
                                BGSObjectInstance kAmmoInstance(reinterpret_cast<TESForm*>(pAmmo), 0);
                                GetEquipManager()->EquipObject(GetPlayer(), kAmmoInstance, 0,
                                                           GetPlayer()->GetInventoryObjectCount(reinterpret_cast<TESBoundObject*>(pAmmo)), 0,
                                                           false, false, true, false, false);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_AddInventoryItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1403fda00  shared/tesforms/world/TESObjectREFR.cpp:16722
namespace ns_TESObjectREFR_InitScripts {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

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



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class TESBoundObject;


struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

template <int I, int J>
class BSUntypedPointerHandle;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void InitScripts();
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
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
    // src: f4decomp_symbols.json (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle)
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000aac0
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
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


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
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
// The handle that points at nothing.  src: f4decomp_symbols.json
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// The handle of an object; the null handle for an object no reference holds.
// src: PC_PDB_2019 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && (apObject->uiRefCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return CreateHandle(apObject);
}

// src: PC_PDB_2019 0x140411410
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetHandle()
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: f4decomp_symbols.json (TESObjectREFR_Events::SendInitScript)
namespace TESObjectREFR_Events {
void SendInitScript(const NiPointer<TESObjectREFR>& arspRef);
}

// Sends the reference's script init event unless the reference is deleted.
// src: PC_PDB_2019 0x1403fda00
void TESObjectREFR::InitScripts()
{
    if (!IsDeleted()) {
        Unknown_ContextScope scope(0x14);
        TESObjectREFR_Events::SendInitScript(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(GetHandle()));
    }
}
}   // namespace ns_TESObjectREFR_InitScripts

// @f4 0x1403fe2f0  shared/tesforms/world/TESObjectREFR.cpp:17495
namespace ns_TESObjectREFR_GetEquippedObject_BIPED_OBJECT {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};


// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1,
};

// Finds the equipped instance of an object, or of a form type worn on a body part.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    FindEquippedObjectFunctor(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) : pObject(0), eBodyPart(aeBodyPart), eFormType(aeFormType), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    BIPED_OBJECT eBodyPart;
    ENUM_FORM_ID eFormType;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of a form type worn on the body part (an empty instance if there is none).
// src: PC_PDB_2019 0x1403fe2f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const
{
    FindEquippedObjectFunctor findIt(aeBodyPart, aeFormType);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).IsEquipped(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace ns_TESObjectREFR_GetEquippedObject_BIPED_OBJECT

// @f4 0x1403fe3f0  shared/tesforms/world/TESObjectREFR.cpp:17505
namespace ns_TESObjectREFR_GetEquippedObject_TESBoundObject {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};


// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

// Finds the equipped instance of an object.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    explicit FindEquippedObjectFunctor(TESBoundObject* apObject) : pObject(apObject), iStackIndex(-1), uiCount(0), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    int iStackIndex;
    unsigned int uiCount;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(TESBoundObject* apObject) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of the object in the reference's inventory (an empty instance if it is not equipped).
// src: PC_PDB_2019 0x1403fe3f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject* apObject) const
{
    FindEquippedObjectFunctor findIt(apObject);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).IsEquipped(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace ns_TESObjectREFR_GetEquippedObject_TESBoundObject

// @f4 0x1403fe600  shared/tesforms/world/TESObjectREFR.cpp:17809
namespace ns_TESObjectREFR_RemoveAllObjectsWorn {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;
class TESBoundObject;

// Unequips every worn stack of an item from the reference.  src: PC_PDB_2019 (CompletelyRemoveWornFunctor)
class CompletelyRemoveWornFunctor
{
public:
    TESObjectREFR* pRef;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    template <class F>
    void Unequip(F& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    void SetCachedWeightDirty();

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    virtual void RemoveAllObjectsWorn();

    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// Takes off everything the reference wears.
// src: PC_PDB_2019 0x1403fe600
void TESObjectREFR::RemoveAllObjectsWorn()
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        CompletelyRemoveWornFunctor completelyRemoveWorn = { this };
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                (*it).Unequip(completelyRemoveWorn);
        }
        pInventoryList->SetCachedWeightDirty();
    }
}
}   // namespace ns_TESObjectREFR_RemoveAllObjectsWorn

// @f4 0x1403ff2d0  shared/tesforms/world/TESObjectREFR.cpp:20221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetBestArmor {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class InventoryIterator : public BSTArrayIteratorBase {
  T *current;

public:
  InventoryIterator(T *p) : current(p) {}
  InventoryIterator(const InventoryIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  InventoryIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const InventoryIterator &other) const {
    return current != other.current;
  }
};

template <class T> class ListIterator {
  T *current;

public:
  ListIterator(T *p) : current(p) {}
  ListIterator(const ListIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  ListIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ListIterator &other) const {
    return current != other.current;
  }
};

class TESObjectREFR;
class TESObjectARMO : public TESForm {};
enum BIPED_OBJECT : int;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      long n = _InterlockedDecrement(&data->refCount);
      if (n == 0)
        delete data;
    }
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &instance)
      : BGSObjectInstance(instance) {}
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSInventoryItem {
public:
  TESForm *pObject;
  struct Stack {
    char flagsAndCount[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  Stack *spStackData;
  template <class F> BSContainer::ForEachResult ForEachStack(const F &) const;
  static BGSInventoryItem &GetScratchItem();
};
class InventoryReadGuard {
  BSReadWriteLock *lock;

public:
  InventoryReadGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~InventoryReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  const TESObjectREFR *pUser;
  BGSObjectInstance BestCandidate;
  unsigned uiBestCandidateCount;
  float fBestScore;
  InventoryScoringFunctor(const TESObjectREFR *user)
      : pUser(user), BestCandidate(0, 0), uiBestCandidateCount(0),
        fBestScore(-FLT_MAX) {}
  BGSObjectInstance GetBestCandidate() const { return BestCandidate; }
};
class GetBestArmorFunctor : public InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  BIPED_OBJECT eBipedObject;
  bool bUseCannotWear;
  GetBestArmorFunctor(const TESObjectREFR *user, BIPED_OBJECT part,
                      bool cannotWear)
      : InventoryScoringFunctor(user), eBipedObject(part),
        bUseCannotWear(cannotWear) {}
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31, uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[8];
  } Buffer;
  void *buffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
  void Deallocate();
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore alloc;
    unsigned char bytes[N + 8];
  } ExtendedBuffer;
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.alloc.uiAllocSize = 0;
    ExtendedBuffer.alloc.uiUsingInternalBuffer = 1;
  }
  __forceinline TBO_InstanceData **buffer() {
    return static_cast<TBO_InstanceData **>(ExtendedBuffer.alloc.buffer());
  }
  void Deallocate() { ExtendedBuffer.alloc.Deallocate(); }
};
class InstanceArray : public BSTSmallArrayHeapAllocator<512>,
                      public BSTArrayBase {
public:
  InventoryIterator<TBO_InstanceData *> begin() { return !size ? 0 : buffer(); }
  InventoryIterator<TBO_InstanceData *> end() {
    return !size ? 0 : buffer() + size;
  }

  ~InstanceArray() {
    if (buffer()) {
      Deallocate();
      size = 0;
    }
  }
};
struct InstanceDataGatherer {
  InstanceArray &array;
  BSContainer::ForEachResult
  operator()(const BGSInventoryItem::Stack *stack) const {
    TBO_InstanceData *candidate = stack->spExtra->GetInstanceData();
    InstanceArray &targets = array;
    unsigned found = ~0u, count = targets.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
      if (targets.buffer()[i] == candidate)
        found = i;
    }
    if (found == ~0u) {
      unsigned i = targets.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>(&targets),
          targets.ExtendedBuffer.alloc.uiAllocSize, sizeof(candidate));
      if (i != ~0u)
        new (targets.buffer() + i) TBO_InstanceData *(candidate);
    }
    return BSContainer::Continue;
  }
  explicit InstanceDataGatherer(InstanceArray &a) : array(a) {}
};
// @f4-second-body 0x140421390
template <class F>
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack(const F &visitor) const {
  auto result = BSContainer::Continue;
  Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = visitor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}

class BGSInventoryList {
public:
  char eventSource[0x58];
  struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ListIterator<BGSInventoryItem> begin() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data);
    }
    ListIterator<BGSInventoryItem> end() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data) + size;
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
struct ContainerVisitor {
  BGSInventoryItem &scratch;
  InventoryScoringFunctor &scorer;
};
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *, unsigned);
extern int TESContainer_ForEachContainerObject_lambda_b3ff7820(BaseFormComponent *, const ContainerVisitor &);
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESForm *pBaseObject;
  char loadedState[0x10];
  BGSInventoryList *pInventoryList;
  BGSObjectInstanceT<TESObjectARMO> GetBestArmor(BIPED_OBJECT aeBodyPart,
                                                 bool abUseCanNotWear) const;
};
// src: PC_PDB_2019 0x1403ff2d0
BGSObjectInstanceT<TESObjectARMO>
TESObjectREFR::GetBestArmor(BIPED_OBJECT aeBodyPart,
                            bool abUseCanNotWear) const {
  GetBestArmorFunctor determineBestArmor(this, aeBodyPart, abUseCanNotWear);
  if (pInventoryList) {
    BGSInventoryList &list = *pInventoryList;
    InventoryScoringFunctor &f = determineBestArmor;
    InventoryReadGuard guard(list.RWLock);
    for (BGSInventoryItem &item : list.DataA) {
      int result;
      {
        InstanceArray instances;
        item.ForEachStack(InstanceDataGatherer(instances));
        result = 1;
        for (TBO_InstanceData *data : instances) {
          result = f.ScoreItem(item, BGSObjectInstance(item.pObject, data));
          if (result != 1)
            break;
        }
      }
      if (result != 1)
        break;
    }
  } else if (pBaseObject) {
    BaseFormComponent *container = TESForm_GetFormComponent_2(pBaseObject, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(),
                                  determineBestArmor};
      TESContainer_ForEachContainerObject_lambda_b3ff7820(container, visitor);
    }
  }
  return determineBestArmor.GetBestCandidate();
}
}   // namespace ns_TESObjectREFR_GetBestArmor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ff5c0  shared/tesforms/world/TESObjectREFR.cpp:20212
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetBestAmmo {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class TESAmmo;

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // 0x08
};

class TESForm
{
public:
    void* TESForm_GetFormComponent_2(unsigned int auiType);   // TESForm::GetFormComponent (PC_PDB_2019 callee name)
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        T* operator->() const { return pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal |= 1;   // Q14: a compound assignment (bLocal = 1 lets VS2012 fold both bitfield writes into one constant
                       // store; the game keeps the load / and / bts / store)
    }

    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };                               // 0x08
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        explicit iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;   // PC_PDB_2019 (named in the map)
};

struct lambda_78f18ee269838c4f0065e78b9e64b46e;

class BGSInventoryItem
{
public:
    // shared/misc/bgsinventoryitem.h: one stack of the item (PDB layout: next stack at 0x10, its extra data at 0x18)
    class Stack
    {
    public:
        void* pVTable;   // 0x00 (BSIntrusiveRefCounted vtable and count, not used here)
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;   // 0x10
        ExtraDataList* pExtra;   // 0x18
    };

    static BGSInventoryItem& GetScratchItem();

    // BGSInventoryItem::ForEachStack<lambda_78f18ee269838c4f0065e78b9e64b46e> (PC_PDB_2019 0x140421390; the map names it
    // only by the lambda's hash, so it is declared under its address name). Q14: its body is carried here because the
    // caller's code depends on the compiler seeing that it keeps no pointer to the functor (the capture store is hoisted
    // out of the item loop); it follows the game's function but is not checked byte for byte.
    BSContainer::ForEachResult ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const;

    TESBoundObject* pObject;   // 0x00
    void* pStackData;          // 0x08
};

// the lambda that gathers the distinct instance data of an item's stacks
struct lambda_78f18ee269838c4f0065e78b9e64b46e
{
    explicit lambda_78f18ee269838c4f0065e78b9e64b46e(BSTSmallArray<TBO_InstanceData*, 64>& arInstances) : rInstances(arInstances) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pData = arStack.pExtra->GetInstanceData();
        int iFound = -1;
        TBO_InstanceData** pItems = static_cast<TBO_InstanceData**>(rInstances.QBuffer());
        for (unsigned int i = 0; i < rInstances.size && iFound == -1; ++i) {
            if (pItems[i] == pData) {
                iFound = i;
            }
        }
        if (iFound == -1) {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > kFunctor(&rInstances);
            unsigned int uiIndex = rInstances.AddUninitialized(kFunctor, rInstances.uiCapacity, sizeof(TBO_InstanceData*));
            if (uiIndex != (unsigned int)-1) {
                TBO_InstanceData** pSlot = static_cast<TBO_InstanceData**>(rInstances.QBuffer()) + uiIndex;
                if (pSlot) {
                    *pSlot = pData;
                }
            }
        }
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& rInstances;
};

inline BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (Stack* pStack = static_cast<Stack*>(pStackData); pStack && eResult == BSContainer::Continue; pStack = pStack->pNextStack) {
        eResult = arFunctor(*pStack);
    }
    return eResult;
}

class BGSInventoryList
{
public:
    char cData000[0x58];   // 0x0 .. 0x58: not used here
    BSTArray<BGSInventoryItem> Data;   // 0x58
    void* unk070;                      // 0x70
    BSReadWriteLock Lock;              // 0x78
};

class TESObjectREFR;

class InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7InventoryScoringFunctor@@6B@)
{
public:
    // src: reasoned (the count and the best score belong to the base: the kept GetBestAmmoFunctor(void*) 0x140425af0 and
    // GetBestLight's functor both set them after BestInstance, before the derived vtable)
    explicit InventoryScoringFunctor(void* apUserData) : pUserData(apUserData), BestInstance(0, 0), uiCount(0), fBestScore(-FLT_MAX) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);

    void* pUserData;                    // 0x08
    BGSObjectInstance BestInstance;     // 0x10
    unsigned int uiCount;   // 0x20
    float fBestScore;       // 0x24
};

class GetBestAmmoFunctor : public InventoryScoringFunctor   // PC_PDB_2019 (constructor GetBestAmmoFunctor(void*) kept at 0x140425af0)
{
public:
    explicit GetBestAmmoFunctor(void* apUserData) : InventoryScoringFunctor(apUserData) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);
};

// the captures of the lambda handed to TESContainer::ForEachContainerObject for the base container (the scratch item, then
// the functor)
struct lambda_9301049b60fa8d0bb68536eea856e04e
{
    BGSInventoryItem* pScratchItem;
    GetBestAmmoFunctor* pFunctor;
};

// TESContainer::ForEachContainerObject<lambda_9301049b60fa8d0bb68536eea856e04e> (named in the map; called by its address name)
void TESContainer_ForEachContainerObject_lambda_7c1f6f0a(TESContainer* apContainer, const lambda_9301049b60fa8d0bb68536eea856e04e& arClosure);

class TESObjectREFR
{
public:
    TESAmmo* GetBestAmmo(unsigned int* apuiCount) const;

    char cData000[0xe0];   // 0x0 .. 0xe0: not used here
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    void* unk0E8;                       // 0xe8
    LOADED_REF_DATA* pLoadedData;                  // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

// src: PC_PDB_2019 0x1403ff5c0
TESAmmo* TESObjectREFR::GetBestAmmo(unsigned int* apuiCount) const
{
    GetBestAmmoFunctor determineBestAmmo(const_cast<TESObjectREFR*>(this));

    InventoryScoringFunctor& rFunctor = determineBestAmmo;   // Q14: called through the base (as GetBestLight's twin loop does); a call on the object loads its vtable after the BGSObjectInstance constructor
    if (BGSInventoryList* list = pInventoryList)
    {
        BSAutoReadLock locker(&list->Lock);
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::iterator item = list->Data.begin(), itemEnd = list->Data.end(); item != itemEnd; ++item)
        {
            {
                BSTSmallArray<TBO_InstanceData*, 64> instances;
                (*item).ForEachStack(lambda_78f18ee269838c4f0065e78b9e64b46e(instances));
                result = BSContainer::Continue;
                for (TBO_InstanceData* data : instances)
                {
                    result = rFunctor(*item, BGSObjectInstance(reinterpret_cast<TESForm*>((*item).pObject), data));
                    if (result != BSContainer::Continue)
                        break;
                }
            }
            if (result != BSContainer::Continue)
                break;
        }
    }
    else if (TESBoundObject* base = pObjectReference)
    {
        TESContainer* container = static_cast<TESContainer*>(reinterpret_cast<TESForm*>(base)->TESForm_GetFormComponent_2('TNCC'));
        if (container)
        {
            lambda_9301049b60fa8d0bb68536eea856e04e closure = { &BGSInventoryItem::GetScratchItem(), &determineBestAmmo };
            TESContainer_ForEachContainerObject_lambda_7c1f6f0a(container, closure);
        }
    }

    if (apuiCount)
        *apuiCount = determineBestAmmo.uiCount;
    BGSObjectInstance best(determineBestAmmo.BestInstance);
    return reinterpret_cast<TESAmmo*>(best.pObject);
}
}   // namespace ns_TESObjectREFR_GetBestAmmo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ff8a0  shared/tesforms/world/TESObjectREFR.cpp:20203
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetBestWeapon {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class InventoryIterator : public BSTArrayIteratorBase {
  T *current;

public:
  InventoryIterator(T *p) : current(p) {}
  InventoryIterator(const InventoryIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  InventoryIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const InventoryIterator &other) const {
    return current != other.current;
  }
};

template <class T> class ListIterator {
  T *current;

public:
  ListIterator(T *p) : current(p) {}
  ListIterator(const ListIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  ListIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ListIterator &other) const {
    return current != other.current;
  }
};

class TESObjectREFR;
enum BIPED_OBJECT : int;
enum COMBAT_WEAPON_TYPE : int;
enum WEAPON_TYPE : int;
extern const BIPED_OBJECT weaponToBipedObject[12];
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      long n = _InterlockedDecrement(&data->refCount);
      if (n == 0)
        delete data;
    }
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &instance)
      : BGSObjectInstance(instance) {}
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSInventoryItem {
public:
  TESForm *pObject;
  struct Stack {
    char flagsAndCount[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  Stack *spStackData;
  template <class F> BSContainer::ForEachResult ForEachStack(const F &) const;
  static BGSInventoryItem &GetScratchItem();
};
class InventoryReadGuard {
  BSReadWriteLock *lock;

public:
  InventoryReadGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~InventoryReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  const TESObjectREFR *pUser;
  BGSObjectInstance BestCandidate;
  unsigned uiBestCandidateCount;
  float fBestScore;
  InventoryScoringFunctor(const TESObjectREFR *user)
      : pUser(user), BestCandidate(0, 0), uiBestCandidateCount(0),
        fBestScore(-FLT_MAX) {}
  BGSObjectInstance GetBestCandidate() const { return BestCandidate; }
};
class GetBestWeaponFunctor : public InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  COMBAT_WEAPON_TYPE eCombatWeaponType;
  WEAPON_TYPE eWeaponType;
  BIPED_OBJECT eBipedObject;
  GetBestWeaponFunctor(const TESObjectREFR *user, COMBAT_WEAPON_TYPE combatType,
                       WEAPON_TYPE weaponType, bool useCannotWear)
      : InventoryScoringFunctor(user), eCombatWeaponType(combatType),
        eWeaponType(weaponType), eBipedObject(static_cast<BIPED_OBJECT>(-1)) {
    if (useCannotWear)
      eBipedObject = unsigned(weaponType) <= 11 ? weaponToBipedObject[weaponType] : static_cast<BIPED_OBJECT>(32);
  }
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31, uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[8];
  } Buffer;
  void *buffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
  void Deallocate();
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore alloc;
    unsigned char bytes[N + 8];
  } ExtendedBuffer;
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.alloc.uiAllocSize = 0;
    ExtendedBuffer.alloc.uiUsingInternalBuffer = 1;
  }
  __forceinline TBO_InstanceData **buffer() {
    return static_cast<TBO_InstanceData **>(ExtendedBuffer.alloc.buffer());
  }
  void Deallocate() { ExtendedBuffer.alloc.Deallocate(); }
};
class InstanceArray : public BSTSmallArrayHeapAllocator<512>,
                      public BSTArrayBase {
public:
  InventoryIterator<TBO_InstanceData *> begin() { return !size ? 0 : buffer(); }
  InventoryIterator<TBO_InstanceData *> end() {
    return !size ? 0 : buffer() + size;
  }

  ~InstanceArray() {
    if (buffer()) {
      Deallocate();
      size = 0;
    }
  }
};
struct InstanceDataGatherer {
  InstanceArray &array;
  BSContainer::ForEachResult
  operator()(const BGSInventoryItem::Stack *stack) const {
    TBO_InstanceData *candidate = stack->spExtra->GetInstanceData();
    InstanceArray &targets = array;
    unsigned found = ~0u, count = targets.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
      if (targets.buffer()[i] == candidate)
        found = i;
    }
    if (found == ~0u) {
      unsigned i = targets.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>(&targets),
          targets.ExtendedBuffer.alloc.uiAllocSize, sizeof(candidate));
      if (i != ~0u)
        new (targets.buffer() + i) TBO_InstanceData *(candidate);
    }
    return BSContainer::Continue;
  }
  explicit InstanceDataGatherer(InstanceArray &a) : array(a) {}
};
// @f4-second-body 0x140421390
template <class F>
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack(const F &visitor) const {
  auto result = BSContainer::Continue;
  Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = visitor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}

class BGSInventoryList {
public:
  char eventSource[0x58];
  struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ListIterator<BGSInventoryItem> begin() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data);
    }
    ListIterator<BGSInventoryItem> end() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data) + size;
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
struct ContainerVisitor {
  BGSInventoryItem &scratch;
  InventoryScoringFunctor &scorer;
};
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *, unsigned);
extern int TESContainer_ForEachContainerObject_lambda_9b7a32b3(BaseFormComponent *, const ContainerVisitor &);
struct __declspec(align(16)) OBJ_REFR {
  NiPoint3A Angle, Location;
  TESForm *pObjectReference;
};
class TESObjectREFR : public TESForm {
public:
  char refData[0xc0 - sizeof(TESForm)];
  OBJ_REFR data;
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList *pInventoryList;
  BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType,
                            bool abUseCanNotWear, float *apfScore) const;
};
// src: PC_PDB_2019 0x1403ff8a0
BGSObjectInstanceT<TESObjectWEAP>
TESObjectREFR::GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType,
                            bool abUseCanNotWear, float *apfScore) const {
  GetBestWeaponFunctor determineBestWeapon(this, aeType, aeWeaponType, abUseCanNotWear);
  if (pInventoryList) {
    BGSInventoryList &list = *pInventoryList;
    InventoryScoringFunctor &f = determineBestWeapon;
    InventoryReadGuard guard(list.RWLock);
    for (BGSInventoryItem &item : list.DataA) {
      int result;
      {
        InstanceArray instances;
        item.ForEachStack(InstanceDataGatherer(instances));
        result = 1;
        for (TBO_InstanceData *data : instances) {
          result = f.ScoreItem(item, BGSObjectInstance(item.pObject, data));
          if (result != 1)
            break;
        }
      }
      if (result != 1)
        break;
    }
  } else if (data.pObjectReference) {
    BaseFormComponent *container = TESForm_GetFormComponent_2(data.pObjectReference, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(),
                                  determineBestWeapon};
      TESContainer_ForEachContainerObject_lambda_9b7a32b3(container, visitor);
    }
  }
  if (apfScore)
    *apfScore = determineBestWeapon.fBestScore;
  return determineBestWeapon.GetBestCandidate();
}
}   // namespace ns_TESObjectREFR_GetBestWeapon
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ffbd0  shared/tesforms/world/TESObjectREFR.cpp:20230
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetBestLight {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class TESObjectLIGH;

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // 0x08
};

class TESForm
{
public:
    void* TESForm_GetFormComponent_2(unsigned int auiType);   // TESForm::GetFormComponent (PC_PDB_2019 callee name)
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        T* operator->() const { return pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal |= 1;   // Q14: a compound assignment (bLocal = 1 lets VS2012 fold both bitfield writes into one constant
                       // store; the game keeps the load / and / bts / store)
    }

    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };                               // 0x08
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        explicit iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;   // PC_PDB_2019 (named in the map)
};

struct lambda_78f18ee269838c4f0065e78b9e64b46e;

class BGSInventoryItem
{
public:
    // shared/misc/bgsinventoryitem.h: one stack of the item (PDB layout: next stack at 0x10, its extra data at 0x18)
    class Stack
    {
    public:
        void* pVTable;   // 0x00 (BSIntrusiveRefCounted vtable and count, not used here)
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;   // 0x10
        ExtraDataList* pExtra;   // 0x18
    };

    static BGSInventoryItem& GetScratchItem();

    // BGSInventoryItem::ForEachStack<lambda_78f18ee269838c4f0065e78b9e64b46e> (PC_PDB_2019 0x140421390; the map names it
    // only by the lambda's hash, so it is declared under its address name). Q14: its body is carried here because the
    // caller's code depends on the compiler seeing that it keeps no pointer to the functor (the capture store is hoisted
    // out of the item loop); it follows the game's function but is not checked byte for byte.
    BSContainer::ForEachResult ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const;

    TESBoundObject* pObject;   // 0x00
    void* pStackData;          // 0x08
};

// the lambda that gathers the distinct instance data of an item's stacks
struct lambda_78f18ee269838c4f0065e78b9e64b46e
{
    explicit lambda_78f18ee269838c4f0065e78b9e64b46e(BSTSmallArray<TBO_InstanceData*, 64>& arInstances) : rInstances(arInstances) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pData = arStack.pExtra->GetInstanceData();
        int iFound = -1;
        TBO_InstanceData** pItems = static_cast<TBO_InstanceData**>(rInstances.QBuffer());
        for (unsigned int i = 0; i < rInstances.size && iFound == -1; ++i) {
            if (pItems[i] == pData) {
                iFound = i;
            }
        }
        if (iFound == -1) {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > kFunctor(&rInstances);
            unsigned int uiIndex = rInstances.AddUninitialized(kFunctor, rInstances.uiCapacity, sizeof(TBO_InstanceData*));
            if (uiIndex != (unsigned int)-1) {
                TBO_InstanceData** pSlot = static_cast<TBO_InstanceData**>(rInstances.QBuffer()) + uiIndex;
                if (pSlot) {
                    *pSlot = pData;
                }
            }
        }
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& rInstances;
};

inline BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (Stack* pStack = static_cast<Stack*>(pStackData); pStack && eResult == BSContainer::Continue; pStack = pStack->pNextStack) {
        eResult = arFunctor(*pStack);
    }
    return eResult;
}

class BGSInventoryList
{
public:
    char cData000[0x58];   // 0x0 .. 0x58: not used here
    BSTArray<BGSInventoryItem> Data;   // 0x58
    void* unk070;                      // 0x70
    BSReadWriteLock Lock;              // 0x78
};

class TESObjectREFR;

class InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7InventoryScoringFunctor@@6B@)
{
public:
    // src: reasoned (the count and the best score belong to the base: the kept GetBestAmmoFunctor(void*) 0x140425af0 and
    // GetBestLight's functor both set them after BestInstance, before the derived vtable)
    explicit InventoryScoringFunctor(void* apUserData) : pUserData(apUserData), BestInstance(0, 0), uiCount(0), fBestScore(-FLT_MAX) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);

    void* pUserData;                    // 0x08
    BGSObjectInstance BestInstance;     // 0x10
    unsigned int uiCount;   // 0x20
    float fBestScore;       // 0x24
};

class GetBestLightFunctor : public InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7GetBestLightFunctor@@6B@)
{
public:
    explicit GetBestLightFunctor(void* apUserData) : InventoryScoringFunctor(apUserData) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);
};

// the captures of the lambda handed to TESContainer::ForEachContainerObject for the base container (the scratch item, then
// the functor)
struct lambda_fe945bdb76f616b9bd259706bc389797
{
    BGSInventoryItem* pScratchItem;
    GetBestLightFunctor* pFunctor;
};

// TESContainer::ForEachContainerObject<lambda_fe945bdb76f616b9bd259706bc389797> (named in the map; called by its address name)
void TESContainer_ForEachContainerObject_lambda_fe945bdb(TESContainer* apContainer, const lambda_fe945bdb76f616b9bd259706bc389797& arClosure);

class TESObjectREFR
{
public:
    TESObjectLIGH* GetBestLight() const;

    char cData000[0xe0];   // 0x0 .. 0xe0: not used here
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    void* unk0E8;                       // 0xe8
    LOADED_REF_DATA* pLoadedData;                  // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

// src: PC_PDB_2019 0x1403ffbd0
TESObjectLIGH* TESObjectREFR::GetBestLight() const
{
    GetBestLightFunctor getBestLight(const_cast<TESObjectREFR*>(this));

    InventoryScoringFunctor& rFunctor = getBestLight;   // Q14: called through the base (as GetBestAmmo's twin loop does); a call on the object loads its vtable after the BGSObjectInstance constructor
    if (BGSInventoryList* list = pInventoryList)
    {
        BSAutoReadLock locker(&list->Lock);
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::iterator item = list->Data.begin(), itemEnd = list->Data.end(); item != itemEnd; ++item)
        {
            {
                BSTSmallArray<TBO_InstanceData*, 64> instances;
                (*item).ForEachStack(lambda_78f18ee269838c4f0065e78b9e64b46e(instances));
                result = BSContainer::Continue;
                for (TBO_InstanceData* data : instances)
                {
                    result = rFunctor(*item, BGSObjectInstance(reinterpret_cast<TESForm*>((*item).pObject), data));
                    if (result != BSContainer::Continue)
                        break;
                }
            }
            if (result != BSContainer::Continue)
                break;
        }
    }
    else if (TESBoundObject* base = pObjectReference)
    {
        TESContainer* container = static_cast<TESContainer*>(reinterpret_cast<TESForm*>(base)->TESForm_GetFormComponent_2('TNCC'));
        if (container)
        {
            lambda_fe945bdb76f616b9bd259706bc389797 closure = { &BGSInventoryItem::GetScratchItem(), &getBestLight };
            TESContainer_ForEachContainerObject_lambda_fe945bdb(container, closure);
        }
    }

    BGSObjectInstance best(getBestLight.BestInstance);
    return reinterpret_cast<TESObjectLIGH*>(best.pObject);
}
}   // namespace ns_TESObjectREFR_GetBestLight
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ffea0  shared/tesforms/world/TESObjectREFR.cpp:20294
namespace ns_TESObjectREFR_GetKeywordItemCount {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: reasoned (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);



class TESBoundObject : public TESForm
{
};


// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted; next stack at 0x10, count at 0x20, flags at 0x24)
    class Stack
    {
    public:
        enum
        {
            EQUIP_STATE_MASK = 7,   // src: reasoned (the equip-state bits of the flags)
        };

        virtual ~Stack();

        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        bool IsEquipped() const { return (usFlags & EQUIP_STATE_MASK) != 0; }

        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        void* spExtra;             // 0x18
        unsigned int iCount;       // 0x20
        unsigned short usFlags;    // 0x24
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        Stack* pStack = pStackData;
        while (eResult == BSContainer::Continue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->pNextStack;
        }
        return eResult;
    }

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    unsigned int uiPad70;
    float fCachedWeight;
    mutable BSReadWriteLock RWLock;
};

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; no map name)
TESContainer* TESForm_GetFormComponent_2(const TESBoundObject* apForm, unsigned int auiComponentType);

// Counts the items of a type whose stacks have the keyword, optionally only equipped ones.
struct KeywordItemCountFunctor   // src: reasoned name
{
    KeywordItemCountFunctor(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly, BSScrapArray<TESForm*>* apOutObjects)
        : pOutObjects(apOutObjects), pKeywordForm(0), pKeyword(apKeyword), pCurrentObject(0), uiCount(0),
          eFilterType(aeFilterType), bEquippedOnly(abEquippedOnly)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
        if (!eFilterType || (arItem.pObject && arItem.pObject->cFormType == eFilterType))
        {
            pCurrentObject = arItem.pObject;
            arItem.ForEachStack(*this);
        }
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pKeywordForm))
        {
            uiCount += arStack.iCount;
            if (pOutObjects)
                AddUnique(*pOutObjects, pCurrentObject);
        }
        return BSContainer::Continue;
    }

    BSScrapArray<TESForm*>* pOutObjects;
    BGSKeywordForm* pKeywordForm;
    const BGSKeyword* pKeyword;
    TESForm* pCurrentObject;
    unsigned int uiCount;
    ENUM_FORM_ID eFilterType;
    bool bEquippedOnly;
};

// The captures of the lambda handed to TESContainer::ForEachContainerObject (the scratch item, then the functor).
struct ContainerObjectVisitor   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;
    KeywordItemCountFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_9301049b(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                     BSScrapArray<TESForm*>* apOutObjects) const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// How many items with the keyword the reference holds (in its inventory, or its base container).
// src: PC_PDB_2019 0x1403ffea0
unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm*>* apOutObjects) const
{
    KeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(&pList->RWLock);
        pList->DataA.ForEach(func);
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? TESForm_GetFormComponent_2(pObjectReference, 'TNCC') : 0;   // src: reasoned (the container component's type)
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_9301049b(pContainer, kVisitor);
        }
    }
    return func.uiCount;
}
}   // namespace ns_TESObjectREFR_GetKeywordItemCount

// @f4 0x140400370  shared/tesforms/world/TESObjectREFR.cpp:20384
namespace ns_TESObjectREFR_GetComponentItemCount {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct Obj400370 {
    uint8_t unk00[0xe0];
    void* ptrE0;
    uint8_t unkE8[0x10];
    InnerF8* innerF8;
};

struct Args400370 {
    void** pArg2;
    uint8_t* pArg3;
    uint32_t* pRes;
};

struct Pair400370 {
    void* a;
    Args400370* b;
};

extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(void* sub58, Args400370* args);
extern void* TESForm_GetFormComponent_2(void* ptrE0, uint32_t tag);
extern void* BGSInventoryItem_GetScratchItem();
extern void TESContainer_ForEachContainerObject_lambda_d6ae7bb7(void* sub, Pair400370* pair);

// src: PC_PDB_2019 0x140400370
uint32_t LocalFn(Obj400370* self, void* apComponent, uint8_t abCountComponents) {
    uint32_t res = 0;
    Args400370 args;
    args.pArg2 = &apComponent;
    args.pArg3 = &abCountComponents;
    args.pRes = &res;
    InnerF8* inner = self->innerF8;
    if (inner) {
        {
            ScopedReadLock guard(&inner->lock78);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(inner->sub58, &args);
        }
        return res;
    }
    if (self->ptrE0) {
        void* sub = TESForm_GetFormComponent_2(self->ptrE0, 0x544e4343);
        if (sub) {
            Pair400370 pair;
            pair.a = BGSInventoryItem_GetScratchItem();
            pair.b = &args;
            TESContainer_ForEachContainerObject_lambda_d6ae7bb7(sub, &pair);
        }
        return res;
    }
    return 0;
}
}   // namespace ns_TESObjectREFR_GetComponentItemCount

// @f4 0x140400640  shared/tesforms/world/TESObjectREFR.cpp:22614
namespace ns_TESObjectREFR_GetPermanentActorValue {
struct Target {
    uint8_t pad0[0x18];
    uint8_t sub[1];
};

struct Inner {
    uint8_t pad0[0x8];
    uint8_t table[0x18];
    uint8_t lock[1];
};

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
Target* BaseExtraList_GetExtraData(void*, uint8_t);
float* ActorValueStorage_GetModifiers(void*, void*);

struct Guard {
    void* p;
    Guard(void* q) : p(q) { BSReadWriteLock_LockForRead(p); }
    ~Guard() { if (p) BSReadWriteLock_UnlockRead(p); }
};

class TESObjectREFR {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float GetBase();
    float Compute(void* key);
    uint8_t pad8[0xa0];
    Inner* inner;
};

float TESObjectREFR::Compute(void* arInfo)
{
    float base = GetBase();
    Inner* in = inner;
    Target* t;
    {
        Guard g(in->lock);
        t = BaseExtraList_GetExtraData((uint8_t*)in + 8, 0xc2);
    }
    if (t)
    {
        void* sub = t->sub;
        if (sub)
        {
            float* p = ActorValueStorage_GetModifiers(sub, arInfo);
            base = base + (p ? *p : 0.0f);
        }
    }
    return base;
}
}   // namespace ns_TESObjectREFR_GetPermanentActorValue

// @f4 0x1404006e0  shared/tesforms/world/TESObjectREFR.cpp:22631
namespace ns_TESObjectREFR_GetBaseActorValue {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct InnerA8 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Entry4006e0 {
    uint8_t unk00[0x18];
    uint8_t sub18[8];
};

struct ActorValueInfo {
    uint8_t unk00[0x184];
    float fDefaultValue;
};

struct Obj4006e0 {
    uint8_t unk00[0x88];
    void* ptr88;
    uint8_t unk90[0x18];
    InnerA8* innerA8;
};

extern Entry4006e0* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern float ActorValueStorage_GetBaseActorValue(void* sub18, ActorValueInfo* arg);
extern void* TESForm_GetFormComponent_2(void* ptr88, uint32_t tag);
extern float BGSPropertySheet_GetPropertyValue(void* p, ActorValueInfo* arg);

// src: PC_PDB_2019 0x1404006e0
float LocalFn(Obj4006e0* self, ActorValueInfo* arInfo) {
    float val = arInfo->fDefaultValue;
    InnerA8* inner = self->innerA8;
    Entry4006e0* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0xc2);
    }
    if (e && e->sub18) {
        val = ActorValueStorage_GetBaseActorValue(e->sub18, arInfo);
    }
    void* p = TESForm_GetFormComponent_2(self->ptr88, 0x53525043);
    if (p) {
        val += BGSPropertySheet_GetPropertyValue(p, arInfo);
    }
    return val;
}
}   // namespace ns_TESObjectREFR_GetBaseActorValue

// @f4 0x140400aa0  shared/tesforms/world/TESObjectREFR.cpp:22792
namespace ns_TESObjectREFR_GetModifier {
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    __forceinline explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        BSReadWriteLock_LockForRead(lock);
    }
    __forceinline ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

struct ValueKey;
struct ValueTable;
float* ActorValueStorage_GetModifiers(ValueTable* table, ValueKey* key);

struct ValueExtra {
    uint8_t unk00[0x18];
    uint8_t table[8];
};

ValueExtra* BaseExtraList_GetExtraData(BaseExtraList* list, uint8_t type);

struct ExtraDataList {
    uint64_t unk00;
    uint8_t list[0x18];
    BSReadWriteLock lock;
};

struct TESObjectREFR {
    float TESObjectREFR_GetModifier(int32_t index, ValueKey* key);

    uint8_t unk00[0xa8];
    ExtraDataList* extraList;
};

// Reads value index of the key's table in extra data 0xC2.
float TESObjectREFR::TESObjectREFR_GetModifier(int32_t aeModifier, ValueKey* arInfo) {
    ExtraDataList* extras = extraList;
    ValueExtra* extra;
    {
        BSAutoReadLock locker(&extras->lock);
        extra = BaseExtraList_GetExtraData(reinterpret_cast<BaseExtraList*>(extras->list), 0xc2);
    }
    if (extra) {
        ValueTable* table = reinterpret_cast<ValueTable*>(extra->table);
        if (table) {
            float* values = ActorValueStorage_GetModifiers(table, arInfo);
            if (values) {
                return values[aeModifier];
            }
        }
    }
    return 0.0f;
}
}   // namespace ns_TESObjectREFR_GetModifier

// @f4 0x140401550  shared/tesforms/world/TESObjectREFR.cpp:23113
namespace ns_TESObjectREFR_UsesStaticVisibility {

// src: PC_PDB_2019 (BSAutoReadAndWriteLockPolicy: the read side)
template <class T>
struct BSAutoReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSet over a scatter table: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key kKey;
        Entry* pNext;
    };

    // Whether the key is in the set.
    __forceinline bool Contains(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == aKey)
                        return true;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return false;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};


// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// src: PC_PDB_2019 (ExtraDataList: the list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    char cData00[0x08];
    BaseExtraList kExtraData;       // 0x08
    char cData09[0x20 - 0x09];
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// The cell extra (type 0x15) listing the form IDs of the references drawn with static visibility (names assumed).
class ExtraStaticVisibilityRefs
{
public:
    enum
    {
        EXTRA_TYPE = 0x15
    };

    char cData00[0x18];
    BSTSet<unsigned int> RefIDs;   // 0x18
};

// src: PC_PDB_2019 (TESObjectCELL: its extra data at 0x48)
class TESObjectCELL
{
public:
    char cData00[0x48];
    ExtraDataList* pExtraList;   // 0x48
};

// src: PC_PDB_2019 (TESForm: its form ID at 0x14)
class TESForm
{
public:
    bool IsCreated() const;

    char cData00[0x14];
    unsigned int uiFormID;   // 0x14
};

// src: PC_PDB_2019 (TESObjectREFR: its cell at 0xb8)
class TESObjectREFR : public TESForm
{
public:
    bool UsesStaticVisibility(bool* apbOutHasAnims) const;

    char cData18[0xb8 - 0x18];
    TESObjectCELL* pParentCell;   // 0xb8
};

// Whether the reference is one its cell draws with static visibility; references created at run time never are.
// (This build does not report animations through apbOutHasAnims.)
// src: PC_PDB_2019 0x140401550
bool TESObjectREFR::UsesStaticVisibility(bool* apbOutHasAnims) const
{
    bool bResult = false;
    if (!IsCreated())
    {
        const TESObjectCELL* pCell = pParentCell;
        if (pCell)
        {
            ExtraDataList* pExtraList = pCell->pExtraList;
            const ExtraStaticVisibilityRefs* pExtra;
            {
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kLock(pExtraList->kExtraRWLock);
                pExtra = reinterpret_cast<const ExtraStaticVisibilityRefs*>(pExtraList->kExtraData.GetExtraData(ExtraStaticVisibilityRefs::EXTRA_TYPE));
            }
            if (pExtra)
                bResult = pExtra->RefIDs.Contains(uiFormID);
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_UsesStaticVisibility

// @f4 0x140401640  shared/tesforms/world/TESObjectREFR.cpp:23294
namespace ns_TESObjectREFR_RegisterWithPrecomputedVisibility {


// src: PC_PDB_2019 (NiLight, BSLight: reference counted)
class NiLight : public NiRefObject
{
};


// src: PC_PDB_2019 (REFR_LIGHT: the light of a reference and its renderer light)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 0x00
    NiPointer<BSLight> spBSLight;     // 0x08
    float fWantDimmer;                      // 0x10
};

// src: PC_PDB_2019 (BSTTuple<void (*)(void*, bool), void*>)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}

    T1 first;
    T2 second;
};

typedef void (*VisibilityCallback)(void* apData, bool abVisible);

bool TryCopyExtraDataValue(void* apExtraList, void* apValue);   // ExtraDataList::GetLight (the map files it under this name)

namespace
{
    void UpdateLightVisibility(void* apLight, bool abVisible);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiFormID, bool abOpen);
    }

    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
}

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObject, const BSTTuple<VisibilityCallback, void*>& arCallback);
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
};

// src: PC_PDB_2019 (TESForm: the form flags at 0x10, the id at 0x14, the in-game flags at 0x18, the type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_form_000();
    virtual void unresolved_vfunc_form_001();
    virtual void unresolved_vfunc_form_002();
    virtual void unresolved_vfunc_form_003();
    virtual void unresolved_vfunc_form_004();
    virtual void unresolved_vfunc_form_005();
    virtual void unresolved_vfunc_form_006();
    virtual void unresolved_vfunc_form_007();
    virtual void unresolved_vfunc_form_008();
    virtual void unresolved_vfunc_form_009();
    virtual void unresolved_vfunc_form_010();
    virtual void unresolved_vfunc_form_011();
    virtual void unresolved_vfunc_form_012();
    virtual void unresolved_vfunc_form_013();
    virtual void unresolved_vfunc_form_014();
    virtual void unresolved_vfunc_form_015();
    virtual void unresolved_vfunc_form_016();
    virtual void unresolved_vfunc_form_017();
    virtual void unresolved_vfunc_form_018();
    virtual void unresolved_vfunc_form_019();
    virtual void unresolved_vfunc_form_020();
    virtual void unresolved_vfunc_form_021();
    virtual void unresolved_vfunc_form_022();
    virtual void unresolved_vfunc_form_023();
    virtual void unresolved_vfunc_form_024();
    virtual void unresolved_vfunc_form_025();
    virtual void unresolved_vfunc_form_026();
    virtual void unresolved_vfunc_form_027();
    virtual void unresolved_vfunc_form_028();
    virtual void unresolved_vfunc_form_029();
    virtual void unresolved_vfunc_form_030();
    virtual void unresolved_vfunc_form_031();
    virtual void unresolved_vfunc_form_032();
    virtual void unresolved_vfunc_form_033();
    virtual void unresolved_vfunc_form_034();
    virtual void unresolved_vfunc_form_035();
    virtual void unresolved_vfunc_form_036();
    virtual void unresolved_vfunc_form_037();
    virtual void unresolved_vfunc_form_038();
    virtual void unresolved_vfunc_form_039();
    virtual void unresolved_vfunc_form_040();
    virtual void unresolved_vfunc_form_041();
    virtual void unresolved_vfunc_form_042();
    virtual void unresolved_vfunc_form_043();
    virtual void unresolved_vfunc_form_044();
    virtual void unresolved_vfunc_form_045();
    virtual void unresolved_vfunc_form_046();
    virtual void unresolved_vfunc_form_047();
    virtual void unresolved_vfunc_form_048();
    virtual void unresolved_vfunc_form_049();
    virtual void unresolved_vfunc_form_050();
    virtual void unresolved_vfunc_form_051();
    virtual void unresolved_vfunc_form_052();
    virtual void unresolved_vfunc_form_053();
    virtual void unresolved_vfunc_form_054();
    virtual void unresolved_vfunc_form_055();
    virtual void unresolved_vfunc_form_056();
    virtual void unresolved_vfunc_form_057();
    virtual void unresolved_vfunc_form_058();
    virtual void unresolved_vfunc_form_059();
    virtual void unresolved_vfunc_form_060();
    virtual void unresolved_vfunc_form_061();
    virtual void unresolved_vfunc_form_062();
    virtual void unresolved_vfunc_form_063();
    virtual void unresolved_vfunc_form_064();
    virtual void unresolved_vfunc_form_065();
    virtual void unresolved_vfunc_form_066();
    virtual void unresolved_vfunc_form_067();
    virtual void unresolved_vfunc_form_068();
    virtual void unresolved_vfunc_form_069();
    virtual void unresolved_vfunc_form_070();
    virtual void unresolved_vfunc_form_071();
    virtual void unresolved_vfunc_form_072();
    virtual void unresolved_vfunc_form_073();
    virtual void unresolved_vfunc_form_074();
    virtual void unresolved_vfunc_form_075();
    virtual void unresolved_vfunc_form_076();
    virtual void unresolved_vfunc_form_077();
    virtual void unresolved_vfunc_form_078();
    virtual void unresolved_vfunc_form_079();
    virtual bool IsLightOn() const;   // slot 80 (+0x280): name assumed

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    unsigned char ucFormType;       // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool IsHidden() const
    {
        const bool bResult = (usFlags >> 13) & 1;
        return bResult;
    }
};

enum
{
    FORM_TYPE_LIGH = 0x22,
    EXTRA_DOOR_STATE = 0x6d   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slots 139/140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D() const;                     // slot 140 (+0x460): overloads are laid out in reverse
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    bool UsesStaticVisibility(bool* apbDoor = 0) const;
    bool IsInitiallyDisabled() const
    {
        const bool bResult = (usInGameFlags >> 2) & 1;
        return bResult;
    }
    bool Is3DHidden() const
    {
        if (pLoadedData)
            return (pLoadedData->usFlags >> 13) & 1;
        return false;
    }
    bool IsFormFlag14Set() const
    {
        const bool bResult = (uiFormFlags >> 14) & 1;
        return bResult;
    }
    bool IsMarker() const;
    void RegisterWithPrecomputedVisibility() const;

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    char cData1A[0xb8 - 0x1a];
    TESObjectCELL* pParentCell;     // 0xb8
    char cDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;      // 0xe0
    char cDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char cDataF8[0x100 - 0xf8];
    ExtraDataList* pExtraList;      // 0x100
};

extern TES* tes_2;                                                  // the TES singleton
extern TESObjectREFR* pPlayer_2;                                        // the player
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;     // the multi-cell visibility data
extern bool bUseAttachRefController_uValue_str;

// Registers the reference's 3D with the precomputed visibility system, once its cell is loaded.
// src: PC_PDB_2019 0x140401640
void TESObjectREFR::RegisterWithPrecomputedVisibility() const
{
    if (!Get3D() || !pParentCell || !tes_2->IsCellLoaded(pParentCell, true))
        return;
    if (UsesStaticVisibility())
    {
        if (pExtraList->GetByType(EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
        return;
    }
    if (IsInitiallyDisabled() && Is3DHidden() && !bUseAttachRefController_uValue_str)
        return;
    NiAVObject* p3D = Get3D();
    if (pObjectReference->ucFormType == FORM_TYPE_LIGH)
    {
        if (pObjectReference->IsLightOn())
        {
            REFR_LIGHT light;
            TryCopyExtraDataValue(pExtraList, &light);
            if (light.spLight)
            {
                BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)));
                if (light.spBSLight && !IsFormFlag14Set())
                {
                    const BSTTuple<VisibilityCallback, void*> callback(UpdateLightVisibility, light.spBSLight);
                    BSPreCulledObjects::AddVisibilityCallBackForObj(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)), callback);
                }
            }
        }
        else
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(p3D);
    }
    else if (p3D != pPlayer_2->Get3D(true) && !IsMarker())
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(p3D);
    BSPreCulledObjects::UpdateIDto3DMap(uiFormID, 0);
}
}   // namespace ns_TESObjectREFR_RegisterWithPrecomputedVisibility

// @f4 0x140401810  shared/tesforms/world/TESObjectREFR.cpp:23362
namespace ns_TESObjectREFR_UnregisterFromPrecomputedVisibility {
// src: PC_PDB_2019 0x140401810
// TESObjectREFR::UnregisterFromPrecomputedVisibility (Shared/TESForms/World/TESObjectREFR.cpp): takes the reference
// out of the precomputed-visibility data. A marker light unregisters its light node; a reference with static
// visibility that has door-state extra data first marks its door as open; everything else unregisters its 3D.




class NiLight : public NiAVObject
{
};


// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 00
    NiPointer<BSLight> spBSLight;     // 08
    float fWantDimmer;                // 10
};




// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    enum
    {
        EXTRA_DOOR_STATE = 0x6D       // the extra data that ties a door to its precomputed-visibility door state
    };

    bool GetLight(REFR_LIGHT& aLight) const;

    __forceinline BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    volatile long uiRefCount;                 // 00
    BaseExtraList ExtraData;                  // 08
    mutable BSReadWriteLock ExtraRWLock;      // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };

    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiDoorID, bool abOpen);
    }
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;   // MultiCellVisibilityData::pinstance

// src: PC_PDB_2019 (TESForm, reduced: virtual slots listed up to TESObject::IsMarker)
class TESFileArray;
class TESForm
{
public:
    enum
    {
        kLIGH = 0x22
    };

    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();

    TESFileArray* pSourceFiles;               // 08
    unsigned int uiFormFlags;         // 10
    unsigned int uiFormID;            // 14
    unsigned short usInGameFormFlags; // 18
    unsigned char cFormType;          // 1a
};

// src: PC_PDB_2019 (TESObject)
class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESBoundObject : public TESObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    bool UsesStaticVisibility(bool* apbIsDoor = 0) const;
    void UnregisterFromPrecomputedVisibility() const;

    char cBaseData20[0xc0];                        // 20 the other bases and fields up to OBJ_REFR's base object
    TESBoundObject* pObjectReference;              // e0 data.objectReference
    char cData28[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;    // 100
};

void TESObjectREFR::UnregisterFromPrecomputedVisibility() const
{
    TESBoundObject* pBase = pObjectReference;
    if (pBase->cFormType == kLIGH)
    {
        if (pBase->IsMarker())
        {
            REFR_LIGHT light;
            spExtraList->GetLight(light);
            if (light.spLight)
                BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(light.spLight);
            return;
        }
    }
    else if (UsesStaticVisibility())
    {
        if (spExtraList->GetByType(ExtraDataList::EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
    }
    BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
    pVisibility->UnregisterDynamicObject(Get3D());
}
}   // namespace ns_TESObjectREFR_UnregisterFromPrecomputedVisibility

// @f4 0x140401970  shared/tesforms/world/TESObjectREFR.cpp:16482
namespace ns_TESObjectREFR_DropAddOn3DReplacement {
class __declspec(align(16)) NiPoint4 {
public:
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float m_pt[4];
  };
  void Set(float a, float b, float c, float d) {
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.v.x, other.v.y, other.v.z, other.v.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSFadeNode;
class NiAVObject;
class TESObjectREFR;
template <class T> struct NiTFlags {
  T bits;
  bool IsSet(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
};
struct SceneMethods {
  void *objectMethods[6];
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char objectNet[0x20];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  NiTransform m_kPreviousWorld;
  NiCollisionObject *m_spCollisionObject;
  NiTFlags<unsigned __int64> m_uFlags;
  TESObjectREFR *pUserData;
  bool HasFlag(unsigned bit) const { return m_uFlags.IsSet(bit); }
};
class BSFadeNode : public NiAVObject {};
class hknpBSWorld;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const *);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class TESObjectCELL;
struct ReferenceMethods {
  void *formAndReferenceMethods[133];
  void (*InitHavok)(TESObjectREFR *);
  void *sceneMethods[2];
  void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
};
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0x98];
  TESObjectCELL *pParentCell;
  void DropAddOn3DReplacement(NiAVObject *);
  void CheckAnimsNeedTransformUpdates(BSFadeNode &) const;
  void Set3DSimple(NiAVObject *, bool);
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern bool bhkWorld_RemoveObjects(NiAVObject *, bool, bool);
extern void TESObjectCELL_AttachReference3D(TESObjectCELL *, TESObjectREFR *, bool, bool);
extern void bhkUtilFunctions_MoveFirstCollisionObjectToRoot(NiAVObject &, NiAVObject *);
extern bool bhkWorld_SetMotion(NiAVObject *, int, bool, bool, bool);
extern void bhkUtilFunctions_SetLayer(NiAVObject *, int);
// src: PC_PDB_2019 0x140401970
void TESObjectREFR::DropAddOn3DReplacement(NiAVObject *ap3d) {
  if (!ap3d || !ap3d->HasFlag(14))
    return;
  BSFadeNode *fade = ap3d->methods->IsFadeNode(ap3d);
  if (!fade || !pParentCell)
    return;
  CheckAnimsNeedTransformUpdates(*fade);
  WorldLock lock(TESObjectCELL_GetbhkWorld(pParentCell));
  ap3d->m_kLocal.translate = ap3d->m_kWorld.translate;
  for (int row = 0; row < 2; ++row)
    ap3d->m_kLocal.rotate.m_pEntry[row] = ap3d->m_kWorld.rotate.m_pEntry[row];
  const NiPoint4 &src = ap3d->m_kWorld.rotate.m_pEntry[2];
  NiPoint4 &dst = ap3d->m_kLocal.rotate.m_pEntry[2];
  const float x = src.v.x;
  const float w = src.v.w;
  const float z = src.v.z;
  const float y = src.v.y;
  dst.v.x = x;
  ReferenceMethods *methods = *reinterpret_cast<ReferenceMethods **>(this);
  dst.v.y = y;
  dst.v.z = z;
  dst.v.w = w;
  methods->Set3D(this, 0, true);
  Set3DSimple(ap3d, true);
  bhkWorld_RemoveObjects(ap3d, true, false);
  fade->pUserData = this;
  TESObjectCELL_AttachReference3D(pParentCell, this, false, false);
  bhkUtilFunctions_MoveFirstCollisionObjectToRoot(*ap3d, 0);
  bhkWorld_SetMotion(ap3d, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, true);
  (*reinterpret_cast<ReferenceMethods **>(this))->InitHavok(this);
  bhkUtilFunctions_SetLayer(ap3d, L_WEAPON);
}
}   // namespace ns_TESObjectREFR_DropAddOn3DReplacement

// @f4 0x140401f90  shared/tesforms/world/TESObjectREFR.cpp:12094
namespace ns_TESObjectREFR_GetMagicCaster {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    virtual ~BSExtraData();
    BSExtraData* pNext;   // 08
    uint64_t unk10;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aeType) const {
        BSAutoReadLock kLocker(&kExtraRWLock);
        return kExtraList.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoWriteLock kLocker(&kExtraRWLock);
        return kExtraList.AddExtra(apExtra);
    }
    uint64_t unk00;
    BaseExtraList kExtraList;                  // 08
    mutable BSReadWriteLock kExtraRWLock;      // 20
};


class ExtraMagicCaster : public BSExtraData, public MagicCaster {
public:
    ExtraMagicCaster();
};

class TESObjectREFR;

class NonActorMagicCaster : public ExtraMagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* apRef) : pCasterReference(apRef), kState() {}
    virtual ~NonActorMagicCaster();
    TESObjectREFR* pCasterReference;   // 60
    struct State { State() : uiFlags(0) {} uint32_t uiFlags; } kState;   // 68
};

namespace MagicSystem {
enum CastingSource { kLeftHand = 0, kRightHand = 1, kOther = 2, kInstant = 3 };
}

class TESObjectREFR {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void AddChange(uint32_t auiChangeFlags);

    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* spExtraList;   // 100
};

// src: PC_PDB_2019 0x140401f90
MagicCaster* TESObjectREFR::GetMagicCaster(MagicSystem::CastingSource) {
    BSAutoWriteLock kLocker(&spExtraList->kExtraRWLock);
    NonActorMagicCaster* pCaster = dynamic_cast<NonActorMagicCaster*>(spExtraList->GetByType(0x31));
    if (!pCaster) {
        pCaster = new NonActorMagicCaster(this);
        spExtraList->AddExtra(pCaster);
        AddChange(0x80000000);
    }
    return pCaster;
}
}   // namespace ns_TESObjectREFR_GetMagicCaster

// @f4 0x1404023f0  shared/tesforms/world/TESObjectREFR.cpp:12281
namespace ns_TESObjectREFR_FilteredAddObject {



class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;

struct NiTransform { float rotation[3][4]; NiPoint3 translate; float scale; };

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;

public:
    enum { SELECTIVE_UPDATE = 2, SELECTIVE_UPDATE_TRANSFORMS = 4, SELECTIVE_UPDATE_RIGID = 16 };
    uint64_t flags;
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }

protected:
    NiAVObject* m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};
class bhkWorld;
namespace bhkWorldNS {
    enum OBJECTACTION : int;
    struct ObjectRecData {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        union UDATA { uintptr_t words[5]; } uDataA;
        bool bRecurse;
    };
}

class bhkWorld {
public:
    static void AddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

class TESFileArray;
enum ENUM_FORM_ID { kLIGH = 0x22 };

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {
    unsigned char boundObjectFields[0x68 - sizeof(TESObject)];
};
class TESBoundAnimObject : public TESBoundObject {};

struct OBJ_LIGH {
    enum { kCanCarryBit = 1 };
    int32_t time;
    uint32_t radius, color, flags;
};

class TESObjectLIGH : public TESBoundAnimObject {
    unsigned char formComponents[0x148 - sizeof(TESBoundAnimObject)];
    OBJ_LIGH data;

public:
    bool CanCarry() const { return (data.flags >> OBJ_LIGH::kCanCarryBit) & 1; }
};

class TESContainer {
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESObjectCELL;
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    unsigned char interfacesAndEvents[0xb8 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

public:
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    static void FilteredAddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

extern SettingT<INISettingCollection> bPreventHavokAddAll;
extern SettingT<INISettingCollection> bPreventHavokAddClutter;

// src: PC_PDB_2019 0x1404023f0
void TESObjectREFR::FilteredAddObject(bhkNPCollisionObject* apCollision, bhkWorldNS::ObjectRecData& arData)
{
    if (!bPreventHavokAddAll.uValue.b) {
        bool add = true;
        if (bPreventHavokAddClutter.uValue.b && apCollision) {
            NiAVObject* sceneObject = apCollision->GetSceneObject();
            NiPointer<TESObjectREFR> reference = FindReferenceFor3D(sceneObject);
            if (reference && reference->GetObjectReference() &&
                TESContainer::ContainerCanHoldType(reference->GetObjectReference()->GetFormType())) {
                add = false;
                TESObjectLIGH* light = 0;
                if (reference->GetObjectReference()->GetFormType() == kLIGH)
                    light = static_cast<TESObjectLIGH*>(reference->GetObjectReference());
                if (light && !light->CanCarry())
                    add = true;
                if (!add) {
                    sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
                    sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
                    arData.bRecurse = false;
                }
            }
        }
        if (add)
            bhkWorld::AddObject(apCollision, arData);
    } else {
        NiAVObject* sceneObject = apCollision->GetSceneObject();
        sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
        sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
        arData.bRecurse = false;
    }
}
}   // namespace ns_TESObjectREFR_FilteredAddObject

// @f4 0x140402680  shared/tesforms/world/TESObjectREFR.cpp:12654
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
#pragma push_macro("VIRTUAL_SLOT")
namespace ns_TESObjectREFR_InitHavok {
class TESObjectREFR;
class hclBSWorld;

enum FormType : uint32_t {
    kAcousticSpace = 0x13,
    kActivator = 0x1b,
    kDoor = 0x20,
    kLight = 0x22,
    kStatic = 0x24,
    kStaticCollection = 0x25,
    kMovableStatic = 0x26
};

enum ExtraDataType : uint8_t {
    kPhysicsAttachCallbacks = 0x16,
    kSavedPhysicsState = 0x3c,
    kDeferredCollision = 0x90
};

// The unused slots preserve the layout of the virtual interface.
#define VIRTUAL_SLOT(n) virtual void UnusedSlot##n();
#define SLOTS_2(n) VIRTUAL_SLOT(n##0) VIRTUAL_SLOT(n##1)
#define SLOTS_4(n) SLOTS_2(n##0) SLOTS_2(n##1)
#define SLOTS_8(n) SLOTS_4(n##0) SLOTS_4(n##1)
#define SLOTS_16(n) SLOTS_8(n##0) SLOTS_8(n##1)
#define SLOTS_32(n) SLOTS_16(n##0) SLOTS_16(n##1)
#define SLOTS_64(n) SLOTS_32(n##0) SLOTS_32(n##1)

class TESForm {
public:
    SLOTS_32(formA)
    VIRTUAL_SLOT(formSlot32)
    virtual bool HasWaterfall() const;
    SLOTS_8(formB)
    SLOTS_4(formC)
    SLOTS_2(formD)
    VIRTUAL_SLOT(formSlot48)
    virtual bool IsWater() const;

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    enum RecordFlags {
        kStartDynamic = 1 << 8,
        kInitiallyDisabledPhysicsBit = 21
    };

    uint8_t formSource[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t formData;
    uint8_t formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() {
        if (object)
            object->DecRef();
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

class TESModel {
public:
    SLOTS_4(modelA)
    SLOTS_2(modelB)
    VIRTUAL_SLOT(modelSlot6)
    virtual const char* GetModel() const;
    BSFixedString model;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};


class NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct hknpMotionPropertiesId {
    enum Preset { kStatic = 0, kDynamic = 1 };
};

struct hknpBodyId {
    bool IsValid() const { return value != 0x7fffffff; }
    int value;
};

class hknpBody {
public:
    bool IsDynamic() const { return (flags & (kStatic | kKeyframed)) == 0; }

private:
    enum { kStatic = 1, kKeyframed = 4 };
    uint8_t bodyTransform[0x40];
    uint32_t flags;
};

class bhkNPCollisionObject {
public:
    bool GetLinearVelocity(hkVector4f&) const;
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class hknpBSWorld {
public:
    void hknpBSWorld_markForWrite(); // Lock for writes.
    void hknpBSWorld_unmarkForWrite(); // Release the write lock.
    void hknpBSWorld_unmarkForRead(); // Release the read lock.
};

class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject*, NiAVObject*);
    static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);

    uint8_t worldData[0x60];
    hknpBSWorld* physicsWorld;
    uint8_t worldSettings[0xe0];
    hclBSWorld* clothWorld;
};

class TESObjectCELL {
public:
    enum State : uint8_t { kAttaching = 7, kAttached = 8 };

    bhkWorld* GetHavokWorld();
    NiNode* DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR*, NiNode*, bool);

    uint8_t cellData[0x44];
    State state;
};

class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
    bool HasExtra(uint8_t) const;
    void GetAttachRef(NiPointer<TESObjectREFR>&) const;
};

struct LOADED_REF_DATA {
    uint8_t sceneData[0x20];
    uint16_t iFlags;

    bool IsHavokInitialized() const { return (static_cast<uint8_t>(iFlags) & 1) == 1; }
    void MarkHavokInitialized() { iFlags |= 1; }
};

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR*);
    static bool ShouldAttachLargeRef(TESObjectREFR*);
};

struct BGSChangeFlags {
    enum Change { kHavokMoved = 1 << 2 };

    explicit BGSChangeFlags(Change change) : flags(change) {}
    uint32_t flags;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
    bool HasChange(TESForm* form, BGSChangeFlags::Change change) {
        const BGSChangeFlags& flags = BGSChangeFlags(change);
        return GetChange(form, flags);
    }
    bool IsLoading() const { return static_cast<uint8_t>(flags >> 1) & 1; }

    uint8_t saveLoadData[0x360];
    uint32_t flags;
};

class ExtraObjectBreakable {
public:
    static void InitializeBreakableData(TESObjectREFR&);
};

class BSXFlags {
public:
    static BSXFlags* Find(NiObjectNET*);
    bool HasConveyorBelt() const { return static_cast<uint8_t>(flags >> 14) & 1; }

    uint8_t extraData[0x18];
    uint32_t flags;
};

class BSClothExtraData {
public:
    void SetWorld(hclBSWorld*);
};

namespace BSClothUtils {
BSClothExtraData* CreateClothFor3d(NiAVObject&, const char*, const NiTransform&, NiAVObject*);
}

namespace BGSConveyorBelt {
enum Errors { kSuccess };
Errors Add(TESObjectREFR&, NiAVObject&);
}

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject*);
void AddVelocity(NiAVObject*, const NiPoint3&, bool);
}

namespace TESHavokUtilities {
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR&, bool);
}

namespace TESObjectREFR_ExtraDataNS {
void AttachToParentPhysics(NiAVObject*, NiAVObject*);
}

extern TESForm* pCollisionMarker; // Collision object base form.
extern BGSSaveLoadGame* pSaveLoadGame;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0; // Zero velocity.
extern const NiPoint3 NiPoint3_UNIT_Z; // Positive world Z direction.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // This thread already controls physics access.
struct DeferredCollisionVisitor {};
int BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(NiAVObject*, const DeferredCollisionVisitor&);
void ExtraInitActions_OnInit(BSExtraData*, TESObjectREFR*);

class ScopedPhysicsWorldLock {
public:
    explicit ScopedPhysicsWorldLock(bhkWorld* world) : mode(kWrite) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            physicsWorld = world->physicsWorld;
            if (physicsWorld)
                physicsWorld->hknpBSWorld_markForWrite();
        } else {
            physicsWorld = nullptr;
            mode = kNone;
        }
    }

    ~ScopedPhysicsWorldLock() {
        if (physicsWorld) {
            if (mode == kRead)
                physicsWorld->hknpBSWorld_unmarkForRead();
            else
                physicsWorld->hknpBSWorld_unmarkForWrite();
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* physicsWorld;
    Mode mode;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS_64(refA)
    SLOTS_16(refB)
    SLOTS_2(refC)
    VIRTUAL_SLOT(refSlot132)
    virtual void InitHavok();
    SLOTS_4(refPre3D)
    VIRTUAL_SLOT(refSlot138)
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    SLOTS_2(refE)
    VIRTUAL_SLOT(refSlot143)
    virtual TESModel* GetTESModel() const;

    void InitHavokForPlaceableWater();
    void InitHavokForCollisionObject();
    void InitHavokForAcousticSpace();
    void InitHavokForPrimitiveTrigger();
    void InitHavokForWaterfall();
    bool IsFurniture() const;
    void InitModHavok(NiAVObject*);
    BSExtraData* GetExtraData(uint8_t) const;
    void UpdateReference3DStencilRef();
    NiMatrix3& GetOrientation(NiMatrix3&) const;
    float GetScale() const;
    static bool IsAshPile(const TESForm&);

    bool IsHavokInitialized() const {
        return loadedData ? loadedData->IsHavokInitialized() : false;
    }

    bool IsDoorOrLight() const {
        return baseObject->formType == kDoor || baseObject->formType == kLight;
    }

    uint8_t referenceComponents[0x88];
    TESObjectCELL* parentCell;
    uint8_t rotationData[0x10];
    NiPoint3 position;
    TESForm* baseObject;
    uint8_t referenceData[8];
    LOADED_REF_DATA* loadedData;
    uint8_t loadedDataState[8];
    ExtraDataList* extraList;
};

#undef SLOTS_64
#undef SLOTS_32
#undef SLOTS_16
#undef SLOTS_8
#undef SLOTS_4
#undef SLOTS_2
#undef VIRTUAL_SLOT

// src: shared symbol registry (TESObjectREFR::InitHavok, 0x140402680)
void TESObjectREFR::InitHavok() {
    if (BGSLargeRefData::IsLargeRef(this) && !BGSLargeRefData::ShouldAttachLargeRef(this))
        return;
    if (parentCell && parentCell->state != TESObjectCELL::kAttaching && parentCell->state != TESObjectCELL::kAttached)
        return;

    NiAVObject* object = Get3D();
    if (!object)
        return;

    if (!IsHavokInitialized()) {
        if (IsWater()) {
            InitHavokForPlaceableWater();
        } else if (baseObject == pCollisionMarker) {
            InitHavokForCollisionObject();
        } else if (baseObject->formType == kAcousticSpace) {
            InitHavokForAcousticSpace();
        } else if (extraList->GetPrimitive() && baseObject->formType == kActivator) {
            InitHavokForPrimitiveTrigger();
        } else if (baseObject->formType == kStatic || baseObject->formType == kMovableStatic) {
            if (IsWater()) {
                InitHavokForWaterfall();
            } else if (TESForm* form = baseObject) {
                switch (form->GetFormType()) {
                case kStatic:
                case kMovableStatic:
                    if (form->HasWaterfall())
                        InitHavokForWaterfall();
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (!IsFurniture() && !IsHavokInitialized())
        InitModHavok(object);

    if (parentCell) {
        bhkWorld* world = parentCell->GetHavokWorld();
        bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
        if (world && collision) {
            ScopedPhysicsWorldLock lock(world);
            if (extraList->HasExtra(kDeferredCollision) && !extraList->HasExtra(kSavedPhysicsState) &&
                !pSaveLoadGame->HasChange(this, BGSChangeFlags::kHavokMoved)) {
                BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(object, DeferredCollisionVisitor());
            }
            world->AddObjectsAndMoveController(object, object);

            if (IsAshPile(*this)) {
                hkVector4f vel;
                collision->GetLinearVelocity(vel);
                if (((pSaveLoadGame->IsLoading() || (static_cast<uint8_t>(formFlags >> kInitiallyDisabledPhysicsBit) & 1)) &&
                     vel.equals3(g_vectorfConstants_2_m128_f32_0, 0.001f)) || IsDoorOrLight() || !(formFlags & kStartDynamic)) {
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                }
            }

            ExtraObjectBreakable::InitializeBreakableData(*this);
            if (BSXFlags* flags = BSXFlags::Find(object)) {
                if (flags->HasConveyorBelt())
                    BGSConveyorBelt::Add(*this, *object);
            }

            NiPointer<TESObjectREFR> spattach;
            extraList->GetAttachRef(spattach);
            if (spattach) {
                TESObjectREFR_ExtraDataNS::AttachToParentPhysics(spattach->Get3D(), object);
            } else {
                if (BSExtraData* callbacks = GetExtraData(kPhysicsAttachCallbacks))
                    ExtraInitActions_OnInit(callbacks, this);

                switch (baseObject->GetFormType()) {
                case kStatic:
                case kStaticCollection:
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                    break;
                default:
                    if (!IsDoorOrLight() && (formFlags & kStartDynamic)) {
                        bhkWorld::SetMotion(object, hknpMotionPropertiesId::kDynamic, true, true, true);
                        if (collision->GetBodyId().IsValid()) {
                            const hknpBody* body = collision->GetBody();
                            if (body && body->IsDynamic())
                                bhkUtilFunctions::AddVelocity(object, NiPoint3_UNIT_Z * -1.0f, false);
                        }
                        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, true);
                        if (!IsDoorOrLight())
                            formFlags &= ~kStartDynamic;
                    }
                    break;
                }
            }
        }
    }

    if (!IsHavokInitialized())
        UpdateReference3DStencilRef();

    const char* modelPath = nullptr;
    TESModel* model = GetTESModel();
    if (model && model->GetModel() && model->model.QLength())
        modelPath = model->GetModel();

    NiTransform refrTransf;
    GetOrientation(refrTransf.rotate);
    refrTransf.translate = position;
    refrTransf.scale = GetScale();
    if (BSClothExtraData* cloth = BSClothUtils::CreateClothFor3d(*object, modelPath, refrTransf, nullptr)) {
        if (TESObjectCELL* cell = parentCell) {
            if (NiNode* node = cell->DynamicNode())
                TESObjectCELL::QueueAttachChild(this, node, true);
            if (bhkWorld* world = cell->GetHavokWorld())
                cloth->SetWorld(world->clothWorld);
        }
    }

    if (loadedData)
        loadedData->MarkHavokInitialized();
}
}   // namespace ns_TESObjectREFR_InitHavok
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")
#pragma pop_macro("VIRTUAL_SLOT")

// @f4 0x140402cb0  shared/tesforms/world/TESObjectREFR.cpp:12463
namespace ns_TESObjectREFR_InitModHavok {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0402cb0 {
    uint8_t unk00[0x1a];
    uint8_t type1a;
    uint8_t unk1b[0xb8 - 0x1b];
    void* subB8;
    uint8_t unkC0[0x40];
    Inner100* inner100;
};

extern void* TESObjectCELL_GetbhkWorld(void* subB8);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void TESObjectREFR_InitModHavok(void* p, void* a2, void* e, bool flag);

// src: PC_PDB_2019 0x140402cb0
void LocalFn(Obj0402cb0* self, void* apRoot) {
    void* p = self->subB8 ? TESObjectCELL_GetbhkWorld(self->subB8) : nullptr;
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x35);
    }
    TESObjectREFR_InitModHavok(p, apRoot, e, self->type1a == 0x41);
}
}   // namespace ns_TESObjectREFR_InitModHavok

// @f4 0x140404410  shared/tesforms/world/TESObjectREFR.cpp:6919
namespace ns_TESObjectREFR_AttachEmbeddedWeapons {
class TESObjectWEAP;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        T* operator->() const { return current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }
};


class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectWEAP : public TESBoundObject
{
public:
    // Weapon data flag 19: the weapon can be embedded in a target.
    bool GetEmbeddedWeapon() const { return ((uiWeaponFlags >> 19) & 1) != 0; }

    unsigned char pad1b[0x2a8 - 0x1b];
    unsigned int uiWeaponFlags;
    unsigned char pad2ac[0x2e0 - 0x2ac];
    NiAVObject* pEmbeddedNode;
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    unsigned char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    unsigned char pad70[0x8];
    BSReadWriteLock rwLock;
};

class TESObjectREFR : public TESForm
{
public:
    bool MakeInventoryChanges();
    void AttachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D);
    void AttachEmbeddedWeapons(NiAVObject* apRef3D);

    unsigned char pad1b[0xf8 - 0x1b];
    BGSInventoryList* pInventoryList;
};

// Attaches every embeddable weapon this actor carries to its 3D.
// src: PC_PDB_2019 0x140404410
void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject* apRef3D)
{
    TESObjectREFR* pActor = formType == 0x41 ? this : 0;
    if (pActor && apRef3D && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock lock(&pList->rwLock);
        for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (it->pObject->formType == 0x2b)
            {
                TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(it->pObject);
                if (pWeapon->GetEmbeddedWeapon() && pWeapon->pEmbeddedNode)
                    AttachEmbeddedWeapon(pWeapon, apRef3D);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_AttachEmbeddedWeapons

// @f4 0x140405c60  shared/tesforms/world/TESObjectREFR.cpp:8988
namespace ns_TESObjectREFR_PostAttach {
class BGSAction;
class BGSKeyword;
class TESIdleForm;
class TBO_InstanceData;

class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();

  const char *pData;
};

class NiAVObject {
public:
  void SetAppCulled(bool abCulled) throw() {
    (*reinterpret_cast<void (***)(NiAVObject *, bool)>(this))[45](this,
                                                                  abCulled);
  }
};

class TESForm {
public:
  virtual ~TESForm();

  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();

  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
      DeleteThis();
    }
  }

  volatile long refCount;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);

  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() {
    bool bResult = NotifyAnimationGraphImpl(arEventName);
    return bResult;
  }
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;

  bool HasKeyword(const BGSKeyword *apKeyword) const throw() {
    return HasKeyword(apKeyword, 0);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase {
public:
  void PostAttach(bool abAnimCallback);
  bool IsFurniture() const throw();
  bool QHasExtra(unsigned char aType) const throw();
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const
      throw();
  NiAVObject *Get3D() const throw() {
    return (*reinterpret_cast<NiAVObject *(***)(const TESObjectREFR *)>(
        const_cast<TESObjectREFR *>(this)))[140](this);
  }
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject) {
      pObject->DecRefCount();
    }
  }
  void Set(T *apValue) throw() {
    T *pOld = pObject;
    if (pOld != apValue) {
      if (apValue) {
        apValue->IncRefCount();
      }
      pObject = apValue;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
  }
  NiPointer(const NiPointer &arRhs) throw() : pObject(arRhs.pObject) {
    if (pObject) {
      pObject->IncRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }

  T *pObject;
};

struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    unsigned int uiValue = aHandle.uiHandle;
    if (!uiValue) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned int uiIndex = uiValue & 0x1fffff;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut.Set(static_cast<T *>(rEntry.pObject));
      if (!(rEntry.uiState & 0x4000000) ||
          ((rEntry.uiState ^ uiValue) & 0x3e00000) != 0 ||
          (static_cast<unsigned int>(spSmartPointerOut.pObject->refCount) >>
           11) != uiIndex) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.pObject != 0;
  }
};

extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();

class BGSDefaultObjectManager {
public:
  char cDefaultObjects[0x178];
  BGSAction *pPostAttachAction;
};


__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) throw() {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned int u;
    };
    Data(float afValue) : f(afValue) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();

  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned int ePriority;
  Data ActionData;
};

class ActionOutput {
public:
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  unsigned int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
  BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR *apSource,
                BGSAction *apAction, TESObjectREFR *apTarget,
                Data aData) throw()
      : ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0) {}
  virtual ~BGSActionData() throw() {}

  unsigned int uiFlags;
};

class TESIdleManager {
public:
  TESIdleForm *GetIdleToPlay(BGSActionData *apActionData) throw();
};
extern TESIdleManager *BSTSingletonSDMBase_pinstanceS_TESIdleManager;

// src: PC_PDB_2019 0x140405c60
void TESObjectREFR::PostAttach(bool abAnimCallback) {
  if (abAnimCallback) {
    ModifyInitialAnimationState(false);
  }
  if (IsFurniture() &&
      HasKeyword(PowerArmor_GetFurnitureKeyword())) {
    NiPointer<Actor> spusingActor = ResolveActor(GetMarkerUser(0, false));
    if (spusingActor) {
      if (spusingActor->QHasExtra(0xcd) && Get3D()) {
        Get3D()->SetAppCulled(true);
        BGSDefaultObjectManager &rDefaults =
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        BGSActionData actionData(ActionInput::Normal, this,
                                 rDefaults.pPostAttachAction, 0,
                                 ActionInput::Data(0.0f));
        BSTSingletonSDMBase_pinstanceS_TESIdleManager->GetIdleToPlay(&actionData);
        if (actionData.AnimEvent.QLength()) {
          NotifyAnimationGraph(actionData.AnimEvent);
        }
      }
    }
  }
}
}   // namespace ns_TESObjectREFR_PostAttach

// @f4 0x140406b50  shared/tesforms/world/TESObjectREFR.cpp:7436
namespace ns_TESObjectREFR_InitHavokForCollisionObject {
class TESObjectCELL;
class bhkWorld;
class NiAVObject;

class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        kBox = 1,
        kSphere = 2,
        kPlane = 3
    };

    void* vtable;
    PRIMITIVE_TYPE type;
    NiPoint3 bounds;
};

class CollisionData
{
public:
    unsigned int layer;
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    CollisionData* GetCollisionData() const;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct NiUpdateData
{
    float time;
    NiCamera* controllerContext;
    void* updateContext;
    unsigned int traversalState;
};

class NiAVObject
{
public:
    char sceneObjectData[0x6c];
    float localScale;

    inline void SetLocalScale(float scale)
    {
        localScale = static_cast<float>(fabs(static_cast<double>(scale)));
    }
};

void ProcessForwardableRequest(void* object, void* data);

class Handler
{
public:
    void Dispatch(void* name, void* result);
};


class hknpConvexShape : public hknpShape
{
public:
    struct BuildConfig
    {
        BuildConfig();
        hkUint64 settings[7];
    };

    static hknpConvexShape* createFromHalfExtents(const hkVector4f& halfExtents, float convexRadius,
        const BuildConfig& config);
};

class hknpSphereShape : public hknpConvexShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);
};


struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    int m_reservedBodyId;
    int m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionCinfo;
struct hknpConstraintCinfo;

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<hkReferencedObject>> m_referencedObjects;
    hkStringPtr m_name;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* instance, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Only the virtual members used here are named in these layout views.
template <unsigned int Slot>
class SceneVirtualSlots : public SceneVirtualSlots<Slot - 1>
{
    virtual void ReservedSlot(SceneVirtualSlots<Slot>*);
};

template <>
class SceneVirtualSlots<0>
{
    virtual void ReservedFirstSlot();
};

class bhkPhysicsSystem
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char physicsSystemData[0x28];
};

class NiCollisionObject : public SceneVirtualSlots<39>
{
public:
    virtual void SetSceneGraphObject(NiAVObject* object);
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bhkNPCollisionObject(unsigned int bodyIndex, bhkPhysicsSystem& system);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual void UpdateWorldData(NiUpdateData& data);
    virtual void ReservedCollisionSlot42();
    virtual void ReservedCollisionSlot43();
    virtual void ReservedCollisionSlot44();
    virtual void CreateInstance(bhkWorld& world);
    virtual void AddToWorld(bhkWorld& world);

private:
    char collisionObjectData[0x28];
};

class TESObjectREFR : public SceneVirtualSlots<139>
{
public:
    virtual NiAVObject* Get3D() const;
    void SetScale(float scale);
    void InitHavokForCollisionObject();

private:
    char referenceFormData[0xb0];
    TESObjectCELL* parentCell;
    char referenceRuntimeData[0x40];
    ExtraDataList* extraList;
};

enum MemoryContext
{
    kInitializeCollision = 0x36,
    kBuildCollisionShape = 0x37,
    kAttachCollision = 0x41
};

extern __declspec(thread) MemoryContext etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(MemoryContext context) : savedContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = savedContext;
    }

private:
    MemoryContext savedContext;
};

extern float fBS2HkScaleSC_TESObjectREFR; // Game units to Havok units.
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern BSFixedString BSXFlags_TagS; // BSXFlags extra-data key.

// src: PC_PDB_2019 0x140406b50
void TESObjectREFR::InitHavokForCollisionObject()
{
    ScopedMemoryContext memoryContext(kInitializeCollision);
    BGSPrimitive* primitive = extraList->GetPrimitive();
    bhkWorld* world = parentCell ? parentCell->GetHavokWorld() : 0;
    if (world && primitive) {
        hknpShape* shape = 0;
        SetScale(1.0f);
        Get3D()->SetLocalScale(1.0f);
        NiUpdateData UpdateData = { 0.0f, 0, 0, 0 };
        ProcessForwardableRequest(Get3D(), &UpdateData);

        {
            ScopedMemoryContext shapeMemoryContext(kBuildCollisionShape);
            hkVector4f hkvec;
            const float convexRadius = 0.01f;
            switch (primitive->type) {
            case BGSPrimitive::kBox: {
                hkvec(0) = primitive->bounds.x;
                hkvec(1) = primitive->bounds.y;
                hkvec(2) = primitive->bounds.z;
                const float scale = fBS2HkScaleSC_TESObjectREFR;
                hkvec(3) = 0.0f;
                hkvec(0) *= scale;
                hkvec(1) *= scale;
                hkvec(2) *= scale;
                shape = hknpConvexShape::createFromHalfExtents(hkvec, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            case BGSPrimitive::kSphere:
                shape = hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_TESObjectREFR * primitive->bounds.x);
                break;
            case BGSPrimitive::kPlane: {
                float width = primitive->bounds.x;
                float height = primitive->bounds.z;
                if (!(width >= 0.001f))
                    width = 1.0f;
                if (!(height >= 0.001f))
                    height = 1.0f;
                const float scale = fBS2HkScaleSC_TESObjectREFR;
                hkvec(0) = scale * width;
                hkvec(1) = scale * convexRadius;
                hkvec(2) = scale * height;
                hkvec(3) = 0.0f;
                shape = hknpConvexShape::createFromHalfExtents(hkvec, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            }
        }

        hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
        hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
        const CollisionData* collisionData = extraList->GetCollisionData();
        const unsigned int collisionFilterInfo = (collisionData ? collisionData->layer : 3) | 0x30000;
        unsigned int& filterInfo = body.m_collisionFilterInfo;
        filterInfo = collisionFilterInfo;
        body.m_motionId = 0x7fffffff;
        body.m_shape = shape;
        body.m_materialId = static_cast<hkUint16>(systemData->m_materials.getSize());
        systemData->m_materials.expandOne();
        systemData->m_referencedObjects.pushBack(hkRefPtr<hkReferencedObject>(shape));
        shape->removeReference();

        bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
        systemData->removeReference();
        unsigned int extraFlags;
        reinterpret_cast<Handler*>(Get3D())->Dispatch(&BSXFlags_TagS, &extraFlags);
        ScopedMemoryContext collisionMemoryContext(kAttachCollision);
        bhkNPCollisionObject* collision = new bhkNPCollisionObject(0, *system);
        collision->SetSceneGraphObject(Get3D());
        collision->AddToWorld(*world);
    }
}
}   // namespace ns_TESObjectREFR_InitHavokForCollisionObject

// @f4 0x140407d80  shared/tesforms/world/TESObjectREFR.cpp:7618
namespace ns_TESObjectREFR_UpdateReference3D {
// Refreshes a placed reference after its 3D or state changed: re-registers it
// with the managers, updates the 3D, and for actors re-runs their setup.

class TESObject
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject();
    virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void Clone3D(); virtual void UnClone3D();
    virtual bool IsLoaded();     // slot 80

    uint64_t SourceFiles;
    uint32_t iFormFlags;              // +0x10
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t  cFormType;           // +0x1a
};

class TESObjectCELL
{
public:
    virtual void V00();
    uint64_t SourceFiles;
    uint32_t iFormFlags;              // +0x10
};

struct LoadedData
{
    uint64_t unk00;
    void*    root;               // +0x08
    uint64_t unk10[2];
    uint8_t  flags;              // +0x20
};


struct ExtraDataList
{
    uint64_t  unk00;
    uint64_t  data[3];           // +0x08
    ExtraLock lock;              // +0x20
};

class NiRefObject
{
public:
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;               // +0x08
};

class AIProcess
{
public:
    virtual void V00(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState();
    virtual void SetState(uint32_t state);   // slot 35
    virtual int32_t GetState();              // slot 36
};

class NiAVObject
{
public:
    virtual void V00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void V03(); virtual void V04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void Refresh(bool full);         // slot 45
};

class ObjectRef
{
public:
    virtual void V000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V005(); virtual void V006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V050(); virtual void V051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void V076(); virtual void V077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void V080(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void V112(); virtual void V113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void Update3DPosition();         // slot 133
    virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual void V139();
    virtual NiAVObject* GetScriptHolder(); // slot 140

    uint64_t     SourceFiles_pArray;
    uint32_t     flags;          // +0x10
    uint32_t     iFormID;
    uint16_t     sInGameFormFlags;
    uint8_t      formType;       // +0x1a
    uint8_t      unk1b[5];
    NiRefObject handle;         // +0x20
    uint64_t     unk30[17];
    TESObjectCELL*    baseForm;       // +0xb8
    uint64_t     unkc0[4];
    TESObject*  parentCell;     // +0xe0
    uint64_t     unke8;
    LoadedData*  loadedData;     // +0xf0
    uint64_t     pInventoryList;
    ExtraDataList*   extraList;      // +0x100
    uint64_t     unk108[4];
    AIProcess    process;        // +0x128
    uint64_t     unk130[58];
    void*        combatGroup;    // +0x300
};

struct NiUpdateData
{
    float    fTime;
    NiCamera*    pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

class RefManager
{
public:
    bool ModelLoader_IsReferenceQueued(ObjectRef* ref);
    void ModelLoader_QueueReference(ObjectRef* ref, uint32_t cellIndex, bool add);
};

class ActorManager
{
public:
    void ProcessLists_RemoveActorFromTempChangeList(ObjectRef* actor);
};

class CellGrid
{
public:
    uint32_t TES_GetCellPriority(TESObjectCELL* base, uint32_t unused);
};

struct SettingsBlock
{
    uint8_t  unk000[0x360];
    uint32_t flags;              // +0x360
};

extern __declspec(thread) ObjectRef* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern bool bLoadMarkers_uValue_str;
extern bool bShowMarkersGame_uValue_str;
extern TESObject* pPortalMarker;
extern TESObject* pRoomMarker;
extern TESObject* pPlaneMarker;
extern TESObject* pCollisionMarker;
extern RefManager* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern ActorManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern CellGrid* tes_2;
extern SettingsBlock* pSaveLoadGame;

bool TESObjectCELL_CheckRefWants3D(TESObjectCELL* base, ObjectRef* ref);
void Actor_MovetoHigh(ObjectRef* actor);
void BSReadWriteLock_LockForRead(ExtraLock* lock);
void BSReadWriteLock_UnlockRead(ExtraLock* lock);
bool BaseExtraList_HasExtra(uint64_t* data, uint8_t type);
void TESObjectREFR_RestoreRagDollData(ObjectRef* ref, bool force);
void NiAVObject_Update(void* root, NiUpdateData* update);
bool Workshop_IsSelectedWorkshopItem(ObjectRef* ref);
void Actor_CreateDismemberedLimbs(ObjectRef* actor);
void Actor_RestoreDismembermentData(ObjectRef* actor);
void ExtraDataList_RestoreSavedHavokData(ExtraDataList* extra, ObjectRef* ref);
void Actor_ApplyCriticalStage(ObjectRef* actor);
void Actor_UpdateDismemberedLimbVel(ObjectRef* actor);
bool Actor_DoesFly(ObjectRef* actor);
bool AIProcess_Get3DUpdateFlag(void* group, uint32_t mask);
void Actor_ClearPath(ObjectRef* actor);
void AIProcess_InitActorAnimPose(void* group, ObjectRef* actor);
bool Actor_HasRequestedFlight(ObjectRef* actor);
void Actor_StartFlight(ObjectRef* actor, uint32_t state);
void* ExtraDataList_GetPrimitive(ExtraDataList* extra);

struct ReadLocker
{
    explicit ReadLocker(ExtraLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
    ~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ExtraLock* lock;
};

static inline bool HasExtra(ExtraDataList* extra, uint8_t type)
{
    ReadLocker guard(&extra->lock);
    return BaseExtraList_HasExtra(extra->data, type);
}

static inline void* Get3D(ObjectRef* ref)
{
    void* root = 0;
    if (ref == TESObjectREFR_pBackgroundLoadingRef)
        root = TESObjectREFR_pBackgroundLoading3D;
    else if (ref->loadedData)
        root = ref->loadedData->root;
    return root;
}

static inline bool IsFullyLoaded(ObjectRef* ref)
{
    if (!ref->loadedData)
        return false;
    return (bool)(ref->loadedData->flags & 1);
}

static inline ObjectRef* AsActor(ObjectRef* ref)
{
    return ref->formType == 0x41 ? ref : 0;
}

static inline bool IsDisabledActor(ObjectRef* ref)
{
    ObjectRef* actor = AsActor(ref);
    if (!actor)
        return false;
    return (bool)((ref->flags >> 9) & 1);
}

void TESObjectREFR_UpdateReference3D(ObjectRef* ref)
{
    bool skip = false;
    if (!bLoadMarkers_uValue_str && ref->parentCell && ref->parentCell->IsLoaded()) {
        TESObject* cell = ref->parentCell;
        if (cell && cell->cFormType != 0x22 && cell != pPortalMarker && cell != pRoomMarker && cell != pPlaneMarker
            && cell != pCollisionMarker)
            skip = true;
    }

    void* root = Get3D(ref);
    if (!root || (ref->flags & 0x80000)) {
        if (!BSTSingletonSDMBase_pinstanceS_ModelLoader->ModelLoader_IsReferenceQueued(ref) && !(bool)((ref->flags >> 5) & 1) && !skip
            && TESObjectCELL_CheckRefWants3D(ref->baseForm, ref)) {
            ObjectRef* actor = AsActor(ref);
            if (actor && !IsDisabledActor(actor)) {
                Actor_MovetoHigh(actor);
                BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessLists_RemoveActorFromTempChangeList(actor);
            }
            RefManager* manager = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            manager->ModelLoader_QueueReference(ref, tes_2->TES_GetCellPriority(ref->baseForm, 0), true);
        }
    }

    if (Get3D(ref)) {
        bool has = HasExtra(ref->extraList, 0x3c);
        if (!has)
            TESObjectREFR_RestoreRagDollData(ref, false);

        NiUpdateData UpdateData;
        UpdateData.fTime = 0.0f;
        UpdateData.pCamera = 0;
        UpdateData.unk10 = 0;
        UpdateData.FadeNodeDepth = 0;
        NiAVObject_Update(Get3D(ref), &UpdateData);

        if (!Workshop_IsSelectedWorkshopItem(ref))
            ref->Update3DPosition();

        ObjectRef* actor = AsActor(ref);
        if (actor) {
            _InterlockedIncrement(&actor->handle.m_uiRefCount);
            if (IsFullyLoaded(ref)) {
                Actor_CreateDismemberedLimbs(actor);
                Actor_RestoreDismembermentData(actor);
                ExtraDataList_RestoreSavedHavokData(ref->extraList, ref);
                Actor_ApplyCriticalStage(actor);
                Actor_UpdateDismemberedLimbVel(actor);
            }
            if (Actor_DoesFly(actor) && actor->combatGroup && ref->baseForm
                && (bool)((ref->baseForm->iFormFlags >> 13) & 1)
                && !(bool)((pSaveLoadGame->flags >> 1) & 1)
                && !AIProcess_Get3DUpdateFlag(actor->combatGroup, 0x80)) {
                int32_t state = actor->process.GetState();
                if (state != 3 && state != 7) {
                    actor->process.SetState(0);
                    Actor_ClearPath(actor);
                    AIProcess_InitActorAnimPose(actor->combatGroup, actor);
                    if (!Actor_HasRequestedFlight(actor))
                        Actor_StartFlight(actor, FLY_STATE_CRUISING);
                }
            }
            NiRefObject* handle = &actor->handle;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                handle->DeleteThis();
        } else if (ref->loadedData && (ref->loadedData->flags & 1)) {
            ExtraDataList_RestoreSavedHavokData(ref->extraList, ref);
        }
    } else if (ExtraDataList_GetPrimitive(ref->extraList)) {
        ref->Update3DPosition();
    }

    if (ref->parentCell && ref->parentCell->IsLoaded()) {
        TESObject* cell = ref->parentCell;
        if (cell && cell->cFormType != 0x22 && ref->GetScriptHolder())
            ref->GetScriptHolder()->Refresh(!bShowMarkersGame_uValue_str);
    }
}
}   // namespace ns_TESObjectREFR_UpdateReference3D

// @f4 0x140409cf0  shared/tesforms/world/TESObjectREFR.cpp:9200
namespace ns_TESObjectREFR_AttachTorch {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    __forceinline static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* pNew = arPointer.pObject;
        if (pNew != pObject) {
            T* pOld = pObject;
            pObject = pNew;
            if (pNew) {
                RefManager<T>::Acquire(pNew);
            }
            if (pOld) {
                RefManager<T>::Release(pOld);
            }
        }
        return *this;
    }

    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectLIGH;


class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void AttachBipedTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);
};

namespace TESAudio
{
void LockAcousticSpace(bool abLock);
}

struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;  // 08
};

class TESObjectREFR;

extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual void Unk_8C();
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
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;  // A1
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;           // A2

    NiAVObject* Get3D() const
    {
        if (this == TESObjectREFR_pBackgroundLoadingRef) {
            return TESObjectREFR_pBackgroundLoading3D;
        }
        return loadedData ? loadedData->data3D : 0;
    }

    void AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);

    char pad08[0x1A - 0x08];
    uint8_t formType;  // 1A
    char pad1B[0xF0 - 0x1B];
    LOADED_REF_DATA* loadedData;  // F0
};

class Actor;

class AIProcess
{
public:
    void StartTorchSound(Actor* apActor);
};

class ActorState
{
public:
    bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class Actor : public TESObjectREFR
{
public:
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();

    void InitLightingPropertyPtr(NiAVObject* apObject);

    char padF8[0x128 - 0xF8];
    ActorState actorState;  // 128
    char pad129[0x300 - 0x129];
    AIProcess* currentProcess;  // 300
};

// src: PC_PDB_2019 0x140409cf0
void TESObjectREFR::AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex)
{
    if (!Get3D()) {
        return;
    }
    BSTSmartPointer<BipedAnim> spBiped;
    TESAudio::LockAcousticSpace(true);
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    if (!pActor || !pActor->actorState.IsSwimming()) {
        if (this == TESObjectREFR_pPlayerRefr) {
            spBiped = GetBiped(true);
            if (spBiped.get()) {
                spBiped->AttachBipedTorch(apTorch, aEquipIndex);
            }
            spBiped = GetBiped(false);
        } else {
            spBiped = GetCurrentBiped();
        }
        if (spBiped.get()) {
            spBiped->AttachBipedTorch(apTorch, aEquipIndex);
        }
        if (pActor) {
            pActor->currentProcess->StartTorchSound(pActor);
            pActor->InitLightingPropertyPtr(Get3D());
            pActor->UpdateAlpha();
        }
    }
    TESAudio::LockAcousticSpace(false);
}
}   // namespace ns_TESObjectREFR_AttachTorch

// @f4 0x140409f20  shared/tesforms/world/TESObjectREFR.cpp:9254
namespace ns_TESObjectREFR_AttachAmmo {
class TESAmmo;
class Actor;
class TESObjectREFR;
namespace TESAudio {
void LockAcousticSpace(bool);
}
class BipedAnim {
  long refCount;

public:
  ~BipedAnim();
  void AttachBipedAmmo(TESAmmo *);
  void AddRef() { _InterlockedIncrement(&refCount); }
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      this->~BipedAnim();
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static T *Acquire(T *p) {
    if (p)
      p->AddRef();
    return p;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    if (ptr)
      ptr->Release();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *const &value = other.ptr;
    if (value != ptr) {
      T *old = ptr;
      ptr = Policy::Acquire(value);
      if (old)
        old->Release();
    }
    return *this;
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
struct ReferenceMethods {
  void *baseMethods[161];
  const BipedPtr &(*GetBipedForView)(TESObjectREFR *, bool);
  const BipedPtr &(*GetCurrentBiped)(TESObjectREFR *);
  void *actorMethods[88];
  void (*RefreshEquipment)(Actor *);
};
struct LOADED_REF_DATA {
  void *HandleList;
  NiAVObject *m_spData3D;
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern Actor *TESObjectREFR_pPlayerRefr;
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formRecord[18];
  unsigned char formType;
  char components[213];
  LOADED_REF_DATA *pLoadedData;
  NiAVObject *Get3D() const {
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      return TESObjectREFR_pBackgroundLoading3D;
    return pLoadedData ? pLoadedData->m_spData3D : 0;
  }
  void AttachAmmo(TESAmmo *, BGSEquipIndex);
};
class Actor : public TESObjectREFR {
public:
  void AdjustArrowsInQuiver(const BipedPtr &, BGSEquipIndex, NiNode *);
  void InitLightingPropertyPtr(NiAVObject *);
};
// src: PC_PDB_2019 0x140409f20
void TESObjectREFR::AttachAmmo(TESAmmo *apAmmo, BGSEquipIndex aEquipIndex) {
  if (!Get3D())
    return;
  BipedPtr spbiped;
  TESAudio::LockAcousticSpace(true);
  Actor *actor = formType == 65 ? static_cast<Actor *>(this) : 0;
  if (this == TESObjectREFR_pPlayerRefr) {
    spbiped = methods->GetBipedForView(this, true);
    if (spbiped.ptr)
      spbiped.ptr->AttachBipedAmmo(apAmmo);
    spbiped = methods->GetBipedForView(this, false);
  } else {
    spbiped = methods->GetCurrentBiped(this);
  }
  if (spbiped.ptr)
    spbiped.ptr->AttachBipedAmmo(apAmmo);
  if (actor) {
    actor->AdjustArrowsInQuiver(spbiped, aEquipIndex, 0);
    actor->InitLightingPropertyPtr(Get3D());
    actor->methods->RefreshEquipment(actor);
  }
  TESAudio::LockAcousticSpace(false);
}
}   // namespace ns_TESObjectREFR_AttachAmmo

// @f4 0x14040bb30  shared/tesforms/world/TESObjectREFR.cpp:1396
namespace ns_TESObjectREFR_GetActivateText {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct TESFullName {
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void GetFullNameLength();
    virtual void* vfn40();
};

struct Sub18 {
    uint8_t unk00[0x20];
    TESFullName sub20;
};

struct Entry40bb30 {
    uint8_t unk00[0x18];
    Sub18* sub18;
};

struct TESObjectREFR;
struct TESBoundObject {
    // 0x300 / 8 = 96
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void v78(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void v82(); virtual void IncRef(); virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void v94(); virtual void v95();
    virtual bool vfn300(TESObjectREFR* obj, void* arg2);
};

struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
    uint8_t unkE8[0x18];
    ExtraDataList* spExtraList;
};

extern char str_s_s_2[];
extern Entry40bb30* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void* TESObjectREFR_GetDisplayFullName(TESObjectREFR* self);
extern void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void* arg2, const char* fmt, void* s, void* r);

// src: PC_PDB_2019 0x14040bb30
bool LocalFn(TESObjectREFR* self, void* arstrResultString) {
    ExtraDataList* inner = self->spExtraList;
    Entry40bb30* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0xc4);
    }
    if (e && e->sub18) {
        void* r = e->sub18->sub20.vfn40();
        void* s = TESObjectREFR_GetDisplayFullName(self);
        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, str_s_s_2, s, r);
        return true;
    }
    return self->data_pObjectReference->vfn300(self, arstrResultString);
}
}   // namespace ns_TESObjectREFR_GetActivateText

// @f4 0x14040c270  shared/tesforms/world/TESObjectREFR.cpp:23510
namespace ns_TESObjectREFR_BuildPathToTarget {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESWorldSpace;

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : worldSpace; }

    char pad1B[0x40 - 0x1B];
    uint16_t cellFlags;  // 40
    char pad42[0xC8 - 0x42];
    TESWorldSpace* worldSpace;  // C8
};

class TESWorldSpace : public TESForm
{
};

class ExtraDataList
{
public:
    TESObjectCELL* GetPersistentCell() const;
};


class TESObjectREFR : public TESForm
{
public:
    TESForm* GetParentSpace() const
    {
        if (parentCell) {
            TESWorldSpace* pWorldSpace = parentCell->GetWorldSpace();
            return pWorldSpace ? pWorldSpace : static_cast<TESForm*>(parentCell);
        }
        TESObjectCELL* pCell = extraList->GetPersistentCell();
        return pCell ? pCell->GetWorldSpace() : 0;
    }

    bool BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apPath, bool abAllowLockedDoors, bool abStraightLine);

    char pad1B[0xB8 - 0x1B];
    TESObjectCELL* parentCell;  // B8
    char padC0[0x100 - 0xC0];
    ExtraDataList* extraList;  // 100
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char pad00[0x30];
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const uint32_t* apActorHandle, bool abLock);
    virtual ~PathingLockData();

    char pad08[0x48];
};

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION
{
    DOOR_LOCK_ALLOW = 1,
    DOOR_LOCK_AVOID = 2
};
}

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    bool BuildLowStraightLinePath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath);
    bool BuildLowPath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath, BSPathingLockData* apLockData,
                      BSPathing::DOOR_LOCK_DISPOSITION aeDoors, bool abFlag);
};

namespace TESObjectREFR_Util
{
bool ExistInSameSpace(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB, bool abFlag);
}

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x14040c270
bool TESObjectREFR::BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apOutResultPath, bool abIgnoreLocks, bool abUseStraightLinePathing)
{
    if (!apTarget || !apTarget->GetParentSpace() || !apOutResultPath) {
        return false;
    }
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    BSPathingLocation refLoc(pActor ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor) : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(this));
    BSPathingLocation targetLoc(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apTarget));
    uint32_t uiActorHandle = (pActor ? pActor->GetActorHandle() : BSUntypedPointerHandle_21_5_hNull).uiHandle;
    PathingLockData refLockData(&uiActorHandle, true);
    apOutResultPath->Clear();
    bool bResult;
    if (abUseStraightLinePathing && TESObjectREFR_Util::ExistInSameSpace(this, apTarget, true)) {
        bResult = BSTSingletonSDMBase_pinstanceS_Pathing->BuildLowStraightLinePath(refLoc, targetLoc, apOutResultPath);
    } else {
        bResult = BSTSingletonSDMBase_pinstanceS_Pathing->BuildLowPath(refLoc, targetLoc, apOutResultPath, &refLockData,
                                              abIgnoreLocks ? BSPathing::DOOR_LOCK_ALLOW : BSPathing::DOOR_LOCK_AVOID, true);
    }
    if (!bResult) {
        apOutResultPath->Clear();
    }
    return bResult;
}
}   // namespace ns_TESObjectREFR_BuildPathToTarget

// @f4 0x14040c750  shared/tesforms/world/TESObjectREFR.cpp:10417
#pragma push_macro("FORM_SLOT")
#pragma push_macro("FORM_SLOTS")
namespace ns_TESObjectREFR_ActivateRef {
class Actor;
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const;
};

class TESForm;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* form);
};

enum class FormType : unsigned {
    Armor = 0x1D,
    Book = 0x1E,
    Container = 0x1F,
    Door = 0x20,
    Ingredient = 0x21,
    Light = 0x22,
    Misc = 0x23,
    Static = 0x24,
    StaticCollection = 0x25,
    MoveableStatic = 0x26,
    Weapon = 0x2B,
    Ammo = 0x2C,
    Key = 0x2F,
    AlchemyItem = 0x30,
    IdleMarker = 0x31,
    Note = 0x32,
    Projectile = 0x33,
    Actor = 0x41
};

// These declarations reserve the intervening entries of the form vtable.
#define FORM_SLOT(n) virtual void UnrecoveredSlot##n();
#define FORM_SLOTS(p) FORM_SLOT(p##0) FORM_SLOT(p##1) FORM_SLOT(p##2) FORM_SLOT(p##3) FORM_SLOT(p##4) FORM_SLOT(p##5) FORM_SLOT(p##6) FORM_SLOT(p##7)

class TESForm {
public:
    FORM_SLOTS(0)
    FORM_SLOTS(1)
    FORM_SLOTS(2)
    FORM_SLOTS(3)
    FORM_SLOTS(4)
    FORM_SLOT(50) FORM_SLOT(51) FORM_SLOT(52) FORM_SLOT(53) FORM_SLOT(54) FORM_SLOT(55)
    virtual bool IsBoundObject() const;
    FORM_SLOT(57) FORM_SLOT(60) FORM_SLOT(61)
    virtual const TESObjectREFR* AsReference() const;
    FORM_SLOT(63) FORM_SLOT(64) FORM_SLOT(65) FORM_SLOT(66) FORM_SLOT(67)
    FORM_SLOT(70) FORM_SLOT(71) FORM_SLOT(72) FORM_SLOT(73) FORM_SLOT(74) FORM_SLOT(75) FORM_SLOT(76)
    virtual bool ActivateDefault(TESObjectREFR* target, TESObjectREFR* activator);
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator, TESBoundObject* object, int count);

    enum RecordFlags {
        kInaccessible = 0x100
    };
    enum { kMarkerFlagBit = 23 };

    uint8_t formData[8];
    uint32_t recordFlags;
    uint32_t formID;
    unsigned formVersion : 16;
    FormType formType : 8;
    unsigned formState : 8;
    uint8_t formDataTail[4];
};

class TESBoundObject : public TESForm {};

class TESObjectDOOR : public TESBoundObject {
public:
    enum DoorFlags { kAutomatic = 2 };

    uint8_t doorData[0x110];
    uint8_t doorFlags;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0)
            DeleteThis();
    }
    bool HasReferences() const { return (refCount & kRefCountMask) != 0; }

private:
    enum { kRefCountMask = 0x3FF };
};

template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
protected:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(unsigned value) : value(value) {}

    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(unsigned value) : Handle(value) {}

    const unsigned* GetValueAddress() const { return &this->value; }
    bool HasValue() const { return this->value != 0; }
    unsigned GetValue() const { return this->value; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* reference);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class DoorTeleportData {
public:
    TESObjectREFR* destination;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    FORM_SLOT(81) FORM_SLOT(82) FORM_SLOT(83) FORM_SLOT(84) FORM_SLOT(85) FORM_SLOT(86) FORM_SLOT(87)
    FORM_SLOTS(9)
    FORM_SLOTS(a)
    FORM_SLOTS(b)
    FORM_SLOTS(c)
    FORM_SLOTS(d)
    FORM_SLOTS(e)
    FORM_SLOT(f0) FORM_SLOT(f1) FORM_SLOT(f2) FORM_SLOT(f3) FORM_SLOT(f4) FORM_SLOT(f5)
    virtual bool IsChild() const;

    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool suppressEvent,
                     bool skipChecks, bool tryAlternate);
    DoorTeleportData* GetTeleport() const;
    bool IsActivationBlocked() const;
    bool IsFurniture() const;
    void InitChildActivates(TESObjectREFR* activator);

    uint8_t referenceData[0xB0];
    TESBoundObject* baseObject;
    uint8_t placementData[0x18];
    ExtraDataList* extraData;
};

#undef FORM_SLOTS
#undef FORM_SLOT

enum EXTRA_FLAGS_ENUM { kSuppressActivate = 8 };
enum OBJECT_ACTION { kUseDefault = 1, kActivationAction = 2 };

class ExtraDataList {
public:
    ObjectRefHandle GetAshPileRef();
    ObjectRefHandle GetOpenCloseActivateRef();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* activator);
    bool IsActivateParentOnly() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
    bool GetAction(OBJECT_ACTION action) const;
    void SetActionAndRef(OBJECT_ACTION action, TESObjectREFR* activator);
    void NotifyGuardsAboutActivation(TESObjectREFR* target, TESObjectREFR* activator, bool activated);
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

enum COMMAND_TYPE { kPickUpObject = 6 };

class AIProcess {
public:
    enum FADE_STATE { kSuppressActivationEvents = 4 };
    FADE_STATE GetFadeState() const;
    COMMAND_TYPE QCommandType();
    ObjectRefHandle GetOccupiedFurniture();
};

namespace EffectArchetypes {
enum ArchetypeID { kAnyArchetype = -1 };
}

class Actor : public TESObjectREFR {
public:
    bool CanChildUseObject(TESObjectREFR* target) const;
    void ActivatedReference(TESObjectREFR* target, TESBoundObject* object, int count, bool fromAction);
    void DispelAlteredStates(EffectArchetypes::ArchetypeID archetype);

    uint8_t actorData[0x1F8];
    AIProcess* process;
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* target) const;
    bool ObjectCloseEnoughToPickUp(const TESObjectREFR* target) const;
    void SetCurrentCommandTarget(TESObjectREFR* target);
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR* target);
    void SayCommand();
    void CheckForQuestTargetUpdate(TESObjectREFR* activator);

    enum CommandState { kSelectTarget = 3 };

    uint8_t playerData[0x820];
    CommandState commandState;
};

class PlayerCamera {
    friend class TESObjectREFR;

    bool QCameraEquals(unsigned state) const;
};

template <class T>
class NiPointer {
public:
    enum AdoptReference { kAdoptReference };
    NiPointer(T* object, AdoptReference) : object(object) {}

    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }
    T* Get() const { return object; }

private:
    T* object;
};

struct SmartPtr {
    TESObjectREFR* object;
};

namespace TESObjectREFR_Events {
void SendActivate(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
void SendExitFurniture(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingAdds;
    SinkArray pendingRemoves;
    bool notifying;
};

namespace Activation {
struct Event {
    Actor* activator;
    TESObjectREFR* target;
};
}

struct PickRefStateChangedEvent {
    bool refresh;
    bool activated;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource {
    public:
        explicit EventSource(KillSDMEventSource* owner);

        void* sinkVtable;
        void* singletonBase;
        BSTEventSource<Event> source;
    };

    KillSDMEventSource* GetKillSource()
    {
        return &killSource;
    }

private:
    void* globalEventData[2];
    KillSDMEventSource killSource;
};

typedef BSTGlobalEvent::EventSource<PickRefStateChangedEvent> PickRefEventSource;

extern "C" {
extern BSSpinLock RefActivateLock;
extern const BGSKeyword* IsAshPile_DO_pForm;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern bool bscriptactivate;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern PickRefEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern PickRefEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;

Actor* GetAsActor_TESForm(TESObjectREFR* reference);
BSTEventSource<Activation::Event>* Activation_QEventSource();
}

bool ResolveHandle(const unsigned* handle, SmartPtr& reference);

static inline TESObjectREFR* ResolveObjectRef(const ObjectRefHandle& handle)
{
    SmartPtr reference;
    reference.object = nullptr;
    ResolveHandle(handle.GetValueAddress(), reference);
    return reference.object;
}

static inline Actor* AsActor(TESObjectREFR& reference)
{
    return reference.formType == FormType::Actor ? static_cast<Actor*>(&reference) : nullptr;
}

static inline ObjectRefHandle GetReferenceHandle(TESObjectREFR* reference)
{
    if (!reference->HasReferences())
        return ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(reference);
}

// src: PC_PDB_2019 0x14040c750
bool TESObjectREFR::ActivateRef(TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount, bool abDefaultProcessingOnly,
                               bool abFromScript, bool abLooping)
{
    enum ActivationResult { kFailed = -1, kPending, kSucceeded };
    enum { kRestrictedCameraState = 5 };

    BSAutoLock<BSSpinLock> guard(RefActivateLock);
    ActivationResult deferredResult = kPending;
    bool activatorFading = false;

    {
        const TESForm* form;
        if (AsReference())
            form = baseObject;
        else if (IsBoundObject())
            form = this;
        else
            goto ashPileDone;

        const BGSKeywordForm* keywords = BGSKeywordForm::GetFormAsKeywordFormConst(form);
        if (keywords && keywords->HasKeyword(IsAshPile_DO_pForm, nullptr)) {
            const NiPointer<TESObjectREFR> ashPile(ResolveObjectRef(extraData->GetAshPileRef()),
                                                  NiPointer<TESObjectREFR>::kAdoptReference);
            if (TESObjectREFR* ashReference = ashPile.Get()) {
                const bool activated = ashReference->ActivateRef(apActionRef, apObjecttoGet, aiCount, abDefaultProcessingOnly, false, false);
                deferredResult = activated ? kSucceeded : kFailed;
            }
        }
    }
ashPileDone:

    bscriptactivate = false;
    if (deferredResult == kPending && apActionRef && AsActor(*apActionRef)) {
        AIProcess* process = static_cast<Actor*>(apActionRef)->process;
        if (process && process->GetFadeState() == AIProcess::kSuppressActivationEvents)
            activatorFading = true;
    }

    if (!abFromScript) {
        if (deferredResult != kPending)
            goto finish;

        if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr) {
            if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(kRestrictedCameraState)) {
                deferredResult = kFailed;
                goto finish;
            }
            if (pPlayer_2->IsChild() && !pPlayer_2->CanChildUseObject(this)) {
                deferredResult = kFailed;
                goto finish;
            }

            Actor* commandedActor = pPlayer_2->GetActorDoingPlayerCommand();
            Actor* targetActor = GetAsActor_TESForm(this);
            const bool issueCommand = commandedActor &&
                (!pPlayer_2->CloseEnoughForPlayerToActivate(this) || commandedActor == targetActor ||
                 pPlayer_2->commandState == PlayerCharacter::kSelectTarget);

            TESBoundObject* base = baseObject;
            const uint8_t type = static_cast<uint8_t>(base->formType);
            if (!(type == static_cast<uint8_t>(FormType::Door) &&
                  (static_cast<TESObjectDOOR*>(base)->doorFlags & TESObjectDOOR::kAutomatic)) && issueCommand) {
                switch (type) {
                case static_cast<uint8_t>(FormType::Armor):
                case static_cast<uint8_t>(FormType::Book):
                case static_cast<uint8_t>(FormType::Container):
                case static_cast<uint8_t>(FormType::Ingredient):
                case static_cast<uint8_t>(FormType::Light):
                case static_cast<uint8_t>(FormType::Misc):
                case static_cast<uint8_t>(FormType::Weapon):
                case static_cast<uint8_t>(FormType::Ammo):
                case static_cast<uint8_t>(FormType::Key):
                case static_cast<uint8_t>(FormType::AlchemyItem):
                case static_cast<uint8_t>(FormType::Note):
                case static_cast<uint8_t>(FormType::Projectile):
                    if (pPlayer_2->ObjectCloseEnoughToPickUp(this))
                        break;
                    // An out-of-reach pickup is issued as a companion command.
                default:
                    pPlayer_2->SetCurrentCommandTarget(this);
                    pPlayer_2->EvaluateAndSetCommandTypeForTarget(this);
                    pPlayer_2->SayCommand();
                    deferredResult = kSucceeded;
                    goto finish;
                }
            }
        }

        if ((static_cast<uint8_t>(recordFlags >> kMarkerFlagBit) & 1u) && !AsActor(*this))
            goto blocked;
        if (baseObject->formType == FormType::Door && apActionRef && AsActor(*apActionRef)) {
            const char* name = TESFullName::GetFullName(baseObject);
            if ((!name || !*name) && (!GetTeleport() || !GetTeleport()->destination))
                goto blocked;
        }
        if (baseObject->formType == FormType::Door && (recordFlags & kInaccessible))
            goto blocked;
        if (extraData->IsActivateParentOnly() && !extraData->GetActivateData(apActionRef)) {
            deferredResult = kFailed;
            goto finish;
        }
    } else if (deferredResult != kPending) {
        goto finish;
    }

    if (apActionRef && !activatorFading && !abDefaultProcessingOnly) {
        Actor* actor = AsActor(*apActionRef);
        if (!abFromScript && extraData->GetExtraFlag(kSuppressActivate)) {
            deferredResult = kFailed;
            goto finish;
        }

        if (actor && actor->process) {
            const unsigned handle = GetReferenceHandle(this).GetValue();
            if (actor->process->GetOccupiedFurniture().GetValue() == handle) {
                TESObjectREFR_Events::SendExitFurniture(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(apActionRef));
                goto activationEventSent;
            }
        }
        TESObjectREFR_Events::SendActivate(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(apActionRef));
    activationEventSent:

        if (this != TESObjectREFR_pPlayerRefr && !extraData->GetAction(kUseDefault)) {
            extraData->SetActionAndRef(kActivationAction, apActionRef);
            if (!bscriptactivate && actor)
                actor->ActivatedReference(this, apObjecttoGet, aiCount, true);
            deferredResult = bscriptactivate ? kSucceeded : kFailed;
        }

        if (!(actor && actor == pPlayer_2->GetActorDoingPlayerCommand() &&
              !pPlayer_2->ObjectCloseEnoughToPickUp(this) && actor->process &&
              actor->process->QCommandType() == kPickUpObject) && IsActivationBlocked()) {
            deferredResult = kFailed;
            goto finish;
        }
        if (deferredResult != kPending)
            goto finish;
    }

    extraData->NotifyGuardsAboutActivation(this, apActionRef, true);
    switch (static_cast<unsigned>(baseObject->formType)) {
    case static_cast<unsigned>(FormType::Door):
        if (GetTeleport() && apActionRef == pPlayer_2 && extraData->GetOpenCloseActivateRef().HasValue()) {
            deferredResult = kFailed;
            goto finish;
        }
        break;
    case static_cast<unsigned>(FormType::Static):
    case static_cast<unsigned>(FormType::StaticCollection):
    case static_cast<unsigned>(FormType::MoveableStatic):
    case static_cast<unsigned>(FormType::IdleMarker):
    blocked:
        deferredResult = kFailed;
        goto finish;
    }

    if (!apActionRef || apActionRef != TESObjectREFR_pPlayerRefr || !IsFurniture())
        InitChildActivates(apActionRef);

    {
        int itemCount;
        if (abLooping && baseObject->ActivateDefault(this, apActionRef)) {
            itemCount = aiCount;
        } else {
            itemCount = aiCount;
            if (!baseObject->Activate(this, apActionRef, apObjecttoGet, itemCount))
                goto finish;
        }
        if (apActionRef) {
            if (Actor* actor = AsActor(*apActionRef)) {
                actor->ActivatedReference(this, apObjecttoGet, itemCount, false);
                if (apActionRef != TESObjectREFR_pPlayerRefr)
                    pPlayer_2->CheckForQuestTargetUpdate(apActionRef);
            }
        }
        bscriptactivate = true;
        deferredResult = kSucceeded;
    }

finish:
    const bool succeeded = deferredResult == kSucceeded;
    if (succeeded) {
        Actor* actor;
        if (apActionRef) {
            if (Actor* alteredActor = AsActor(*apActionRef))
                alteredActor->DispelAlteredStates(EffectArchetypes::kAnyArchetype);
            actor = AsActor(*apActionRef);
        } else {
            actor = nullptr;
        }

        Activation::Event event = {actor, this};
        Activation_QEventSource()->Notify(event);

        const PickRefStateChangedEvent pickEvent = {true, true};
        PickRefEventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
        if (!source) {
            source = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) PickRefEventSource(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->GetKillSource());
            BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = source;
        }
        source->source.Notify(pickEvent);
    }
    return succeeded;
}
}   // namespace ns_TESObjectREFR_ActivateRef
#pragma pop_macro("FORM_SLOT")
#pragma pop_macro("FORM_SLOTS")

// @f4 0x14040da90  shared/tesforms/world/TESObjectREFR.cpp:11131
namespace ns_TESObjectREFR_Enable {

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
class TESObjectREFR;
class Actor;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
    static HandleType CreateHandle(T *apPtr);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;
extern void BSSimpleList_RemoveAll(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg); // BSSimpleList::RemoveAll

class ExtraDataList {
  public:
    bool HasType(unsigned char acType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    ObjectRefHandle GetAshPileRef();
    bool ShouldPopOutWhenDisabledByParent();
    bool ShouldPopInWhenEnabledByParent();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

namespace SpecialRefMetaData {
enum FLAG { kDisabled = 1 };
}
class BGSLocation {
  public:
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

class NiAVObject;
enum ENUM_FORM_ID { kFormCONT = 0x1f, kFormNPC = 0x2d, kFormACHR = 0x41 };
inline bool TestFlagBit(unsigned int auiFlags, unsigned int auiBit) { return ((auiFlags >> auiBit) & 1) != 0; }
class TESFileArray;
class TESForm {
  public:
    virtual ~TESForm();
    virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4();
    virtual void formVf5(); virtual void formVf6(); virtual void formVf7(); virtual void formVf8();
    virtual void formVf9(); virtual void formVf10(); virtual void formVf11(); virtual void formVf12();
    virtual void formVf13(); virtual void formVf14(); virtual void formVf15(); virtual void formVf16();
    virtual void formVf17(); virtual void formVf18(); virtual void formVf19(); virtual void formVf20();
    virtual void formVf21(); virtual void formVf22(); virtual void formVf23(); virtual void formVf24();
    virtual void formVf25(); virtual void formVf26(); virtual void formVf27(); virtual void formVf28();
    virtual void formVf29(); virtual void formVf30(); virtual void formVf31(); virtual void formVf32();
    virtual void formVf33(); virtual void formVf34(); virtual void formVf35(); virtual void formVf36();
    virtual void formVf37(); virtual void formVf38(); virtual void formVf39(); virtual void formVf40();
    virtual void SetAltered(bool abAltered);
    virtual void formVf42(); virtual void formVf43(); virtual void formVf44(); virtual void formVf45();
    virtual void formVf46(); virtual void formVf47(); virtual void formVf48(); virtual void formVf49();
    virtual void formVf50(); virtual void formVf51(); virtual void formVf52(); virtual void formVf53();
    virtual void formVf54(); virtual void formVf55(); virtual void formVf56(); virtual void formVf57();
    virtual void formVf58(); virtual void formVf59(); virtual void formVf60(); virtual void formVf61();
    virtual void formVf62(); virtual void formVf63(); virtual void formVf64(); virtual void formVf65();
    virtual void formVf66(); virtual void formVf67(); virtual void formVf68(); virtual void formVf69();
    virtual void formVf70(); virtual void formVf71(); virtual void formVf72(); virtual void formVf73();
    virtual void formVf74(); virtual void formVf75(); virtual void formVf76(); virtual void formVf77();
    virtual void formVf78(); virtual void formVf79(); virtual void formVf80(); virtual void formVf81();
    virtual void formVf82(); virtual void formVf83(); virtual void formVf84(); virtual void formVf85();
    virtual void formVf86(); virtual void formVf87(); virtual void formVf88(); virtual void formVf89();
    virtual void formVf90(); virtual void formVf91(); virtual void formVf92(); virtual void formVf93();
    virtual void formVf94(); virtual void formVf95(); virtual void formVf96(); virtual void formVf97();
    virtual void formVf98(); virtual void formVf99(); virtual void formVf100(); virtual void formVf101();
    virtual void formVf102(); virtual void formVf103(); virtual void formVf104(); virtual void formVf105();
    virtual void formVf106(); virtual void formVf107(); virtual void formVf108(); virtual void formVf109();
    virtual void AddWornOutfitImpl(BGSOutfit *apOutfit, bool abQueueItem);
    virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
    virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
    virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
    virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
    virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
    virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
    virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
    virtual void formVf139();
    virtual NiAVObject *Get3D() const;
    virtual void formVf141(); virtual void formVf142(); virtual void formVf143(); virtual void formVf144();
    virtual void formVf145(); virtual void formVf146(); virtual void formVf147(); virtual void formVf148();
    virtual void formVf149(); virtual void formVf150(); virtual void formVf151(); virtual void formVf152();
    virtual void formVf153(); virtual void formVf154(); virtual void formVf155(); virtual void formVf156();
    virtual void formVf157(); virtual void formVf158(); virtual void formVf159(); virtual void formVf160();
    virtual void formVf161(); virtual void formVf162(); virtual void formVf163(); virtual void formVf164();
    virtual void formVf165(); virtual void formVf166(); virtual void formVf167(); virtual void formVf168();
    virtual void formVf169(); virtual void formVf170(); virtual void formVf171(); virtual void formVf172();
    virtual void formVf173(); virtual void formVf174(); virtual void formVf175();
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);

    void SetDisabled(bool abDisabled);
    bool IsCreated() const;
    bool GetFormFlag(unsigned bit) const { return TestFlagBit(iFormFlags, bit); }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectCONT : public TESForm {
  public:
    char pad20[0x149 - 0x20];
    char cFlags;
};
class TESNPC : public TESForm {
  public:
    char pad20[0x70 - 0x20];
    int iActorBaseFlags;
    char pad74[0x2b0 - 0x74];
    BGSOutfit *pDefOutfit;
};
class TESObjectCELL {
  public:
    char pad00[0x44];
    unsigned char cCellState;
};
struct __declspec(align(16)) OBJ_REFR {
    char Angle[0x10];
    char Location[0x10];
    TESForm *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    void Enable(bool aResetInventory);
    static bool IsAshPile(const TESForm &arForm);
    void InitFromLeveledItemBase();
    bool HasNonStartsEnabledAlias() const;
    ObjectRefHandleList *GetEnableStateChildList();
    ObjectRefHandle GetHandle() {
        if ((m_uiRefCount & 0x3ff) == 0)
            return ObjectRefHandle();
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
    bool ShouldRespawn() const {
        bool bRespawn = false;
        if (!IsCreated()) {
            switch (data.pObjectReference->GetFormType()) {
            case kFormCONT:
                bRespawn = TestFlagBit(static_cast<TESObjectCONT *>(data.pObjectReference)->cFlags, 1);
                break;
            case kFormNPC:
                bRespawn = TestFlagBit(static_cast<TESNPC *>(data.pObjectReference)->iActorBaseFlags, 3);
                break;
            default:
                bRespawn = !GetFormFlag(30);
                break;
            }
        }
        return bRespawn;
    }

    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padf0[0x100 - 0xf0];
    ExtraDataList *spExtraList;
    char pad108[8];
};
extern bool TESObjectREFR_GetEnableStateInverse(TESObjectREFR *self); // TESObjectREFR::IsEnableStateInverse

enum PROCESS_TYPE { kProcessHigh = 0, kProcessLow = 3 };
enum IO_TASK_PRIORITY { kIOPriorityNone };
class Actor;
class ProcessLists;
class ModelLoader;
class TES;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TES *tes_2;
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;
struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
};
class TESPackage : public TESForm {
  public:
    PACKAGE_DATA PackData;
};
struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage *pPackage;
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
  public:
    AIProcess();
    ~AIProcess();
    void FadeIn(Actor *, bool abTeleport);
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    char pad28[0xe8 - 0x28];
};
class Actor : public TESObjectREFR {
  public:
    ActorHandle GetActorHandle();
    bool RecalcLeveledActor(unsigned int auiCurrentTime);
    TESNPC *GetNPC() const;
    bool ChangeProcessLevel(bool &abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    void EvaluatePackageAfter3DLoaded(bool abResetAI);
    void Process(float afDelta);
    void EquipBestWeapon();

    char pad110[0x300 - 0x110];
    AIProcess *pCurrentProcess;
    char pad308[0x43c - 0x308];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
};
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor *self); // Actor::GetProcessLevel
extern void Actor_ForceMovementControllerToHigh(Actor *self);
extern void Actor_ForceMovementControllerToNotHigh(Actor *self);

class ProcessLists {
  public:
    static ProcessLists *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddActorToTempChangeList(Actor *apActor);
};
class NiPoint3;
class TES {
  public:
    static TES *GetSingleton() { return tes_2; }
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
};
class ModelLoader {
  public:
    static ModelLoader *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ModelLoader; }
    bool IsReferenceQueued(const TESObjectREFR *apRef) const;
    void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};
class PlayerCharacter {
  public:
    void CheckForQuestTargetUpdate(TESObjectREFR *apMovingRef);
};
namespace DeferredDeleter {
void Add(const ObjectRefHandle &ahRef);
}
extern PlayerCharacter *pPlayer_2;

// src: PC_PDB_2019 0x14040da90
void TESObjectREFR::Enable(bool aResetInventory) {
    if (GetFormFlag(11)) {
        SetAltered(true);
        SetDisabled(false);
        if (!spExtraList->HasType(0x36) && !(sInGameFormFlags & 1))
            BGSLocation::SetRefMetaDataFlag(iFormID, SpecialRefMetaData::kDisabled, false);
        ObjectRefSmartPointer spashpileref(spExtraList->GetAshPileRef());
        if (spashpileref && IsAshPile(*spashpileref))
            spashpileref->Enable(true);
        Actor *pActor = GetFormType() == kFormACHR ? static_cast<Actor *>(this) : 0;
        if (pActor) {
            if (pActor->pCurrentProcess) {
                ProcessLists::GetSingleton()->RemoveReference(pActor->GetActorHandle(), Actor_GetProcessLevel(pActor));
                delete pActor->pCurrentProcess;
            }
            pActor->uiFlags |= 0x10000000;
            pActor->pCurrentProcess = new AIProcess;
            ProcessLists::GetSingleton()->AddReference(pActor->GetActorHandle(), kProcessLow);
        }
        switch (data.pObjectReference->GetFormType()) {
        case kFormCONT:
            if (aResetInventory)
                ResetInventory(!ShouldRespawn());
            break;
        case kFormNPC:
            if (pActor && aResetInventory) {
                if (!pActor->HasNonStartsEnabledAlias())
                    pActor->RecalcLeveledActor(0xffffffff);
                pActor->ResetInventory(!pActor->ShouldRespawn());
                if (!TestFlagBit(pActor->uiMoreFlags, 12)) {
                    BGSOutfit *pOutfit = pActor->GetNPC()->pDefOutfit;
                    AddWornOutfitImpl(pOutfit, pParentCell ? pParentCell->cCellState != 0 : false);
                }
            }
            break;
        default:
            InitFromLeveledItemBase();
            break;
        }
        bool bQueued = false;
        if (pParentCell) {
            if (TES::GetSingleton()->IsCellLoaded(pParentCell, false) && !Get3D() && !ModelLoader::GetSingleton()->IsReferenceQueued(this)) {
                bQueued = true;
                if (pActor)
                    ProcessLists::GetSingleton()->AddActorToTempChangeList(pActor);
                if (!GetFormFlag(5))
                    ModelLoader::GetSingleton()->QueueReference(this, TES::GetSingleton()->GetCellPriority(pParentCell, 0), false);
            }
        }
        if (pActor) {
            bool bDeleteMeOut = false;
            if (!bQueued) {
                pActor->ChangeProcessLevel(bDeleteMeOut, false, false);
                if (bDeleteMeOut) {
                    DeferredDeleter::Add(pActor->GetHandle());
                    return;
                }
            }
            if (pActor->pCurrentProcess) {
                pActor->EvaluatePackageAfter3DLoaded(true);
                if (Actor_GetProcessLevel(pActor) != kProcessHigh)
                    pActor->Process(0.0f);
                pActor->pCurrentProcess->FadeIn(pActor, true);
                if (Actor_GetProcessLevel(pActor) == kProcessHigh)
                    Actor_ForceMovementControllerToHigh(pActor);
                else
                    Actor_ForceMovementControllerToNotHigh(pActor);
                TESPackage *pPackage = pActor->pCurrentProcess->CurrentPackage.pPackage;
                if (pPackage && TestFlagBit(pPackage->PackData.iPackFlags, 23))
                    pActor->EquipBestWeapon();
            }
        }
        pPlayer_2->CheckForQuestTargetUpdate(this);
        ObjectRefHandleList *pChildList = GetEnableStateChildList();
        while (pChildList) {
            ObjectRefHandleList *pNext = pChildList->m_pkNext;
            if (!pNext && !pChildList->m_item.iBits)
                break;
            ObjectRefSmartPointer spchild(pChildList->m_item);
            if (spchild) {
                if (TESObjectREFR_GetEnableStateInverse(spchild)) {
                    spchild->spExtraList->ShouldPopOutWhenDisabledByParent();
                    spchild->Disable();
                } else {
                    if (spchild->spExtraList->ShouldPopInWhenEnabledByParent())
                        spchild->iFormFlags |= 0x8000000;
                    spchild->Enable(true);
                }
                pChildList = pNext;
            } else {
                ObjectRefHandleList *pRemoved = pChildList->m_pkNext;
                if (pRemoved) {
                    pChildList->m_pkNext = pRemoved->m_pkNext;
                    pChildList->m_item.iBits = pRemoved->m_item.iBits;
                    pRemoved->m_pkNext = 0;
                    BSSimpleList_RemoveAll(pRemoved, 0, 0);
                    MemoryManager::Instance().Deallocate(pRemoved, false);
                } else {
                    pChildList->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_Enable

// @f4 0x14040ecd0  shared/tesforms/world/TESObjectREFR.cpp:9342
namespace ns_TESObjectREFR_MarkAsPickedUp {
// src: PC_PDB_2019 0x14040ecd0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int QRefCount() const { return m_uiRefCount & 0x3FF; }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                _InterlockedIncrement(&pObject->m_uiRefCount);
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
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


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};


class TESObjectREFR;

enum EXTRA_DATA_TYPE { EXTRA_DROPPED_ITEM = 0x90 };

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetItemDropper() const;
    void RemoveDroppedItem(BSPointerHandle<TESObjectREFR> ahItem);

    bool RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        return BaseExtra.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtra;       // 0x08
    BSReadWriteLock ExtraRWLock;   // 0x20
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;  // the null handle

// Looks up the reference a handle names; the handle is evaluated before the smart pointer is built.
inline NiPointer<TESObjectREFR> GetRefByHandle(const BSPointerHandle<TESObjectREFR>& ahHandle) {
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spRef);
    return spRef;
}

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void SetDelete(bool abSet);   // 40
    virtual void SetAltered(bool abSet);  // 41
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);  // 136

    TESFileArray* pSourceFiles;
    void* pUnknown10;
    void* pUnknown18;
};

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void MarkAsPickedUp();

    BSPointerHandle<TESObjectREFR> GetHandle() {
        if (QRefCount() == 0) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    TESObjectCELL* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    TESBoundObject* pUnknownE0;
    void* pUnknownE8;
    LOADED_REF_DATA* pUnknownF0;
    BGSInventoryList* pUnknownF8;
    ExtraDataList* spExtraList;  // 0x100
};

// Clears the dropped-item link to whoever dropped this reference, then marks it deleted and altered and drops its 3D.
void TESObjectREFR::MarkAsPickedUp() {
    NiPointer<TESObjectREFR> spdropper = GetRefByHandle(spExtraList->GetItemDropper());
    if (spdropper) {
        spdropper->spExtraList->RemoveDroppedItem(GetHandle());
        spdropper = nullptr;
    }
    spExtraList->RemoveByType(EXTRA_DROPPED_ITEM);
    SetDelete(true);
    SetAltered(true);
    Set3D(nullptr, true);
}
}   // namespace ns_TESObjectREFR_MarkAsPickedUp

// @f4 0x14040ef00  shared/tesforms/world/TESObjectREFR.cpp:11958
namespace ns_TESObjectREFR_MoveToStartingLocation {
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
    uint64_t data;
};

struct AutoReadLock {
    __forceinline explicit AutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        lock->BSReadWriteLock_LockForRead();
    }
    __forceinline ~AutoReadLock() {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }
    BSReadWriteLock* lock;
};

struct ExtraData {
    uint8_t unk00[0x18];
    uint8_t valueA[0xc];
    uint8_t valueB[4];
};

struct BaseExtraList {
    ExtraData* BaseExtraList_GetExtraData(uint8_t type) const;
    uint64_t head;
};

struct ExtraDataList {
    uint64_t unk00;
    BaseExtraList base;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock lock;
};

struct TESObjectREFR {
    void TESObjectREFR_SetAngleOnReference(void* value);
    void TESObjectREFR_SetLocationOnReference(void* value);
    void TESObjectREFR_MoveToStartingLocation();

    uint8_t unk000[0x100];
    ExtraDataList* spExtraList;
};

// Applies the reference's type-0xe extra data.
void TESObjectREFR::TESObjectREFR_MoveToStartingLocation() {
    ExtraDataList* list = spExtraList;
    ExtraData* extra;
    {
        AutoReadLock locker(&list->lock);
        extra = list->base.BaseExtraList_GetExtraData(0xe);
    }
    if (extra) {
        TESObjectREFR_SetAngleOnReference(extra->valueB);
        TESObjectREFR_SetLocationOnReference(extra->valueA);
    }
}
}   // namespace ns_TESObjectREFR_MoveToStartingLocation

// @f4 0x14040ef80  shared/tesforms/world/TESObjectREFR.cpp:11970
namespace ns_TESObjectREFR_GetStartingPosition {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Entry30 {
    uint8_t unk00[0x18];
    NiPoint3 pt18;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj040ef80 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern Entry30* BaseExtraList_GetExtraData(void* sub, uint8_t idx);

// src: PC_PDB_2019 0x14040ef80
void LocalFn(Obj040ef80* self, NiPoint3* arOutLoc) {
    Inner100* inner = self->inner100;
    Entry30* entry;
    {
        ScopedReadLock guard(&inner->lock20);
        entry = BaseExtraList_GetExtraData(inner->sub8, 0xe);
    }
    if (entry) {
        arOutLoc->x = entry->pt18.x;
        arOutLoc->y = entry->pt18.y;
        arOutLoc->z = entry->pt18.z;
    }
}
}   // namespace ns_TESObjectREFR_GetStartingPosition

// @f4 0x14040f080  shared/tesforms/world/TESObjectREFR.cpp:11979
namespace ns_TESObjectREFR_GetEditorLocation {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
};


class BGSEncounterZone {
public:
    char beforeLocation[0x28];
    BGSLocation* pLocation;
};

class TESWorldSpace {
public:
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : pWorldSpace; }

private:
    char beforeCellFlags[0x40];
    unsigned short sCellFlags;
    char beforeWorldSpace[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};


class ExtraStartingPosition : public BSExtraData {
public:
    NiPoint3 position;
};




class ExtraDataList {
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetEditorLocation() const;
    BGSLocation* GetLocation() const;

    enum { kStartingPosition = 0xe };
    char beforeExtraList[8];
    BaseExtraList extraList;
    mutable BSReadWriteLock extraLock;
};

// An 8-byte primary base keeps the aligned transform at its original offset.
struct ReferenceBase { virtual BGSLocation* GetEditorLocation() const; };
class TESObjectREFR : public ReferenceBase {
public:
    virtual BGSLocation* GetEditorLocation() const;

private:
    struct VTable {
        void* beforeGetSaveParentCell[0x5f0 / sizeof(void*)];
        TESObjectCELL* (*GetSaveParentCell)(const TESObjectREFR*);
    };

    TESObjectCELL* GetSaveParentCell() const
    {
        return (*reinterpret_cast<const VTable* const*>(this))->GetSaveParentCell(this);
    }

    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char beforeExtraList[0x100 - 0xe0];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14040f080
BGSLocation* TESObjectREFR::GetEditorLocation() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (zone && zone->pLocation)
        return zone->pLocation;

    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->GetLocation();

    TESObjectCELL* cell = pParentCell;
    if (!cell)
        cell = GetSaveParentCell();
    TESWorldSpace* world = cell ? cell->GetWorldSpace() : nullptr;
    if (world) {
        NiPoint3 coord = data.location;
        const ExtraStartingPosition* startingPosition;
        {
            ExtraDataList* extra = spExtraList;
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extra->extraLock);
            startingPosition = static_cast<ExtraStartingPosition*>(extra->extraList.GetExtraData(ExtraDataList::kStartingPosition));
        }
        if (startingPosition)
            coord = startingPosition->position;
        return world->GetLocationForWorldCoord(coord);
    }

    BGSLocation* location = spExtraList->GetEditorLocation();
    return location ? location : spExtraList->GetLocation();
}
}   // namespace ns_TESObjectREFR_GetEditorLocation

// @f4 0x140410740  shared/tesforms/world/TESObjectREFR.cpp:14974
namespace ns_TESObjectREFR_UpdateAddonNodeSoundsRecursive {
// Walks a 3D tree and attaches (or detaches) the sound handle extra data of every addon node in it.

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiNode;
class NiExtraData;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNodeConst_() const;
    virtual NiNode* IsNode();

    volatile long m_uiRefCount;
};

class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    char pad028[0xe0];
    uint64_t m_uFlags;        // 0x108
    uint64_t uiUserData;      // 0x110
    float fFadeAmount;        // 0x118
    char pad11c[0x4];
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
    float m_fMaxWeight_;                       // 0x138
    char pad13c[0x4];
};

class BSValueNode : public NiNode
{
public:
    char pad140[0x4];
    int iValue;   // 0x144
};

extern const NiRTTI BSValueNode_ms_RTTI;   // BSValueNode's RTTI

inline bool IsBSValueNode_(const NiAVObject* apObject)
{
    for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &BSValueNode_ms_RTTI)
            return true;
    }
    return false;
}


class BGSAddonNode
{
public:
    char pad00[0xb0];
    BGSSoundDescriptorForm* pSoundDescriptor;   // 0xb0

    BGSSoundDescriptorForm* GetSound_() const { return pSoundDescriptor; }
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler's instance
extern BSFixedString* BGSAddonNodeSoundHandleExtra_pTag;    // the extra data's name

class NiExtraData
{
public:
    virtual ~NiExtraData();
};

class BGSAddonNodeSoundHandleExtra : public NiExtraData
{
public:
    BGSAddonNodeSoundHandleExtra(NiAVObject& arObject, const BGSSoundDescriptorForm& arSound);

    char pad08[0x18];
};

class TESObjectREFR
{
public:
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll);
};

// src: PC_PDB_2019 0x140410740
void TESObjectREFR::UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll)
{
    if (!apRoot)
        return;

    bool bDetach = (apRoot->m_uFlags & 1) ? true : abDetachAll;
    if (IsBSValueNode_(apRoot))
    {
        BGSAddonNode* pAddonNode = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(static_cast<BSValueNode*>(apRoot)->iValue);
        BGSSoundDescriptorForm* pSound = pAddonNode ? pAddonNode->GetSound_() : nullptr;
        if (pSound)
        {
            NiExtraData* pExtra = apRoot->GetExtraData(*BGSAddonNodeSoundHandleExtra_pTag);
            if (bDetach)
            {
                if (pExtra)
                    apRoot->RemoveExtraData(*BGSAddonNodeSoundHandleExtra_pTag);
            }
            else if (!pExtra)
            {
                apRoot->AddExtraData(new BGSAddonNodeSoundHandleExtra(*apRoot, *pSound));
            }
        }
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode)
    {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild)
                UpdateAddonNodeSoundsRecursive(pChild, bDetach);
        }
    }
}
}   // namespace ns_TESObjectREFR_UpdateAddonNodeSoundsRecursive

// @f4 0x140411730  shared/tesforms/world/TESObjectREFR.cpp:22810
namespace ns_TESObjectREFR_SetBoneCulled {
void BSFixedString_ctor(BSFixedString_dtor_* self) throw();

struct Registry;
uint8_t AnimationUtils_CullBoneHelper(void* self, void* id, uint8_t flag, BSFixedString_dtor_* name) throw();
void ExtraDataList_AddCulledBone(Registry* reg, void* id, BSFixedString_dtor_* name) throw();
void ExtraDataList_RemoveCulledBone(Registry* reg, void* id) throw();

class TESObjectREFR
{
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Notify(uint32_t flags);      // 0x68

    char pad[0x100 - 8];
    Registry* spExtraList;             // 0x100

    uint8_t TESObjectREFR_SetBoneCulled(void* id, bool flag);
};

uint8_t TESObjectREFR::TESObjectREFR_SetBoneCulled(void* arBoneNameC, bool abCull)
{
    BSFixedString_dtor_ parentBone;
    BSFixedString_ctor(&parentBone);
    uint8_t result = AnimationUtils_CullBoneHelper(this, arBoneNameC, abCull, &parentBone);
    if (result)
    {
        if (abCull)
        {
            ExtraDataList_AddCulledBone(spExtraList, arBoneNameC, &parentBone);
            Notify(0x80000000);
        }
        else
            ExtraDataList_RemoveCulledBone(spExtraList, arBoneNameC);
    }
    return result;
}
}   // namespace ns_TESObjectREFR_SetBoneCulled

// @f4 0x140412130  shared/tesforms/world/TESObjectREFR.cpp:15600
namespace ns_TESObjectREFR_CreateLoadedData {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class TESFile;








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESBoundObject;

struct ENCOUNTER_ZONE_DATA {
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    signed char ownerRank; // guessed name
    unsigned char minimumLevel; // guessed name
    signed char flags; // guessed name
};
class BGSEncounterZone : public TESForm {
public:
    bool IsWorkshop() const { return (Data.flags & 8) != 0; } // guessed name: flag 8 is taken to mark a workshop zone
    ENCOUNTER_ZONE_DATA Data;
};

struct LOADED_REF_DATA {
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
    unsigned short flags; // guessed name
    unsigned short uiUnknown22; // meaning unknown

    LOADED_REF_DATA() : uiUnknown00(0), uiUnknown08(0), uiUnknown10(0),
        fUnknown18(-FLT_MAX), fUnknown1C(-1.0f), flags(0), uiUnknown22(0) {}

    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

class BGSInventoryList;

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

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
    BGSEncounterZone* GetEncounterZone() const;
protected:
    void CreateLoadedData();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 0x140412130
void TESObjectREFR::CreateLoadedData()
{
    if (pLoadedData)
        return;

    AutoMemContext context(static_cast<MEM_CONTEXT>(100), false, 0, 0);
    pLoadedData = new LOADED_REF_DATA;
    BGSEncounterZone* zone = GetEncounterZone();
    if (zone && zone->IsWorkshop() && pLoadedData)
        pLoadedData->flags |= 0x8000;
    spExtraList->CreateInstanceData(data.pObjectReference, true);
}
}   // namespace ns_TESObjectREFR_CreateLoadedData

// @f4 0x140412fe0  shared/tesforms/world/TESObjectREFR.cpp:14812
namespace ns_RefrAudioUtils_KillRefrLoopingSound {
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle(T* object)
    {
        *this = GetHandle(object);
    }
    static BSPointerHandle GetHandle(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            return BSPointerHandle();
        return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    static void DestructEntry(Entry* entry);

    __forceinline bool RemoveAt(Entry* table, unsigned int hash, const Key& key)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            DestructEntry(entry);
                        } else {
                            DestructEntry(entry);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::RemoveAt(this->entries, hash, key);
    }
};

namespace RefrAudioUtils {
class RefrLoopingSoundEntry {
public:
    uint64_t unk00;
};
void KillRefrLoopingSound(TESObjectREFR& arRef);
}

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

extern uint16_t uiDefaultReferenceSoundFadeTimeMS_uValue_str;
extern BSSpinLock RefrAudioUtils_RefrLoopLock;
extern BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> > RefrAudioUtils_RefrLoopingSoundMap_at_8;

extern "C" void StopLoopingSoundOnRefr(TESObjectREFR& arRef, uint16_t auiSlot);

// src: PC_PDB_2019 0x140412fe0
void RefrAudioUtils::KillRefrLoopingSound(TESObjectREFR& arRef)
{
    StopLoopingSoundOnRefr(arRef, uiDefaultReferenceSoundFadeTimeMS_uValue_str);
    BSAutoLock<BSSpinLock> lock(RefrAudioUtils_RefrLoopLock);
    BSPointerHandle<TESObjectREFR> handle(&arRef);
    RefrAudioUtils_RefrLoopingSoundMap_at_8.RemoveAt(handle);
}
}   // namespace ns_RefrAudioUtils_KillRefrLoopingSound

// @f4 0x140416f30  shared/tesforms/world/TESObjectREFR.cpp:14863
namespace ns_TESObjectREFR_lambda_d477fbaf_helper_func_cdecl {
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

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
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

// Points the smart pointer at the handle's object; a stale handle is cleared and gives nothing.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

namespace RefrAudioUtils {
// A looping sound playing on a reference.  src: PC_PDB_2019 RefrAudioUtils::RefrLoopingSoundEntry
struct RefrLoopingSoundEntry;
}

// src: PC_PDB_2019 BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>
template <class T, template <class> class RefManager>
class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// (anonymous namespace)::StopLoopingSoundOnRefr.  src: PC_PDB_2019 0x140416d10
void StopLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned int aFadeMS);

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown_Handle;

// The lambda that stops the looping sound of every reference in the table.
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(Unknown_Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>&) const
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aRefHndl, spref);
        if (spref.m_pObject) {
            StopLoopingSoundOnRefr(*spref.m_pObject, 0);
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }

    // The lambda as a plain function.
    static BSContainer::ForEachResult TESObjectREFR_lambda_d477fbaf_helper_func_cdecl(Unknown_Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>& p0);
};

// src: PC_PDB_2019 0x140416f30 (a lambda's helper function)
BSContainer::ForEachResult Unknown_Lambda::TESObjectREFR_lambda_d477fbaf_helper_func_cdecl(Unknown_Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>& parameter0)
{
    return Unknown_Lambda()(aRefHndl, parameter0);
}
}   // namespace ns_TESObjectREFR_lambda_d477fbaf_helper_func_cdecl

// @f4 0x140417000  shared/tesforms/world/TESObjectREFR.cpp:17042
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_lambda_f5aeb87c_operator_call {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESObject {};
class ExtraDataList {
public:
  ExtraDataList() throw();
  ~ExtraDataList() throw();
  void SetLevelItemExtra(unsigned) throw();
  void SetOverrideName(const char *) throw();
  long uiRefCount;
  char extraListData[0x24];
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) throw() : pObject(rhs.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
      delete pObject;
  }
  BSTSmartPointer &operator=(T *rhs) throw() {
    if (pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->uiRefCount);
      if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
        delete pObject;
      pObject = rhs;
    }
    return *this;
  }
  T *pObject;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  bool IsDefault() const throw();
  void AddToExtraDataList(BSTSmartPointer<ExtraDataList>,
                          TESBoundObject *) const throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
enum LeveledListAllBelowForce { LEVELED_LIST_DEFAULT };
class TESLeveledList {
public:
  void CalculateCurrentFormList(unsigned short, unsigned short,
                                BSScrapArray<CALCED_OBJECT> &,
                                LeveledListAllBelowForce, bool,
                                INSTANCE_FILTER *, const char *) throw();
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};
class BGSInventoryList {
public:
  unsigned GetCount(const TESBoundObject *) const throw();
};
extern TESContainer *TESForm_GetFormComponent_2(TESForm *, unsigned) throw();
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
  char refData2[0x10];
  BGSInventoryList *pInventoryList;
  int GetInventoryObjectCount(TESBoundObject *object) const {
    int count = 0;
    if (object) {
      if (pInventoryList) {
        count = pInventoryList->GetCount(object);
      } else if (pObjectReference) {
        TESContainer *container = TESForm_GetFormComponent_2(pObjectReference, 0x544e4343);
        if (container)
          count = container->GetObjectCount(object);
      }
    }
    return count;
  }
  void AddInventoryItem(TESBoundObject *, BSTSmartPointer<ExtraDataList>,
                        unsigned, TESObjectREFR *, const INSTANCE_FILTER *,
                        const TESObjectREFR *) throw();
};
struct lambda_f5aeb87ce47e6d80026f2fe45e791488 {
  unsigned short &usLevel;
  TESObjectREFR *pThis;
  void operator()(TESLevItem *apLev) const;
};
// src: PC_PDB_2019 0x140417000
void lambda_f5aeb87ce47e6d80026f2fe45e791488::operator()(
    TESLevItem *apLev) const {
  if (apLev) {
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    apLev->leveledList.CalculateCurrentFormList(
        usLevel, 1, calcobjA, LEVELED_LIST_DEFAULT, true, 0, 0);
    for (unsigned i = 0; i < calcobjA.size; ++i) {
      int have = pThis->GetInventoryObjectCount(calcobjA[i].object);
      if (have < calcobjA[i].count) {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = new ExtraDataList;
        spExtra.pObject->SetLevelItemExtra(apLev->iFormID);
        if (!calcobjA[i].itemExtra.IsDefault())
          calcobjA[i].itemExtra.AddToExtraDataList(spExtra,
                                                   calcobjA[i].object);
        const char *name = calcobjA[i].overrideName;
        if (name && *name)
          spExtra.pObject->SetOverrideName(name);
        pThis->AddInventoryItem(calcobjA[i].object, spExtra,
                                      calcobjA[i].count - have, 0,
                                      &calcobjA[i].instanceFilter, 0);
      }
    }
  }
}
}   // namespace ns_TESObjectREFR_lambda_f5aeb87c_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140418140  shared/tesforms/world/TESObjectREFR.cpp:22574
namespace ns_CreateActorValueStorage {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* Instance() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForRead(); }
    ~BSAutoReadLock() { if (m_pLock) m_pLock->UnlockRead(); }
    BSReadWriteLock* m_pLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (m_pLock) m_pLock->UnlockWrite(); }
    BSReadWriteLock* m_pLock;
};

class BSExtraData {
public:
    BSExtraData(uint8_t aType) : pNext(0), usFlags(0), ucType(aType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool HasExtra(uint8_t aType) const;
};

class ExtraDataList {
public:
    uint8_t pad00[0x08];
    BaseExtraList m_ExtraData;
    uint8_t pad09[0x17];
    BSReadWriteLock m_Lock;
};

class ActorValueStorage {
public:
    ActorValueStorage() throw();
    uint8_t data[0x38];
};

class ExtraActorValueStorage : public BSExtraData {
public:
    ExtraActorValueStorage() : BSExtraData(0xC2) {}
    virtual ~ExtraActorValueStorage();

    ActorValueStorage storage;
};

class TESObjectREFR {
public:
    bool HasExtra(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.HasExtra(aType);
    }
    BSExtraData* GetExtraData(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.GetExtraData(aType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoWriteLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.AddExtra(apExtra);
    }

    uint8_t pad00[0x100];
    ExtraDataList* spExtraList;
};

namespace {

// src: PC_PDB_2019 0x140418140
ActorValueStorage* CreateActorValueStorage(TESObjectREFR& arReference) {
    if (arReference.HasExtra(0xC2)) {
        ExtraActorValueStorage* pkExtra = static_cast<ExtraActorValueStorage*>(arReference.GetExtraData(0xC2));
        if (pkExtra) {
            return &pkExtra->storage;
        }
        return 0;
    } else {
        void* pMem = MemoryManager::Instance()->Allocate(sizeof(ExtraActorValueStorage), 0, false);
        ExtraActorValueStorage* pkExtra = pMem ? new (pMem) ExtraActorValueStorage() : 0;
        arReference.AddExtra(pkExtra);
        return &pkExtra->storage;
    }
}

}
}   // namespace ns_CreateActorValueStorage

// @f4 0x140419f00  shared/misc/BGSInventoryItem.h:585
namespace ns_TESObjectREFR_lambda_e407fc68_operator_call {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

struct LookupResult {
    ~LookupResult() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    void* key;
    NiRefObject* object;
};

LookupResult BGSObjectInstance_ctor_TESForm(void* key, void* unused);

struct ValueSource {
    void* key;
};

struct Value;
Value* BGSEquipType_GetEquipSlot_uint(ValueSource* source);

class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4c();
    virtual void Unk4d();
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
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void Apply(const LookupResult& result, Value* value);
};

struct ApplyVisitor {
    uint32_t TESObjectREFR_lambda_e407fc68_operator_call();

    TESObjectREFR** target;
    ValueSource* source;
};

// Looks the source key up and applies the result to the target; always continues.
uint32_t ApplyVisitor::TESObjectREFR_lambda_e407fc68_operator_call() {
    void* key = source->key;
    Value* value = BGSEquipType_GetEquipSlot_uint(source);
    TESObjectREFR** destination = target;
    LookupResult result = BGSObjectInstance_ctor_TESForm(key, 0);
    (*destination)->Apply(result, value);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectREFR_lambda_e407fc68_operator_call

// @f4 0x14041b680  shared/misc/BGSInventoryList.h:227
namespace ns_BGSInventoryList_ForEach_lambda_30569f16 {

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CompletelyRemoveWornFunctor;

struct UnequipEachFunctor
{
    CompletelyRemoveWornFunctor& unequipFunctor;
};

class TESBoundObject;
class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void ForEach(const UnequipEachFunctor& arFunctor) const;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x14041b680 (BGSInventoryList::ForEach<lambda>; placeholder name)
void BGSInventoryList::ForEach(const UnequipEachFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunctor.unequipFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_30569f16

// @f4 0x14041b710  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown_Array {
    void Add(TESBoundObject* object)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.data) + index;
        if (slot) {
            *slot = object;
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

enum EXTRA_DATA_TYPE {
};

// An object and its stacks.  src: PC_PDB_2019 0x1401a5eb0
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Collects the object of every item that carries extra data 0x8e.
struct Unknown_Visit {
    void operator()(BGSInventoryItem item) const
    {
        if (item.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
            objects.Add(item.pObject);
        }
    }

    Unknown_Array& objects;
};

// A BSTArray of inventory items.  src: PC_PDB_2019 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator> layout)
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(const Unknown_Visit& functor) const;
};

// Visits every item of the array.  src: PC_PDB_2019 0x14041b710
BSContainer::ForEachResult Unknown_ItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(const Unknown_Visit& functor) const
{
    BGSInventoryItem* last = nullptr;
    BGSInventoryItem* first = nullptr;
    if (size) {
        first = static_cast<BGSInventoryItem*>(data);
        last = first + size;
    }
    for (BGSInventoryItem* item = first; item != last; ++item) {
        functor(*item);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a

// @f4 0x14041bc10  bscore/BSTArray.h:712
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<lambda_8c8cb38120e409319a3032432d0ada3f>
// instantiation, written under ForEach; the functor parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)
// The lambda of TESObjectREFR::GetComponentItems, written out as the closure the compiler generates (its captures
// and its call operator), because the checker binds only placeholders.

class BGSComponent;
class TESBoundObject;
class TESForm;
class TESObject;
class TESObjectMISC;
class lambda_8c8cb38120e409319a3032432d0ada3f;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (enumerators)
enum ENUM_FORM_ID
{
    MISC_ID = 0x23,
    WEAP_ID = 0x2b,
    NPC__ID = 0x2d,
    REFR_ID = 0x40,
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (CheckInGameFormFlags and its parameter, the members, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    bool CheckInGameFormFlags(unsigned short ausFlags) const { return (sInGameFormFlags & ausFlags) != 0; }

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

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
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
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

private:
    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;

public:
    unsigned char cFormType;

private:
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
private:
    uint8_t InitComponent[0x48];
};

// src: PDB 1.10.155 (member, GetPtr and operator->)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the nested stack class, the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class T, class BlockAllocator>
class BSTArray;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal, named only: this function never reads its members)
namespace BGSTypedFormValuePair
{
union SharedVal;

// src: PDB 1.10.155 (GetFormValue)
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}


// src: PDB 1.10.155 (QAllocSize, operator[], Add, AddUninitialized and ConstructItems with their parameters); the
// inline members with their bodies as the template defines them, Add and AddUninitialized after the game's own
// copies (0x140429530, 0x140429d30)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach over the lambda of TESObjectREFR::GetComponentItems
    // (src: PDB 1.10.155): the shared map name carries the raw lambda type, so the instance is written under its
    // placeholder name.
    BSContainer::ForEachResult ForEach(const lambda_8c8cb38120e409319a3032432d0ada3f& functor) const;

    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    void* QBuffer() { return BlockAllocator::QBuffer(); }
    const void* QBuffer() const { return BlockAllocator::QBuffer(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->data)[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0]); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0] + size); }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (base, the size, 0xa8)
class BGSComponent : public TESBoundObject
{
private:
    uint8_t AddChange[0x40];
};

// src: PDB 1.10.155 (member, the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = MISC_ID };

    uint8_t AddChange[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;

private:
    uint8_t SavePreviewTransform[0x8];
};


// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af00: the index of the first item
// from the start index on that the functor matches with the value, or 0xFFFFFFFF
template <class Item, class EqualFunctor, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const EqualFunctor& arFunctor)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < arArray.size && index == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af60
template <class Item, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<Item, Sought>());
}

// src: PDB 1.10.155 (AddUnique with its parameters), after the game's own copy 0x14041a180: the value's index, added
// when the array does not hold it yet
template <class Item, class BlockAllocator>
unsigned int AddUnique(BSTArray<Item, BlockAllocator>& arArray, const Item& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == 0xFFFFFFFF)
        index = arArray.Add(arValue);
    return index;
}

// src: PDB 1.10.155 (class lambda_8c8cb38120e409319a3032432d0ada3f: the captures in order and its call operator): the lambda of
// TESObjectREFR::GetComponentItems, which gathers the misc objects of the inventory that carry the component
class lambda_8c8cb38120e409319a3032432d0ada3f
{
public:
    lambda_8c8cb38120e409319a3032432d0ada3f(BGSComponent*& apComponentArg, BSScrapArray<TESForm*>& arOutObjectsArg)
        : apComponent(apComponentArg), arOutObjects(arOutObjectsArg)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESForm* form = arItem.pObject;
        TESObjectMISC* pMisc = (form && form->cFormType == TESObjectMISC::kFormType) ? form->As<TESObjectMISC>() : 0;
        if (pMisc && BGSTypedFormValuePair::GetFormValue(pMisc->pComponentDataA, apComponent))
            AddUnique(arOutObjects, static_cast<TESForm*>(arItem.pObject));
        return BSContainer::Continue;
    }

    BGSComponent*& apComponent;
    BSScrapArray<TESForm*>& arOutObjects;
};

// src: PDB 1.10.155 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach over the lambda of TESObjectREFR::GetComponentItems)
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(
    const lambda_8c8cb38120e409319a3032432d0ada3f& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> pItem = begin(), pItemEnd = end(); pItem != pItemEnd; ++pItem)
    {
        result = functor(*pItem);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14041c2b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_TBO_InstanceData {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;   // a BSTSmartPointer in the game; its release is written out in the destructor
};

class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};
// Class name from RTTI. Slot 0 name is a guess (an operator() overload next to the one-argument operator());
// slot 1 is pure here and GetBestWeaponFunctor overrides it as ItemQualifies.
class InventoryScoringFunctor {
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem&, const BGSObjectInstance&);
    virtual bool ItemQualifies(const BGSObjectInstance& arInstance) const = 0;
};

struct lambda_cabe194b51389450c378396b1f0927a0 {
    InventoryScoringFunctor* pScorer;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(TBO_InstanceData* const& apData) const {
        TESForm* pObject = rItem.pObject;
        return (*pScorer)(rItem, BGSObjectInstance(pObject, apData));
    }
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000u) ? local : pHeap; }
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the high capacity bit is set.
    };
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->GetBuffer())); }
    iterator end() { return iterator(this->size ? static_cast<T*>(this->GetBuffer()) + this->size : 0); }

    // src: PC_PDB_2019 0x14041c2b0
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) {
        iterator aIt(0);
        aIt = begin();
        const iterator aEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach(const lambda_cabe194b51389450c378396b1f0927a0&);
}   // namespace ns_BSTArray_ForEach_TBO_InstanceData

// @f4 0x14041c830  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CollectUsedUniqueIDsVisitor;

class TESBoundObject;
class BGSInventoryItem
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;

    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void ForEach(CollectUsedUniqueIDsVisitor& arFunctor) const;

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }};

// src: PC_PDB_2019 0x14041c830 (BGSInventoryList::ForEach<CollectUsedUniqueIDsVisitor>; a member template, so placeholder name)
void BGSInventoryList::ForEach(CollectUsedUniqueIDsVisitor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (const BGSInventoryItem& item : *this)
        item.ForEachExtraList(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor

// @f4 0x14041d820  bsanimation/BSAnimationGraphManager.h:157
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

// src: reasoned layout (BSTSmallArray<T,N>: capacity with the local-buffer bit 31, then the heap pointer or the local
// buffer, then the size)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* QBuffer() { return (uiFlags & 0x80000000) ? reinterpret_cast<T*>(&pHeap) : pHeap; }
    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }

    uint32_t uiFlags;    // +0x00
    uint32_t uiPad04;
    T* pHeap;            // +0x08 (or the local buffer)
    uint32_t uiSize;     // +0x10
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }

    T* pPtr;
};


// src: PC_PDB_2019 (BShkbAnimationGraph: its BSTEventSource<BSAnimationGraphEvent> base is at +0x68)
class BShkbAnimationGraphHead
{
public:
    char cPad00[0x68];
};
class BShkbAnimationGraph : public BShkbAnimationGraphHead, public BSTEventSource<BSAnimationGraphEvent>
{
};

namespace AnimationSystemUtils
{
// src: PC_PDB_2019 (GetEventSourcePointersFunctor<E>: the array to fill and whether anything was found)
template <class Event>
struct GetEventSourcePointersFunctor
{
    BSTArray<BSTEventSource<Event>*, BSScrapArrayAllocator>& rEventSourceA;   // +0x00
    bool bSuccessful;                                                        // +0x08

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
    {
        if (aspGraph.get()) {
            rEventSourceA.push_back(aspGraph.get());
            bSuccessful = true;
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 (BSAnimationGraphManager, 0xe0 bytes)
class BSAnimationGraphManager
{
public:
    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    char cPad00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;   // +0x40
    char cPad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                                           // +0xc8
};

template <class T>
void BSAnimationGraphManager::ForEachAnimationGraph(T& arFunctor)
{
    MemoryContextScope kScope(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i)
        arFunctor(spGraphA[i]);
}

// src: PC_PDB_2019 0x14041d820
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> >(
    AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>& arFunctor);
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14041d9a0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor

// @f4 0x14041e7e0  shared/formcomponents/TESContainer.h:183
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESContainer_ForEachContainerObject_lambda_a989d63b {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSComponent : public TESForm {};

template <class K, class V>
struct BSTTuple;

namespace BGSTypedFormValuePair {
    union SharedVal;
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

class TESObjectMISC : public TESForm {
public:
    unsigned char unk20[0x158 - 0x20];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentData;
};

typedef BSTArray<TESForm*, BSScrapArrayAllocator> FormScrapArray;

struct ContainerObject {
    unsigned int uiCount;
    TESForm* pObject;
};

struct EntryData {
    unsigned char unk00[0x20];
    unsigned int uiCount;
};

struct CurrentEntry {
    TESForm* pObject;
    EntryData* pData;
    TESForm* QObject() const { return pObject; }
};

struct ComponentFilter {
    BGSComponent*& rpComponent;
    FormScrapArray& rFound;
};

class TESContainer {
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    unsigned char unk00[8];
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

__forceinline void SetCurrent(CurrentEntry& arCurrent, ContainerObject& arObject)
{
    unsigned int count = arObject.uiCount;
    arCurrent.pObject = arObject.pObject;
    if (arCurrent.pData)
        arCurrent.pData->uiCount = count < 1 ? 1 : count;
}

__forceinline unsigned int AddUninitialized(FormScrapArray& arArray)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arArray);
    return arArray.AddUninitialized(functor, arArray.QAllocSize(), sizeof(TESForm*));
}

__forceinline void Push(FormScrapArray& arArray, TESForm* const& arItem)
{
    unsigned int slot = AddUninitialized(arArray);
    if (slot != 0xffffffff) {
        new (static_cast<TESForm**>(arArray.data) + slot) TESForm*(arItem);
    }
}

__forceinline unsigned int Find(const FormScrapArray& arArray, TESForm* const& arItem)
{
    unsigned int index = 0xffffffff;
    for (unsigned int i = 0; i < arArray.size && index == 0xffffffff; ++i)
        if (static_cast<TESForm* const*>(arArray.data)[i] == arItem)
            index = i;
    return index;
}

__forceinline void AddUniqueForm(CurrentEntry& arCurrent, ComponentFilter& arFilter)
{
    TESObjectMISC* misc = arCurrent.QObject() && arCurrent.QObject()->cFormType == 0x23   // ENUM_FORM_ID kMISC
        ? static_cast<TESObjectMISC*>(arCurrent.QObject()) : 0;
    if (misc && BGSTypedFormValuePair::GetFormValue(misc->pComponentData, arFilter.rpComponent)) {
        TESForm* item = arCurrent.pObject;
        FormScrapArray& found = arFilter.rFound;
        if (Find(found, item) == 0xffffffff)
            Push(found, item);
    }
}

namespace {
class Collect {
public:
    CurrentEntry& rCurrent;
    ComponentFilter& rFilter;

    __forceinline BSContainer::ForEachResult operator()(ContainerObject& arObject) const
    {
        SetCurrent(rCurrent, arObject);
        AddUniqueForm(rCurrent, rFilter);
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x14041e7e0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            if (arFunc(*object) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<Collect>(const Collect&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_a989d63b
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14041eae0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_bc8a8526 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown_Array {
    void Add(TESBoundObject* object)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESBoundObject**>(allocator.data) + index) TESBoundObject*(object);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    void* next;
    void* extra;
    uint32_t count;
};

enum EXTRA_DATA_TYPE {
};

// An object and its stacks.  src: PC_PDB_2019 0x1401a5eb0
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Adds the item's object to the array when the item carries extra data 0x8e.
inline void Collect(Unknown_Array*& objects, BGSInventoryItem copy)
{
    if (copy.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
        objects->Add(copy.pObject);
    }
}

// What the visit captures: the item to fill and the array collecting the objects.
struct Unknown_Visit {
    BGSInventoryItem& item;
    Unknown_Array*& objects;


};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult ForEachContainerObject(const Unknown_Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and collects the
// objects whose copied item carries extra data 0x8e.  src: PC_PDB_2019 0x14041eae0
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const Unknown_Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Collect(arFunc.objects, arFunc.item);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_bc8a8526

// @f4 0x140421290  shared/extradata/ExtraDataList.h:1185
namespace ns_ExtraDataList_ForEachLinkedRef_lambda_9109c88b {
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& l) : lock(&l) { l.LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class LinkedRefs : public BSExtraData { public: char refs; };
struct Callback;
struct Visitor { const Callback& callback; LinkedRefs* record; bool& continued; };
void BSTArray_ForEach_lambda_e4761c29(void*,const Visitor&);
class ExtraDataList {
    void* state; BaseExtraList base; mutable BSReadWriteLock lock;
public:
    void ForEachLinkedRef(const Callback& callback) const;
};
void ExtraDataList::ForEachLinkedRef(const Callback& arFunc) const {
    LinkedRefs* record;
    {
        ReadGuard guard(lock);
        record=static_cast<LinkedRefs*>(base.GetExtraData(0x50));
    }
    if (record) {
        bool continued = true;
        Visitor visitor = {arFunc,record,continued};
        BSTArray_ForEach_lambda_e4761c29(&record->refs,visitor);
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRef_lambda_9109c88b

// @f4 0x140421390  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_78f18ee2 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one InventoryScoringFunctor::operator() passes to this ForEachStack instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's member,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); the members with the bodies of the game's own copies
// (0x14002ef10, 0x14000e7d0, 0x14002ef90)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer, after this instance's own copies 0x14042cc60,
// 0x14042cde0, 0x14042ce00); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, operator[], Add, AddUninitialized and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them, Add and
// AddUninitialized after the game's own copies (0x140429530, 0x140429d30)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};


// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af00: the index of the first item
// from the start index on that the functor matches with the value, or 0xFFFFFFFF
template <class Item, class EqualFunctor, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const EqualFunctor& arFunctor)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < arArray.size && index == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af60
template <class Item, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<Item, Sought>());
}

// src: PDB 1.10.155 (AddUnique with its parameters), after the game's own copy 0x14041a180: the value's index, added
// when the array does not hold it yet
template <class Item, class BlockAllocator>
unsigned int AddUnique(BSTArray<Item, BlockAllocator>& arArray, const Item& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == 0xFFFFFFFF)
        index = arArray.Add(arValue);
    return index;
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

class TESBoundObject;


// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QExtra and QNext, ForEachStack
// and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint8_t unknown020[0x8];
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's member, its constructor and call operator; the closure's name is ours):
// InventoryScoringFunctor::operator()'s lambda, which gathers the instance data of every stack once
struct InstanceDataGatherer
{
    InstanceDataGatherer(BSTSmallArray<TBO_InstanceData*, 64>& instanceDataArray)
        : instanceDataArray(instanceDataArray)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        AddUnique(instanceDataArray, arStack.QExtra().GetInstanceData());
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& instanceDataArray;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<InstanceDataGatherer>(
    const InstanceDataGatherer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_78f18ee2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140421500  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_aac15f3f {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one RemoveMostValuableItem passes to this ForEachStack instance.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (member, GetPtr and the dereference); a private stand-in until include/ has it
template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray base types: QAllocSize, QBuffer, Add, AddUninitialized and
// ConstructItems with their parameters, and Clear with its parameter); Add and AddUninitialized after the game's
// own copy 0x14004e010, Clear after the game's own copies of the other array instantiations
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }
    void* QBuffer() { return BlockAllocator::QBuffer(); }
    const void* QBuffer() const { return BlockAllocator::QBuffer(); }

    void Clear(bool abDeallocate)
    {
        if (QBuffer())
        {
            if (abDeallocate)
                this->Deallocate();
            size = 0;
        }
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (the scrap array over its allocator, as the game's own copies show it)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (GetPlayable in slot 29); the other slots by their offset, a private stand-in until include/ has it
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
};

// src: PDB 1.10.155 (a keyword form's keyword-access subobject at offset 8, its slot 1 test); a private stand-in
// for the parts this function touches, its layout beyond that is unproven
class BGSKeywordFormPrimaryComponent
{
public:
    virtual ~BGSKeywordFormPrimaryComponent();
};

class BGSKeywordFormKeywordAccess
{
public:
    virtual ~BGSKeywordFormKeywordAccess();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BGSKeywordFormPrimaryComponent, public BGSKeywordFormKeywordAccess
{
};

namespace BGSInventoryItemUtils
{
int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QExtra and QNext, ForEachStack
// and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint8_t unknown020[0x8];
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the nested closure's members, in order); the closure's name is ours
struct BestStackFinder
{
    const BGSInventoryItem* apItem;
    bool* pbNoMatchingStack;
    const BGSInventoryItem::Stack* apStack;
};

// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEach<<lambda_ba60dd45fae09928755640c7d2f56c60> > (src: PDB 1.10.155 0x14041c120)
BSContainer::ForEachResult BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(BSScrapArray<unsigned int>* apArray, const BestStackFinder& arFinder);

// src: PDB 1.10.155 (the closure's members and call operator; the closure's name is ours):
// RemoveMostValuableItem's lambda, which keeps the most valuable stack of an item and every stack tied with it
struct MostValuableStackFinder
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* instanceData = arStack.QExtra().GetInstanceData(); // Q14: the stack's instance data, kept for the bytes (the PDB lists no such local); 475 B with it, 494 B without
        if (arItem.QObject()->GetPlayable(instanceData) && !arStack.QExtra().HasQuestObjectAlias())
        {
            if (!apIgnoreKeyword || !pkeywordForm || !pkeywordForm->HasKeyword(apIgnoreKeyword, instanceData))
            {
                int value = BGSInventoryItemUtils::GetInventoryValue(arItem.QObject(), arStack.QExtra());
                if (!pbestItem || value > ibestVal)
                {
                    bestStackIDA.Clear(true);
                    pbestItem = &arItem;
                    bestStackIDA.Add(ithisStackID);
                    ibestVal = value;
                }
                else if (pbestItem == &arItem && value == ibestVal)
                {
                    bool bNoMatchingStack = true; // Q14: whether no existing best stack matches, kept for the bytes (the PDB lists no such local); 475 B with the separate local, 473 B with the flag kept inside the finder
                    BestStackFinder finder = { &arItem, &bNoMatchingStack, &arStack };
                    BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(&bestStackIDA, finder);
                    if (bNoMatchingStack)
                        bestStackIDA.Add(ithisStackID);
                }
            }
        }
        ++ithisStackID;
        return BSContainer::Continue;
    }

    const BGSInventoryItem& arItem;
    BGSKeyword*& apIgnoreKeyword;
    BGSKeywordForm*& pkeywordForm;
    const BGSInventoryItem*& pbestItem;
    int& ibestVal;
    BSScrapArray<unsigned int>& bestStackIDA;
    unsigned int& ithisStackID;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
// src: PDB 1.10.155 0x140421500
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<MostValuableStackFinder>(
    const MostValuableStackFinder& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_aac15f3f
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140421a10  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_InitWornFunctor {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char data[0x46];
    unsigned short usIndex;
  };
  char armoData[0x2a6 - sizeof(TESForm)];
  unsigned short usIndex;
  static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor,
                         TESRace *apRace,
                         const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex,
                         unsigned short auiIndex);
};
class TESNPC : public TESForm {
public:
  char npcData[0x70 - sizeof(TESForm)];
  unsigned int uiActorBaseFlags;
  char npcData2[0x1b8 - 0x74];
  TESRace *pRace;
  SEX GetSex() const { return (SEX)(uiActorBaseFlags & 1); }
};
class TESObjectREFR {
public:
  char refData[0xe0];
  TESForm *pBaseObject;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    long refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };
  TESForm *pObject;
  Stack *spStackData;
  template <class F>
  BSContainer::ForEachResult ForEachStack(F &arFunctor) const;
};

class InitWornFunctor;
struct WeaponWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
struct LightWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(const unsigned int &auiSlots,
                          const WeaponWornLambda &arFunc);
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(const unsigned int &auiSlots,
                          const LightWornLambda &arFunc);

class InitWornFunctor {
public:
  TESObjectREFR *pRef;
  const BSTSmartPointer<BipedAnim> &spBiped;
  unsigned int uiUnk10;
  int eFormType;
  TESForm *pObject;
  bool bUnk20;
  bool bArmorAdded;
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack *apStack) {
    BGSObjectInstance instance(pObject, apStack->spExtra->GetInstanceData());
    switch (eFormType) {
    case 0x2b: {
      WeaponWornLambda func = {&instance, this};
      BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(apStack->usFlags & 7, func);
    } break;
    case 0x22: {
      LightWornLambda func = {&instance, this};
      BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(apStack->usFlags & 7, func);
    } break;
    case 0x1d:
      if (apStack->usFlags & 7) {
        TESNPC *npc = static_cast<TESNPC *>(pRef->pBaseObject);
        BGSObjectInstanceT<TESObjectARMO> armor(
            pObject, apStack->spExtra->GetInstanceData());
        unsigned short index =
            armor.pInstanceData
                ? static_cast<TESObjectARMO::InstanceData *>(
                      armor.pInstanceData)->usIndex
                : static_cast<TESObjectARMO *>(armor.pObject)->usIndex;
        TESObjectARMO::AddToBiped(armor, npc->pRace, spBiped, npc->GetSex(),
                                  index);
        bArmorAdded = true;
      }
      break;
    }
    return BSContainer::Continue;
  }
};

template <>
// src: PC_PDB_2019 0x140421a10
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack<InitWornFunctor>(InitWornFunctor &arFunctor) const {
  BSContainer::ForEachResult result = BSContainer::Continue;
  const Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = arFunctor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_InitWornFunctor

// @f4 0x140421d80  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForWrite() throw();   // LockForWrite
    void BSReadWriteLock_UnlockWrite() throw();   // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockWrite();
    }

    BSReadWriteLock* lock;
};


struct NiExtraDataContainer
{
    NiExtraData** data;                 // 0x00
    char pad08[0x10];
    BSReadWriteLock Lock;     // 0x18

    NiExtraData* GetOrCreate(const BSFixedString& arKey);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* self, const BSFixedString& key);       // FindIndex
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* self);                                // CheckLargeSize
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* self, NiExtraData* item);             // BSTArray::Add
NiExtraData* BSXFlags_ctor_int(void* memory, int flags);                           // BSXFlags::BSXFlags

NiExtraData* NiExtraDataContainer::GetOrCreate(const BSFixedString& arKey)
{
    BSAutoWriteLock guard(&Lock);
    NiExtraData* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        result = data[(uint32_t)index];
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        result = memory ? BSXFlags_ctor_int(memory, 2) : 0;
        if (result)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d

// @f4 0x140421e40  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_be24b7a4 {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Entry;
void* BSXFlags_ctor(void* memory);

struct NiExtraDataContainer
{
    Entry** ExtraA_pBuffer;  // 00
    uint64_t capacity;          // 08
    uint32_t ExtraA_iSize;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry* NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(const void* key);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* map, const void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* map, Entry* entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* map);

Entry* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(const void* arKey)
{
    BSAutoWriteLock locker(&lock);
    Entry* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0) {
        result = ExtraA_pBuffer[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_be24b7a4

// @f4 0x1404244d0  shared/misc/BGSInventoryList.h:155
namespace ns_BGSInventoryList_UnequipAll_CompletelyRemoveWornFunctor {

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CompletelyRemoveWornFunctor;

class TESBoundObject;
class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void UnequipAll(CompletelyRemoveWornFunctor& arFunc);

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1404244d0 (BGSInventoryList::UnequipAll<CompletelyRemoveWornFunctor>; a member template, so placeholder name)
void BGSInventoryList::UnequipAll(CompletelyRemoveWornFunctor& arFunc)
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunc);
}
}   // namespace ns_BGSInventoryList_UnequipAll_CompletelyRemoveWornFunctor

// @f4 0x140425690  bsanimation/BSAnimationGraphEvent.h:35
namespace ns_BSAnimationGraphEvent_ctor_TESObjectREFR {
extern void BSFixedString_ctor(void *string);
class BSFixedString {
public:
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString(const BSFixedString &source);
  ~BSFixedString();
  const char *data;
};
// src: reasoned — constructs a named context with an empty auxiliary string.
struct NamedContextRecord {
  void *context;
  BSFixedString name;
  BSFixedString auxiliary;
  NamedContextRecord(const BSFixedString &source, void *initialContext);
};
NamedContextRecord::NamedContextRecord(const BSFixedString &arTagC,
                                       void *auiHolderIDC)
    : context(auiHolderIDC), name(arTagC), auxiliary() {}
}   // namespace ns_BSAnimationGraphEvent_ctor_TESObjectREFR

// @f4 0x1404283a0  shared/tesforms/world/TESObjectREFR.cpp:16867
namespace ns_FindOutfitFunctor_operator_call_ExtraDataList {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BaseExtraList, 24 bytes)

// src: PC_PDB_2019 (ExtraOutfitItem: the outfit's form id at 0x18)
class ExtraOutfitItem
{
public:
    char cBSExtraData[0x18];
    unsigned int iOutfitID;
};

// src: PC_PDB_2019 (ExtraDataList, 40 bytes)
class ExtraDataList
{
public:
    // Whether the list holds extra data of the type.
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }

    ExtraOutfitItem* GetOutfitItem() const;   // ExtraDataList::GetOutfitItem

    unsigned int uiRefCount;
    unsigned int uiPad04;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};


// Whether the list's outfit item names the outfit.
inline bool IsItemOfOutfit(const ExtraDataList& arList, const BGSOutfit& arOutfit)
{
    const unsigned int iOutfitID = arOutfit.iFormID;
    return arList.GetOutfitItem()->iOutfitID == iOutfitID;
}

// Looks for the extra data list of an item that belongs to the outfit.  src: PC_PDB_2019 (FindOutfitFunctor, 24 bytes)
struct FindOutfitFunctor
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arList);

    const BGSOutfit& rOutfit;
    TESBoundObject* pTargetObj;
    bool bFound;
};

// Stops at the first list whose outfit item names the outfit.
// src: PC_PDB_2019 0x1404283a0
BSContainer::ForEachResult FindOutfitFunctor::operator()(const ExtraDataList& arList)
{
    bFound = arList.HasType(0x8e) && IsItemOfOutfit(arList, rOutfit);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_FindOutfitFunctor_operator_call_ExtraDataList

// @f4 0x1429cd5b0  shared/tesforms/world/TESObjectREFR.cpp:20567
namespace ns_init_bLeveledCreaturesAreMarkers {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace ns_init_bLeveledCreaturesAreMarkers

// @f4 0x1429cd610  shared/tesforms/world/TESObjectREFR.cpp:495
namespace ns_init_bPreventHavokAddAll {
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
}   // namespace ns_init_bPreventHavokAddAll

// @f4 0x1429cd670  shared/tesforms/world/TESObjectREFR.cpp:493
namespace ns_init_bPreventHavokAddClutter {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace ns_init_bPreventHavokAddClutter

// @f4 0x1429cd790  shared/tesforms/world/TESObjectREFR.cpp:499
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);

// @f4 0x1429cd800  shared/tesforms/world/TESObjectREFR.cpp:500
namespace ns_init_fDogmeatAttachWEAPRotY {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace ns_init_fDogmeatAttachWEAPRotY

// @f4 0x1429cd870  shared/tesforms/world/TESObjectREFR.cpp:501
namespace ns_init_fDogmeatAttachWEAPRotZ {
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
}   // namespace ns_init_fDogmeatAttachWEAPRotZ

// @f4 0x1429cd920  shared/tesforms/world/TESObjectREFR.cpp:430
namespace ns_init_fPrimitiveAlphaAcousticSpace {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace ns_init_fPrimitiveAlphaAcousticSpace

// @f4 0x1429cd990  shared/tesforms/world/TESObjectREFR.cpp:428
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);

// @f4 0x1429cda00  shared/tesforms/world/TESObjectREFR.cpp:435
namespace ns_init_fPrimitiveAlphaCollision {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace ns_init_fPrimitiveAlphaCollision

// @f4 0x1429cda70  shared/tesforms/world/TESObjectREFR.cpp:436
namespace ns_init_fPrimitiveAlphaCurrent {
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
}   // namespace ns_init_fPrimitiveAlphaCurrent

// @f4 0x1429cdae0  shared/tesforms/world/TESObjectREFR.cpp:439
namespace ns_init_fPrimitiveAlphaDecalVolume {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace ns_init_fPrimitiveAlphaDecalVolume

// @f4 0x1429cdb50  shared/tesforms/world/TESObjectREFR.cpp:438
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);

// @f4 0x1429cdbc0  shared/tesforms/world/TESObjectREFR.cpp:437
namespace ns_init_fPrimitiveAlphaLight {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace ns_init_fPrimitiveAlphaLight

// @f4 0x1429cdc30  shared/tesforms/world/TESObjectREFR.cpp:429
namespace ns_init_fPrimitiveAlphaMultibound {
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
}   // namespace ns_init_fPrimitiveAlphaMultibound

// @f4 0x1429cdca0  shared/tesforms/world/TESObjectREFR.cpp:440
namespace ns_init_fPrimitiveAlphaMultiplier {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace ns_init_fPrimitiveAlphaMultiplier

// @f4 0x1429cdd10  shared/tesforms/world/TESObjectREFR.cpp:432
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);

// @f4 0x1429cdd80  shared/tesforms/world/TESObjectREFR.cpp:433
namespace ns_init_fPrimitiveAlphaPortal {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace ns_init_fPrimitiveAlphaPortal

// @f4 0x1429cddf0  shared/tesforms/world/TESObjectREFR.cpp:434
namespace ns_init_fPrimitiveAlphaRoom {
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
}   // namespace ns_init_fPrimitiveAlphaRoom

// @f4 0x142b69c20
namespace ns_atexit_bLeveledCreaturesAreMarkers {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace ns_atexit_bLeveledCreaturesAreMarkers

// @f4 0x142b69c60
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);

// @f4 0x142b69ca0
namespace ns_atexit_bPreventHavokAddClutter {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace ns_atexit_bPreventHavokAddClutter

// @f4 0x142b69e20
namespace ns_atexit_fDogmeatAttachWEAPRotX {
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
}   // namespace ns_atexit_fDogmeatAttachWEAPRotX

// @f4 0x142b69e60
namespace ns_atexit_fDogmeatAttachWEAPRotY {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace ns_atexit_fDogmeatAttachWEAPRotY

// @f4 0x142b69ea0
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);

// @f4 0x142b69ee0
namespace ns_atexit_fPrimitiveAlphaAcousticSpace {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace ns_atexit_fPrimitiveAlphaAcousticSpace

// @f4 0x142b69f20
namespace ns_atexit_fPrimitiveAlphaActivator {
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
}   // namespace ns_atexit_fPrimitiveAlphaActivator

// @f4 0x142b69f60
namespace ns_atexit_fPrimitiveAlphaCollision {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace ns_atexit_fPrimitiveAlphaCollision

// @f4 0x142b69fa0
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);

// @f4 0x142b69fe0
namespace ns_atexit_fPrimitiveAlphaDecalVolume {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace ns_atexit_fPrimitiveAlphaDecalVolume

// @f4 0x142b6a020
namespace ns_atexit_fPrimitiveAlphaLODClipVolume {
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
}   // namespace ns_atexit_fPrimitiveAlphaLODClipVolume

// @f4 0x142b6a060
namespace ns_atexit_fPrimitiveAlphaLight {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace ns_atexit_fPrimitiveAlphaLight

// @f4 0x142b6a0a0
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);

// @f4 0x142b6a0e0
namespace ns_atexit_fPrimitiveAlphaMultiplier {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace ns_atexit_fPrimitiveAlphaMultiplier

// @f4 0x142b6a120
namespace ns_atexit_fPrimitiveAlphaOcclusion {
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
}   // namespace ns_atexit_fPrimitiveAlphaOcclusion

// @f4 0x142b6a160
namespace ns_atexit_fPrimitiveAlphaPortal {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace ns_atexit_fPrimitiveAlphaPortal

// @f4 0x142b6a1a0
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);

// @f4 0x142b6a1e0
// src: PC_PDB_2019 0x1429cde60: fPrimitiveAlphaSoundEmitter. One definition, two functions: its dynamic initializer 0x1429cde60 and its atexit
// destructor 0x142b6a1e0.
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
