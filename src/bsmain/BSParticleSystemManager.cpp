// Functions of bsmain/BSParticleSystemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/ReadWriteLock.h"
#include "fields/BSParticleSystemManager.h"
#include "fields/NiParticleSystem.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/BSValueNode.h"
#include "types/BSParticleSystemManager.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x141cd5910  bsmain/BSModelDB.h:365
struct PointerPair {
    PointerPair(void* a_first, void* a_second);
    void* first;
    void* second;
};

// src: reasoned name (two-pointer pair constructor)
PointerPair::PointerPair(void* a_first, void* a_second) : first(a_first), second(a_second)
{
}

// @f4 0x141cd5930  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

extern "C" bool BSParticleSystemManager_lambda_615dbdd5_operator_call(void** self, void** node)
{
    void* a = *self;
    void* fn = &BSTSmartPointerPrivate_IfHelperDummy;
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}

// @f4 0x141cd5ac0  bsmain/BSParticleSystemManager.cpp:44
namespace ns_BSParticleSystemManager_dtor {
struct BSParticleSystemManager;
struct Object2;

struct BSParticleSystemManager
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char BSParticleSystemManager_vftable[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void NiNode_dtor(BSParticleSystemManager*);
void* ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator(void*, unsigned char);

void BSParticleSystemManager_dtor(BSParticleSystemManager* apArg1)
{
    apArg1->m0 = BSParticleSystemManager_vftable;
    ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator(&apArg1->m140, 1);
    Object2* sub = (Object2*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    NiNode_dtor(apArg1);
}
}   // namespace ns_BSParticleSystemManager_dtor

// @f4 0x141cd5b30  bsmain/BSParticleSystemManager.cpp:317
namespace ns_BSParticleSystemManager_AttachChild {
struct Object;
struct BSParticleSystemManager;

struct Object
{
    virtual void vf0();
    virtual void* DeleteThis();
    virtual void* GetRTTI();
    int m_uiRefCount;
    uint8_t padc[0x164];
    int m170;
};

struct Array
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0x4];
    unsigned short m16;
    void SetSize(unsigned int);
    void SetAt(unsigned int, void* const&);
    void SetAtAndGrow(unsigned int idx, void* const& val)
    {
        if (idx >= m10)
        {
            SetSize(m16 + idx);
        }
        SetAt(idx, val);
    }
};

struct BSParticleSystemManager
{
    uint8_t pad0[0x120];
    Array m_kChildren;
};

extern unsigned char ParticleSystemManagerLock[];
extern unsigned char BSMasterParticleSystem_ms_RTTI[];
void NiTArray_SetSize_NiAVObject_NiTNewInterface(void*, unsigned int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(void*, unsigned int, void*);
void NiAVObject_AttachParent(void*, void*);

static inline void SetAtAndGrow2(Array* arr, unsigned int idx, void* const& val)
{
    if (idx >= arr->m10)
    {
        NiTArray_SetSize_NiAVObject_NiTNewInterface(arr, arr->m16 + idx);
    }
    NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(arr, idx, (void*)&val);
}

void BSParticleSystemManager_AttachChild(BSParticleSystemManager* apArg1, Object* apArg2)
{
    BSReadWriteLock_LockForWrite(ParticleSystemManagerLock);
    if (apArg2 != 0)
    {
        if (apArg2->GetRTTI() == BSMasterParticleSystem_ms_RTTI)
        {
            unsigned int idx = apArg2->m170;
            if (idx != (unsigned int)-1)
            {
                NiAVObject_AttachParent(apArg2, apArg1);
                void* tmp = apArg2;
                _InterlockedIncrement((long*)&apArg2->m_uiRefCount);
                SetAtAndGrow2(&apArg1->m_kChildren, idx, tmp);
                if (_InterlockedDecrement((long*)&apArg2->m_uiRefCount) == 0)
                {
                    apArg2->DeleteThis();
                }
            }
        }
    }
    BSReadWriteLock_UnlockWrite(ParticleSystemManagerLock);
}
}   // namespace ns_BSParticleSystemManager_AttachChild

// @f4 0x141cd5c00  bsmain/BSParticleSystemManager.cpp:353
namespace ns_BSParticleSystemManager_DetachChild {
typedef uint64_t (*MemberCallback_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSParticleSystemManager_DetachChild(uint64_t self, uint64_t pkChild)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback_15*>(value41 + 0x1e0))(self, pkChild, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_BSParticleSystemManager_DetachChild

// @f4 0x141cd5c40  bsmain/BSParticleSystemManager.cpp:369
namespace ns_BSParticleSystemManager_DetachChild_NiPointer {
class NiAVObject;
class NiNode;
class BSParticleSystemManager;

extern BSReadWriteLock ParticleSystemManagerLock;

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* object;
};

class NiAVObject : public NiRefObject
{
public:
    uint8_t pad08[0x118];
};

class NiNode : public NiAVObject
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);
};

class BSParticleSystemManager : public NiNode
{
public:
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
};

// src: PC_PDB_2019 0x141cd5c40
void BSParticleSystemManager::DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject)
{
    BSReadWriteLock_LockForWrite(&ParticleSystemManagerLock);

    NiPointer<NiAVObject> spChild;
    spChild.object = 0;
    NiNode::DetachChild(pkChild, spChild);

    NiAVObject* oldObject = aspAVObject.object;
    NiAVObject* newObject = spChild.object;
    if (oldObject != newObject)
    {
        NiAVObject* retained = newObject;
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        aspAVObject.object = retained;
        if (oldObject)
        {
            long count0 = _InterlockedDecrement(&oldObject->refCount);
            if (count0 == 0)
                oldObject->DeleteThis();
        }
    }

    NiAVObject* local = spChild.object;
    if (local)
    {
        if (_InterlockedDecrement(&local->refCount) == 0)
            local->DeleteThis();
    }

    BSReadWriteLock_UnlockWrite(&ParticleSystemManagerLock);
}
}   // namespace ns_BSParticleSystemManager_DetachChild_NiPointer

// @f4 0x141cd5cf0  bsmain/BSParticleSystemManager.cpp:387
namespace ns_BSParticleSystemManager_DetachChildAt {
typedef uint64_t (*MemberCallback_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSParticleSystemManager_DetachChildAt(uint64_t self, uint64_t i)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback_15*>(value41 + 0x1f0))(self, i, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_BSParticleSystemManager_DetachChildAt

// @f4 0x141cd5d30  bsmain/BSParticleSystemManager.cpp:401
namespace ns_BSParticleSystemManager_DetachChildAt_NiPointer {



struct NodeHolder {
    NiAVObject* m_pObject;
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};


extern BSReadWriteLock ParticleSystemManagerLock;     // ParticleSystemManagerLock

struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BSParticleSystemManager {
public:
    virtual ~BSParticleSystemManager();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void DetachChild(NiAVObject* apChild, NodeHolder& aspChild);
    virtual void Unk61();
    virtual void DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&);

    uint8_t unk08[0x118];
    const void* const* childrenVtable;      // 0x120
    NiAVObject** m_pBase;                   // 0x128
    uint16_t m_usMaxSize;                   // 0x130
    uint16_t m_usSize;                      // 0x132

};

// src: PC_PDB_2019 0x141cd5d30
void BSParticleSystemManager::DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&)
{
    NiAVObject* child;
    {
        BSAutoReadLock lock(&ParticleSystemManagerLock);
        child = 0;
        if (auiIndex < m_usMaxSize)
            child = m_pBase[auiIndex];
    }
    if (child) {
        NodeHolder spChild;
        spChild.m_pObject = 0;
        DetachChild(child, spChild);
        NiAVObject* object = spChild.m_pObject;
        if (object)
            object->DecRefCount();
    }
}
}   // namespace ns_BSParticleSystemManager_DetachChildAt_NiPointer

// @f4 0x141cd5dd0  bsmain/BSParticleSystemManager.cpp:422
namespace ns_BSParticleSystemManager_SetAt {
typedef uint64_t (*MemberCallback_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSParticleSystemManager_SetAt(uint64_t self, uint64_t i, uint64_t pkChild)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback_15*>(value41 + 0x200))(self, i, pkChild, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_BSParticleSystemManager_SetAt

// @f4 0x141cd5e10  bsmain/BSParticleSystemManager.cpp:439
class Counted {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

// src: reasoned; clears the pointer the fourth argument holds and drops its reference. Name unknown.
void BSParticleSystemManager_SetAt_NiPointer(void* unused0, void* unused1, void* unused2, Counted** pointer)
{
    Counted* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->Release();
        }
    }
}

// @f4 0x141cd5e40  bsmain/BSParticleSystemManager.cpp:64
namespace ns_BSParticleSystemManager_AddEmitter {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
struct BSAutoReadLock {
  BSReadWriteLock *lock;
  explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForRead(); }
  ~BSAutoReadLock() throw() { lock->UnlockRead(); }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() throw() {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
struct BSAutoSpinLock {
  BSNonReentrantSpinLock *lock;
  explicit BSAutoSpinLock(BSNonReentrantSpinLock &arLock) throw() : lock(&arLock) { lock->Lock(); }
  ~BSAutoSpinLock() throw() {
    if (lock)
      lock->Unlock();
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

extern BSReadWriteLock ParticleSystemManagerLock;
extern BSNonReentrantSpinLock AddQueueLock;

class NiAVObject {
public:
  virtual ~NiAVObject();
  long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
};

template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  NiAVObject *GetAt(unsigned i) const throw() {
    NiAVObject *pObject = 0;
    if (i < m_usMaxSize)
      pObject = m_pBase[i].ptr;
    return pObject;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(this->data)[i]; }
  template <class U> __forceinline void Add(const U &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

class BSMasterParticleSystem {
public:
  void AddEmitterObj(NiAVObject *apEmitterObj) throw();
};

class NiNode {
public:
  virtual ~NiNode();
  char avData[0x120 - 8];
  NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
  char nodeData[0x140 - 0x138];
};

class BSParticleSystemManager : public NiNode {
public:
  struct QueuedMPS {
    BSTArray<NiPointer<NiAVObject> > EmitterA;
    char pad[0x2c - 0x18];
    unsigned uiIndex;
  };
  BSTArray<QueuedMPS *> AddQueue;
  char pad[352 - 0x158];

  void AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter);
};

// src: PC_PDB_2019 0x141cd5e40
void BSParticleSystemManager::AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter) {
  BSAutoWriteLock writeLock(ParticleSystemManagerLock);
  BSAutoSpinLock spinLock(AddQueueLock);
  MemoryContextScope context(0x5c);
  BSMasterParticleSystem *pMPS;
  {
    BSAutoReadLock readLock(ParticleSystemManagerLock);
    pMPS = reinterpret_cast<BSMasterParticleSystem *>(m_kChildren.GetAt(auiMasterParticleSystemIndex));
  }
  if (pMPS) {
    pMPS->AddEmitterObj(apEmitter);
  } else {
    for (unsigned i = 0; i < AddQueue.size; ++i) {
      if (AddQueue[i]->uiIndex == auiMasterParticleSystemIndex) {
        AddQueue[i]->EmitterA.Add(apEmitter);
        break;
      }
    }
  }
}
}   // namespace ns_BSParticleSystemManager_AddEmitter

// @f4 0x141cd5ff0  bsmain/BSParticleSystemManager.cpp:273
void BSMasterParticleSystem_ClearAllParticles(void* entry);

struct EntryTable
{
    void** unk000;
    uint8_t unk008[0x120];
    void** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

void BSParticleSystemManager_ClearAllParticles(EntryTable* table)
{
    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        void* entry = table->entries[i];
        if (entry != 0)
            BSMasterParticleSystem_ClearAllParticles(entry);
    }
}

// @f4 0x141cd60a0  bsmain/BSParticleSystemManager.cpp:100
namespace ns_BSParticleSystemManager_UpdateChild {
class Item
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void Handle(void* arg, uint32_t flag);     // 0x180

    uint32_t state;                     // 0x08
    char pad0c[0x17e - 0xc];
    uint8_t active;                     // 0x17e
};

struct Array
{
    void* pad00;
    Item** data;              // 0x08
};

int BSMasterParticleSystem_GetChildParticleCount(Item* item);
void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(Array* array, uint32_t index, Item** value);

class BSParticleSystemManager
{
public:
    void BSParticleSystemManager_UpdateChild(void* arg, uint32_t index);

    char pad00[0x120];
    Array items;              // 0x120
};

void BSParticleSystemManager::BSParticleSystemManager_UpdateChild(void* updateData, uint32_t auiIndex)
{
    Item** slot = &items.data[auiIndex];
    Item* item = *slot;
    if (item)
    {
        if (item->active && item->state <= 2 && BSMasterParticleSystem_GetChildParticleCount(item) == 0)
        {
            Item* empty = 0;
            NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(&items, auiIndex, &empty);
        }
        else
        {
            (*slot)->Handle(updateData, 0);
        }
    }
}
}   // namespace ns_BSParticleSystemManager_UpdateChild

// @f4 0x141cd6140  bsmain/BSParticleSystemManager.cpp:236
namespace ns_BSParticleSystemManager_UpdateAll {
struct Element
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(void* context, int flags);

    uint32_t type;
    uint8_t unk0c[0x172];
    uint8_t flag;
};

struct BSParticleSystemManager
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void UpdateUpwardPass(void* context);

    uint8_t reserved08[0x118];
    uint64_t subObject;
    Element** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
    void UpdateAll(void* context);
};

extern uint8_t ParticleSystemManagerLock;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
int BSMasterParticleSystem_GetChildParticleCount(Element* element);
void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(void* target, uint32_t index, uint64_t* value);

void BSParticleSystemManager::UpdateAll(void* updateData)
{
    BSReadWriteLock_LockForRead(&ParticleSystemManagerLock);

    uint16_t count = m_kChildren_m_usSize;
    for (uint32_t index = 0; index < count; ++index)
    {
        Element* element = m_kChildren_m_pBase[index];
        if (element == 0)
            continue;

        if (element->flag != 0 && element->type <= 2 && BSMasterParticleSystem_GetChildParticleCount(element) == 0)
        {
            uint64_t value = 0;
            NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(&subObject, index, &value);
        }
        else
        {
            element->UpdateDownwardPass(updateData, 0);
        }
    }

    UpdateUpwardPass(updateData);
    return BSReadWriteLock_UnlockRead(&ParticleSystemManagerLock);
}
}   // namespace ns_BSParticleSystemManager_UpdateAll

// @f4 0x141cd6220  bsmain/BSParticleSystemManager.cpp:186
namespace ns_BSParticleSystemManager_FlushAddQueue {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (data name "BSNonReentrantSpinLock AddQueueLock")
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    long lock;
};

extern BSNonReentrantSpinLock AddQueueLock;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        MoveItems(data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
};

extern NiRTTI BSMasterParticleSystem_ms_RTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
public:
    virtual void unk018();
    virtual void unk020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* child, bool firstAvail);

    char padAV[0x130];
};

class BSMasterParticleSystem : public NiAVObject
{
public:
    void AddEmitterObj(NiAVObject* emitter);

    char pad140[0x30];
    uint32_t uiIndex;
    char pad174[8];
    uint16_t usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

class BSValueNode
{
public:
    void ReserveAssociatedObject(NiObject* object);
};

struct ModelEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;
    void* unk10;
    void* unk18;
    NiAVObject* root;
};

namespace
{
    struct CullChildMarkersFunctor
    {
        bool cull;
    };
}

namespace BSVisit
{
    template <class F> void TraverseScenegraphAVObjects(NiAVObject* root, F& functor);
}
void BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(NiAVObject* root, CullChildMarkersFunctor& functor);

class BSParticleSystemManager : public NiAVObject
{
public:
    struct QueuedMPS
    {
        ~QueuedMPS();

        BSTArray<NiAVObject*> emitters;
        ModelEntry* model;
        BSValueNode* valueNode;
        uint16_t unk28;
        uint32_t unk2C;
        bool unk30;
    };

    void FlushAddQueue();

    BSTArray<QueuedMPS*> AddQueue;
};

// src: PC_PDB_2019 0x141cd6220
void BSParticleSystemManager::FlushAddQueue()
{
    AddQueueLock.Lock();
    for (int i = AddQueue.size - 1; i >= 0; --i)
    {
        QueuedMPS* queued = AddQueue[i];
        if (queued && queued->model)
        {
            uint32_t state = queued->model->flags & 0x70000000;
            if (state == 0x30000000 || state == 0x40000000)
            {
                NiAVObject* root = queued->model->root;
                if (root)
                    root->IncRefCount();
                if (root)
                {
                    CullChildMarkersFunctor functor;
                    functor.cull = true;
                    BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(root, functor);
                    if (root->GetRTTI() == &BSMasterParticleSystem_ms_RTTI)
                    {
                        BSMasterParticleSystem* system = static_cast<BSMasterParticleSystem*>(root);
                        system->bDestroyWhenNotInUse = !queued->unk30;
                        system->uiIndex = queued->unk2C;
                        system->usMaxParticlesPerFrame = queued->unk28;
                        AttachChild(system, true);
                        if (queued->valueNode)
                            queued->valueNode->ReserveAssociatedObject(system);
                        for (uint32_t j = 0; j < queued->emitters.size; ++j)
                            system->AddEmitterObj(queued->emitters[j]);
                    }
                }
                queued->~QueuedMPS();
                MemoryManager::Instance().Deallocate(queued, false);
                AddQueue.RemoveFast(i);
                if (root)
                    root->DecRefCount();
            }
        }
    }
    AddQueueLock.Unlock();
}
}   // namespace ns_BSParticleSystemManager_FlushAddQueue

// @f4 0x141cd6500  bsmain/BSParticleSystemManager.cpp:634
namespace ns_BSParticleSystemManager_IsValidMasterParticleSystem {
// The type descriptor.  src: reasoned name
extern "C" char BSMasterParticleSystem_ms_RTTI[];

// Runs the typed operation.  src: reasoned name
extern "C" bool BSParticleSystemManager_CheckEmitterRecurse(void* aObj, void* aObj2);

// The object's virtual table.  src: reasoned name
struct ObjVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(void* aSelf);  // 0x10
};

// The object.  src: reasoned name
struct NiAVObject
{
    ObjVtbl* m_pVtbl;  // 0x00
};

// Runs the typed operation when the object has the expected type.
// src: reasoned name
bool BSParticleSystemManager_IsValidMasterParticleSystem(NiAVObject* apObject)
{
    if (apObject != NULL)
    {
        void* type = apObject->m_pVtbl->m_pfn10(apObject);
        if (type == BSMasterParticleSystem_ms_RTTI)
            return BSParticleSystemManager_CheckEmitterRecurse(apObject, apObject);
    }
    return false;
}
}   // namespace ns_BSParticleSystemManager_IsValidMasterParticleSystem

// @f4 0x141cd66c0  bsmain/BSParticleSystemManager.cpp:293
namespace ns_BSParticleSystemManager_RemoveMasterParticleSystem_uint {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
typedef void (*Callback)(__int64, __int64, __int64);

extern unsigned char ParticleSystemManagerLock[];
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64);

void BSParticleSystemManager_RemoveMasterParticleSystem_uint(__int64 obj, unsigned int value)
{
    __int64 ptr;
    __int64 value4;
    __int64 ptr2;
    __int64 value5;
    __int64 ptr3;
    int interlockedDecrement;
    BSReadWriteLock_LockForRead((__int64)ParticleSystemManagerLock);
    unsigned int kChildren_m_usMaxSize = *(unsigned short *)&((fields::BSParticleSystemManager *)obj)->m_kChildren_m_usMaxSize;
    __int64 value3 = 0;
    if ((unsigned int)(__int64)(unsigned int)value < kChildren_m_usMaxSize) {
        value3 = *(__int64*)((char*)*(__int64 *)&((fields::BSParticleSystemManager *)obj)->m_kChildren_m_pBase + (__int64)(unsigned int)value * 8);
    }
    BSReadWriteLock_UnlockRead((__int64)ParticleSystemManagerLock);
    if (value3 != 0) {
        ptr = *(__int64*)obj;
        value4 = (__int64)&ptr2;
        value5 = value3;
        ptr2 = 0;
        ((Callback)*(__int64*)(ptr + 0x1e0))(obj, value5, value4);
        ptr3 = ptr2;
        if (ptr3 != 0) {
            interlockedDecrement = _InterlockedDecrement((long*)(ptr3 + 8));
            if (interlockedDecrement == 0) {
                ((NiRefObject*)ptr3)->DeleteThis();
            }
        }
    }
}
}   // namespace ns_BSParticleSystemManager_RemoveMasterParticleSystem_uint

// @f4 0x141cd6760  bsmain/BSParticleSystemManager.cpp:485
namespace ns_BSParticleSystemManager_GetMasterParticleSystem {

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

// The lock that guards scene-graph child lists.
extern ReadWriteLock ParticleSystemManagerLock;

struct SceneObject;

// Scene node (NiNode): its children array and its capacity.
struct BSParticleSystemManager
{
    uint8_t headerData[0x128];
    SceneObject** m_kChildren_m_pBase;  // 0x128
    uint16_t m_kChildren_m_usMaxSize;       // 0x130

    SceneObject* BSParticleSystemManager_GetMasterParticleSystem(uint32_t index);
};

// Returns the child in slot index (null when out of range), under the child-list lock.
SceneObject* BSParticleSystemManager::BSParticleSystemManager_GetMasterParticleSystem(uint32_t auiIndex)
{
    ReadLocker locker(&ParticleSystemManagerLock);
    SceneObject* child = 0;
    if (auiIndex < m_kChildren_m_usMaxSize)
        child = m_kChildren_m_pBase[auiIndex];
    return child;
}
}   // namespace ns_BSParticleSystemManager_GetMasterParticleSystem

// @f4 0x141cd67c0  bsmain/BSParticleSystemManager.cpp:457
namespace ns_BSParticleSystemManager_FindChildIndex {
class NiAVObject;
extern "C" unsigned char ParticleSystemManagerLock[];
extern "C" void BSReadWriteLock_LockForRead(void*);
extern "C" void BSReadWriteLock_UnlockRead(void*);

struct BSParticleSystemManager
{
    uint8_t pad0[0x128];
    void** m_kChildren_m_pBase;
    uint8_t pad130[0x2];
    unsigned short m_kChildren_m_usSize;
    unsigned int FindChildIndex(NiAVObject* apChild);
};

unsigned int BSParticleSystemManager::FindChildIndex(NiAVObject* apChild)
{
    unsigned int index;
    unsigned int count;
    void** child;

    BSReadWriteLock_LockForRead(ParticleSystemManagerLock);

    index = 0;
    count = m_kChildren_m_usSize;
    if (count != 0)
    {
        child = m_kChildren_m_pBase;
        do
        {
            if (*child == apChild)
            {
                goto found;
            }
            ++index;
            child = (void**)((uint8_t*)child + 8);
        } while (index < count);
    }
    index = 0xffffffff;

found:
    BSReadWriteLock_UnlockRead(ParticleSystemManagerLock);
    return index;
}
}   // namespace ns_BSParticleSystemManager_FindChildIndex

// @f4 0x141cd6830  bsmain/BSParticleSystemManager.cpp:669
namespace ns_BSParticleSystemManager_ReplaceEmitterRecurse {
class BSMasterParticleSystem;
// Reference: saved confirmed F03 FUN_00aae800 traversal; target omits logging/world checks and instead marks system and assigns modifier context.
extern const unsigned char NiParticleSystem_ms_RTTI[],BSPSysMultiTargetEmitterCtlr_ms_RTTI[];
struct Modifier {virtual void slot0();virtual void DeleteThis();virtual const void* GetRTTI();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
Modifier* next;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* context;};
struct Object {virtual void slot0();virtual void DeleteThis();virtual const void* GetRTTI();virtual void slot3();virtual Object* AsNode();
virtual void IsSwitchNode();
virtual void IsFadeNode();
virtual void IsMultiBoundNode();
virtual void IsGeometry();
virtual void IsTriStrips();
virtual void IsTriShape();
virtual void IsDynamicTriShape();
virtual void IsSegmentedTriShape();
virtual void IsSubIndexTriShape();
virtual void IsNiGeometry();
virtual void IsNiTriBasedGeom();
virtual void IsNiTriShape();
virtual void* Category();void* field8;void* field10;Modifier* modifiers;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Object** children;unsigned short capacity,count,field134,field136;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
unsigned field198;unsigned short field19c;bool marked;};
bool BSParticleSystemManager_ReplaceEmitterRecurse(Object* apObject,BSMasterParticleSystem* apMasterSystem){if(!apObject)return false;if(apObject->Category()){if(apObject->GetRTTI()==NiParticleSystem_ms_RTTI){apObject->marked=true;Modifier* modifier=apObject->modifiers;while(modifier){if(modifier->GetRTTI()==BSPSysMultiTargetEmitterCtlr_ms_RTTI){modifier->context=apMasterSystem;return true;}modifier=modifier->next;}}return false;}else{Object* node=apObject?apObject->AsNode():0;if(node){unsigned count=node->count;for(unsigned i=0;i<count;++i){Object* child=node->children[i];if(child && !BSParticleSystemManager_ReplaceEmitterRecurse(child,apMasterSystem))return false;}}}return true;}
}   // namespace ns_BSParticleSystemManager_ReplaceEmitterRecurse

// @f4 0x141cd6950  bsmain/BSParticleSystemManager.cpp:514
namespace ns_BSParticleSystemManager_CheckEmitterRecurse {
// src: modding community and the named scene graph and particle layouts.
struct NiRTTI
{
    const char* m_pcName;         // 0x00
    const NiRTTI* m_pkBaseRTTI;   // 0x08
};

template <typename T>
struct NiPointer
{
    T* m_pObject;                 // 0x00
};

class NiAVObject;
class NiCollisionObject;
class NiNode;
class NiParticles;
class NiParticleSystem;
class NiPSysModifier;
class NiExtraDataContainer;
class NiInterpolator;
class NiFloatInterpolator;
class NiBoolInterpolator;
class NiParticlesData;
class NiSkinInstance;
class BSShaderProperty;
class NiAlphaProperty;
class BSMasterParticleSystem;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 02
    virtual const NiNode* IsNodeConst() const;   // 03, the const form of the node cast
    virtual NiNode* IsNode();                // 04
    virtual void* IsSwitchNode();            // 05
    virtual void* IsFadeNode();              // 06
    virtual void* IsMultiBoundNode();        // 07
    virtual void* IsGeometry();              // 08
    virtual void* IsTriStrips();             // 09
    virtual void* IsTriShape();              // 0A
    virtual void* IsDynamicTriShape();       // 0B
    virtual void* IsSegmentedTriShape();     // 0C
    virtual void* IsSubIndexTriShape();      // 0D
    virtual void* IsNiGeometry();            // 0E
    virtual void* IsNiTriBasedGeom();        // 0F
    virtual void* IsNiTriShape();            // 10
    virtual NiParticles* IsParticlesGeom();  // 11
};

class NiTimeController;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    NiExtraDataContainer* m_pkExtraData;
};




class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                          // 0x28
    NiTransform m_kLocal;                        // 0x30
    NiTransform m_kWorld;                        // 0x70
    NiBound m_kWorldBound;                       // 0xb0
    NiTransform m_kPreviousWorld;                // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    unsigned __int64 m_uFlags;                   // 0x108
    unsigned __int64 uiUserData;                 // 0x110
    float fFadeAmount;                           // 0x118
    unsigned char eMultType;                     // 0x11c
    unsigned char cMeshLODFadingLevel;           // 0x11d
    unsigned char ucCurrentMeshLODLevel;         // 0x11e
    unsigned char ucPreviousMeshLODLevel;        // 0x11f
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                         // 0x120
    NiPointer<BSShaderProperty> spShaderProperty;
    NiPointer<NiAlphaProperty> spAlphaProperty;
    NiPointer<NiSkinInstance> spSkinInstance;
    void* pRendererData;                         // 0x148
    unsigned __int64 uiVertexDesc;               // 0x150
    unsigned char ucType;                        // 0x158
    bool Registered;                             // 0x159
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;                // 0x168
    unsigned short sFarFadeEnd;                  // 0x16a
    unsigned short sNearFadeBegin;               // 0x16c
    unsigned short sNearFadeEnd;                 // 0x16e
};

template <typename T>
class NiTPointerList
{
public:
    struct Node;
    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;                      // 0x10
};

class NiParticleSystem : public NiParticles
{
public:
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 0x170
    float fLODEmitScale;                         // 0x188
    float fLODLastEmitScale;                     // 0x18c
    float fLODSizeScale;                         // 0x190
    float fEmitScale;                            // 0x194
    float m_fLastTime;                           // 0x198
    bool m_bResetSystem;                         // 0x19c
    bool m_bDynamicBounds;                       // 0x19d
    bool m_bWorldSpace;                          // 0x19e
};

template <typename T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;                                  // 0x08
    unsigned short m_usMaxSize;                  // 0x10
    unsigned short m_usSize;                     // 0x12
    unsigned short m_usESize;                    // 0x14
    unsigned short m_usGrowBy;                   // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;                     // 0x138
    float fMeshLODFadeAmount;                    // 0x13c
};

class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;                     // 0x10
    float m_fFrequency;                          // 0x14
    float m_fPhase;                              // 0x18
    float m_fLoKeyTime;                          // 0x1c
    float m_fHiKeyTime;                          // 0x20
    float m_fStartTime;                          // 0x24
    float m_fLastTime;                           // 0x28
    float m_fWeightedLastTime;                   // 0x2c
    float m_fScaledTime;                         // 0x30
    NiObjectNET* m_pkTarget;                     // 0x38
    NiPointer<NiTimeController> m_spNext;        // 0x40
};

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
public:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;                // 0x58
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    NiPointer<NiBoolInterpolator> m_spEmitterActiveInterpolator;
    NiFloatInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;                     // 0x70
    float fFracParticle;                         // 0x74
    bool m_bLastActive;                          // 0x78
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    BSMasterParticleSystem* pMasterParticleSystem;   // 0x80
    unsigned short usMaxFullEmitters;                // 0x88
};

class NiPSysModifier : public NiObject
{
};

class BSMasterParticleSystem : public NiNode
{
};

// RTTI records the traversal compares against.
extern const NiRTTI NiParticleSystem_ms_RTTI;   // NiParticleSystem
extern const NiRTTI NiPSysVolumeEmitter_ms_RTTI;   // NiPSysVolumeEmitter
extern const NiRTTI BSPSysMultiTargetEmitterCtlr_ms_RTTI;   // BSPSysMultiTargetEmitterCtlr

class BSParticleSystemManager
{
protected:
    // src: PC_PDB_2019 0x141cd6950
    static bool CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem);
};

// src: PC_PDB_2019 0x141cd6950
bool BSParticleSystemManager::CheckEmitterRecurse(NiAVObject* apObject, BSMasterParticleSystem* apMasterSystem)
{
    // Q14: The traversal and its early exits preserve the original branch layout.
    if (apObject == nullptr)
        return false;

    if (apObject->IsParticlesGeom() != nullptr)
    {
        if (apObject->GetRTTI() != &NiParticleSystem_ms_RTTI)
            return false;

        NiParticleSystem* pParticleSystem = static_cast<NiParticleSystem*>(apObject);
        if (!pParticleSystem->m_bWorldSpace)
            return false;

        NiTimeController* pController = pParticleSystem->m_spControllers.m_pObject;
        if (!pController)
            return false;

        while (pController ? pController->GetRTTI() != &BSPSysMultiTargetEmitterCtlr_ms_RTTI : false)
        {
            NiTimeController* nextController = pController->m_spNext.m_pObject;
            if (!nextController)
                return false;
            pController = nextController;
        }
        if (!pController)
            return false;

        BSPSysMultiTargetEmitterCtlr* pEmitterCtlr = static_cast<BSPSysMultiTargetEmitterCtlr*>(pController);
        NiPSysModifier* pModifier = pEmitterCtlr->m_pkModifier;

        if (apMasterSystem != nullptr && pEmitterCtlr->pMasterParticleSystem != apMasterSystem)
            return false;
        if (pModifier == nullptr)
            return false;

        const NiRTTI* pRTTI = pModifier->GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == &NiPSysVolumeEmitter_ms_RTTI)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
    else
    {
        NiNode* pNode = apObject->IsNode();
        if (pNode != nullptr)
        {
            unsigned int uiChildren = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiChildren; ++i)
            {
                NiAVObject* pChild = pNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild != nullptr && !CheckEmitterRecurse(pChild, apMasterSystem))
                    return false;
            }
        }
        return true;
    }
}
}   // namespace ns_BSParticleSystemManager_CheckEmitterRecurse

// @f4 0x141cd6ab0  bsmain/BSParticleSystemManager.cpp:173
void* BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(void* object, const bool* flag);

// src: reasoned; BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager with the address of a copy of the flag. Name unknown.
void* CullChildMarkersOn3D_BSParticleSystemManager(void* object, bool flag)
{
    bool local = flag;
    return BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(object, &local);
}

// @f4 0x141cd6ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSParticleSystemManager_lambda_0434e04d_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSParticleSystemManager_lambda_0434e04d_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSParticleSystemManager_lambda_0434e04d_operator_call

// @f4 0x141cd6b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSParticleSystemManager_lambda_30d21a7c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSParticleSystemManager_lambda_30d21a7c_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BSParticleSystemManager_lambda_30d21a7c_operator_call

// @f4 0x141cd6bc0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSParticleSystemManager_lambda_30d21a7c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x141cd6c20  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSParticleSystemManager_QueuedMPS_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BSParticleSystemManager_QueuedMPS_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator

// @f4 0x141cd6d20  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSParticleSystemManager {
// BSTArray_ForEach_BSParticleSystemManager: destroys every item an array points to with BSParticleSystemManager_QueuedMPS_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BSParticleSystemManager_QueuedMPS_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_BSParticleSystemManager(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BSParticleSystemManager_QueuedMPS_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BSParticleSystemManager

// @f4 0x141cd6db0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager {
struct TraversalVisitor;

int CullChildMarkersFunctor_operator_call_BSParticleSystemManager(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = CullChildMarkersFunctor_operator_call_BSParticleSystemManager(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_BSParticleSystemManager

// @f4 0x141cd6e90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_ctor

// @f4 0x141cd6f10  bsmain/BSParticleSystemManager.h:108
namespace ns_BSParticleSystemManager_QueuedMPS_ctor {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);





namespace BSModelDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(RHandleType& other)
    {
        EntryType* entry = other.pEntry;
        other.pEntry = 0;
        pEntry = entry;
    }

    EntryType* pEntry;
};

}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> with an initial reserve.
struct EmitterArray {
    EmitterArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(NiAVObject*));
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class BSParticleSystemManager {
public:
    struct QueuedMPS {
        QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded);

        EmitterArray pEmitters;              // 00
        ModelHandle Handle;                  // 18
        NiPointer<BSValueNode> spValueNode;  // 20
        unsigned int uiParticleCap;          // 28
        unsigned int uiIndex;                // 2C
        bool bAlwaysLoaded;                  // 30
    };
};

// src: PC_PDB_2019 0x141cd6f10
BSParticleSystemManager::QueuedMPS::QueuedMPS(ModelHandle& aHandle, BSValueNode* apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded)
    : pEmitters(16), Handle(aHandle), spValueNode(apValueNode), uiParticleCap(auiParticleCap), uiIndex(auiIndex), bAlwaysLoaded(abAlwaysLoaded)
{
}
}   // namespace ns_BSParticleSystemManager_QueuedMPS_ctor

// @f4 0x141cd6fc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_dtor {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSParticleSystemManager_QueuedMPSPtrArray::BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_dtor

// @f4 0x141cd7150  bscore/bstarrayalg.h:114
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleSystemManager_QueuedMPS_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_operator_call_BSParticleSystemManager(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        BSParticleSystemManager_QueuedMPS_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}

// @f4 0x141cd71a0  bsmain/BSParticleSystemManager.cpp:146
namespace ns_CullChildMarkersFunctor_operator_call_BSParticleSystemManager {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct BSFixedString
{
    const char* pData;

    const char* BSFixedString_QString() const;  // c_str
};

const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* pattern);

// Scene-graph object: name at 0x10, visibility setter in slot 45.
class NiAVObject
{
public:
    virtual void Slot000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot003();
    virtual void Slot004();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetMarkerState(bool state);  // slot 45

    void* unk08;
    BSFixedString m_kName;  // 0x10
};

// Visitor that applies one state to every marker object.
struct MarkerVisitor
{
    bool state;

    uint32_t CullChildMarkersFunctor_operator_call_BSParticleSystemManager(NiAVObject* object);
};

// Applies the state when the object's name marks it as an editor, LRT, interaction or furniture marker.
uint32_t MarkerVisitor::CullChildMarkersFunctor_operator_call_BSParticleSystemManager(NiAVObject* apObject)
{
    if (apObject) {
        const char* name = apObject->m_kName.BSFixedString_QString();
        if (name && *name &&
            (BSstristr_BGSModelMaterialSwap(name, "EditorMarker") || BSstristr_BGSModelMaterialSwap(name, "LRTMarker") ||
             BSstristr_BGSModelMaterialSwap(name, "AnimInteractionMarker") || BSstristr_BGSModelMaterialSwap(name, "FurnitureMarker")))
            apObject->SetMarkerState(state);
    }
    return BSVisit::Continue;
}
}   // namespace ns_CullChildMarkersFunctor_operator_call_BSParticleSystemManager

// @f4 0x141cd7260
namespace ns_BSParticleSystemManager_scalar_deleting_dtor {
struct BSParticleSystemManager;
struct Object2;

struct BSParticleSystemManager
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSParticleSystemManager_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSParticleSystemManager*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* NiNode_dtor(BSParticleSystemManager*);
void* ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator(void*, unsigned char);

BSParticleSystemManager* BSParticleSystemManager_scalar_deleting_dtor(BSParticleSystemManager* apArg1, int apArg2)
{
    apArg1->m0 = BSParticleSystemManager_vftable;
    ClearArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator(&apArg1->m140, 1);
    Object2* sub = (Object2*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    NiNode_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSParticleSystemManager_scalar_deleting_dtor

// @f4 0x141cd7310
namespace ns_BSParticleSystemManager_QueuedMPS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleSystemManager_QueuedMPS_dtor(void*, int);

void* BSParticleSystemManager_QueuedMPS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSParticleSystemManager_QueuedMPS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSParticleSystemManager_QueuedMPS_scalar_deleting_dtor

// @f4 0x141cd7380  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Add

// @f4 0x141cd73f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSParticleSystemManager {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleSystemManager_QueuedMPSPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSParticleSystemManager

// @f4 0x141cd7430  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Clear {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSParticleSystemManager_QueuedMPSPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSParticleSystemManager_QueuedMPS_BSTArrayHeapAllocator_Clear

// @f4 0x141cd7470  gamebryo/corelibs/nimain/NiParticles.h:39
namespace ns_NiParticles_GetActiveVertexCount {
class NiParticlesData {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual unsigned short GetActiveVertexCount();
};

struct NiParticles {
    char unk000[0x160];
    NiParticlesData* m_spModelData;  // 160
    unsigned int GetActiveVertexCount() const;
};

// src: reasoned; the inner object slot 41 value, widened. Name unknown.
unsigned int NiParticles::GetActiveVertexCount() const
{
    return m_spModelData->GetActiveVertexCount();
}
}   // namespace ns_NiParticles_GetActiveVertexCount

// @f4 0x141cd74a0  bsmain/BSMasterParticleSystem.h:96
namespace ns_BSMasterParticleSystem_GetChildParticleCount {
class NiParticlesData
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual uint16_t GetCount();
};

struct Element
{
    char pad00[0x160];
    NiParticlesData* inner;     // 0x160
};

struct BSMasterParticleSystem
{
    char pad00[0x158];
    Element** elements;   // 0x158
    uint32_t ChildParticles_iAllocSize;              // 0x160
    uint32_t pad164;
    uint32_t ChildParticles_iSize;                 // 0x168

    uint32_t BSMasterParticleSystem_GetChildParticleCount();
};

uint32_t BSMasterParticleSystem::BSMasterParticleSystem_GetChildParticleCount()
{
    uint32_t total = 0;
    for (uint32_t i = 0; i < ChildParticles_iSize; ++i)
        total += elements[i]->inner->GetCount();
    return total;
}
}   // namespace ns_BSMasterParticleSystem_GetChildParticleCount

// @f4 0x141cd7520  bsmain/BSParticleSystemManager.h:44
extern const NiRTTI BSParticleSystemManager_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParticleSystemManager::GetRTTI() const
{
    return &BSParticleSystemManager_ms_RTTI;
}

// @f4 0x141cd7530  gamebryo/corelibs/niparticle/NiParticleSystem.inl:80
// movzx eax, byte ptr [rcx + 0x19e]. // src: reasoned name

unsigned char NiParticleSystem_GetWorldSpace(void* self, void* a2)
{
    return *(unsigned char *)&((fields::NiParticleSystem *)self)->m_bWorldSpace;
}

// @f4 0x141cd7540  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSParticleSystemManager {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSParticleSystemManager_QueuedMPSPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace ns_BSTArray_MoveItems_BSParticleSystemManager

// @f4 0x141cd75a0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSParticleSystemManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141cd7600  bsmain/BSParticleSystemManager.h:81
namespace ns_BSParticleSystemManager_RemoveMasterParticleSystem_BSMasterParticleSystem {
typedef uint64_t (*MemberCallback_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSParticleSystemManager_RemoveMasterParticleSystem_BSMasterParticleSystem(uint64_t self, uint64_t apMasterParticleSystem)
{
    uint64_t spAVObject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spAVObject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback_15*>(value41 + 0x1e0))(self, apMasterParticleSystem, reinterpret_cast<uintptr_t>(&spAVObject));
    const uint64_t value271 = spAVObject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_BSParticleSystemManager_RemoveMasterParticleSystem_BSMasterParticleSystem

// @f4 0x142af4d20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager);
}

// @f4 0x142af4d30  bsmain/BSParticleSystemManager.cpp:17
namespace ns_init_BSParticleSystemManager_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParticleSystemManager_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParticleSystemManager type by name.  src: STRING "BSParticleSystemManager"
void init_BSParticleSystemManager_ms_RTTI()
{
    NiRTTI_ctor(&BSParticleSystemManager_ms_RTTI, "BSParticleSystemManager", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSParticleSystemManager_ms_RTTI

// @f4 0x142af4d50  bsmain/BSParticleSystemManager.cpp:19
void atexit_BSParticleSystemManager_spInstance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSParticleSystemManager_spInstance()
{
    atexit_atonexit(atexit_BSParticleSystemManager_spInstance);
}

// @f4 0x142af4d60  bsmain/BSParticleSystemManager.cpp:50
namespace ns_init_AddQueueLock {
void atexit_AddQueueLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AddQueueLock()
{
    atexit_atonexit(atexit_AddQueueLock);
}
}   // namespace ns_init_AddQueueLock

// @f4 0x142af4d70  bsmain/BSParticleSystemManager.cpp:23
extern char ParticleSystemManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_ParticleSystemManagerLock() { BSReadWriteLock_ctor(&ParticleSystemManagerLock); }

// @f4 0x142bfe6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleSystemManager

// @f4 0x142bfe700
namespace ns_atexit_BSParticleSystemManager_spInstance {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSParticleSystemManager_spInstance;

void atexit_BSParticleSystemManager_spInstance()
{
    NiRefObject* object = BSParticleSystemManager_spInstance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSParticleSystemManager_spInstance

// @f4 0x142bfe720
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_AddQueueLock()
{
}
