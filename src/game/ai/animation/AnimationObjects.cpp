// Functions of game/ai/animation/AnimationObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include <new>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include "shared/ManagedObject.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "TESObjectREFR.h"
#include "types/TESObjectANIO.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSInputEnableLayer.h"
#include "types/NiTimeController.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "enums/BSVisit.h"

// @f4 0x140f8c6f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationObjects_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AnimationObjects_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AnimationObjects_lambda_3917b636_operator_call

// @f4 0x140f8c740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationObjects_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationObjects_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationObjects_lambda_4b841932_operator_call

// @f4 0x140f8c790  game/ai/animation/AnimationObjects.cpp:53
namespace ns_AnimationObject_ctor_AnimationObjects {
// src: PC_PDB_2019 0x140f8c790 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();
    virtual ~SimpleAnimationGraphManagerHolder();
    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAVObject
{
    NiPointer_NiAVObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct NiPointer_QueuedAnimationObject
{
    NiPointer_QueuedAnimationObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    AnimationObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a hRef;   // 1C BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    TESObjectANIO* pTESAnimObject;   // 20
    NiPointer_NiAVObject spLoaded3D;   // 28 NiPointer<NiAVObject>
    NiPointer_QueuedAnimationObject spQueuedAnimObj;   // 30 NiPointer<QueuedAnimationObject>
    unsigned __int64 BackupCheckOnRelease;   // 38
    bool bAttachVisible;   // 40
    bool bLoadOnFinishLoadSave;   // 41
};

AnimationObject::AnimationObject()
    : SimpleAnimationGraphManagerHolder(), hRef(), pTESAnimObject(0), spLoaded3D(), spQueuedAnimObj(), BackupCheckOnRelease(0), bAttachVisible(false), bLoadOnFinishLoadSave(false)
{
}
}   // namespace ns_AnimationObject_ctor_AnimationObjects

// @f4 0x140f8c7e0  game/ai/animation/AnimationObjects.cpp:63
namespace ns_AnimationObject_ctor_AnimationObjects_2 {
extern const void* AnimationObject_vftable[];

struct AnimationGraph
{
    const void* const* vtable;  // 00
    long refCount;              // 08
};

struct AnimationGraphPointer
{
    AnimationGraph* object;

    void Attach(AnimationGraph* graph)
    {
        if (graph)
            _InterlockedIncrement(&graph->refCount);
        object = graph;
    }
    void CopyFrom(const AnimationGraphPointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

struct QueuedAnimationObject
{
    uint8_t unk00[0x30];
    long iRefCount;  // 30
};

struct AnimationSourcePointer
{
    QueuedAnimationObject* object;

    void Attach(QueuedAnimationObject* source)
    {
        if (source)
            _InterlockedIncrement(&source->iRefCount);
        object = source;
    }
    void CopyFrom(const AnimationSourcePointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

class SimpleAnimationGraphManagerLoadingTask;
struct AnimationObject
{
    const void* const* vtable;  // 00
    BSAnimationGraphManager* spAnimationGraphManager_pPtr;                // 08
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask_m_pObject;                // 10
    uint32_t refCount;          // 18
    uint32_t hRef_iBits;             // 1C
    TESObjectANIO* pTESAnimObject;                // 20
    AnimationGraphPointer graph;    // 28
    AnimationSourcePointer source;  // 30
    void* BackupCheckOnRelease;                // 38
    bool bAttachVisible;                 // 40
    bool bLoadOnFinishLoadSave;                 // 41

    AnimationObject* AnimationObject_ctor_AnimationObjects(const AnimationObject& other);
};

void SimpleAnimationGraphManagerHolder_ctor(AnimationObject* holder);

// Copies another animation object; the reference count starts again at zero.
AnimationObject* AnimationObject::AnimationObject_ctor_AnimationObjects(const AnimationObject& arRhs)
{
    SimpleAnimationGraphManagerHolder_ctor(this);
    refCount = 0;
    vtable = AnimationObject_vftable;
    hRef_iBits = arRhs.hRef_iBits;
    pTESAnimObject = arRhs.pTESAnimObject;
    graph.CopyFrom(arRhs.graph);
    source.CopyFrom(arRhs.source);
    BackupCheckOnRelease = arRhs.BackupCheckOnRelease;
    bAttachVisible = arRhs.bAttachVisible;
    bLoadOnFinishLoadSave = false;
    return this;
}
}   // namespace ns_AnimationObject_ctor_AnimationObjects_2

// @f4 0x140f8c870  game/ai/animation/AnimationObjects.cpp:74
namespace ns_AnimationObject_ctor_BSPointerHandle {
struct AnimationObject;
struct Object2;
struct Object3;
struct QueuedAnimationObject;

struct AnimationObject
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int uiRefCount; // +0x18
    int hRef; // +0x1c
    void* pTESAnimObject; // +0x20
    NiAVObject* spLoaded3D; // +0x28
    void* spQueuedAnimObj; // +0x30
    uint8_t pad38[0x8];
    unsigned short m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    QueuedAnimationObject* m0; // +0x0
};

struct QueuedAnimationObject
{
    uint8_t pad0[0x30];
    int iRefCount; // +0x30
};


extern unsigned char AnimationObject_vftable[];
void SimpleAnimationGraphManagerHolder_ctor(void*, void*, void*, void*);

void* AnimationObject_ctor_BSPointerHandle(AnimationObject* apArg1, Object2* ahRef, TESObjectANIO* apTESAnimObj, Object3* arspQueued)
{
    SimpleAnimationGraphManagerHolder_ctor(apArg1, ahRef, apTESAnimObj, arspQueued);
    apArg1->uiRefCount = 0;
    (&apArg1->m0)[0] = AnimationObject_vftable;
    (&apArg1->hRef)[0] = ahRef->m0;
    apArg1->pTESAnimObject = apTESAnimObj;
    apArg1->spLoaded3D = 0;
    apArg1->spQueuedAnimObj = arspQueued->m0;
    void* value3 = arspQueued->m0;
    if (arspQueued->m0 != 0)
    {
        void* value2 = arspQueued->m0;
        _InterlockedIncrement((long*)&arspQueued->m0->iRefCount);
        value3 = value2;
    }
    apArg1->spQueuedAnimObj = value3;
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace ns_AnimationObject_ctor_BSPointerHandle

// @f4 0x140f8ca60  game/ai/animation/AnimationObjects.cpp:123
// src: PC_PDB_2019 0x140f8ca60 (declaration types; members are read and written at byte offsets)

uint8_t* AnimationObject_operator_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement2;
    *(uint32_t*)(self + 0x1c) = *(uint32_t*)(a1 + 0x1c);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x20);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)(a1 + 0x28);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x28) = v0;
        if ((t0 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x30);
    t4 = *(uint64_t*)(a1 + 0x30);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x30));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t3 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x30));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3)))(t3, 1);
            }
        }
    }
    *(uint8_t*)(self + 0x40) = (uint8_t)*(uint8_t*)(a1 + 0x40);
    return self;
}

// @f4 0x140f8cc10  game/ai/animation/AnimationObjects.cpp:160
namespace ns_AnimationObjects_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class AnimationObjects;
// The one AnimationObjects.  src: reasoned (.data)
extern AnimationObjects* BSTSingletonSDMBase_pinstanceS_AnimationObjects;

// The objects actors hold in their animations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, &BSTSingletonSDMBase_pinstanceS_AnimationObjects> {
public:
    AnimationObjects();

    uint64_t unknown00;
    BSTArray objects;
    BSInputEnableLayer* current;
    uint32_t lowestIndex;
    uint32_t ObjectALock_uiLock;
};

// src: modding community (Buffout 4 PDB)
AnimationObjects::AnimationObjects() : current(0), lowestIndex(0x7fffffff), ObjectALock_uiLock(0)
{
}
}   // namespace ns_AnimationObjects_ctor

// @f4 0x140f8cc60  game/ai/animation/AnimationObjects.cpp:165
namespace ns_AnimationObjects_dtor {
struct AnimationObjects;

struct Member8_Object
{
	char data[0x18];
};

struct AnimationObjects
{
	char pad00[0x8];
	Member8_Object AnimObject;
	unsigned __int64 pInputEnableLayer;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationObjects;
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor_AnimationObject(void*);

void AnimationObjects_dtor(AnimationObjects* apThis)
{
	unsigned __int64 u202 = apThis->pInputEnableLayer;
	if (u202)
	{
	unsigned int decRef = BSInputEnableLayer_DecRef(u202);
	if (!(unsigned int)decRef)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u202, false);
	}
	}
	BSTArray_dtor_AnimationObject(&apThis->AnimObject);
	BSTSingletonSDMBase_pinstanceS_AnimationObjects = 0;
}
}   // namespace ns_AnimationObjects_dtor

// @f4 0x140f8d510  game/ai/animation/AnimationObjects.cpp:171
namespace ns_AnimationObjects_GetUsingAnimationObject {
// src: PC_PDB_2019 0x140f8d510

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// Yields for the first waits, then sleeps.
struct BSSafeSleep {
    BSSafeSleep() : uiSpinCount(0) {}
    void Wait()
    {
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    uint32_t uiSpinCount;
};

// A spin lock that is not reentrant.
class BSNonReentrantSpinLock {
public:
    void Lock()
    {
        BSSafeSleep kSleeper;
        if (_InterlockedCompareExchange(&lLock, 1, 0)) {
            do
                kSleeper.Wait();
            while (_InterlockedCompareExchange(&lLock, 1, 0));
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    long lLock;
};

// Holds a lock for the lifetime of the scope.
template <class T>
class BSAutoLock {
public:
    explicit BSAutoLock(T* apLock) : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }
    T* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->iHandle = arOther.iHandle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->iHandle == arOther.iHandle; }
};

class AnimationObject {
public:
    uint8_t unk00[0x1c];
    BSPointerHandle<TESObjectREFR> hUser;
};

// An array of animation objects (a BSTArray of smart pointers).
struct AnimObjectArray {
    AnimationObject** pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class AnimationObjects {
public:
    bool GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef);

    uint8_t unk00[0x08];
    AnimObjectArray AnimObject;
    BSInputEnableLayer* pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// True when some animation object is being used by the reference.
bool AnimationObjects::GetUsingAnimationObject(BSPointerHandle<TESObjectREFR> ahRef)
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(&ObjectALock);
    bool bFound = false;
    for (uint32_t i = 0; i < AnimObject.uiSize && !bFound; ++i) {
        AnimationObject* pObject = AnimObject.pData[i];
        if (pObject && pObject->hUser == ahRef)
            bFound = true;
    }
    return bFound;
}
}   // namespace ns_AnimationObjects_GetUsingAnimationObject

// @f4 0x140f8dc70  game/ai/animation/AnimationObjects.cpp:312
namespace ns_AnimationObjects_CheckEvent {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void acquire() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      spin.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

struct QueueGuard {
  BSNonReentrantSpinLock *lock;
  QueueGuard(BSNonReentrantSpinLock &mutex) : lock(&mutex) { lock->acquire(); }
  ~QueueGuard() {
    if (lock) {
      lock->release();
    }
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

class BSFixedString {
public:
  const char *data;
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};

template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
  bool operator==(const BSPointerHandle &o) const { return this->iBits == o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectANIO {
public:
  char pad[0x68];
  BSFixedString AnimEvent;
};

class AnimationObject {
public:
  virtual ~AnimationObject();
  char state[16];
  volatile long references;
  RefHandle hRef;
  TESObjectANIO *pTESAnimObject;
};

struct AnimationArray : BSTArrayHeapAllocator, BSTArrayBase {
  AnimationObject *operator[](unsigned i) const { return static_cast<AnimationObject **>(data)[i]; }
};
extern void BSTArray_RemoveFast_AnimationObject(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();

class BSInputEnableLayer;
extern unsigned int BSInputEnableLayer_DecRef(BSInputEnableLayer *self) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern RefHandle hPlayer_2;

class AnimationObjects {
public:
  void *manager;
  AnimationArray AnimObject;
  BSInputEnableLayer *pInputEnableLayer;
  unsigned iInputLayerID;
  BSNonReentrantSpinLock ObjectALock;
  void CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent);
};

// src: PC_PDB_2019 0x140f8dc70
void AnimationObjects::CheckEvent(RefHandle ahRef, const BSFixedString &arTestEvent) {
  MemoryContext context(101);
  QueueGuard guard(ObjectALock);
  bool bRemoved = false;
  bool bAllMatch = true;
  for (unsigned i = 0; i < AnimObject.size; ++i) {
    AnimationObject *o = AnimObject[i];
    if (o && o->hRef == ahRef) {
      if (o->pTESAnimObject->AnimEvent == arTestEvent) {
        bRemoved = true;
        BSTArray_RemoveFast_AnimationObject(&AnimObject, i, 1);
        --i;
      } else {
        bAllMatch = false;
      }
    }
  }
  if (ahRef == hPlayer_2 && bRemoved && bAllMatch) {
    BSInputEnableLayer *layer = pInputEnableLayer;
    if (layer) {
      pInputEnableLayer = 0;
      if (!BSInputEnableLayer_DecRef(layer)) {
        if (MemoryManager_Instance_uiinitFence != 2)
          MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), layer, false);
      }
    }
    iInputLayerID = 0x7fffffff;
  }
}
}   // namespace ns_AnimationObjects_CheckEvent

// @f4 0x140f8e0f0  game/ai/animation/AnimationObjects.cpp:560
namespace ns_AnimationObjects_LoadGame {
// Loads a list of (reference, animated object, flag) records from a save stream into the owner;
// the old list block is released first, and the version decides if a leading value is read.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* initState);

static inline void FreeHeap(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectREFR : public TESForm {
public:
    uint8_t unk08[0x20];
    uint32_t flags;
};


struct Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle {
    Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle() {}
    explicit Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t value) : id(value) {}
    Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(const Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle& other) : id(other.id) {}
    uint32_t id;
};

extern Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle BSUntypedPointerHandle_21_5_hNull;

class BGSLoadGameBuffer {
public:
    virtual void Unk00();
    virtual uint8_t GetVersion();
};

int BSInputEnableLayer_DecRef(void* block);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* out, uint32_t size, uint32_t elementSize);
void BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* buffer, Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle* out, TESObjectREFR* ref);

class Owner_AnimationObjects_LoadGame {
public:
    void Load(BGSLoadGameBuffer* buffer);

    uint8_t unk00[0x20];
    void* block;
    uint32_t value;
};

void AnimationObjects_QueueAnimationObject(Owner_AnimationObjects_LoadGame* owner, const Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle& key, TESObjectANIO* object);
void AnimationObjects_DrawAnimationObject(Owner_AnimationObjects_LoadGame* owner, const Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle& key, TESObjectANIO* object);

void Owner_AnimationObjects_LoadGame::Load(BGSLoadGameBuffer* buffer)
{
    void* old = block;
    if (old) {
        block = 0;
        if (!BSInputEnableLayer_DecRef(old))
            FreeHeap(old);
    }
    value = 0x7fffffff;
    if (buffer->GetVersion() >= 0x28)
        BGSLoadGameBuffer_LoadDataEndian(buffer, &value, 4, 4);
    uint32_t icount;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &icount, 4, 4);
    for (uint32_t i = 0; i < icount; ++i) {
        uint8_t bvisible = 0;
        Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle formID(0);
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID.id));
        Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle handle;
        uint32_t key;
        if (ref && !(ref->flags & 0x3ff))
            key = handle.id = BSUntypedPointerHandle_21_5_hNull.id;
        else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
            key = handle.id;
        }
        formID.id = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        TESForm* form = TESForm_GetFormByNumericID(formID.id);
        TESObjectANIO* object = dynamic_cast<TESObjectANIO*>(form);
        BGSLoadGameBuffer_LoadDataEndian(buffer, &bvisible, 1, 1);
        if (object) {
            AnimationObjects_QueueAnimationObject(this, Handle_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(key), object);
            if (bvisible) {
                formID.id = key;
                AnimationObjects_DrawAnimationObject(this, formID, object);
            }
        }
    }
}
}   // namespace ns_AnimationObjects_LoadGame

// @f4 0x140f8e2f0  game/ai/animation/AnimationObjects.cpp:592
namespace ns_AnimationObjects_FinishLoadGame {
extern "C" bool AnimationObjects_Loaded(void* self, void* a, uint8_t b);

struct AnimationObjects {
    uint8_t unk00[8];
    void** AnimObject_pBuffer;
    uint8_t unk10[8];
    uint32_t AnimObject_iSize;
};

extern "C" void AnimationObjects_FinishLoadGame(AnimationObjects* self)
{
    uint32_t i = 0;
    if (self->AnimObject_iSize <= i) {
        return;
    }
    do {
        void* rdx = self->AnimObject_pBuffer[i];
        bool skip = true;
        if (rdx != nullptr &&
            *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0x30) != nullptr &&
            *(static_cast<uint8_t*>(rdx) + 0x41) != 0) {
            *(static_cast<uint8_t*>(rdx) + 0x41) = 0;
            void* rcx = self->AnimObject_pBuffer[i];
            void* arg = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 0x30);
            skip = !AnimationObjects_Loaded(self, arg, 1);
        }
        if (skip) {
            ++i;
        }
    } while (i < self->AnimObject_iSize);
}
}   // namespace ns_AnimationObjects_FinishLoadGame

// @f4 0x140f8e750  game/ai/animation/AnimationObjects.cpp:678
namespace ns_AnimationObjects_Update {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern float appTimer_fDelta;

struct BSAnimationUpdateData
{
    float distance;
    const NiPoint3* filter;
    const IPostAnimationChannelUpdateFunctor* context;
    uint32_t flags;
    bool includeStatic;
    bool includeDynamic;

    BSAnimationUpdateData()
        : distance(appTimer_fDelta), filter(0), context(0), flags(0x1000000),
          includeStatic(true), includeDynamic(true)
    {}
};

struct BSAnimationGraphManager
{
    virtual ~BSAnimationGraphManager();
    volatile long references;
};

void BSAnimationGraphManager_Update(BSAnimationGraphManager* resource, const BSAnimationUpdateData* settings);

struct IAnimationGraphManagerHolder
{
    virtual ~IAnimationGraphManagerHolder();
    virtual void Reset();
    virtual void Activate();
    virtual void Deactivate();
    virtual bool GetResource(BSAnimationGraphManager** resource);
};

struct ResourceReference
{
    BSAnimationGraphManager* resource;

    ResourceReference() : resource(0) {}

    bool Get(IAnimationGraphManagerHolder* source)
    {
        if (source)
            return source->GetResource(&resource);
        return false;
    }

    void Release()
    {
        BSAnimationGraphManager* current = resource;
        if (current && !_InterlockedDecrement(&current->references))
            delete current;
    }
};

struct BSNonReentrantSpinLock
{
    volatile long state;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (attempts < 10000)
            {
                ++attempts;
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
        _InterlockedExchange(&state, 0);
    }
};

struct AnimationObjects
{
    void* dispatch;
    IAnimationGraphManagerHolder** sources;
    uint32_t capacity;
    uint32_t generation;
    uint32_t count;
    BSInputEnableLayer* owner;
    uint32_t flags;
    BSNonReentrantSpinLock lock;

    void AnimationObjects_Update();
};

void AnimationObjects::AnimationObjects_Update()
{
    BSNonReentrantSpinLock* heldLock = &lock;
    heldLock->Lock();
    uint32_t index = 0;
    BSAnimationUpdateData updateData;
    if (count > index)
    {
        do
        {
            ResourceReference spobjectAnimGraph;
            IAnimationGraphManagerHolder* source = sources[index];
            if (spobjectAnimGraph.Get(source) && spobjectAnimGraph.resource)
                BSAnimationGraphManager_Update(spobjectAnimGraph.resource, &updateData);
            spobjectAnimGraph.Release();
            ++index;
        } while (index < count);
    }
    if (heldLock)
        heldLock->Unlock();
}
}   // namespace ns_AnimationObjects_Update

// @f4 0x140f8e870  game/ai/animation/AnimationObjects.cpp:95
namespace ns_AnimationObjects_lambda_1c70347b_operator_call {
extern "C" void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);

struct Cls {
    void* unk00;
};

struct Cls_arg {
    void* unk00;
};

extern "C" void* AnimationObjects_lambda_1c70347b_operator_call(Cls* self, Cls_arg* apObj)
{
    Cls_arg* rbx = apObj;
    Cls_arg* rcx = apObj;
    void* result = reinterpret_cast<void*(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rcx)) + 0xa0))(rcx);
    if (result != nullptr) {
        void* result2 = reinterpret_cast<void*(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rbx)) + 0xa0))(rbx);
        void* p = *reinterpret_cast<void**>(self->unk00);
        ShadowSceneNode_RemoveLight_NiLight(p, result2);
    }
    return nullptr;
}
}   // namespace ns_AnimationObjects_lambda_1c70347b_operator_call

// @f4 0x140f8e8c0  game/ai/animation/AnimationObjects.cpp:428
namespace ns_AnimationObjects_lambda_29f7c148_operator_call {
// src: PC_PDB_2019 0x140f8e8c0
// <lambda>::operator() (Game/AI/Animation/AnimationObjects.cpp): a scenegraph visitor. For a node (RTTI BSValueNode_ms_RTTI)
// that has a controller of the RTTI NiVisController_ms_RTTI kind, it walks that node's subtree with a second visitor (the
// GraphVisitor of the shared symbol map). Always continues.

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // +00
    const NiRTTI* m_pkBaseRTTI;    // +08
};

extern const NiRTTI BSValueNode_ms_RTTI;   // node RTTI
extern const NiRTTI NiVisController_ms_RTTI;   // controller RTTI


// src: PC_PDB_2019 (NiObjectNET / NiAVObject, reduced)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkCurrent = GetRTTI(); pkCurrent; pkCurrent = pkCurrent->GetBaseRTTI()) {
            if (pkCurrent == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (BSVisitControl)
enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

// The inner visitor (the compiler-named lambda; the shared symbol map calls it GraphVisitor). Its closure is one
// byte, value-initialised where it is created.
class GraphVisitor
{
public:
    bool bState;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, const Visitor* apVisitor);
}

// Stand-in for the compiler-named lambda closure (it captures nothing).
struct NodeControllerVisitor
{
    BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisitControl NodeControllerVisitor::operator()(NiAVObject* apObject) const
{
    if (apObject && apObject->IsKindOf(&BSValueNode_ms_RTTI) && apObject->GetController(&NiVisController_ms_RTTI)) {
        GraphVisitor kVisitor = GraphVisitor();
        BSVisit::TraverseScenegraphAVObjects(apObject, &kVisitor);
    }
    return BSVISIT_CONTINUE;
}
}   // namespace ns_AnimationObjects_lambda_29f7c148_operator_call

// @f4 0x140f8e930  game/ai/animation/AnimationObjects.cpp:441
namespace ns_AnimationObjects_lambda_29f7c148_helper_func_cdecl {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI BSValueNode_ms_RTTI;
extern BSFixedString NiVisController_ms_RTTI;

class NiObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

void* NiObjectNET_GetController(NiObject* object, const BSFixedString& name);
struct UpdateFlags {
    bool flag;
};
void BSVisit_TraverseScenegraphAVObjects_lambda_9220d0f5(NiObject* object, UpdateFlags& flags);

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    while (rtti) {
        if (rtti == target) {
            return true;
        }
        rtti = rtti->baseRTTI;
    }
    return false;
}

// Applies the update to nodes that carry the extra data.
uint32_t AnimationObjects_lambda_29f7c148_helper_func_cdecl(NiObject* object) {
    if (object && IsKindOf(object->GetRTTI(), &BSValueNode_ms_RTTI)) {
        if (NiObjectNET_GetController(object, NiVisController_ms_RTTI)) {
            UpdateFlags flags = {};
            BSVisit_TraverseScenegraphAVObjects_lambda_9220d0f5(object, flags);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_AnimationObjects_lambda_29f7c148_helper_func_cdecl

// @f4 0x140f8e9b0  game/ai/animation/AnimationObjects.cpp:432
namespace ns_AnimationObjects_lambda_9220d0f5_operator_call {
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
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
    virtual void* Get3D();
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
    virtual void Update3D(bool force);
};

// Visitor: refreshes each reference that has 3D; always continues.
uint32_t AnimationObjects_lambda_9220d0f5_operator_call(void* unused, TESObjectREFR* apChild) {
    if (apChild && apChild->Get3D()) {
        apChild->Update3D(true);
    }
    return BSVisit::Continue;
}
}   // namespace ns_AnimationObjects_lambda_9220d0f5_operator_call

// @f4 0x140f8e9f0  game/ai/animation/AnimationObjects.cpp:432

int AnimationObjects_lambda_9220d0f5_helper_func_cdecl(NiAVObject* object)
{
    if (object)
    {
        if (object->IsLight())
            object->SetAppCulled(1);
    }
    return 0;
}

// @f4 0x140f8ea60  game/ai/animation/AnimationObjects.cpp:614
namespace ns_AnimationObjects_lambda_19b3bd4f_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class IAnimationStreamWrite
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38(uint8_t* flag);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

class BGSSaveGameBuffer
{
public:
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> aHandle, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
};

struct ExtraAnimData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t uiFormID;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSave) const;
};

class BSAnimObject : public IAnimationGraphManagerHolder
{
public:
    void* unk08;
    void* unk10;
    uint32_t unk18;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHandle;
    ExtraAnimData* pExtra;
};

struct SaveAnimObjectFunctor
{
    IAnimationStreamWrite* pStream;
    BGSSaveGameBuffer** ppBuffer;

    // src: PC_PDB_2019 0x140f8ea60
    BSContainer::ForEachResult AnimationObjects_lambda_19b3bd4f_operator_call(BSAnimObject* const& aspAnimObject) const;
};

// src: PC_PDB_2019 0x140f8ea60
BSContainer::ForEachResult SaveAnimObjectFunctor::AnimationObjects_lambda_19b3bd4f_operator_call(BSAnimObject* const& aspAnimObject) const
{
    if (aspAnimObject != 0 && aspAnimObject->pExtra != 0)
    {
        BGSSaveGameBuffer* buffer = *ppBuffer;
        buffer->SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(aspAnimObject->hHandle, 0);
        (*ppBuffer)->SaveFormID(aspAnimObject->pExtra->uiFormID, 0);
        aspAnimObject->SaveAnimationGraphManager(*pStream, true);
    }
    else
    {
        (*ppBuffer)->SaveFormID(0, 0);
        (*ppBuffer)->SaveFormID(0, 0);
        uint8_t flag = 0;
        pStream->vf38(&flag);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AnimationObjects_lambda_19b3bd4f_operator_call

// @f4 0x140f8eb50  game/ai/animation/AnimationObjects.cpp:655
namespace ns_AnimationObjects_lambda_c40ca313_operator_call {
// A queued work item with a type code and an optional payload.
struct WorkItem {
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18;
    int typeCode;
    void* payload;
};

// The object that owns the item list and a completion flag.
struct WorkQueue {
    void* owner;
    bool* completed;
    int wantedType;
};

struct WorkBatch {
    WorkItem* item;
};

void IAnimationGraphManagerHolder_LoadAnimationGraphManager(WorkItem* item, void* owner);

// AnimationObjects_lambda_c40ca313_operator_call: dispatch a matching queued item, then report whether the
// queue has not yet been completed.
bool AnimationObjects_lambda_c40ca313_operator_call(WorkQueue* queue, WorkBatch* aspAnimObject)
{
    WorkItem* item = aspAnimObject->item;
    if (item != nullptr && item->typeCode == queue->wantedType && item->payload != nullptr) {
        IAnimationGraphManagerHolder_LoadAnimationGraphManager(item, queue->owner);
        *queue->completed = true;
    }
    return *queue->completed == false;
}
}   // namespace ns_AnimationObjects_lambda_c40ca313_operator_call

// @f4 0x140f8ebb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationObjects_lambda_9a5fccf9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AnimationObjects_lambda_9a5fccf9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AnimationObjects_lambda_9a5fccf9_operator_call

// @f4 0x140f8ec30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationObjects_lambda_a47ad428_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AnimationObjects_lambda_a47ad428_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AnimationObjects_lambda_a47ad428_operator_call

// @f4 0x140f8ecc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationObjects_lambda_9c1a1c02_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationObjects_lambda_9c1a1c02_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationObjects_lambda_9c1a1c02_operator_call

// @f4 0x140f8ed10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationObjects_lambda_9c1a1c02_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationObjects_lambda_9c1a1c02_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationObjects_lambda_9c1a1c02_helper_func_cdecl

// @f4 0x140f8ed90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationObjects_lambda_5ac8c4ef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AnimationObjects_lambda_5ac8c4ef_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationObjects_lambda_5ac8c4ef_operator_call

// @f4 0x140f8edb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationObjects_lambda_5ac8c4ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool AnimationObjects_lambda_5ac8c4ef_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationObjects_lambda_5ac8c4ef_helper_func_cdecl

// @f4 0x140f8ede0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_AnimationObject {
// A reference-counted object the array keeps pointers to.
struct AnimationObject {
    void* dispatch;
    uint64_t unk08[2];
    long uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct LocalObjectPointer {
    AnimationObject* object;

    explicit LocalObjectPointer(AnimationObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->uiRefCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_AnimationObject(ObjectPointerArray* array, AnimationObject* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(LocalObjectPointer));
    if (index != uint32_t(-1))
        new (static_cast<LocalObjectPointer*>(array->data) + index) LocalObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationObject

// @f4 0x140f8ee80  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_19b3bd4f {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int AnimationObjects_lambda_19b3bd4f_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_19b3bd4f(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = AnimationObjects_lambda_19b3bd4f_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_19b3bd4f

// @f4 0x140f8eef0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c40ca313 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}


class IAnimationGraphManagerHolder {
public:
    bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(const BSFixedString& projectName);
};

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    uint8_t pad00[0x1c];
    uint32_t objectID;
    TESObjectANIO* graphSource;
};

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// The functor of the load pass: loads the graph of every object with the given ID that has a source.
struct LoadMatchingGraphs {
    const BSFixedString& projectName;
    bool& loaded;
    uint32_t objectID;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<AnimationObject>& object) const
    {
        AnimationObject* animObject = object.get();
        if (animObject && animObject->objectID == objectID && animObject->graphSource) {
            animObject->IAnimationGraphManagerHolder_LoadAnimationGraphManager(projectName);
            loaded = true;
        }
        return loaded ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class AnimationObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<AnimationObject> value_type;

    value_type* begin() const { return !size ? 0 : static_cast<value_type*>(data); }
    value_type* end() const { return !size ? 0 : static_cast<value_type*>(data) + size; }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_c40ca313(const LoadMatchingGraphs& functor) const;
};

// src: PC_PDB_2019 0x140f8eef0
BSContainer::ForEachResult AnimationObjectArray::BSTArray_ForEach_lambda_c40ca313(const LoadMatchingGraphs& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (value_type* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c40ca313

// @f4 0x140f8ef90  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectANIO {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESObjectANIO; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESObjectANIO(Reader* reader, TESObjectANIO** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESObjectANIO*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectANIO

// @f4 0x140f8f000  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b {
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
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
    virtual void* IsLight();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

void ShadowSceneNode_RemoveLight_NiLight(void* target, void* value);

int BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(NiAVObject* apAVObject, void** visitor)
{
    int result = 0;
    if (apAVObject) {
        if (void* target = apAVObject->IsLight()) {
            void* value = apAVObject->IsLight();
            void* inner = *visitor;
            void* first = *(void**)inner;
            ShadowSceneNode_RemoveLight_NiLight(first, value);
        }

        if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b

// @f4 0x140f8f0c0  bsmain/bsnodevisitation.h:431
struct TraversalVisitor;

int AnimationObjects_lambda_29f7c148_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_29f7c148(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = AnimationObjects_lambda_29f7c148_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_29f7c148(child, visitor);
                }
            }
        }
    }
    return result;
}

// @f4 0x140f8f190  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_9220d0f5 {
// Tells the walker whether to keep visiting the scene graph.  src: reasoned
enum BSVisitControl
{
    BSVC_CONTINUE = 0,
    BSVC_STOP = 1
};

class NiAVObject;
class NiNode;
class GraphVisitor;

// The virtual slots of a scene graph object that the walk uses.  src: PDB 1.10.155
struct NiAVObjectVtbl
{
    void* m_pSlotsUpToNode[4];                                            // 000-01F
    NiNode* ( *IsNode_2 )( NiAVObject* apAVObject );                      // 020, the non-const IsNode
    void* m_pSlotsUpToLight[15];                                          // 028-09F
    NiAVObject* ( *IsLight )( NiAVObject* apAVObject );                   // 0A0
    void* m_pSlotsUpToAppCulled[24];                                      // 0A8-167
    void ( *SetAppCulled )( NiAVObject* apAVObject, bool abAppCulled );   // 168
};

// A scene graph object.  src: PDB 1.10.155
class NiAVObject
{
public:
    NiAVObjectVtbl* m_pVtbl;  // 000
};

// The child array of a node, NiTArray<NiAVObject*> without the members the walk skips.  src: F4SE
struct NiChildArray
{
    void* m_pVtbl;               // 00
    NiAVObject** m_ppObjects;    // 08
    uint16_t m_usCapacity;       // 10
    uint16_t m_usEmptyRunStart;  // 12
    uint16_t m_usSize;           // 14
    uint16_t m_usGrowSize;       // 16
};

// A node of the scene graph; only its child array is read here.  src: PDB 1.10.155
class NiNode
{
public:
    uint8_t m_ucPadding[0x120];
    NiChildArray m_kChildren;  // 120
};

// The visitor callbacks the walk runs on every scene graph object.  src: reasoned
class GraphVisitor
{
};

namespace BSVisit
{
// Walks the subtree of apAVObject depth first.  src: PDB 1.10.155
template <class TVisitor>
BSVisitControl TraverseScenegraphAVObjects( NiAVObject* apAVObject, const TVisitor* visitor )
{
    BSVisitControl result = BSVC_CONTINUE;
    if ( apAVObject != nullptr )
    {
        if ( apAVObject->m_pVtbl->IsLight( apAVObject ) != nullptr )
            apAVObject->m_pVtbl->SetAppCulled( apAVObject, true );
        NiNode* node = apAVObject->m_pVtbl->IsNode_2( apAVObject );
        if ( node != nullptr )
        {
            unsigned int count = node->m_kChildren.m_usEmptyRunStart;
            unsigned int index = 0;
            if ( count != 0 )
            {
                size_t offset = 0;
                do
                {
                    if ( result == BSVC_STOP )
                        break;
                    NiAVObject* child = *(NiAVObject**)( (char*)node->m_kChildren.m_ppObjects + offset );
                    result = TraverseScenegraphAVObjects( child, visitor );
                    ++index;
                    offset += sizeof( NiAVObject* );
                } while ( index < count );
            }
        }
    }
    return result;
}

// The instance the animation object loader calls.  src: PDB 1.10.155
template BSVisitControl TraverseScenegraphAVObjects<GraphVisitor>( NiAVObject* apAVObject, const GraphVisitor* visitor );
}  // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_9220d0f5

// @f4 0x140f8f270  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationObject {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AnimationObject(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationObject

// @f4 0x140f8f330  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationObject {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class AnimationObject
{
public:
    virtual ~AnimationObject();

    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
    long refCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140f8f330
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_AnimationObject

// @f4 0x140f8f440  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects(IOTask** apThis, IOTask* const* arPtr)
{
	IOTask* pNew = *arPtr;
	IOTask* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects

// @f4 0x140f8f480  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects_2 {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects_2(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedAnimationObject_operator_assign_AnimationObjects_2

// @f4 0x140f8f570
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_AnimationObject(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 24)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140f8f5e0
namespace ns_AnimationObject_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AnimationObject;

void AnimationObject_dtor(AnimationObject* object);  // AnimationObject's destructor

// src: RTTI (slot 0 of AnimationObject's vtable, .?AVAnimationObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AnimationObject* object, unsigned int flags)
{
    AnimationObject_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimationObject_scalar_deleting_dtor

// @f4 0x140f8f660  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_AnimationObject(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140f8f6a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationObject {
struct AnimationObject
{
    virtual void Release(int flags) = 0;

    uint64_t spAnimationGraphManager;
    uint64_t spLoadingTask;
    long uiRefCount;
};

struct Array
{
    AnimationObject** data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

void BSTArray_Clear_AnimationObject(Array* array, uint8_t abFreeMemory)
{
    AnimationObject** items = array->data;
    if (items != 0)
    {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            AnimationObject* item = items[i];
            if (item != 0 && _InterlockedDecrement(&item->uiRefCount) == 0)
                item->Release(1);
        }

        if (abFreeMemory)
            ((BSTArrayHeapAllocator*)array)->Deallocate();

        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationObject

// @f4 0x140f8f720  bscore/BSTArray.inl:1452
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct RefArray
{
    RefCountedObject** items;
};

void BSTArray_DestructItems_AnimationObject(RefArray* array, uint32_t startIndex, uint32_t count)
{
    RefCountedObject** slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = *slot;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}

// @f4 0x140f8f780  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_AnimationObject {
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerAnimationObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<AnimationObject,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_AnimationObject

// @f4 0x140f8f800  bscore/BSTArray.inl:1146
struct Ref {
    void* vtbl;
    uint8_t pad08[16];
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}

// @f4 0x142ab3750  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects

// @f4 0x142ab3780  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AnimationObjects()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab3790  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationObjects();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationObjects()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationObjects);
}

// @f4 0x142ab37a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects

// @f4 0x142ab37b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects

// @f4 0x142ab37c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationObjects {
extern float DEG_1_AnimationObjects;
extern float DEG_15_AnimationObjects;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationObjects()
{
    DEG_15_AnimationObjects = DEG_1_AnimationObjects * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationObjects

// @f4 0x142ab37e0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_AnimationObjects;
extern float DEG_1_AnimationObjects;

void init_DEG_1_AnimationObjects()
{
    DEG_1_AnimationObjects = DEG_TO_RAD_AnimationObjects;
}

// @f4 0x142ab3800  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationObjects[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationObjects()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationObjects, 0);
}

// @f4 0x142ab3810  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationObjects {
extern float fHk2BSScaleSC_AnimationObjects;
extern float fBS2HkScaleSC_AnimationObjects;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AnimationObjects()
{
    fBS2HkScaleSC_AnimationObjects = 1.0f / fHk2BSScaleSC_AnimationObjects;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationObjects

// @f4 0x142ab3830  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationObjects {
extern float DEG_15_AnimationObjects;
extern float fMaxAngleToConsiderForwardC_AnimationObjects;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationObjects()
{
    fMaxAngleToConsiderForwardC_AnimationObjects = DEG_15_AnimationObjects;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationObjects

// @f4 0x142ab3850  bspathfinding/MovementDefines.h:205
extern float DEG_1_AnimationObjects;
extern float fSmallAngleS_AnimationObjects;

void init_Movement_Constants_fSmallAngleS_AnimationObjects()
{
    fSmallAngleS_AnimationObjects = DEG_1_AnimationObjects;
}

// @f4 0x142ab3870  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationObjects {
extern float DEG_1_AnimationObjects;
extern float fSmallAngleSpeedS_AnimationObjects;

void init_Movement_Constants_fSmallAngleSpeedS_AnimationObjects()
{
    fSmallAngleSpeedS_AnimationObjects = DEG_1_AnimationObjects;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationObjects

// @f4 0x142ab3890  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationObjects {
extern float fBS2HkScaleSC_AnimationObjects;
extern float vBS2HkScaleSC_AnimationObjects;
extern float vBS2HkScaleSC_m128_f32_1_AnimationObjects;
extern float vBS2HkScaleSC_m128_f32_2_AnimationObjects;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AnimationObjects()
{
    vBS2HkScaleSC_AnimationObjects = fBS2HkScaleSC_AnimationObjects;
    vBS2HkScaleSC_m128_f32_1_AnimationObjects = fBS2HkScaleSC_AnimationObjects;
    vBS2HkScaleSC_m128_f32_2_AnimationObjects = fBS2HkScaleSC_AnimationObjects;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationObjects

// @f4 0x142ab38c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationObjects {
extern float fHk2BSScaleSC_AnimationObjects;
extern float vHk2BSScaleSC_AnimationObjects;
extern float vHk2BSScaleSC_m128_f32_1_AnimationObjects;
extern float vHk2BSScaleSC_m128_f32_2_AnimationObjects;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AnimationObjects()
{
    vHk2BSScaleSC_AnimationObjects = fHk2BSScaleSC_AnimationObjects;
    vHk2BSScaleSC_m128_f32_1_AnimationObjects = fHk2BSScaleSC_AnimationObjects;
    vHk2BSScaleSC_m128_f32_2_AnimationObjects = fHk2BSScaleSC_AnimationObjects;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationObjects

// @f4 0x142be7da0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct ReferenceSlot
{
    NiRefObject* object;
    uint64_t state;
};

extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        NiRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AnimationObjects

// @f4 0x142be7e00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationObjects()
{
}

// @f4 0x142be7e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationObjects

// @f4 0x142be7e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationObjects
