// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include <cstdint>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include "enums/ITEM_REMOVE_REASON.h"

// @f4 0x1403eb590  shared/tesforms/world/TESObjectREFR.cpp:567
namespace ns_TESObjectREFR_ctor {
extern long NiRefObject_ms_uiObjects;
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class TESFileArray;
class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void ExtraDataList_dtor(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  ExtraDataList() throw();
  long refCount;
  char listData[0x28 - 4];
  static void* operator new(unsigned __int64 aSize) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
  ~ExtraDataList() throw() { ExtraDataList_dtor(this); }
  static void operator delete(void* memory) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(T* apObject) throw() : ptr(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR();
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb590
TESObjectREFR::TESObjectREFR()
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(new ExtraDataList), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESObjectREFR::InitializeData();
  data.pObjectReference = 0;
}
}   // namespace ns_TESObjectREFR_ctor

// @f4 0x1403eb770  shared/tesforms/world/TESObjectREFR.cpp:594
namespace ns_TESObjectREFR_ctor_BSTSmartPointer {
extern long NiRefObject_ms_uiObjects;
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class TESFileArray;
class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  TESFileArray* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void ExtraDataList_dtor(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  long refCount;
  ~ExtraDataList() throw() { ExtraDataList_dtor(this); }
  static void operator delete(void* memory) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb770
TESObjectREFR::TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra)
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(aspExtra), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESObjectREFR::InitializeData();
  data.pObjectReference = 0;
}
}   // namespace ns_TESObjectREFR_ctor_BSTSmartPointer

// @f4 0x1403fe6d0  shared/tesforms/world/TESObjectREFR.cpp:17912
namespace ns_TESObjectREFR_RemoveAllItems {
enum ITEM_REMOVE_REASON : int {};
struct TESObjectREFR;
struct Item;
struct TESBoundObject;
struct Removal;

struct ObjectMethods {
    void* prior[29];
    bool (*canRemove)(TESBoundObject*, void*);
};
struct TESBoundObject {
    ObjectMethods* methods;
    char formHeader[18];
    unsigned char cFormType;
};
struct Item {
    TESBoundObject* object;
    void* stacks;
};
void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock*);
struct ScopedWrite {
    BSReadWriteLock* held;
    void Enter(BSReadWriteLock& lock) { held = &lock; BSReadWriteLock_LockForWrite(held); }
    void Leave() { if (held) BSReadWriteLock_UnlockWrite(held); }
};
struct BGSInventoryList {
    char eventSource[0x58];
    Item* DataA_pBuffer;
    uint64_t capacity;
    uint32_t DataA_iSize;
    char metadata[12];
    BSReadWriteLock RWLock;
};
struct RefMethods {
    void* formMethods[109];
    void (*remove)(TESObjectREFR*, uint32_t*, Removal*);
    void* inventoryMethods[57];
    void (*populate)(TESObjectREFR*, void*);
};
struct TESObjectREFR {
    void RemoveAllItems(TESObjectREFR* destination, ITEM_REMOVE_REASON reason);
    RefMethods* methods;
    char formAndTransform[0xd8];
    TESBoundObject* base;
    char loadedState[16];
    BGSInventoryList* inventory;
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
void* TESForm_GetFormComponent_2(TESBoundObject*, uint32_t);
void* BGSInventoryItem_GetInstanceData(Item*, uint32_t);
bool BGSInventoryItem_IsQuestObject(Item*, uint32_t);
void BGSInventoryList_Clear(BGSInventoryList*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct StackSelection {
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* external; uint32_t internal[4]; };
    BSTArrayBase array;
};
void BSTSmallArrayHeapAllocatorCore_Deallocate(StackSelection*);
struct Removal {
    StackSelection selection;
    TESBoundObject* item;
    int count;
    int reason;
    TESObjectREFR* destination;
    void* position;
    void* rotation;
    Removal(TESBoundObject* object, int why, TESObjectREFR* other) {
        selection.capacity = 0;
        selection.local = 1;
        BSTArrayBase_ctor(&selection.array);
        item = object;
        count = 0x7fffffff;
        reason = why;
        destination = other;
        position = 0;
        rotation = 0;
    }
};

// src: PC_PDB_2019 0x1403fe6d0
void TESObjectREFR::RemoveAllItems(TESObjectREFR* apOtherContainer, ITEM_REMOVE_REASON aeReason)
{
    TESObjectREFR* source = this;
    if (source == apOtherContainer) return;
    if (!source->inventory && source->base) {
        void* container = TESForm_GetFormComponent_2(source->base, 'TNCC');
        if (container) source->methods->populate(source, container);
    }
    BGSInventoryList* inventory = source->inventory;
    if (!inventory) return;
    if (!apOtherContainer && aeReason != IRR_DROPPING) {
        BGSInventoryList_Clear(inventory);
        return;
    }
    ScopedWrite guard;
    guard.Enter(inventory->RWLock);
    uint32_t index = 0;
    for (;;) {
        Item* entry = index < source->inventory->DataA_iSize ? source->inventory->DataA_pBuffer + index : 0;
        if (!entry) break;
        TESBoundObject* form = entry->object;
        if (!form->methods->canRemove(form, BGSInventoryItem_GetInstanceData(entry, 0)) ||
            (source == TESObjectREFR_pPlayerRefr && (BGSInventoryItem_IsQuestObject(entry, 0) || entry->object->cFormType == 47))) {
            ++index;
            continue;
        }
        Removal rem(entry->object, aeReason, apOtherContainer);
        uint32_t removed;
        source->methods->remove(source, &removed, &rem);
        if (rem.selection.local || rem.selection.external) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&rem.selection);
            rem.selection.array.size = 0;
        }
        BSTArrayBase_dtor(&rem.selection.array);
    }
    guard.Leave();
}
}   // namespace ns_TESObjectREFR_RemoveAllItems

// @f4 0x140401b90  shared/tesforms/world/TESObjectREFR.cpp:12188
namespace ns_TESObjectREFR_AddObjecttoContainer {
class TESBoundObject;
class ExtraDataList { public: long references; };
struct ExtraPointer {
    ExtraDataList* ptr;
    ExtraPointer(const ExtraPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->references);
    }
    void Release();
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void Release() { if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff)) DeleteThis(); }
};
class TESObjectREFR {
public:
    char formData[0x14];
    unsigned formID;
    void* formState;
    NiRefObject handle;
    void IncRefCount() { _InterlockedIncrement(&handle.m_uiRefCount); }
    void DecRefCount() { handle.Release(); }
    char referenceData[0xd0];
    ExtraDataList* extraList;
    void AddObjecttoContainer(TESBoundObject* object, ExtraPointer& extra, int count, TESObjectREFR* previous, int reason);
};
class Actor : public TESObjectREFR {};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    NiRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handle.m_uiRefCount) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};


struct Handle { unsigned bits; };
struct ScrapAllocator {
    void* heap;
    Handle* data;
    unsigned capacity;
};
struct ScrapArray : ScrapAllocator {
    BSTArrayBase base;
};
extern TESForm* ExtraDataList_GetOwner(ExtraDataList*);
extern TESForm* TESObjectREFR_GetOwner(TESObjectREFR*);
extern bool ExtraDataList_RemoveOwnership(ExtraDataList*);
typedef BSPointerHandle<TESObjectREFR> RefHandle;
extern RefHandle* ExtraDataList_GetOriginalReferenceHandle(ExtraDataList*, RefHandle*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSScrapArrayAllocator_Deallocate(ScrapArray*);
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void ProcessLists_GetActorTargetinganObject(void*, unsigned, TESObjectREFR*, ScrapArray*);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle*, Actor**);
extern Handle* Actor_GetCurrentPackageTarget(Actor*, Handle*);
extern void Actor_SetCurrentTarget(Actor*, TESObjectREFR*);
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Handle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle*, TESObjectREFR*);
extern void ExtraDataList_SetContainerReferenceHandle(ExtraDataList*, Handle*);
extern void TESObjectREFR_AddBoundObjectItem(TESObjectREFR*, TESBoundObject*, ExtraPointer&, int, TESObjectREFR*);
extern void ExtraDataList_dtor(ExtraDataList*);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void MemoryManager_Deallocate(char*, void*, bool);

inline void ExtraPointer::Release() {
    ExtraDataList* released = ptr;
    if (released && !_InterlockedDecrement(&released->references)) {
        ExtraDataList_dtor(released);
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, false);
    }
}

// src: PC_PDB_2019
void TESObjectREFR::AddObjecttoContainer(TESBoundObject* apObj, ExtraPointer& extra, int aicount, TESObjectREFR* apOldContainer, int reason) {
    if (extra.ptr) {
        if (ExtraDataList_GetOwner(extra.ptr) && ExtraDataList_GetOwner(extra.ptr) == TESObjectREFR_GetOwner(this))
            ExtraDataList_RemoveOwnership(extra.ptr);
        RefHandle originalHandle;
        const RefHandle* handleValue = ExtraDataList_GetOriginalReferenceHandle(extra.ptr, &originalHandle);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*handleValue, spref);
        if (spref) {
            unsigned id = spref->formID;
            ScrapArray targetingObjectA;
            targetingObjectA.heap = 0;
            targetingObjectA.data = 0;
            targetingObjectA.capacity = 0;
            BSTArrayBase_ctor(&targetingObjectA.base);
            ProcessLists_GetActorTargetinganObject(BSTSingletonSDMBase_pinstanceS_ProcessLists, id, this, &targetingObjectA);
            const unsigned size = targetingObjectA.base.size;
            for (unsigned i = 0; i < size; ++i) {
                Actor* spactor = 0;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&targetingObjectA.data[i], &spactor);
                Actor* resolved = spactor;
                Handle target;
                Actor_SetCurrentTarget(resolved, resolved && Actor_GetCurrentPackageTarget(resolved, &target)->bits ? this : 0);
                if (resolved) resolved->handle.Release();
            }
            Handle container;
            if (this && !(handle.m_uiRefCount & 0x3ff)) container.bits = BSUntypedPointerHandle_21_5_hNull;
            else BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&container, this);
            TESObjectREFR* reference = spref;
            ExtraDataList_SetContainerReferenceHandle(reference->extraList, &container);
            if (targetingObjectA.data) {
                BSScrapArrayAllocator_Deallocate(&targetingObjectA);
                targetingObjectA.base.size = 0;
            }
            BSTArrayBase_dtor(&targetingObjectA.base);
            reference->handle.Release();
        }
    }
    ExtraPointer copy(extra);
    TESObjectREFR_AddBoundObjectItem(this, apObj, copy, aicount, apOldContainer);
    extra.Release();
}
}   // namespace ns_TESObjectREFR_AddObjecttoContainer
