// Functions of game/script/eventhandlers/BGSGameScriptTimerEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/PointerEntry.h"
#include "shared/RefObj.h"
#include "shared/StringHandle.h"
#include "BSTArray_inst.h"
#include "shared/BSStorage.h"
#include "enums/BSContainer.h"

// @f4 0x14146c770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptTimerEventHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptTimerEventHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_3917b636_operator_call

// @f4 0x14146c7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptTimerEventHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptTimerEventHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_4b841932_operator_call

// @f4 0x14146c810  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:197
namespace ns_GameScript_TimerEventHandler_ctor {
namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();

template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_TimerEventHandler = static_cast<T*>(this); }
    char bState;
};

struct IVirtualMachine {
    virtual ~IVirtualMachine();
    long refCount;
};

class GameVM {
public:
    char pad[0xb0];
    IVirtualMachine* spVM;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct SmartVM {
    IVirtualMachine* ptr;
    SmartVM() throw() : ptr(0) {}
};

struct ReserveFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct ArrayBlock {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit ArrayBlock(unsigned itemSize) throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        ReserveFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), 0, itemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
};

struct TimerLockInit : BSSpinLock {
    TimerLockInit() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace GameScript {
class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler> {
public:
    TimerEventHandler(GameVM* apGameVM) throw();
    virtual ~TimerEventHandler();

    GameVM& rGameVM;
    SmartVM pVM;
    TimerLockInit WaitTimerLock;
    ArrayBlock WaitingTimers;
    ArrayBlock MenuModeWaitingTimers;
    ArrayBlock GameTimeWaitingTimers;
    TimerLockInit TimerLock;
    ArrayBlock TimerQueue;
    ArrayBlock TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146c810
TimerEventHandler::TimerEventHandler(GameVM* apGameVM) throw()
    : rGameVM(*apGameVM), WaitingTimers(16), MenuModeWaitingTimers(16), GameTimeWaitingTimers(16),
      TimerQueue(8), TimerGameTimeQueue(8)
{
    IVirtualMachine* vm = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
    IVirtualMachine* old = pVM.ptr;
    if (vm != old) {
        if (vm)
            _InterlockedIncrement(&vm->refCount);
        pVM.ptr = vm;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}
}
}   // namespace ns_GameScript_TimerEventHandler_ctor

// @f4 0x14146ca00  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:203
namespace ns_GameScript_TimerEventHandler_dtor {
uint64_t BSTArray_dtor_ScriptTimer(uint64_t);
uint64_t BSTArray_dtor_TimerEventHandler(uint64_t);
class IVirtualMachine {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_TimerEventHandler_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

uint64_t GameScript_TimerEventHandler_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x90) - 0x90) = reinterpret_cast<uintptr_t>(GameScript_TimerEventHandler_vftable);
    BSTArray_dtor_ScriptTimer((self + 0x90));
    BSTArray_dtor_ScriptTimer(self + 0x78);
    BSTArray_dtor_TimerEventHandler(self + 0x58);
    BSTArray_dtor_TimerEventHandler(self + 0x40);
    const uint64_t callResult5 = BSTArray_dtor_TimerEventHandler(self + 0x28);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value7 == 0) {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = 0;
        return callResult5;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = 0;
        return callResult5;
    }
    const uint64_t callResult6 = reinterpret_cast<IVirtualMachine*>(value7)->Invoke(1);
    BSTSingletonSDMBase_pinstanceS_TimerEventHandler = 0;
    return callResult6;
}
}   // namespace ns_GameScript_TimerEventHandler_dtor

// @f4 0x14146ca80  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:210
namespace ns_GameScript_TimerEventHandler_Update {
// Sums the counts of four sub-lists of a holder under memory context 0x12.

extern __declspec(thread) uint32_t etMemContextS;
extern void* sOnTimerEventC;
extern void* sOnTimerGameTimeEventC;
extern void* pPlayer_2;

int GameVM_GetCurrentVMTime(void* p);
int GameVM_GetCurrentVMMenuModeTime(void* p);
int GameVM_GetCurrentVMGameTime(void* p);
void BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call(void* ctx, void* list, int n);
void BGSGameScriptTimerEventHandler_lambda_e6f77bd0_operator_call(void* ctx, void* list, int n, int* out, void* tag);
bool PlayerCharacter_IsSleepingorResting(void* p);

struct ContextSave_GameScript_TimerEventHandler_Update
{
    explicit ContextSave_GameScript_TimerEventHandler_Update(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct List18_GameScript_TimerEventHandler_Update { uint64_t unk00, unk08, unk10; };
struct List20_GameScript_TimerEventHandler_Update { uint64_t unk00, unk08, unk10, unk18; };

struct TimerEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    void* source;
    uint64_t unk18;
    uint64_t unk20;
    List18_GameScript_TimerEventHandler_Update listA;
    List18_GameScript_TimerEventHandler_Update listB;
    List20_GameScript_TimerEventHandler_Update listC;
    List18_GameScript_TimerEventHandler_Update listD;
    List18_GameScript_TimerEventHandler_Update listE;
    void Update(uint32_t* out);
};

void TimerEventHandler::Update(uint32_t* out)
{
    ContextSave_GameScript_TimerEventHandler_Update save(0x12);
    int a = GameVM_GetCurrentVMTime(source);
    int b = GameVM_GetCurrentVMMenuModeTime(source);
    int c = GameVM_GetCurrentVMGameTime(source);
    {
        TimerEventHandler* r = this;
        BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call(&r, &listA, a);
        BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call(&r, &listB, b);
        BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call(&r, &listC, c);
    }
    {
        TimerEventHandler* pingTimers = this;
        int first = 0;
        BGSGameScriptTimerEventHandler_lambda_e6f77bd0_operator_call(&pingTimers, &listD, a, &first, &sOnTimerEventC);
        int second = 0;
        int count = 0;
        if (!PlayerCharacter_IsSleepingorResting(pPlayer_2))
        {
            BGSGameScriptTimerEventHandler_lambda_e6f77bd0_operator_call(&pingTimers, &listE, c, &count, &sOnTimerGameTimeEventC);
            second = count;
        }
        *out = first + second;
    }
    save.Restore();
}
}   // namespace ns_GameScript_TimerEventHandler_Update

// @f4 0x14146cbb0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:283
namespace ns_GameScript_TimerEventHandler_DropAllRunningData {
inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { BSSpinLock_Lock(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};

struct IVirtualMachine {
  virtual ~IVirtualMachine();
  long references;
};
struct ListenerEntry {
  void *event;
  IVirtualMachine *listener;
  void release() const {
    IVirtualMachine *object = listener;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
struct Registration {
  long references;
};
void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(Registration *, unsigned);
struct RegistrationEntry {
  Registration *record;
  void release() const {
    Registration *object = record;
    if (object && !_InterlockedDecrement(&object->references))
      GameScript_Internal_ScriptTimer_scalar_deleting_dtor(object, 1);
  }
};
template <class T> void releaseEntries(T *current, unsigned count) {
  for (unsigned i = 0; i < count; ++i)
    current[i].release();
}
template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct TimerEventHandler {
  char registryBase[0x20];
  BSSpinLock listenersLock;
  EntryArray<ListenerEntry> listeners, pendingAdds, pendingRemoves;
  BSSpinLock registrationsLock;
  EntryArray<RegistrationEntry> registrations, pendingRegistrations;
};
extern __declspec(thread) unsigned etMemContextS;
struct Context {
  unsigned previous;
  Context() : previous(etMemContextS) { etMemContextS = 18; }
  void restore() { etMemContextS = previous; }
};
void GameScript_TimerEventHandler_DropAllRunningData(TimerEventHandler &registry) {
  Context context;
  QueueLock listeners(registry.listenersLock);
  {
    EntryArray<ListenerEntry> &entries = registry.listeners;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingAdds;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingRemoves;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  listeners.release();
  QueueLock registrations(registry.registrationsLock);
  {
    EntryArray<RegistrationEntry> &entries = registry.registrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<RegistrationEntry> &entries = registry.pendingRegistrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  registrations.release();
  context.restore();
}
}   // namespace ns_GameScript_TimerEventHandler_DropAllRunningData

// @f4 0x14146de50  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:616
namespace ns_GameScript_TimerEventHandler_CancelTimer {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Request
{
    void* object;               // 0x00
    uint32_t id;                // 0x08
    uint8_t flag;               // 0x0c
};

struct Table
{
    void BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer(Request* request) throw();
};

struct TimerEventHandler
{
    char pad00[0x70];
    BSSpinLock lock;            // 0x70
    Table table;      // 0x78

    void GameScript_TimerEventHandler_CancelTimer(uint32_t id, void** object);
};

void TimerEventHandler::GameScript_TimerEventHandler_CancelTimer(uint32_t auiTimerID, void** apObject)
{
    if (*apObject)
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock guard(&lock);
        Request kfunctor;
        kfunctor.object = *apObject;
        kfunctor.id = auiTimerID;
        kfunctor.flag = 0;
        table.BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer(&kfunctor);
    }
}
}   // namespace ns_GameScript_TimerEventHandler_CancelTimer

// @f4 0x14146e290  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:675
namespace ns_GameScript_TimerEventHandler_CancelGameTimeTimer {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
	explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
	~ScopedMemoryContext() throw() { etMemContextS = saved; }

	uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
	explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
	~BSAutoLock() throw()
	{
		if (lock)
		{
			uint32_t expected = lock->lockCount;
			uint32_t count = expected - 1;
			if (count == 0)
			{
				lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
			}
			else
			{
				_InterlockedDecrement((long*)&lock->lockCount);
			}
		}
	}

	BSSpinLock* lock;
};

struct Request
{
	void* source;
	uint32_t value;
	uint8_t flag;
};

struct Handle
{
	void* object;
};

struct TimerEventHandler
{
	char pad[0x70];
	BSSpinLock lock;        // 0x70
	char pad78[0x90 - 0x78];
	char table[1];          // 0x90

	void GameScript_TimerEventHandler_CancelGameTimeTimer(uint32_t value, Handle* source);
};

void BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer(void* table, Request* request) throw();

void TimerEventHandler::GameScript_TimerEventHandler_CancelGameTimeTimer(uint32_t auiTimerID, Handle* apObject)
{
	if (apObject->object) {
		ScopedMemoryContext memoryContext(0x12);
		BSAutoLock guard(&lock);
		Request kfunctor;
		kfunctor.source = apObject->object;
		kfunctor.value = auiTimerID;
		kfunctor.flag = 0;
		BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer(table, &kfunctor);
	}
}
}   // namespace ns_GameScript_TimerEventHandler_CancelGameTimeTimer

// @f4 0x14146e990  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:828
namespace ns_GameScript_TimerEventHandler_LoadWaitingTimer {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t, int) const;
    virtual int Read(size_t, void*) const;
    template<class T> int Read(T& value) const {
        __declspec(align(8)) T stored;
        int result = Read(sizeof(T), &stored);
        if (!result) value = stored;
        return result;
    }
};

struct TimerErrorContext {
    unsigned& stackID;
    int& timeOffset;
    unsigned& currentTime;
};
struct CachedErrorMessage {
    const void* vftable;
    const TimerErrorContext* Functor;
    BSFixedString sCachedValue;
};
extern void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage*);
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable;
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable;
namespace BSScript {
    class IVirtualMachine;
    struct VMOps {
        void (*destroy)(IVirtualMachine*, unsigned);
        void* otherMethods[60];
        void (*PostCachedErrorToLogger)(IVirtualMachine*, const CachedErrorMessage&, unsigned);
    };
    class IVirtualMachine {
    public:
        const VMOps* vtable;
        long refCount;
        void post(const TimerErrorContext& context, const void* type) {
            CachedErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vftable = type;
            message.Functor = &context;
            BSFixedString_ctor(&message.sCachedValue);
            vtable->PostCachedErrorToLogger(this, message, 1);
            BSFixedString_dtor(&message.sCachedValue);
            BSScript_ICachedErrorMessage_dtor(&message);
        }
    };
}
class VMPointer {
public:
    BSScript::IVirtualMachine* pData;
    VMPointer(BSScript::IVirtualMachine* p) : pData(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    VMPointer(const VMPointer& rhs) : pData(rhs.pData) {
        if (pData) _InterlockedIncrement(&pData->refCount);
    }
};
template<class T> class GreaterThanOperator {};
class BSTDefaultBinaryHeap;
extern unsigned BSTBinaryHeap_MoveUp_WaitingTimer(void*, unsigned);
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
template<class T, class C, class H> class BSTPriorityQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Push(const T& timer) {
        struct ArrayFunctor {
            const void* vftable;
            BSTArrayHeapAllocator* allocator;
        } functor = {&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != ~0u) {
            new (static_cast<T*>(data) + index) T(timer);
            BSTBinaryHeap_MoveUp_WaitingTimer(this, index);
        }
    }
};

namespace GameScript {
class TimerEventHandler {
    void* eventHandlerVtable;
    void* singletonBase;
    class GameVM* rGameVM;
    VMPointer pVM;
    struct WaitingTimer {
        unsigned uiTargetTime;
        unsigned uiStackID;
        VMPointer pVM;
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitingQueue;
    bool LoadWaitingTimer(const BSStorage&, unsigned, unsigned, WaitingQueue&);
};

// src: PC_PDB_2019 0x14146e990
bool TimerEventHandler::LoadWaitingTimer(const BSStorage& aStorage, unsigned auiCurTime, unsigned auiMaxTime, WaitingQueue& arTargetQueue)
{
    int itimeOffset = 0;
    unsigned uistackID = 0;
    bool loaded = aStorage.Read(itimeOffset) == 0 && aStorage.Read(uistackID) == 0;
    if (loaded) {
        if (auiMaxTime && static_cast<unsigned>(abs(itimeOffset)) > auiMaxTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable);
            itimeOffset = 1000;
        } else if (itimeOffset < 0 && static_cast<unsigned>(-itimeOffset) > auiCurTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable);
            itimeOffset = 1000;
        }
        BSScript::IVirtualMachine* vm = pVM.pData;
        WaitingTimer timer = {auiCurTime + itimeOffset, uistackID, vm};
        arTargetQueue.Push(timer);
        if (vm && !_InterlockedDecrement(&vm->refCount))
            vm->vtable->destroy(vm, 1);
    }
    return loaded;
}
}
}   // namespace ns_GameScript_TimerEventHandler_LoadWaitingTimer

// @f4 0x14146ebf0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:874
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_LoadTimer {
#define BSTARRAY_SPECIAL_MEMBERS

// MemoryManager's shared buffer and its initialisation fence.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// The four class vtables the code stores.
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable[];

extern void MemoryManager_UpdateInitState(void * apBuffer, unsigned int * apFence);          // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern void * MemoryManager_Allocate(void * apPool, size_t auiSize, unsigned int auiAlign, bool abAligned);  // MemoryManager::Allocate  src: PDB 1.10.155
extern void MemoryManager_Deallocate(void * apPool, void * apMemory, bool abAligned);   // MemoryManager::Deallocate  src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_ctor(void * apError);                                  // BSScript::ICachedErrorMessage::ICachedErrorMessage  src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void * apError);                                  // BSScript::ICachedErrorMessage::~ICachedErrorMessage  src: PDB 1.10.155
extern void BSFixedString_ctor(void * apString);                                 // BSFixedString::BSFixedString  src: PDB 1.10.155
extern void BSFixedString_dtor(void * apString);                                 // BSFixedString::~BSFixedString  src: PDB 1.10.155
extern void * GameScript_Internal_ScriptTimer_scalar_deleting_dtor(void * apTimer, unsigned int auiFlags);         // GameScript::Internal::ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
extern void BSTBinaryHeap_MoveUp_BSTSmartPointer(void * apHeap, unsigned int auiIndex);            // BSTBinaryHeap<...ScriptTimer...>::MoveUp  src: PDB 1.10.155

// Reference-count policy tag of the engine's smart pointer.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: one raw pointer, reference counted.  src: PDB 1.10.155
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T * pPtr;
};


// BSTBinaryHeap<T,TCompare,TAllocator>: a comparer and the heap's array.  src: PDB 1.10.155
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
public:
    BSTArray<T, TAllocator> HeapArray;
};

// BSTDefaultBinaryHeap<T,TCompare>  src: PDB 1.10.155
template <class T, class TCompare>
class BSTDefaultBinaryHeap : public BSTBinaryHeap<T, TCompare, BSTArrayHeapAllocator>
{
};

// BSTPriorityQueue<T,TCompare,THheap>  src: PDB 1.10.155
template <class T, class TCompare, template <class, class> class THeap>
class BSTPriorityQueue : public THeap<T, TCompare>
{
};

namespace BSScript
{
    class Object;

    // BSScript::Object: a Papyrus object. Only the reference counting is needed here.  src: PDB 1.10.155
    class Object
    {
    public:
        void IncRef();              // src: PDB 1.10.155
        unsigned int DecRef();      // src: PDB 1.10.155
        ~Object();                  // src: PDB 1.10.155
    };

    // A cached error message: the vtable, then the captured values its message is built from.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        void * __vftable;
        void * pCaptures;
    };

    // BSScript::ErrorLogger::Severity  src: PDB 1.10.155
    enum ErrorSeverity
    {
        ERR_WARNING = 1,
        ERR_ERROR = 2
    };
}


// BSScript::IVirtualMachine: the Papyrus virtual machine.  src: PDB 1.10.155
namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(void * apLoader);
        virtual void SetLinkedCallback(void * apCallback);
        virtual void Update(float afInterval);
        virtual void UpdateTasklets(float afInterval);
        virtual void SetOverstressed(bool abOverstressed);
        virtual bool IsCompletelyFrozen();
        virtual bool RegisterObjectType(unsigned int auiType, const char * apName);
        virtual bool GetScriptObjectType(const void * apName, void * apResult);
        virtual bool GetScriptObjectType_2(unsigned int auiType, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad_2(unsigned int auiType, void * apResult);
        virtual bool GetTypeIDForScriptObject(const void * apName, unsigned int * apuiType);
        virtual void GetScriptObjectsWithATypeID(void * apTypes);
        virtual bool GetParentNativeType(const void * apName, void * apResult);
        virtual bool TypeIsValid(const void * apName);
        virtual bool ReloadType(const char * apName);
        virtual void TasksToJobs(void * apJobs);
        virtual void CalculateFullReloadList(const void * apTypes, void * apReloadList);
        virtual bool GetScriptStructType(const void * apName, void * apResult);
        virtual bool GetScriptStructTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetChildStructTypes(const void * apName, void * apTypes);
        virtual bool CreateObject(const void * apName, const void * apInitialValues, void * apResult);
        virtual bool CreateObject_2(const void * apName, void * apResult);
        virtual bool CreateStruct(const void * apName, void * apResult);
        virtual bool CreateArray(const void * apElementType, unsigned int auiSize, void * apResult);
        virtual bool CreateArray_2(int aeElementType, const void * apStructName, unsigned int auiSize, void * apResult);
        virtual bool BindNativeMethod(void * apFunction);
        virtual void SetCallableFromTasklets(const char * apClass, const char * apFunction, const char * apParams, bool abAllowed);
        virtual void SetCallableFromTasklets_2(const char * apClass, const char * apFunction, bool abAllowed);
        virtual void ForEachBoundObject(unsigned __int64 auiHandle, const void * apFunction);
        virtual bool FindBoundObject(unsigned __int64 auiHandle, const char * apName, bool abExpected, void * apResult, bool abWait);
        virtual void MoveBoundObjects(unsigned __int64 auiFrom, unsigned __int64 auiTo);
        virtual void ResetAllBoundObjects(unsigned __int64 auiHandle);
        virtual bool CastObject(const void * apObject, const void * apTargetType, void * apResult);
        virtual void SetPropertyValue(const void * apObject, const char * apName, const void * apValue, const void * apCallback);
        virtual void GetPropertyValue(const void * apObject, const char * apName, const void * apCallback);
        virtual bool GetVariableValue(const void * apObject, unsigned int auiIndex, void * apValue);
        virtual bool GetVariableValue_2(unsigned __int64 auiHandle, const void * apName, unsigned int auiIndex, void * apValue);
        virtual bool HandleImplementsEvent(unsigned __int64 auiHandle, const void * apName);
        virtual void AddEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveAllEventRelays(const void * apCallback);
        virtual void SendEvent(unsigned __int64 auiHandle, const void * apName, const void * apGetArgs, const void * apGetResult, const void * apCallback);
        virtual void DispatchStaticCall(const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall(const void * apObject, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall_2(unsigned __int64 auiHandle, const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchUnboundMethodCall(unsigned __int64 auiHandle, const void * apBound, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual bool IsWaitingOnLatent(unsigned int auiTasklet);
        virtual void ReturnFromLatent(unsigned int auiTasklet, const void * apValue);
        virtual void * GetErrorLogger();
        virtual void * GetObjectHandlePolicy();
        virtual const void * GetObjectHandlePolicy_2();
        virtual void * GetObjectBindPolicy();
        virtual const void * GetObjectBindPolicy_2();
        virtual void * GetSavePatcherInterface();
        virtual void RegisterForLogEvent(void * apSink);
        virtual void UnregisterForLogEvent(void * apSink);
        virtual void RegisterForStatsEvent(void * apSink);
        virtual void UnregisterForStatsEvent(void * apSink);
        virtual void PostCachedErrorToLogger(ICachedErrorMessage * apError, unsigned int auiType, unsigned int auiSeverity);
        virtual void PostCachedErrorToLogger_2(ICachedErrorMessage * apError, unsigned int auiSeverity);
    };

    // BSScript::IVMSaveLoadInterface: object save handles.  src: PDB 1.10.155
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage * apStorage, const void * apReaderWriter, bool abClean);
        virtual bool LoadGame(const BSStorage * apStorage, const void * apReaderWriter, bool * apbValid, bool * apbDataValid);
        virtual void MarkSaveInvalid(BSStorage * apStorage);
        virtual unsigned short GetSaveGameVersion();
        virtual void CleanupSave();
        virtual void CleanupLoad();
        virtual void DropAllRunningData();
        virtual unsigned __int64 GetSaveHandleForObject(const Object * apObject);
        virtual void SetSaveHandleForObject(const Object * apObject, unsigned __int64 auiHandle);
        virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, const void * apType, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult);
        virtual bool GetObjectBySaveHandle_2(unsigned __int64 auiHandle, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult) const;
    };
}

namespace GameScript
{
    namespace Internal
    {
        // GameScript::Internal::ScriptTimer: one queued timer.  src: PC_PDB_2019 0x14146ebf0
        class ScriptTimer
        {
        public:
            ~ScriptTimer();

            volatile long uiRefCount;
            unsigned int uiTargetTime;
            unsigned int uiTimerID;
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;
        };
    }
}

// GameScript::TimerEventHandler  src: PC_PDB_2019 0x14146ebf0
namespace GameScript
{
    class GameVM;

    class TimerEventHandler
    {
    public:
        // Orders the queued timers by their target time.  src: PC_PDB_2019 0x14146ebf0
        struct ScriptTimerCompare
        {
        };

        typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
                                 ScriptTimerCompare, BSTDefaultBinaryHeap> ScriptTimerQueue;

        void * __vftable;                                                       // 0x00
        void * pUnk08;                                                          // 0x08
        GameVM * rGameVM;                                                       // 0x10
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;   // 0x18

    private:
        bool LoadTimer(BSStorage const & aStorage, BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                       unsigned int auiCurTime, unsigned int auiMaxTime, ScriptTimerQueue & arTargetQueue,
                       bool & arDataValid);
    };
}

// The stack image the function builds: the read buffers and the three cached error messages it posts.
struct LoadTimerLocals
{
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pscriptObject;  // +0x00
    unsigned int uiTimerID;                                                            // +0x08
    int iPad0c;                                                                        // +0x0c
    int iTimeOffsetRead;                                                               // +0x10
    unsigned __int64 uiobjectSaveID;                                                   // +0x18
    BSScript::ICachedErrorMessage maxTimeError;                                        // +0x20
    BSFixedString maxTimeErrorText;                                                    // +0x30
    BSScript::ICachedErrorMessage lookupError;                                         // +0x38
    BSFixedString lookupErrorText;                                                     // +0x48
    BSScript::ICachedErrorMessage expiredError;                                        // +0x50
    BSFixedString expiredErrorText;                                                    // +0x60
    void * apLookupCaptures[1];                                                        // +0x68
    unsigned __int64 uiSaveIDRead;                                                     // +0x70
    // The allocator functor handed to BSTArrayBase::AddUninitialized, as the array builds it.
    struct
    {
        const void * pVftable;                                                         // +0x78
        void * pAllocator;                                                             // +0x80
    } arrayFunctor;
    void * apMaxTimeCaptures[3];                                                       // +0x88
    void * apExpiredCaptures[3];                                                       // +0xa0
};

// src: PC_PDB_2019 0x14146ebf0
bool GameScript::TimerEventHandler::LoadTimer(BSStorage const & aStorage,
                                              BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                                              unsigned int auiCurTime, unsigned int auiMaxTime,
                                              GameScript::TimerEventHandler::ScriptTimerQueue & arTargetQueue,
                                              bool & arDataValid)
{
    int itimeOffset = 0;
    LoadTimerLocals locals;

    locals.uiobjectSaveID = 0;
    if (aStorage.Read(4, (unsigned __int8 *)&locals.iTimeOffsetRead) == 0)
    {
        itimeOffset = locals.iTimeOffsetRead;
        if (aStorage.Read(4, (unsigned __int8 *)&locals.uiTimerID) == 0)
        {
            if (aStorage.Read(8, (unsigned __int8 *)&locals.uiSaveIDRead) == 0)
            {
                locals.uiobjectSaveID = locals.uiSaveIDRead;
                locals.pscriptObject.pPtr = nullptr;

                if (aSaveLoadInterface.GetObjectBySaveHandle_2(locals.uiobjectSaveID, &locals.pscriptObject))
                {
                    if (auiMaxTime != 0 && (unsigned int)abs(itimeOffset) > auiMaxTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apMaxTimeCaptures[0] = &locals.pscriptObject;
                        locals.apMaxTimeCaptures[1] = &itimeOffset;
                        locals.apMaxTimeCaptures[2] = &auiCurTime;
                        BSScript_ICachedErrorMessage_ctor(&locals.maxTimeError);
                        locals.maxTimeError.__vftable = (void *)BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable;
                        locals.maxTimeError.pCaptures = locals.apMaxTimeCaptures;
                        BSFixedString_ctor(&locals.maxTimeErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.maxTimeError, BSScript::ERR_WARNING);
                        BSFixedString_dtor(&locals.maxTimeErrorText);
                        BSScript_ICachedErrorMessage_dtor(&locals.maxTimeError);
                        itimeOffset = 1000;
                    }
                    else if (itimeOffset < 0 && (unsigned int)-itimeOffset > auiCurTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apExpiredCaptures[0] = &locals.pscriptObject;
                        locals.apExpiredCaptures[1] = &itimeOffset;
                        locals.apExpiredCaptures[2] = &auiCurTime;
                        BSScript_ICachedErrorMessage_ctor(&locals.expiredError);
                        locals.expiredError.__vftable = (void *)BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable;
                        locals.expiredError.pCaptures = locals.apExpiredCaptures;
                        BSFixedString_ctor(&locals.expiredErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.expiredError, BSScript::ERR_WARNING);
                        BSFixedString_dtor(&locals.expiredErrorText);
                        BSScript_ICachedErrorMessage_dtor(&locals.expiredError);
                        itimeOffset = 1000;
                    }

                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    GameScript::Internal::ScriptTimer * pNewTimer = (GameScript::Internal::ScriptTimer *)
                        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(GameScript::Internal::ScriptTimer), 0, false);
                    GameScript::Internal::ScriptTimer * pTimer;
                    if (pNewTimer != nullptr)
                    {
                        unsigned int uiTargetTime = itimeOffset + auiCurTime;
                        pNewTimer->uiRefCount = 0;
                        pNewTimer->uiTargetTime = uiTargetTime;
                        pNewTimer->uiTimerID = locals.uiTimerID;
                        pNewTimer->pObject.pPtr = locals.pscriptObject.pPtr;
                        if (locals.pscriptObject.pPtr != nullptr)
                            locals.pscriptObject.pPtr->IncRef();
                        _InterlockedIncrement(&pNewTimer->uiRefCount);
                        pTimer = pNewTimer;
                    }
                    else
                    {
                        pTimer = nullptr;
                    }

                    locals.arrayFunctor.pVftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                    locals.arrayFunctor.pAllocator = &arTargetQueue.HeapArray;
                    unsigned int uiNewIndex = arTargetQueue.HeapArray.AddUninitialized(
                        *(BSTArrayBase::IAllocatorFunctor *)&locals.arrayFunctor,
                        arTargetQueue.HeapArray.capacity, 8);
                    locals.arrayFunctor.pVftable = BSTArrayBase_IAllocatorFunctor_vftable;
                    if (uiNewIndex != 0xFFFFFFFF)
                    {
                        BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> * pSlot =
                            (BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> *)
                            arTargetQueue.HeapArray.data + uiNewIndex;
                        if (pSlot != nullptr)
                        {
                            pSlot->pPtr = pTimer;
                            if (pTimer != nullptr)
                                _InterlockedIncrement(&pTimer->uiRefCount);
                        }
                        BSTBinaryHeap_MoveUp_BSTSmartPointer(&arTargetQueue, uiNewIndex);
                    }

                    if (pTimer != nullptr)
                    {
                        if (_InterlockedDecrement(&pTimer->uiRefCount) == 0)
                            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(pTimer, 1);   // ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
                    }
                }
                else
                {
                    arDataValid = false;
                    BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                    locals.apLookupCaptures[0] = &locals.uiobjectSaveID;
                    BSScript_ICachedErrorMessage_ctor(&locals.lookupError);
                    locals.lookupError.__vftable = (void *)BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable;
                    locals.lookupError.pCaptures = locals.apLookupCaptures;
                    BSFixedString_ctor(&locals.lookupErrorText);
                    pVM->PostCachedErrorToLogger_2(&locals.lookupError, BSScript::ERR_ERROR);
                    BSFixedString_dtor(&locals.lookupErrorText);
                    BSScript_ICachedErrorMessage_dtor(&locals.lookupError);
                }

                BSScript::Object * pScriptObject = locals.pscriptObject.pPtr;
                if (pScriptObject != nullptr)
                {
                    if (pScriptObject->DecRef() == 0)
                    {
                        pScriptObject->~Object();
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pScriptObject, false);
                    }
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_GameScript_TimerEventHandler_LoadTimer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146ef50  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:171
namespace ns_GameScript_ScriptTimerRelayFunctor_operator_call {
class GameVM;
uint32_t GameScript_ScriptTimerRelayFunctor_operator_call(int64_t *a1,int64_t *a2);
class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_GameVM;

uint32_t GameScript_ScriptTimerRelayFunctor_operator_call(int64_t *a1,int64_t *a2)
{
    int64_t v1;
    int64_t *v2;
    uint32_t v3;
    uint32_t v4;
    float home_10;
    uint32_t home_18;

    v1 = *a2;
    v4 = 1;
    if ((v1 != 0) && (*(int64_t *)(v1 + 0x10) == *a1)) {
        if ((char)a1[2] != '\0') {
            v3 = ((GameVM *)(BSTSingletonSDMBase_pinstanceS_GameVM))->GetCurrentVMGameTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f * 24.0f;
        }
        else {
            v3 = ((GameVM *)(BSTSingletonSDMBase_pinstanceS_GameVM))->GetCurrentVMTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f;
        }
        home_18 = *(uint32_t *)(*a2 + 8);
        v2 = *(int64_t **)(a1[1] + 0x18);
        if (v2 == (int64_t *)0x0) {

            std::_Xbad_function_call();
        }
        v4 = (*(uint32_t (**)(int64_t *, uint32_t *, float *))(*v2 + 0x10))(v2,&home_18,&home_10);
    }
    return v4;
}
}   // namespace ns_GameScript_ScriptTimerRelayFunctor_operator_call

// @f4 0x14146f030  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:220
namespace ns_BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The engine's spin-lock acquire, written out where the compiler inlined it.
template <class T>
struct BSAutoLockInlinePolicy
{
    static __forceinline void Lock(T& arLock)
    {
        uint32_t uiThreadID = GetCurrentThreadId();
        if (arLock.owningThread == uiThreadID) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThreadID;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Variable, 0x10 bytes)
    class Variable
    {
    public:
        Variable() : uiRawType(0) { uiType = 0; pValue = 0; }
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        union {
            uint64_t uiRawType;   // 00
            uint32_t uiType;
        };
        void* pValue;             // 08
    };
}

// the timer's script receiver (intrusively ref-counted)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void FireTimer(uint32_t auiTimerID, BSScript::Variable& arResult);   // 49

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }

    long iRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) pNew->IncRef();
            pObject = pNew;
            if (pOld) pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // src: PC_PDB_2019 (GameScript::TimerEventHandler::WaitingTimer, 0x10 bytes)
        struct WaitingTimer
        {
            WaitingTimer() : uiTimerID(0) {}

            uint32_t uiFireTime;                  // 00
            uint32_t uiTimerID;                   // 04
            BSTSmartPointer<IVirtualMachine> spTarget;   // 08
        };
    }
}

// src: PC_PDB_2019 (BSTBinaryHeap<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTArrayHeapAllocator>, reduced)
class WaitingTimerHeap : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTBinaryHeap_PopImpl_GameScript();   // PopImpl

    GameScript::TimerEventHandler::WaitingTimer& Top() const { return *(GameScript::TimerEventHandler::WaitingTimer*)data; }
};

// the timer queue's shared data (its lock at 20)
struct TimerQueueData
{
    char kHeader[0x20];
    BSSpinLock kLock;   // 20
};

// Fires every waiting timer whose time has come, each outside the queue lock.
void BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call(TimerQueueData* const& arpData, WaitingTimerHeap& arTargetQueue, uint32_t auiTargetTime) throw()
{
    BSScript::Variable noneVarValue;
    GameScript::TimerEventHandler::WaitingTimer topTimer;
    bool bFire;
    do {
        BSSpinLock& kLock = arpData->kLock;
        BSAutoLockInlinePolicy<BSSpinLock>::Lock(kLock);
        bFire = arTargetQueue.size != 0 && (topTimer = arTargetQueue.Top(), topTimer.uiFireTime <= auiTargetTime);
        if (bFire) {
            arTargetQueue.BSTBinaryHeap_PopImpl_GameScript();
        }
        kLock.Unlock();
        if (bFire) {
            topTimer.spTarget->FireTimer(topTimer.uiTimerID, noneVarValue);
        }
    } while (bFire);
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_f46d4e0c_operator_call

// @f4 0x14146f490  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:316
namespace ns_BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call {
struct Source {
    uint32_t count;
    uint32_t secondary;
};

struct BSFixedString {
    ~BSFixedString();
    void* data;
};

struct Capture {
    Source* source;
    uint32_t* argument;
    int32_t* difference;
};

struct CachedErrorMessage {
    void** vtbl;
    Capture* capture;
    uint8_t textStorage[8];
};

struct IVirtualMachine {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(CachedErrorMessage* message, uint32_t code);
};

struct Provider {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    IVirtualMachine* stream;
};

struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* writePointer;
};

struct BSStorage {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, uint32_t* value);

    uint64_t unk08Field;
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

struct State {
    uint8_t* valid;
    Provider* provider;
    BSStorage* storage;
    int32_t operator()(Source* source, uint32_t argument, uint32_t maxDifference) const;
};

extern "C" {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(BSFixedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint32_t size);
uint32_t BSStorage_Write_unsigned_int(BSStorage* storage, uint32_t value);
}

// src: PC_PDB_2019 0x14146f490 (<lambda_a06b4dd02a6c87285d33125163d95084>::operator(); closure type modeled as State)
int32_t State::operator()(Source* source, uint32_t argument, uint32_t maxDifference) const
{
    const State* state = this;
    if (*state->valid != 0) {
        int32_t difference = (int32_t)(source->count - argument);
        int32_t success = 1;

        if (maxDifference != 0) {
            if ((uint32_t)(difference < 0 ? -difference : difference) > maxDifference) {
                CachedErrorMessage message;
                Capture capture;

                capture.source = source;
                capture.argument = &argument;
                capture.difference = &difference;

                IVirtualMachine* stream = state->provider->stream;

                BSScript_ICachedErrorMessage_ctor(&message);
                message.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable;
                message.capture = &capture;
                BSFixedString_ctor(reinterpret_cast<BSFixedString*>(message.textStorage));
                stream->unk1e8(&message, success);
                reinterpret_cast<BSFixedString*>(message.textStorage)->~BSFixedString();
                BSScript_ICachedErrorMessage_dtor(&message);

                difference = 1000;
            }
        }

        BSStorage* storage = state->storage;
        uint32_t valueToWrite = (uint32_t)difference;

        uint32_t result;
        if (storage->UseStreamBuffer != 0 && storage->upStreamBuffer != 0) {
            result = BSStorage_PrepareStreamBuffer(storage, 4);
            if (result == 0) {
                StreamBuffer* buffer = storage->upStreamBuffer;
                uint32_t value = valueToWrite;
                uint32_t* write = buffer->writePointer;
                *write = value;
                ++buffer->writePointer;
            }
        } else {
            result = storage->unk28(4, &valueToWrite);
        }

        *state->valid = (result == 0);

        if (*state->valid != 0) {
            if (BSStorage_Write_unsigned_int(state->storage, source->secondary) != 0)
                success = 0;
        } else {
            success = 0;
        }
        *state->valid = success;
    }
    return *state->valid != 0;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call

// @f4 0x14146f6e0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:382
namespace ns_BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSScript
{
    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);    // 0x3d
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual uint64_t GetSaveHandle(uint64_t aHandle) const;    // 0x08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // a script timer waiting to fire
        class ScriptTimer
        {
        public:
            uint32_t uiRefCount;        // +0x00
            uint32_t uiExpireTime;      // +0x04
            uint32_t uiTimerID;         // +0x08
            uint64_t hObject;           // +0x10

            uint64_t QHandle() const { return hObject; }
        };
    }

    typedef BSTSmartPointer<Internal::ScriptTimer> ScriptTimerPtr;

    class TimerEventHandler
    {
    public:
        uint64_t uiUnk00[3];                                    // +0x00
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // +0x18
    };
}

// the warning about a timer too far from the current time: captures the timer, the time and the difference
struct TimerDeltaLambda
{
    TimerDeltaLambda(const GameScript::ScriptTimerPtr& arspTimer, const uint32_t& aruiTime, const int32_t& ariDelta) : rspTimer(arspTimer), ruiTime(aruiTime), riDelta(ariDelta) {}

    const GameScript::ScriptTimerPtr& rspTimer;
    const uint32_t& ruiTime;
    const int32_t& riDelta;
};

// vftable of the CachedErrorMessageImpl holding the timer delta lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable[];

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) TimerDeltaMessage : public CachedErrorMessageBase
        {
        public:
            explicit TimerDeltaMessage(const TimerDeltaLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const TimerDeltaLambda& rFunctor;   // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

// TimerEventHandler::SaveGame's lambda: writes one timer
struct SaveTimerLambda
{
    BSContainer::ForEachResult BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(const GameScript::ScriptTimerPtr& arspTimer, uint32_t auiCurrentTime, uint32_t auiMaxDelta) const throw();

    bool& rbResult;
    const GameScript::TimerEventHandler* pThis;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoad;
};

// src: PC_PDB_2019 0x14146f6e0
BSContainer::ForEachResult SaveTimerLambda::BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(const GameScript::ScriptTimerPtr& apScript, uint32_t auiCurrentTime, uint32_t auiMaxTime) const throw()
{
    rbResult = rbResult && apScript.pObject != 0;
    if (rbResult)
    {
        int32_t itimeOffset = apScript->uiExpireTime - auiCurrentTime;
        if (auiMaxTime && (uint32_t)abs(itimeOffset) > auiMaxTime)
        {
            TimerDeltaLambda kLambda(apScript, auiCurrentTime, itimeOffset);
            pThis->pVM->PostError(BSScript::Internal::TimerDeltaMessage(kLambda), BSScript::ErrorLogger::kWarning);
            itimeOffset = 1000;
        }
        rbResult = rbResult && rStorage.Write(itimeOffset) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(apScript->uiTimerID) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(rSaveLoad.GetSaveHandle(apScript->QHandle())) == BSStorageDefs::kSuccess;
    }
    return rbResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call

// @f4 0x14146f910  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:330
namespace ns_BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call {
// A pooled, shared string.  src: shared symbol map (class name and assignment), modding community
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* data;
};

// A string that formats into a buffer of its own.
struct FormattedText {
    FormattedText() : text(0), length(0) {}

    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...);
    const char* c_str() const { return text ? text : ""; }

    char buffer[0x400];
    char* text;
    uint32_t length;
};

// The stack a wait offset was computed for.
struct StackWaitTarget {
    uint32_t target;
    uint32_t stackID;
};

// What the warning needs, each by reference.
struct WaitOffsetWarning {
    void BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call(BSFixedString& message) const;

    const StackWaitTarget* stack;
    const uint32_t* current;
    const int32_t* offset;
};

// Writes the warning about a wait offset that is over the maximum.
void WaitOffsetWarning::BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call(BSFixedString& arsError) const
{
    FormattedText serrorBuffer;
    serrorBuffer.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("Wait offset for stack ID %u is over the maximum - forcing to 1 second before save. (Target: %u, "
                       "Current: %u, Offset: %d)",
                       stack->stackID, stack->target, *current, *offset);
    arsError = serrorBuffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call

// @f4 0x14146f9b0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:393
namespace ns_BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call {
extern const char str_Update_offset_for_object_s_is_over_the_m[];
extern const char str_empty[];

namespace BSScript {
class Object {
public:
    void CastToString(char* apBuffer, uint32_t auiSize, bool abIncludeType) const;
};
}

class BSFixedString {
public:
    BSFixedString& operator=(const char* apData);
    const char* data;
};

template <class T>
class FixedLengthMemoryManagementPol {
public:
    T m_cBuffer[1024];
};

template <class T, int N, template <class> class AllocPol>
class BSStringT : public AllocPol<T> {
public:
    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}

    int32_t SPrintF(const char* apFormat, ...);

    const char* c_str() const {
        return pData ? pData : str_empty;
    }

    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad40C;
};

struct TimerEvent {
    uint32_t unk00;
    uint32_t timerId;
    uint64_t unk08;
    BSScript::Object* object;
};

struct TimerErrorFunctor {
    TimerEvent** ppEvent;
    uint32_t* pArg1;
    uint32_t* pArg2;

    void BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x14146f9b0
void TimerErrorFunctor::BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call(BSFixedString& arsError) const {
    char sobjectName[1024];
    (*ppEvent)->object->CastToString(sobjectName, 1024, false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> serrorBuffer;
    serrorBuffer.SPrintF(str_Update_offset_for_object_s_is_over_the_m, sobjectName, (*ppEvent)->timerId, *pArg1, *pArg2);
    arsError = serrorBuffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call

// @f4 0x14146fa70  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:704
namespace ns_BGSGameScriptTimerEventHandler_lambda_0319b62d_operator_call {
struct Object_46fa70;
struct Object2_46fa70;
struct Object3_46fa70;
struct IVirtualMachine;

struct Object_46fa70
{
    void* m0;
};

struct Object2_46fa70
{
    Object3_46fa70* m0;
};

struct Object3_46fa70
{
    uint8_t pad0[0x18];
    IVirtualMachine* m18;
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20_46fa70
{
    void* m0;
    void* m8;
};

extern "C" unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable[1];
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*, Object_46fa70*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);

// src: PC_PDB_2019 0x14146fa70
int BGSGameScriptTimerEventHandler_lambda_0319b62d_operator_call(Object2_46fa70* apArg1, Object_46fa70* apArg2)
{
    void* tmp;
    StackObj20_46fa70 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3_46fa70* value = apArg1->m0;
        tmp = apArg2;
        IVirtualMachine* value2 = value->m18;
        BSScript_ICachedErrorMessage_ctor(&tmp2, apArg2);
        tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;
        tmp2.m8 = &tmp;
        BSFixedString_ctor(tmp3);
        value2->vf61(&tmp2, 0);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_0319b62d_operator_call

// @f4 0x14146fb10  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:724
namespace ns_BGSGameScriptTimerEventHandler_lambda_be1fd3be_operator_call {
struct Object;
struct Object2;
struct Object3;
struct IVirtualMachine;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    IVirtualMachine* m18; // +0x18
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, Object*);
void BSScript_ICachedErrorMessage_dtor(void*);

int BGSGameScriptTimerEventHandler_lambda_be1fd3be_operator_call(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3* value = apArg1->m0;
        tmp = apArg2;
        IVirtualMachine* value2 = value->m18;
        BSScript_ICachedErrorMessage_ctor(&tmp2, apArg2);
        tmp2.m0 = BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;
        tmp2.m8 = &tmp;
        BSFixedString_ctor(tmp3);
        value2->vf61(&tmp2, 0);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_be1fd3be_operator_call

// @f4 0x14146fbb0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:708
namespace ns_BGSGameScriptTimerEventHandler_lambda_7b9ecf76_operator_call {
struct String {
    const char* data;
};

void BSFixedString_operator_shl(String* string, const char* str);

struct Node {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

struct Holder {
    Node* node;
};

struct Context {
    Holder* holder;
};

struct FormatState {
    char unk00[0x400];
    const char* text;
    uint32_t unk404;
};

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern float real_3a83126f;
extern const char str_s_ID_u_2f_seconds_left[];
extern const char str_empty[];

uint32_t GameVM_GetCurrentVMTime(void* value);
void BSScript_Object_CastToString(void* object, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatState* state, const char* format, char* buffer, uint32_t count, ...);

void BGSGameScriptTimerEventHandler_lambda_7b9ecf76_operator_call(Context* context, String* arsMessage)
{
    FormatState smessageBuffer;
    char sobjectName[0x400];

    Node* node = context->holder->node;
    int64_t delta = node->unk04 - GameVM_GetCurrentVMTime(BSTSingletonSDMBase_pinstanceS_GameVM);
    float elapsed = (float)delta * real_3a83126f;

    BSScript_Object_CastToString(context->holder->node->unk10, sobjectName, 0x400, 0);

    smessageBuffer.text = 0;
    smessageBuffer.unk404 = 0;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&smessageBuffer, str_s_ID_u_2f_seconds_left, sobjectName, context->holder->node->unk08, (double)elapsed);

    BSFixedString_operator_shl(arsMessage, smessageBuffer.text != 0 ? smessageBuffer.text : str_empty);
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_7b9ecf76_operator_call

// @f4 0x14146fcb0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:728
namespace ns_BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call {
class ScriptObject;

class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

// Game-side script virtual machine; GameVM_GetCurrentVMGameTime reads its current timer clock.
class GameScriptVM {
public:
    uint32_t GameVM_GetCurrentVMGameTime();
};

extern GameScriptVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern const char str_empty[];  // ""

// Writes the object's display name into buffer.
void BSScript_Object_CastToString(ScriptObject* object, char* buffer, uint32_t bufferSize, uint32_t flags);

// String with 1024 characters of inline storage.
struct FixedString1024 {
    char buffer[1024];
    char* data;      // +0x400
    uint16_t size;   // +0x408
    uint16_t maxSize;

    FixedString1024() : data(0), size(0), maxSize(0) {}
    int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...);
    const char* c_str() const { return data ? data : str_empty; }
};

// Registered script timer.
struct ScriptTimer {
    uint32_t unk00;
    uint32_t expireTime;  // +0x04
    uint32_t timerID;     // +0x08
    uint32_t unk0C;
    ScriptObject* object;  // +0x10
};

// Describes one timer for a listing: object name, id and hours left.
struct TimerDescriber {
    ScriptTimer* const* timer;

    void BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call(BSFixedString& text);
};

void TimerDescriber::BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call(BSFixedString& arsMessage) {
    ScriptTimer* current = *timer;
    float hoursLeft = static_cast<float>(current->expireTime - BSTSingletonSDMBase_pinstanceS_GameVM->GameVM_GetCurrentVMGameTime()) * 0.001f * 24.0f;
    char sobjectName[1024];
    BSScript_Object_CastToString((*timer)->object, sobjectName, sizeof(sobjectName), 0);
    FixedString1024 smessageBuffer;
    smessageBuffer.BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF("\t%s ID: %u - %.2f hours left", sobjectName, (*timer)->timerID, static_cast<double>(hoursLeft));
    arsMessage = smessageBuffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call

// @f4 0x14146fdb0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:776
namespace ns_BGSGameScriptTimerEventHandler_lambda_be00e65b_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void BGSGameScriptTimerEventHandler_lambda_be00e65b_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sTimers:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_be00e65b_operator_call

// @f4 0x14146fe40  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:788
namespace ns_BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call {
extern unsigned char str_empty[];
extern unsigned char str_seconds[];
extern unsigned char str_real_time[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

int BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 fourth2;
    __int64 third2;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)(obj + 0x18) + 0x40);
        value5 = *(__int64*)(obj + 8);
        value6 = *(__int64*)(obj + 0x10);
        value7 = *(__int64*)(ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)str_empty;
        if (value7 != 0) {
            if (BSScript_Object_GetHandle(value7, value4) == value2) {
                if ((unsigned int)BSFixedString_QLength(value5) != 0) {
                    if (BSScript_IsTypeOrParentType(value5, *(__int64*)(ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)str_real_time;
                locals.eighth = ptr;
                locals.sixth = (__int64)str_seconds;
                locals.seventh = (__int64)&value3;
                BSScript_ICachedErrorMessage_ctor(value9);
                locals.first = (__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;
                fourth2 = (__int64)&locals.fourth;
                third2 = (__int64)&locals.third;
                locals.second = fourth2;
                BSFixedString_ctor(third2);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value6, (__int64)&locals, 0);
                BSFixedString_dtor((__int64)&locals.third);
                BSScript_ICachedErrorMessage_dtor((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call

// @f4 0x14146ffb0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:803
namespace ns_BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call {
extern unsigned char str_empty[];
extern unsigned char str_hours[];
extern unsigned char str_game_time[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

int BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 fourth2;
    __int64 third2;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)(obj + 0x18) + 0x40);
        value5 = *(__int64*)(obj + 8);
        value6 = *(__int64*)(obj + 0x10);
        value7 = *(__int64*)(ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)str_empty;
        if (value7 != 0) {
            if (BSScript_Object_GetHandle(value7, value4) == value2) {
                if ((unsigned int)BSFixedString_QLength(value5) != 0) {
                    if (BSScript_IsTypeOrParentType(value5, *(__int64*)(ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)str_game_time;
                locals.eighth = ptr;
                locals.sixth = (__int64)str_hours;
                locals.seventh = (__int64)&value3;
                BSScript_ICachedErrorMessage_ctor(value9);
                locals.first = (__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;
                fourth2 = (__int64)&locals.fourth;
                third2 = (__int64)&locals.third;
                locals.second = fourth2;
                BSFixedString_ctor(third2);
                BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value6, (__int64)&locals, 0);
                BSFixedString_dtor((__int64)&locals.third);
                BSScript_ICachedErrorMessage_dtor((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call

// @f4 0x141470180  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:838
namespace ns_BGSGameScriptTimerEventHandler_lambda_7e5af306_operator_call {
extern const char str_Loaded_wait_offset_for_stack_ID_u_is_ove[];
extern const char str_empty[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void BGSGameScriptTimerEventHandler_lambda_7e5af306_operator_call(Params* object, BSFixedString* arsError)
{
    StringFormatter serrorBuffer;
    serrorBuffer.result = nullptr;
    serrorBuffer.unknown408 = 0;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Loaded_wait_offset_for_stack_ID_u_is_ove, *object->first, *object->second, *object->third);

    *arsError = serrorBuffer.result ? serrorBuffer.result : str_empty;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_7e5af306_operator_call

// @f4 0x141470210  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:850
namespace ns_BGSGameScriptTimerEventHandler_lambda_2a1f1212_operator_call {
extern const char str_Loaded_update_offset_for_stack_ID_u_is_t[];
extern const char str_empty[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void BGSGameScriptTimerEventHandler_lambda_2a1f1212_operator_call(Params* object, BSFixedString* arsError)
{
    StringFormatter serrorBuffer;
    serrorBuffer.result = nullptr;
    serrorBuffer.unknown408 = 0;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Loaded_update_offset_for_stack_ID_u_is_t, *object->first, *object->second, *object->third);

    *arsError = serrorBuffer.result ? serrorBuffer.result : str_empty;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_2a1f1212_operator_call

// @f4 0x1414702a0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:889
namespace ns_BGSGameScriptTimerEventHandler_lambda_92d8ddaf_operator_call {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

extern const char str_empty[];

// A formatted string built in a fixed 1 KB buffer.
struct ScratchString {
    ScratchString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x400];
    const char* data;
    uint32_t length;
};

inline const char* ScratchString::c_str() const { return data ? data : str_empty; }

extern const char str_Loaded_timer_offset_for_s_is_over_the_ma[];
void BSScript_Object_CastToString(void* source, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(ScratchString* string, const char* format, const char* text, uint32_t first, uint32_t second);

struct LabelSource {
    void** owner;
    uint32_t* first;
    uint32_t* second;
};

// Formats the owner's text with the two numbers into label.
void BGSGameScriptTimerEventHandler_lambda_92d8ddaf_operator_call(LabelSource* source, BSFixedString* arsError) {
    char sobjectName[0x400];
    BSScript_Object_CastToString(*source->owner, sobjectName, sizeof(sobjectName), 0);
    ScratchString serrorBuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Loaded_timer_offset_for_s_is_over_the_ma, sobjectName, *source->first, *source->second);
    *arsError = serrorBuffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_92d8ddaf_operator_call

// @f4 0x141470360  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:903
namespace ns_BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call {
extern const char str_Loaded_timer_offset_for_s_is_too_negativ[];
extern const char str_empty[];

class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    void* data;
};

struct FormName;
void BSScript_Object_CastToString(FormName* form, char* buffer, uint32_t size, uint32_t flags);

struct StackString {
    __forceinline StackString() : heap(0), length(0) {}

    __forceinline const char* c_str() const {
        return heap ? heap : str_empty;
    }

    char buffer[0x400];
    char* heap;
    uint32_t length;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(StackString* out, const char* format, ...);

struct NameFormatter {
    void BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call(BSFixedString& out);

    FormName** form;
    const uint32_t* first;
    const uint32_t* second;
};

// Builds the display name into out.
void NameFormatter::BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call(BSFixedString& arsError) {
    char sobjectName[0x400];
    BSScript_Object_CastToString(*form, sobjectName, 0x400, 0);
    StackString serrorBuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Loaded_timer_offset_for_s_is_too_negativ, sobjectName, *first, *second);
    arsError = serrorBuffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call

// @f4 0x141470410  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:922
namespace ns_BGSGameScriptTimerEventHandler_lambda_914ba33a_operator_call {
extern "C" {
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_10[];
    extern const char str_empty[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct FmtBuf {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    FmtBuf() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : str_empty; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* arsError) {
    FmtBuf serrorBuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&serrorBuffer, str_Object_with_save_ID_0x_016I64X_is_missin_10, **a);
    BSFixedString_operator_shl(arsError, serrorBuffer.CStr());
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_914ba33a_operator_call

// @f4 0x141470480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptTimerEventHandler_lambda_8c989522_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptTimerEventHandler_lambda_8c989522_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_8c989522_operator_call

// @f4 0x141470500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptTimerEventHandler_lambda_b3c7e5b4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptTimerEventHandler_lambda_b3c7e5b4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_b3c7e5b4_operator_call

// @f4 0x141470590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptTimerEventHandler_lambda_7878732c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptTimerEventHandler_lambda_7878732c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_7878732c_operator_call

// @f4 0x1414705b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptTimerEventHandler_lambda_7878732c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x141470600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptTimerEventHandler_lambda_e3e7217e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptTimerEventHandler_lambda_e3e7217e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_e3e7217e_operator_call

// @f4 0x141470650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptTimerEventHandler_lambda_e3e7217e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptTimerEventHandler_lambda_e3e7217e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_e3e7217e_helper_func_cdecl

// @f4 0x1414706e0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:71
namespace ns_BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call {
// BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call: builds the description of a script timer ("<prefix><kind> <name> timer (ID n)
// with x.xx <unit> left") into a fixed string.

struct ScriptTimer
{
    unsigned char pad00[0x4];
    unsigned int expiry;
    unsigned int id;
    unsigned char pad0c[0x4];
    void* owner;
};

struct TimerFormatBuffer
{
    char inlineText[0x400];
    char* text;
    unsigned int length;
};

void BSScript_Object_CastToString(void* a_owner, char* a_out, unsigned int a_size, int a_unk);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TimerFormatBuffer* a_buffer, const char* a_format, ...);
void BSFixedString_operator_shl(void* a_out, const char* a_text);

extern float real_3a83126f;

struct TimerMessageCapture
{
    void BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call(void* a_out);

    const char* prefix;
    const char* kind;
    const char* unit;
    unsigned int* now;
    ScriptTimer* timer;
};

void TimerMessageCapture::BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call(void* arMessage)
{
    unsigned int remaining = timer->expiry - *now;
    char objectName[0x400];
    BSScript_Object_CastToString(timer->owner, objectName, 0x400, 0);
    TimerFormatBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s %s timer (ID %u) with %.2f %s left", prefix, objectName, kind, timer->id,
                  static_cast<double>(static_cast<float>(remaining) * real_3a83126f), unit);
    BSFixedString_operator_shl(arMessage, buffer.text ? buffer.text : "");
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call

// @f4 0x1414707f0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:71
namespace ns_BGSGameScriptTimerEventHandler_lambda_5ae28fa0_operator_call {
class BSFixedString {
 const char* pData;
public:BSFixedString& operator=(const char*);
};
template<class T,int Length>class FixedLengthMemoryManagementPol {
protected:T pMemberString[Length];
};
template<class T,int Length,template<class,int>class Policy>class BSStringT:public Policy<T,Length> {
public:T* pString;unsigned short sLen,sMaxLen;
 BSStringT():pString(0),sLen(0),sMaxLen(0){}
 int SPrintF(const char*,...);
 const T* c_str()const;
};
extern const char str_empty[];
template<class T,int Length,template<class,int>class Policy>
const T* BSStringT<T,Length,Policy>::c_str()const{return pString?pString:str_empty;}
namespace BSScript {class Object {public:void CastToString(char*,unsigned int,bool)const;};}
struct TimerRecord {
 unsigned int timerState,expiryTime,timerID;
 BSScript::Object* object;
};
struct TimerDescription {
 const char* prefix;const char* kind;const char* units;
 const unsigned int& currentTime;const TimerRecord& timer;
 void operator()(BSFixedString&)const;
};
// src: PC_PDB_2019 0x1414707f0
// src: reasoned TimerDescription name for the timer-formatting closure
void TimerDescription::operator()(BSFixedString& arMessage)const {
 unsigned int remainingTicks=timer.expiryTime-currentTime;
 float remaining=static_cast<float>(remainingTicks)*0.001f;
 char objectName[1024];
 timer.object->CastToString(objectName,sizeof(objectName),false);
 BSStringT<char,1024,FixedLengthMemoryManagementPol> buffer;
 buffer.SPrintF("%s%s %s timer (ID %u) with %.2f %s left",prefix,objectName,kind,timer.timerID,static_cast<double>(remaining*24.0f),units);
 arMessage=buffer.c_str();
}
}   // namespace ns_BGSGameScriptTimerEventHandler_lambda_5ae28fa0_operator_call

// @f4 0x141470900  bscore/bstbinaryheap.inl:204
namespace ns_BSTBinaryHeap_ConditionalRemoveImpl {
namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    volatile long uiRefCount;
    uint32_t uiTimerId;
    uint64_t uiFireTime;
    const void* pObject;
};
}
namespace TimerEventHandler {
struct ScriptTimerCompare {};
}
namespace {
struct RemoveTimerItemWithObjectFunctor {
    const void* pObject;
    bool operator()(const GameScript::Internal::ScriptTimer* apTimer) const {
        return apTimer->pObject == pObject;
    }
};
}
}

extern "C" void* GameScript_Internal_ScriptTimer_scalar_deleting_dtor(GameScript::Internal::ScriptTimer* apTimer, uint32_t auiFlags);
uint32_t BSTBinaryHeap_MoveDown_BSTSmartPointer(void* apHeap, uint32_t auiIndex);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(apPtr, 1);
        }
    }
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pPtr) {
            RM<T>::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    void Swap(BSTSmartPointer& arOther) {
        T* pTemp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTemp;
    }
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    uint32_t QSize() const { return size; }
    bool IsValidIndex(uint32_t auiIndex) const {
        if (auiIndex < size) {
            return true;
        }
        return false;
    }
    void PopBack() {
        (*this)[size - 1].~T();
        --size;
    }
};

template <class T, class Compare, class Allocator = BSTArrayHeapAllocator>
class BSTBinaryHeap : public Compare {
public:
    BSTArray<T, Allocator> HeapArray;

    template <class Functor>
    uint32_t ConditionalRemoveImpl(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x141470900
template <class T, class Compare, class Allocator>
template <class Functor>
uint32_t BSTBinaryHeap<T, Compare, Allocator>::ConditionalRemoveImpl(const Functor& arFunctor)
{
    uint32_t uiRemoved = 0;
    for (uint32_t uiIndex = 0; HeapArray.IsValidIndex(uiIndex); ++uiIndex) {
        if (arFunctor(HeapArray[uiIndex])) {
            uint32_t uiLast = HeapArray.QSize() - 1;
            if (uiIndex == uiLast) {
                HeapArray.PopBack();
                ++uiRemoved;
                continue;
            }
            HeapArray[uiIndex].Swap(HeapArray[uiLast]);
            HeapArray.PopBack();
            BSTBinaryHeap_MoveDown_BSTSmartPointer(this, uiIndex);
            ++uiRemoved;
        }
    }
    return uiRemoved;
}

template uint32_t BSTBinaryHeap<
    BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
    GameScript::TimerEventHandler::ScriptTimerCompare,
    BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameScript::RemoveTimerItemWithObjectFunctor>(
        const GameScript::RemoveTimerItemWithObjectFunctor& arFunctor);
}   // namespace ns_BSTBinaryHeap_ConditionalRemoveImpl

// @f4 0x141470a60  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:65
namespace ns_GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_5d47a03d {
extern "C" {
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
uint32_t BSFixedString_QLength(void*) throw();
uint64_t BSScript_Object_GetHandle(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, int) throw();
bool BSScript_IsTypeOrParentType(void*, void*) throw();
}

extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable[];

struct ScriptTimer
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_5d47a03d(ScriptTimer* self, void* apLinePrefix, void* apType, void* apUnits, uint64_t aObject, void* aScriptName, void* arLogger, void* aTimeConversion)
{
    if (self->owner != 0 && BSScript_Object_GetHandle(self->owner) == aObject)
    {
        if (BSFixedString_QLength(aScriptName) == 0 || BSScript_IsTypeOrParentType(aScriptName, self->owner) != 0)
        {
            Locals locals;
            void* arg8Value = aTimeConversion;

            locals.capture.arg2 = apLinePrefix;
            locals.capture.arg3 = apType;
            locals.capture.arg4 = apUnits;
            locals.capture.arg1 = self;
            locals.capture.arg8 = arg8Value;

            BSScript_ICachedErrorMessage_ctor(locals.message);
            *(const void**)(locals.message) = BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;
            *(void**)(locals.message + 8) = &locals.capture;
            BSFixedString_ctor(locals.name);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, locals.message, 0);
            BSFixedString_dtor(locals.name);
            BSScript_ICachedErrorMessage_dtor(locals.message);
        }
    }
}
}   // namespace ns_GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_5d47a03d

// @f4 0x141470b60  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:65
namespace ns_GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_db3fb666 {
extern "C" {
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
uint32_t BSFixedString_QLength(void*) throw();
uint64_t BSScript_Object_GetHandle(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, int) throw();
bool BSScript_IsTypeOrParentType(void*, void*) throw();
}

extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable[];

struct ScriptTimer
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_db3fb666(ScriptTimer* self, void* apLinePrefix, void* apType, void* apUnits, uint64_t aObject, void* aScriptName, void* arLogger, void* aTimeConversion)
{
    if (self->owner != 0 && BSScript_Object_GetHandle(self->owner) == aObject)
    {
        if (BSFixedString_QLength(aScriptName) == 0 || BSScript_IsTypeOrParentType(aScriptName, self->owner) != 0)
        {
            Locals locals;
            void* arg8Value = aTimeConversion;

            locals.capture.arg2 = apLinePrefix;
            locals.capture.arg3 = apType;
            locals.capture.arg4 = apUnits;
            locals.capture.arg1 = self;
            locals.capture.arg8 = arg8Value;

            BSScript_ICachedErrorMessage_ctor(locals.message);
            *(const void**)(locals.message) = BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;
            *(void**)(locals.message + 8) = &locals.capture;
            BSFixedString_ctor(locals.name);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, locals.message, 0);
            BSFixedString_dtor(locals.name);
            BSScript_ICachedErrorMessage_dtor(locals.message);
        }
    }
}
}   // namespace ns_GameScript_Internal_ScriptTimer_DumpToLogIfMatches_lambda_db3fb666

// @f4 0x141470c60  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_GameScript_Internal_ScriptTimer_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141470cb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_GameScript_Internal_ScriptTimer_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_GameScript_Internal_ScriptTimer_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_GameScript_Internal_ScriptTimer_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x141470d10  bscore/bstbinaryheap.inl:239
namespace ns_BSTBinaryHeap_FindImpl_BSTSmartPointer {
namespace BSScript {
    struct Object;
}

extern "C" void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(void* pTimer, unsigned int flags);

namespace GameScript {
    namespace Internal {
        struct ScriptTimer { // src: PDB 1.10.155
            volatile long refCount;
            uint32_t uiTargetTime;
            uint32_t uiTimerID;
            const BSScript::Object* pObject;
        };
    }
}

template <class T>
struct BSTSmartPointer { // src: PDB 1.10.155
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.pPtr;
        T* oldPtr = pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            pPtr = newPtr;
            if (oldPtr) {
                if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                    GameScript_Internal_ScriptTimer_scalar_deleting_dtor(oldPtr, 1);
                }
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
};

namespace GameScript {
    struct FindTimerItemWithObjectAndIDFunctor { // src: PDB 1.10.155
        const BSScript::Object* TargetObj;
        uint32_t uiTimerID;
        bool bFound;

        bool operator()(const BSTSmartPointer<Internal::ScriptTimer>& timer) {
            bool match = (timer->pObject == TargetObj && timer->uiTimerID == uiTimerID);
            bFound = bFound || match;
            return match;
        }
    };
}

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* entries() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return entries()[i]; }
};

struct BSTBinaryHeap { // src: PDB 1.10.155
    BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer>> HeapArray;

    bool FindImpl(
        GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
        BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement);
};

// BSTBinaryHeap::FindImpl // src: PDB 1.10.155
bool BSTBinaryHeap::FindImpl(
    GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
    BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement)
{
    uint32_t foundIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < HeapArray.size && foundIndex == (uint32_t)-1; ++i) {
        if (arFunctor(HeapArray[i])) {
            foundIndex = i;
        }
    }

    bool found = (foundIndex != (uint32_t)-1);
    if (found) {
        *arElement = HeapArray[foundIndex];
    }
    return found;
}
}   // namespace ns_BSTBinaryHeap_FindImpl_BSTSmartPointer

// @f4 0x141470e30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_0319b62d {
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;

class IVirtualMachine {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void Log(void* msg, uint32_t sev) throw();
};

struct TimerEventHandler {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t rGameVM;
    IVirtualMachine* pVM;
};

struct Param2 {
    TimerEventHandler* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* func;
    const char* str;
};

int BSTArray_ForEach_lambda_0319b62d(PtrArray* arr, Param2* functor)
{
    for (void*& item : *arr) {
        if (item) {
            void* lam = &item;
            IVirtualMachine* logger = functor->holder->pVM;
            CachedErrorMessage msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.vtbl = &BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;
            msg.func = &lam;
            BSFixedString_ctor(&msg.str);
            logger->Log(&msg, 0);
            BSFixedString_dtor(&msg.str);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_0319b62d

// @f4 0x141470f00  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_4a5d0a47 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_4a5d0a47(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_4a5d0a47(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(functor->unknown000, element, *functor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_4a5d0a47

// @f4 0x141470f90  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_69e0c315 {
struct Item;
struct VisitContext;

struct Visitor
{
    VisitContext* context;
    const uint32_t* mode;
};

uint32_t BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(VisitContext* context, Item* const* item, uint32_t mode, void* output);

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t BSTArray_ForEach_lambda_69e0c315(Visitor* visitor);
};

uint32_t ItemArray::BSTArray_ForEach_lambda_69e0c315(Visitor* functor)
{
    Item** current = GetIterator(0);
    Item** end = GetIterator(count);
    uint32_t result = 1;
    while (current != end)
    {
        result = BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(functor->context, current, *functor->mode, 0);
        if (result != 1)
            break;
        ++current;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_69e0c315

// @f4 0x141471020  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_94ff71a3 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_94ff71a3(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_94ff71a3

// @f4 0x1414710a0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a8c9ec5a {
struct Visitor
{
    void* context;
    int* value;
};

int BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(void* context, void** item, int value, uint32_t flags);

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_a8c9ec5a(Visitor* visitor);
};

int ItemList::BSTArray_ForEach_lambda_a8c9ec5a(Visitor* functor)
{
    void** it = begin();
    void** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(functor->context, it, *functor->value, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a8c9ec5a

// @f4 0x141471130  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_b55d5a49 {
struct Element
{
    char bytes[0x10];
};

struct Context
{
    void* owner;                // 0x00
    uint32_t* key;             // 0x08
};

int BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(void* owner, Element* element, uint32_t key, void* extra);

struct ElementList
{
    Element* data;    // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_b55d5a49(Context* context);
};

// Visits every element; stops at the first result other than 1 and returns it.
int ElementList::BSTArray_ForEach_lambda_b55d5a49(Context* functor)
{
    Element* it = begin();
    Element* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(functor->owner, it, *functor->key, 0);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b55d5a49

// @f4 0x1414711c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_bab57426 {
struct ArrayItem;

struct ItemVisitor {
    int BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call(ArrayItem* const& item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ArrayItem** begin() {
        ArrayItem** first = 0;
        if (size)
            first = static_cast<ArrayItem**>(data);
        return first;
    }
    ArrayItem** end() {
        ArrayItem** last = 0;
        if (size)
            last = static_cast<ArrayItem**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_lambda_bab57426(ItemVisitor& visitor);
};

// Visits every item until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_lambda_bab57426(ItemVisitor& functor) {
    int result = 1;
    for (ArrayItem*& item : *this) {
        result = functor.BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_bab57426

// @f4 0x141471240  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_be1fd3be {
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable[];

class IVirtualMachine {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void Log(void*, int) throw();
};

struct TimerEventHandler {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t rGameVM;
    IVirtualMachine* pVM;
};

struct Functor {
    TimerEventHandler* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* lambda;
    const char* text;
};

int BSTArray_ForEach_lambda_be1fd3be(PtrArray* arr, Functor* functor)
{
    void** item = arr->begin();
    void** end = arr->end();
    void* vt = BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;
    for (; item != end; ++item) {
        if (*item) {
            void** savedItem = item;
            IVirtualMachine* logger = functor->holder->pVM;
            CachedErrorMessage msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.vtbl = vt;
            msg.lambda = &savedItem;
            BSFixedString_ctor(&msg.text);
            logger->Log(&msg, 0);
            BSFixedString_dtor(&msg.text);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_be1fd3be

// @f4 0x141471310  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e1dcbef6 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_e1dcbef6(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_e1dcbef6(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(functor->unknown000, element, *functor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e1dcbef6

// @f4 0x1414713a0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ScriptTimerRelayFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int GameScript_ScriptTimerRelayFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_ScriptTimerRelayFunctor(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = GameScript_ScriptTimerRelayFunctor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ScriptTimerRelayFunctor

// @f4 0x1414714c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5ae28fa0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_5ae28fa0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5ae28fa0

// @f4 0x141471540  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_a066242f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_a066242f(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_a066242f

// @f4 0x1414715c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_be00e65b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_be00e65b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_be00e65b

// @f4 0x141471640  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_18 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_18

// @f4 0x1414716c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2a1f1212 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2a1f1212

// @f4 0x141471740  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2f99d02b {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2f99d02b

// @f4 0x1414717c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7b9ecf76 {
// The engine's cached error message: a base error object, the script value the
// message was built from, and a reference-counted payload.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable at 0x142db5980)
struct CachedErrorMessageImpl {
    void* vtable;     // 0x00
    void* payload;    // 0x08
    void* reference;  // 0x10
};

// The receiver of the message: its vtable pointer, with the reporting entry at
// +0x1e8.  src: reasoned name (BSScript error sink)
struct BSReportTargetVtbl {
    uint8_t pad000[0x1E8];                                            // 0x000
    void (__fastcall* report)(void* self, void* message, uint32_t code);  // 0x1E8
};

struct BSReportTarget {
    BSReportTargetVtbl* vtbl;  // 0x00
};

// The derived vtable of CachedErrorMessageImpl for this call site.
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable[];

extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);  // ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);  // ICachedErrorMessage dtor
extern "C" void BSFixedString_ctor(void* reference);  // payload ctor
extern "C" void BSFixedString_dtor(void* reference);  // payload dtor

// Builds a cached error message for a script value and reports it through the
// receiver's vtable slot +0x1e8.  src: reasoned name (RTTI:
// BSScript::Internal::CachedErrorMessageImpl at the vtable load)
void BSScript_ReportCachedErrorMessage(BSReportTarget* self, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.payload = aFunctorOrString;
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;
    BSFixedString_ctor(&message.reference);

    self->vtbl->report(self, &message, aSeverity);

    BSFixedString_dtor(&message.reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7b9ecf76

// @f4 0x141471840  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7e5af306 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7e5af306

// @f4 0x1414718c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_914ba33a {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_914ba33a

// @f4 0x141471940  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_92d8ddaf {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_92d8ddaf

// @f4 0x1414719c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9bb0063a {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9bb0063a

// @f4 0x141471a40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad594db7 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad594db7

// @f4 0x141471ac0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_f81463f1 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_f81463f1

// @f4 0x141471b40  bssystem/BSStorage.h:177
namespace ns_BSStorage_Read_int {
class BSStorage {
public:
    virtual void Slot00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(unsigned int size, void* buffer);
};

// src: reasoned; reads a 32-bit value through slot 4 and stores it in *result on success; returns the read status. Name unknown.
int BSStorage_Read_int(BSStorage* stream, unsigned int* arkValue)
{
    unsigned int value;
    int error = stream->Read(4, &value);
    if (error == 0) {
        *arkValue = value;
    }
    return error;
}
}   // namespace ns_BSStorage_Read_int

// @f4 0x141471b80  bscore/bstbinaryheap.inl:172
namespace ns_BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer {
// A script timer's intrusive reference count and the two fields the search compares.
namespace GameScript {
namespace Internal {
struct ScriptTimer {
    volatile long refCount;
    uint32_t reserved0;
    uint32_t id;
    uint32_t reserved1;
    void* object;
};
}
}

using GameScript::Internal::ScriptTimer;

struct FindTimerItemWithObjectAndIDFunctor {
    void* object;
    uint32_t id;
    mutable bool found;
};

struct ScriptTimerHeap {
    ScriptTimer** items;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

extern "C" void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(ScriptTimer* timer, int flags);
extern "C" void BSTBinaryHeap_MoveDown_BSTSmartPointer(ScriptTimerHeap* heap, uint32_t index);

// Drop one intrusive reference to a timer, destroying it when the count reaches zero.
static inline void ReleaseTimer(ScriptTimer* timer)
{
    if (timer && _InterlockedDecrement(&timer->refCount) == 0)
        GameScript_Internal_ScriptTimer_scalar_deleting_dtor(timer, 1);
}

bool BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer(ScriptTimerHeap* heap, const FindTimerItemWithObjectAndIDFunctor& arFunctor)
{
    bool removed = false;

    for (uint32_t index = 0; index < heap->size; ++index) {
        ScriptTimer* const timer = heap->items[index];
        const bool matches = timer->object == arFunctor.object && timer->id == arFunctor.id;
        arFunctor.found = arFunctor.found || matches;
        if (!matches)
            continue;

        const uint32_t last = heap->size - 1;
        if (index == last) {
            ReleaseTimer(heap->items[last]);
            --heap->size;
        } else {
            ScriptTimer** const slot = &heap->items[index];
            ScriptTimer** const lastSlot = &heap->items[last];
            ScriptTimer* const displaced = *slot;
            ScriptTimer* const moved = *lastSlot;
            *slot = moved;
            *lastSlot = displaced;
            ReleaseTimer(heap->items[heap->size - 1]);
            --heap->size;
            BSTBinaryHeap_MoveDown_BSTSmartPointer(heap, index);
        }
        index = heap->size;
        removed = true;
    }
    return removed;
}
}   // namespace ns_BSTBinaryHeap_RemoveAtImpl_BSTSmartPointer

// @f4 0x141471c90  bssystem/BSStorage.h:244
namespace ns_BSStorage_Write_int {
namespace BSStorageDefs {
enum ErrorCode { kNoError = 0 };

struct StreamBuffer {
  char pad_00[0x10];
  char* cursor;
};
}  // namespace BSStorageDefs

// src: PC_PDB_2019 0x141471c90
class BSStorage;
BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* self, unsigned int size);

class BSStorage {
 public:
  virtual ~BSStorage() {}
  virtual void GetSize() {}
  virtual void GetPosition() {}
  virtual void Seek() {}
  virtual void Read() {}
  virtual BSStorageDefs::ErrorCode WriteBytes(unsigned int size, const void* data);

  BSStorageDefs::ErrorCode Write(int akValue);

  void* pad_08;
  BSStorageDefs::StreamBuffer* upStreamBuffer;
  bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage::Write(int akValue) {
  if (UseStreamBuffer && upStreamBuffer) {
    BSStorageDefs::ErrorCode result = BSStorage_PrepareStreamBuffer(this, sizeof(int));
    if (result == BSStorageDefs::kNoError) {
      BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
      *reinterpret_cast<int*>(buffer->cursor) = akValue;
      buffer->cursor += sizeof(int);
    }
    return result;
  }
  return WriteBytes(sizeof(int), &akValue);
}
}   // namespace ns_BSStorage_Write_int

// @f4 0x141471d00  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_TimerEventHandler {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ctor_TimerEventHandler

// @f4 0x141471d60  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_ScriptTimer {
struct BSTArray_ctor_ScriptTimer_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: initialises the heap allocator and array base, then reserves room for the requested count of 8-byte items.
BSTArray_ctor_ScriptTimer_Array* BSTArray_ctor_ScriptTimer(BSTArray_ctor_ScriptTimer_Array* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_ctor_ScriptTimer

// @f4 0x141471de0  bscore/bstbinaryheap.inl:42
namespace ns_BSTBinaryHeap_ctor_WaitingTimer {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTBinaryHeap_ctor_WaitingTimer

// @f4 0x141471e40  bscore/bstbinaryheap.inl:42
namespace ns_BSTBinaryHeap_ctor_BSTSmartPointer {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTBinaryHeap_ctor_BSTSmartPointer(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTBinaryHeap_ctor_BSTSmartPointer

// @f4 0x141471ea0  bscore/bstbinaryheap.h:143
namespace ns_BSTDefaultBinaryHeap_ctor_WaitingTimer {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTDefaultBinaryHeap_ctor_WaitingTimer

// @f4 0x141471f00  bscore/bstbinaryheap.h:143
namespace ns_BSTDefaultBinaryHeap_ctor_BSTSmartPointer {
// A heap-allocated array of 8-byte elements: the allocator block first, then
// the element count.  src: reasoned name (0x18-byte array object)
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Constructs an empty array and reserves room for capacity pointers.
// src: reasoned name (array construction with an initial capacity)
PointerArray* PointerArray_Construct(PointerArray* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(&self->alloc);
    BSTArrayBase_ctor(&self->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    BSTArrayBase_InitialReserve(&self->base, functor, aiReserveSize, sizeof(void*));
    return self;
}
}   // namespace ns_BSTDefaultBinaryHeap_ctor_BSTSmartPointer

// @f4 0x141471f60  bscore/bstpriorityqueue.h:91
namespace ns_BSTPriorityQueue_ctor_WaitingTimer {
// One element of the array: two words.  src: reasoned name
struct ArrayEntry
{
    void* key;
    void* value;
};

// BSTArray<ArrayEntry, BSTArrayHeapAllocator>
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for capacity elements.
EntryArray* BSTPriorityQueue_ctor_WaitingTimer(EntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(ArrayEntry));
    return array;
}
}   // namespace ns_BSTPriorityQueue_ctor_WaitingTimer

// @f4 0x141471fc0  bscore/bstpriorityqueue.h:91
namespace ns_BSTPriorityQueue_ctor_BSTSmartPointer {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTPriorityQueue_ctor_BSTSmartPointer(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTPriorityQueue_ctor_BSTSmartPointer

// @f4 0x1414720d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_ctor

// @f4 0x141472110  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_ctor

// @f4 0x141472150  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_ctor

// @f4 0x141472190  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_ctor

// @f4 0x1414721d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_ctor

// @f4 0x141472210  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_ctor

// @f4 0x141472250  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_ctor

// @f4 0x141472290  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_ctor

// @f4 0x1414722d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_ctor

// @f4 0x141472310  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_ctor

// @f4 0x141472350  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_ctor

// @f4 0x141472390  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_ctor

// @f4 0x1414723f0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:43
void BSScript_Object_IncRef(void* object);

struct Record {
    unsigned int state;  // 00
    int a;               // 04
    int b;               // 08
    unsigned int unk0c;  // 0c
    void* object;        // 10
};

// src: reasoned; fills the record and takes a reference on the object (BSScript_Object_IncRef), returning the record. Name unknown.
Record* GameScript_Internal_ScriptTimer_ctor(Record* record, int a, int b, void* const* object)
{
    record->state = 0;
    record->a = a;
    record->b = b;
    record->object = *object;
    if (*object) {
        BSScript_Object_IncRef(*object);
    }
    return record;
}

// @f4 0x1414724a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TimerEventHandler {
namespace BSScript {

// Script virtual machine: vtable first, then the intrusive reference count.  // src: PDB 1.10.155
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    long uiRefCount;
};

} // namespace BSScript

// Intrusive smart pointer: releases the object when the last reference goes away.  // src: PDB 1.10.155
template <typename T>
struct BSTSmartPointer {
    T* pPtr;

    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p != nullptr && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

// One queued script timer: when it fires, which stack owns it, and the VM it calls back.  // src: PDB 1.10.155
struct WaitingTimer {
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>.  // src: PDB 1.10.155
struct WaitingTimerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_dtor_TimerEventHandler();
};

extern "C" {
void BSTArrayBase_dtor(void* self);  // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void* self);  // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void* self);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
}

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void WaitingTimerArray::BSTArray_dtor_TimerEventHandler()
{
    if (allocator.data != nullptr)
    {
        uint32_t iSize = base.size;
        if (iSize != 0)
        {
            WaitingTimer* pTimer = (WaitingTimer*)allocator.data;
            unsigned __int64 i = iSize;
            do
            {
                pTimer->~WaitingTimer();
                ++pTimer;
            } while (--i != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&allocator);
        base.size = 0;
    }

    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_dtor_TimerEventHandler

// @f4 0x141472520  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ScriptTimer {
// The reference-counted element type; its count sits in the first dword.  src: reasoned name
struct RefCounted {
    volatile long refCount;  // 0x00
};

// The array: the heap allocator first, the element count behind it.  src: reasoned name
struct RefArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern "C" void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(RefCounted* object, int flags);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

// Releases every element, frees the block and destroys the base and allocator parts.  src: reasoned name
void RefArray_Destroy(RefArray* self)
{
    if (self->allocator.data != NULL) {
        RefCounted** cursor = (RefCounted**)self->allocator.data;
        uint32_t count = self->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefCounted* item = *cursor;
            if (item != NULL && _InterlockedDecrement(&item->refCount) == 0)
                GameScript_Internal_ScriptTimer_scalar_deleting_dtor(item, 1);
            ++cursor;
        }
        self->allocator.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_ScriptTimer

// @f4 0x141472670
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_dtor

// @f4 0x141472690
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_dtor

// @f4 0x1414726b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_dtor

// @f4 0x1414726d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_dtor

// @f4 0x1414726f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_dtor

// @f4 0x141472710
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_dtor

// @f4 0x141472730
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_dtor

// @f4 0x141472750
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_dtor

// @f4 0x141472770
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_dtor

// @f4 0x141472790
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_dtor

// @f4 0x1414727b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_dtor

// @f4 0x1414727d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_dtor

// @f4 0x1414727f0
namespace ns_GameScript_Internal_ScriptTimer_dtor {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct ScriptTimer {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void GameScript_Internal_ScriptTimer_dtor(ScriptTimer* self)
{
    void* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(p) != 0) {
        return;
    }
    BSScript_Object_dtor(p);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_GameScript_Internal_ScriptTimer_dtor

// @f4 0x141472870  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler(RefPointer* target, RefPointer* aRhs)
{
    RefObject* newPointer = aRhs->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                GameScript_Internal_ScriptTimer_scalar_deleting_dtor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler

// @f4 0x1414728b0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler_2 {
void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler_2(RefPtr* self, void* apRhs)
{
    void* rcx = self->target;
    if (apRhs != rcx) {
        if (apRhs != 0) {
            _InterlockedIncrement((long*)apRhs);
        }
        self->target = apRhs;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                GameScript_Internal_ScriptTimer_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_ScriptTimer_BGSGameScriptTimerEventHandler_2

// @f4 0x1414728f0
namespace ns_GameScript_TimerEventHandler_WaitingTimer_operator_assign {
struct IVirtualMachine {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Obj {
    uint32_t field0;
    uint32_t field4;
    IVirtualMachine* ptr8;
};

extern "C" Obj* GameScript_TimerEventHandler_WaitingTimer_operator_assign(Obj* self, Obj* src)
{
    self->field0 = src->field0;
    self->field4 = src->field4;
    IVirtualMachine* incoming = src->ptr8;
    IVirtualMachine* current = self->ptr8;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr8 = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    return self;
}
}   // namespace ns_GameScript_TimerEventHandler_WaitingTimer_operator_assign

// @f4 0x141472a40  VC/functional:516
namespace ns_std_Func_class_operator_call_BSContainer_uint {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

class Callable {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(int* first, float* second);
};

struct Function {
    char unk00[0x18];
    Callable* impl;  // 18
};

// src: reasoned (std::function<R(int, float)> call operator): calls the held callable, or throws bad_function_call. Name unknown.
void* std_Func_class_operator_call_BSContainer_uint(const Function* function, int _Vx0, float _Vx1)
{
    Callable* impl = function->impl;
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->Slot02(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSContainer_uint

// @f4 0x141472ad0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_ScriptTimer {
extern "C" void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct
{
    long* refCount;
};

extern "C" BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct* BSTSmartPointer_scalar_deleting_dtor_ScriptTimer(BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(rc, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_ScriptTimer

// @f4 0x141472b40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2a1f1212 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2a1f1212 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2a1f1212* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2a1f1212* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2a1f1212* CachedErrorMessageImpl_2a1f1212::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2a1f1212

// @f4 0x141472bb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2f99d02b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2f99d02b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2f99d02b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2f99d02b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2f99d02b* CachedErrorMessageImpl_2f99d02b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2f99d02b

// @f4 0x141472c20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5ae28fa0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5ae28fa0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5ae28fa0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5ae28fa0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5ae28fa0* CachedErrorMessageImpl_5ae28fa0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5ae28fa0

// @f4 0x141472c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7b9ecf76 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7b9ecf76 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7b9ecf76* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7b9ecf76* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7b9ecf76* CachedErrorMessageImpl_7b9ecf76::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7b9ecf76

// @f4 0x141472d00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7e5af306 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7e5af306 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7e5af306* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7e5af306* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7e5af306* CachedErrorMessageImpl_7e5af306::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7e5af306

// @f4 0x141472d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_914ba33a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_914ba33a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_914ba33a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_914ba33a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_914ba33a* CachedErrorMessageImpl_914ba33a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_914ba33a

// @f4 0x141472de0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_92d8ddaf {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_92d8ddaf {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_92d8ddaf* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_92d8ddaf* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_92d8ddaf* CachedErrorMessageImpl_92d8ddaf::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_92d8ddaf

// @f4 0x141472e50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9bb0063a {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9bb0063a395270cebfdcc140d6668582>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9bb0063a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9bb0063a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9bb0063a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9bb0063a* CachedErrorMessageImpl_9bb0063a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9bb0063a::~CachedErrorMessageImpl_9bb0063a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9bb0063a

// @f4 0x141472ec0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a066242f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_a066242f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_a066242f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_a066242f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_a066242f* CachedErrorMessageImpl_a066242f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a066242f

// @f4 0x141472f30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad594db7 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ad594db7 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ad594db7* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ad594db7* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ad594db7* CachedErrorMessageImpl_ad594db7::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad594db7

// @f4 0x141472fa0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_be00e65b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_be00e65b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_be00e65b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_be00e65b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_be00e65b* CachedErrorMessageImpl_be00e65b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_be00e65b

// @f4 0x141473010
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f81463f1 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f81463f1 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f81463f1* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f81463f1* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f81463f1* CachedErrorMessageImpl_f81463f1::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f81463f1

// @f4 0x141473080
namespace ns_GameScript_Internal_ScriptTimer_scalar_deleting_dtor {
struct ScriptTimer;

struct ScriptTimer
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*, int);

ScriptTimer* GameScript_Internal_ScriptTimer_scalar_deleting_dtor(ScriptTimer* apArg1, int apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        int result = BSScript_Object_DecRef(apArg1->m10, apArg2);
        if (result == 0)
        {
            BSScript_Object_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value6 = value;
    }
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
}   // namespace ns_GameScript_Internal_ScriptTimer_scalar_deleting_dtor

// @f4 0x141473130
namespace ns_GameScript_TimerEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_TimerEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_TimerEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_TimerEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_TimerEventHandler_scalar_deleting_dtor

// @f4 0x141473190
namespace ns_GameScript_TimerEventHandler_WaitingTimer_scalar_deleting_dtor {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct IVirtualMachine
{
    virtual void DeleteThis(unsigned int a_flags);
    long uiRefCount;
};

struct WaitingTimer
{
    void* owner;
    IVirtualMachine* pVM;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

WaitingTimer* GameScript_TimerEventHandler_WaitingTimer_scalar_deleting_dtor(WaitingTimer* a_this, unsigned int a_flags)
{
    IVirtualMachine* object = a_this->pVM;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_GameScript_TimerEventHandler_WaitingTimer_scalar_deleting_dtor

// @f4 0x141473210  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TimerEventHandler {
struct Object;
struct WaitingTimer;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct WaitingTimer
{
	unsigned int u0;
	unsigned int u4;
	IVirtualMachine* p8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	IVirtualMachine* p8;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_Add_TimerEventHandler(Object* apThis, WaitingTimer* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->u4 = aValue->u4;
	v2->p8 = aValue->p8;
	IVirtualMachine* v3 = aValue->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_TimerEventHandler

// @f4 0x141473290  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ScriptTimer {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class ScriptTimer : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_ScriptTimerPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_ScriptTimerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_ScriptTimerPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_ScriptTimerPtrArray::Add(const GameScript_Internal_ScriptTimerPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_ScriptTimerPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_ScriptTimerPtr*>(data)[index]) GameScript_Internal_ScriptTimerPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ScriptTimer

// @f4 0x141473300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TimerEventHandler {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_TimerEventHandler_WaitingTimerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TimerEventHandler

// @f4 0x141473340  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ScriptTimer {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ScriptTimer

// @f4 0x141473390  bscore/bstbinaryheap.inl:411
namespace ns_BSTBinaryHeap_AdjustPriorityHelper_BSTSmartPointer {
struct Container
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

uint32_t BSTBinaryHeap_MoveUp_BSTSmartPointer();
void BSTBinaryHeap_MoveDown_BSTSmartPointer(Container* container, uint32_t index);

bool BSTBinaryHeap_AdjustPriorityHelper_BSTSmartPointer(Container* container, uint32_t auiHeapPosition)
{
    if (auiHeapPosition < container->unknown010)
    {
        if (BSTBinaryHeap_MoveUp_BSTSmartPointer() == auiHeapPosition)
            BSTBinaryHeap_MoveDown_BSTSmartPointer(container, auiHeapPosition);
        return true;
    }
    return false;
}
}   // namespace ns_BSTBinaryHeap_AdjustPriorityHelper_BSTSmartPointer

// @f4 0x1414733e0  bscore/bstbinaryheap.inl:270
namespace ns_BSTBinaryHeap_AdjustPriorityImpl_BSTSmartPointer {
struct List
{
    void** data;            // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

uint32_t BSTBinaryHeap_MoveUp_BSTSmartPointer(List* list, uint32_t index);
void BSTBinaryHeap_MoveDown_BSTSmartPointer(List* list, uint32_t index);

bool BSTBinaryHeap_AdjustPriorityImpl(List* list, void** arElement)
{
    uint32_t index = (uint32_t)-1;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count && index == (uint32_t)-1; ++i)
    {
        if (list->data[i] == *arElement)
            index = i;
    }
    if (index < count)
    {
        if (BSTBinaryHeap_MoveUp_BSTSmartPointer(list, index) == index)
            BSTBinaryHeap_MoveDown_BSTSmartPointer(list, index);
        return true;
    }
    return false;
}
}   // namespace ns_BSTBinaryHeap_AdjustPriorityImpl_BSTSmartPointer

// @f4 0x141473460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TimerEventHandler {
struct IVirtualMachine
{
    virtual ~IVirtualMachine();
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }
};

struct ObjectEntry
{
    uint64_t key;
    IVirtualMachine* object;
};

struct ObjectEntries
{
    ObjectEntry* entries;
    uint64_t allocationSize;
    uint32_t count;

    void BSTArray_Clear_TimerEventHandler(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(ObjectEntries* entries);

void ObjectEntries::BSTArray_Clear_TimerEventHandler(bool abFreeMemory)
{
    ObjectEntry* entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                IVirtualMachine* object = entry->object;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TimerEventHandler

// @f4 0x1414734e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ScriptTimer {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape, like the bound Clear functions): releases every
// smart pointer in the array, optionally frees the block, and empties it.

struct SharedObject;
void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(SharedObject* object, unsigned int flags);   // scalar deleting destructor

struct SharedObject
{
    long refCount;   // 00
};

struct SharedPtr
{
    ~SharedPtr()
    {
        SharedObject* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(object, 1);
    }

    SharedObject* ptr;
};

class SharedPtr_Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void SharedPtr_Array::Clear(bool abFreeMemory)
{
    SharedPtr* items = (SharedPtr*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~SharedPtr();
            ++items;
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ScriptTimer

// @f4 0x1414735a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TimerEventHandler {
// The reference counted base of a stored object.  src: reasoned name
struct IVirtualMachine {
    virtual void Destroy(int aFlags);  // 0x00
    volatile long refCount;  // +0x08
};

// One stored slot: a value and the object it owns.  src: reasoned name
struct Slot {
    unsigned char unknown00[8];
    IVirtualMachine* object;  // +0x08
};

// The array the slots live in.  src: reasoned name
struct SlotArray {
    Slot* items;  // +0x00
};

// Releases a range of stored objects.  src: reasoned name
void SlotArray_Release(SlotArray* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* slot = &self->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++slot)
    {
        IVirtualMachine* object = slot->object;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_TimerEventHandler

// @f4 0x1414735f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ScriptTimer {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    long refCount;
};
}
}

extern void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(GameScript::Internal::ScriptTimer* timer, unsigned int flags);

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* ptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(ptr, 1);
    }
};

template <class T, template <class> class RefCount> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        if (ptr)
            RefCount<T>::Release(ptr);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1414735f0
void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_ScriptTimer

// @f4 0x141473660  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_GetErrorMsg {
class ScriptErrorArguments;

class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

    const char* data;
};

struct CachedScriptErrorMessage {
    const void* dispatch;
    ScriptErrorArguments* arguments;
    BSFixedString text;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*callback)());
void BGSGameScriptTimerEventHandler_lambda_2a1f1212_operator_call(ScriptErrorArguments* arguments, BSFixedString* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);

// src: RTTI (the cached script error interface) and the lazy text initialization.
BSFixedString* ReadCachedScriptErrorMessage(CachedScriptErrorMessage* message, BSFixedString* arMessage)
{
    const uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        ::new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (message->text.data == BSFixedString_QEmptyString_empty.data) {
        BGSGameScriptTimerEventHandler_lambda_2a1f1212_operator_call(message->arguments, &message->text);
    }
    return BSFixedString_operator_assign(arMessage, &message->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a1f1212_GetErrorMsg

// @f4 0x1414736e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_2f99d02b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f99d02b_GetErrorMsg

// @f4 0x141473760  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_GetErrorMsg {
// BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_GetErrorMsg: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());
void BGSGameScriptTimerEventHandler_lambda_5ae28fa0_operator_call(void* a_capture, BSFixedString* a_message);
void BSFixedString_operator_assign(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_GetErrorMsg(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData) {
        BGSGameScriptTimerEventHandler_lambda_5ae28fa0_operator_call(capture, &message);
    }
    BSFixedString_operator_assign(arMessage, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae28fa0_GetErrorMsg

// @f4 0x1414737e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_7b9ecf76_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_7b9ecf76_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b9ecf76_GetErrorMsg

// @f4 0x141473860  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_7e5af306_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_7e5af306_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e5af306_GetErrorMsg

// @f4 0x1414738e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern char str_Object_with_save_ID_0x_016I64X_is_missin_10[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_GetErrorMsg(CachedErrorMessageStandIn* self, void* arMessage) {
    const char* text = str_empty;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Object_with_save_ID_0x_016I64X_is_missin_10, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(arMessage, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_914ba33a_GetErrorMsg

// @f4 0x1414739b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_92d8ddaf_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_92d8ddaf_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_92d8ddaf_GetErrorMsg

// @f4 0x141473a30  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_9bb0063a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9bb0063a_GetErrorMsg

// @f4 0x141473ab0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_GetErrorMsg {
// src: RTTI (BSFixedString constructor symbol in the executable)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }
    void* m_data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call(void* context, BSFixedString* message);
void BSFixedString_operator_assign(void* destination, BSFixedString* source);
void atexit_atonexit(void* cleanup);

struct CachedErrorMessage {
    void* unk00;
    void* unk08;
    BSFixedString cachedMessage;
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_GetErrorMsg(CachedErrorMessage* self, BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1u)) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit((void*)&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->cachedMessage == BSFixedString_QEmptyString_empty) {
        BGSGameScriptTimerEventHandler_lambda_a066242f_operator_call(self->unk08, &self->cachedMessage);
    }
    BSFixedString_operator_assign(arMessage, &self->cachedMessage);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a066242f_GetErrorMsg

// @f4 0x141473b30  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_ad594db7_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad594db7_GetErrorMsg

// @f4 0x141473bb0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_GetErrorMsg {
// src: PC_PDB_2019 0x141473bb0

struct BSFixedString {
    const char* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_sTimers[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : str_empty; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_sTimers, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_GetErrorMsg

// @f4 0x141473c80  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptTimerEventHandler_lambda_f81463f1_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f81463f1_GetErrorMsg

// @f4 0x141473d00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_TimerEventHandler {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_TimerEventHandler(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_TimerEventHandler(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_TimerEventHandler

// @f4 0x141473d40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_ScriptTimer {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_ScriptTimer(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_ScriptTimer(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_ScriptTimer

// @f4 0x141473d80  bscore/bstbinaryheap.inl:353
namespace ns_BSTBinaryHeap_MoveDown_WaitingTimer {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

struct Element
{
    uint32_t key;
    uint8_t unk04[12];
};

struct Heap
{
    Element* elements;
    uint64_t unk08;
    uint32_t count;
};

uint32_t BSTBinaryHeap_MoveDown_WaitingTimer(Heap* heap, uint32_t aiIndex)
{
    uint32_t count = heap->count;
    if (aiIndex >= count / 2)
        return aiIndex;

    Element tempBuffer;
    memcpy_s(&tempBuffer, 0x10, &heap->elements[aiIndex], 0x10);

    count = heap->count;
    uint32_t original = aiIndex;
    if (aiIndex >= count / 2)
        return aiIndex;

    do
    {
        uint32_t child = aiIndex * 2 + 1;
        if (child < count - 1)
        {
            uint32_t right = child + 1;
            if (heap->elements[child].key > heap->elements[right].key)
                child = right;
        }

        if (heap->elements[child].key > tempBuffer.key)
            break;

        memcpy_s(&heap->elements[aiIndex], 0x10, &heap->elements[child], 0x10);
        aiIndex = child;
        count = heap->count;
    } while (aiIndex < count / 2);

    if (aiIndex != original)
        memcpy_s(&heap->elements[aiIndex], 0x10, &tempBuffer, 0x10);

    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_WaitingTimer

// @f4 0x141473e80  bscore/bstbinaryheap.inl:353
namespace ns_BSTBinaryHeap_MoveDown_BSTSmartPointer {
// An intrusive reference count for BSTSmartPointer.  src: RTTI
class BSTSmartPointerIntrusiveRefCount
{
};

// A pending script timer; m_uiFireTime orders it inside the timer heap.  src: PDB 2019-10-20
namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer
        {
        public:
            uint32_t m_uiUnused;   // 0x00
            uint32_t m_uiFireTime; // 0x04
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Moves the element at aiIndex down to where it belongs, copying the elements it passes on its way up.
// src: PC_PDB_2019 0x141473e80
uint32_t BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    BSTSmartPointer<GameScript::Internal::ScriptTimer> tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiFirstIndex = aiIndex;
    if (aiIndex < (uiHeapSize >> 1))
    {
        uint32_t uiChild;
        do
        {
            uiChild = 2 * aiIndex + 1;
            if (uiChild < uiHeapSize - 1)
            {
                BSTSmartPointer<GameScript::Internal::ScriptTimer>* const pRight = &HeapArray[uiChild + 1];
                GameScript::Internal::ScriptTimer* const pLeft = HeapArray[uiChild].m_pObject;
                if (pLeft == nullptr || pRight->m_pObject == nullptr || pLeft->m_uiFireTime > pRight->m_pObject->m_uiFireTime)
                    uiChild = uiChild + 1;
            }

            GameScript::Internal::ScriptTimer* const pChild = HeapArray[uiChild].m_pObject;
            if (pChild == nullptr)
                break;
            if (tempBuffer.m_pObject == nullptr)
                break;
            if (pChild->m_uiFireTime > tempBuffer.m_pObject->m_uiFireTime)
                break;

            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[uiChild], sizeof(tempBuffer));
            uiHeapSize = HeapArray.size;
            aiIndex = uiChild;
        } while (uiChild < (uiHeapSize >> 1));

        if (aiIndex != uiFirstIndex)
            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    }

    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_BSTSmartPointer

// @f4 0x141473f90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TimerEventHandler {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_TimerEventHandler_WaitingTimerArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace ns_BSTArray_MoveItems_TimerEventHandler

// @f4 0x141473fc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ScriptTimer {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_ScriptTimer

// @f4 0x141473ff0  bscore/bstbinaryheap.inl:313
namespace ns_BSTBinaryHeap_MoveUp_WaitingTimer {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct HeapEntry
{
    uint32_t key;
    uint32_t data[3];
};

struct Heap
{
    HeapEntry* entries;
};

uint32_t BSTBinaryHeap_MoveUp_WaitingTimer(Heap* heap, uint32_t aiIndex)
{
    if (aiIndex == 0)
        return 0;

    HeapEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &heap->entries[aiIndex], sizeof(HeapEntry));
    uint32_t start = aiIndex;
    while (aiIndex > 0)
    {
        uint32_t parent = (aiIndex - 1) >> 1;
        if (!(heap->entries[parent].key > tempBuffer.key))
            break;
        memcpy_s(&heap->entries[aiIndex], sizeof(HeapEntry), &heap->entries[parent], sizeof(HeapEntry));
        aiIndex = parent;
    }
    if (aiIndex != start)
        memcpy_s(&heap->entries[aiIndex], sizeof(HeapEntry), &tempBuffer, sizeof(HeapEntry));
    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveUp_WaitingTimer

// @f4 0x1414740b0  bscore/bstbinaryheap.inl:313
namespace ns_BSTBinaryHeap_MoveUp_BSTSmartPointer {
// The engine's array, instantiated for a heap block from BSTArray.h.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

// The CRT element-copy routine the timer code reaches through a pointer.
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace GameScript
{
    namespace Internal
    {
        // One queued script timer: its reference count, then the time it runs at.
        class ScriptTimer
        {
        public:
            uint32_t refCount;
            uint32_t time;
        };
    }
}

// The reference-count policy a smart pointer to a script timer uses.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // Orders queued timers by their run time; a null timer sorts after everything.
        struct ScriptTimerCompare
        {
            bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& a,
                            const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& b) const
            {
                return a && b && a->time <= b->time;
            }
        };
    }
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> TimerPtr;

// src: PC_PDB_2019 0x1414740b0
template <>
unsigned int BSTBinaryHeap<TimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TimerPtr tempBuffer;
    imp_memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if ((*this)(HeapArray[parent], tempBuffer))
            break;
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveUp_BSTSmartPointer

// @f4 0x141474180  bscore/bstpriorityqueue.h:105
namespace ns_BSTPriorityQueue_Peek_WaitingTimer {
struct IVirtualMachine
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct WaitingTimer
{
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    IVirtualMachine* pVM;
};

struct Array
{
    WaitingTimer* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

bool BSTPriorityQueue_Peek_WaitingTimer(Array* self, WaitingTimer* arElement)
{
    if (self->size == 0)
        return false;
    WaitingTimer* first = self->data;
    arElement->uiTargetTime = first->uiTargetTime;
    arElement->uiStackID = first->uiStackID;
    IVirtualMachine* newObj = first->pVM;
    IVirtualMachine* old = arElement->pVM;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        arElement->pVM = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }
    return true;
}
}   // namespace ns_BSTPriorityQueue_Peek_WaitingTimer

// @f4 0x1414741e0  bscore/bstpriorityqueue.h:105
namespace ns_BSTPriorityQueue_Peek_BSTSmartPointer {
// A reference-counted object (count at +0).
struct ScriptTimer
{
    volatile long refCount;     // 0x00
};

// Destroys the object (called with 1 when the last reference goes away).
void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(ScriptTimer* object, int flags);

// A smart pointer to a counted object.
struct CountedPtr
{
    CountedPtr& operator=(const CountedPtr& other)
    {
        ScriptTimer* newObject = other.object;
        ScriptTimer* oldObject = object;
        if (newObject != oldObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
                GameScript_Internal_ScriptTimer_scalar_deleting_dtor(oldObject, 1);
        }
        return *this;
    }

    ScriptTimer* object;
};

struct PtrArray
{
    CountedPtr* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

// Copies the first element into out; false when the array is empty.
bool BSTPriorityQueue_Peek_BSTSmartPointer(PtrArray* array, CountedPtr* arElement)
{
    if (array->size == 0)
        return false;
    *arElement = array->data[0];
    return true;
}
}   // namespace ns_BSTPriorityQueue_Peek_BSTSmartPointer

// @f4 0x141474230  bscore/bstbinaryheap.inl:132
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t BSTBinaryHeap_PeekImpl_WaitingTimer(uint64_t self, uint64_t arElement)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (!(value41 != 0)) {
        return 0;
    } else {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(self);
        const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value171);
        *reinterpret_cast<uint32_t*>(arElement) = value201;
        const uint32_t value241 = *reinterpret_cast<const uint32_t*>(value171 + 0x4);
        *reinterpret_cast<uint32_t*>(arElement + 0x4) = value241;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value171 + 0x8);
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arElement + 0x8);
        if (!(value301 == value341)) {
            if (!(value301 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value301)->value);
            }
            *reinterpret_cast<uint64_t*>(arElement + 0x8) = value301;
            if (!(value341 == 0)) {
                const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedExchangeAdd(&reinterpret_cast<InterlockedWord4At8*>(value341)->value, static_cast<long>((static_cast<uint32_t>(value301) | 0xffffffffu))));
                if (!((atomicValue641 - 1) != 0)) {
                    const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value341);
                    reinterpret_cast<DispatchInterface_51*>(value341)->Invoke(1);
                }
            }
        }
        return 1;
    }
}

// @f4 0x141474290  bscore/bstbinaryheap.inl:132
namespace ns_BSTBinaryHeap_PeekImpl_BSTSmartPointer {
struct ScriptTimer
{
    volatile long references;
};

ScriptTimer* GameScript_Internal_ScriptTimer_scalar_deleting_dtor(ScriptTimer* resource, uint32_t flags);

struct ResourceRef
{
    ScriptTimer* resource;

    void Assign(ScriptTimer* replacement)
    {
        ScriptTimer* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous)
            {
                const long remaining = _InterlockedExchangeAdd(&previous->references, -1) - 1;
                if (!remaining)
                    GameScript_Internal_ScriptTimer_scalar_deleting_dtor(previous, 1);
            }
        }
    }
};

struct ResourceArray
{
    ResourceRef* entries;
    size_t capacity;
    uint32_t count;

    bool BSTBinaryHeap_PeekImpl_BSTSmartPointer(ResourceRef& output) const;
};

bool ResourceArray::BSTBinaryHeap_PeekImpl_BSTSmartPointer(ResourceRef& arElement) const
{
    if (count == 0)
        return false;
    arElement.Assign(entries[0].resource);
    return true;
}
}   // namespace ns_BSTBinaryHeap_PeekImpl_BSTSmartPointer

// @f4 0x141474300  bscore/bstbinaryheap.inl:106
namespace ns_BSTBinaryHeap_PopImpl_WaitingTimer {
struct Object;
struct Object2;
struct IVirtualMachine;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    IVirtualMachine* m8; // +0x8
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int m8; // +0x8
};


void* BSTBinaryHeap_MoveDown_WaitingTimer(Object*, int);
void* BSTArray_RemoveFast_TimerEventHandler(Object*, int, int);
void* BSTArrayInternal_SwapElements(void*, void*, void*, int);

bool BSTBinaryHeap_PopImpl_GameScript(Object* apArg1)
{
    unsigned char tmp[16];
    if (apArg1->m10 == 0)
    {
        return 0;
    }
    if (apArg1->m10 == 1)
    {
        BSTArray_RemoveFast_TimerEventHandler(apArg1, 0, apArg1->m10);
        return true;
    }
    BSTArrayInternal_SwapElements(apArg1->m0, (uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4), tmp, 0x10);
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        IVirtualMachine* value4 = sub->m8;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8->m8, -1);
        if ((result3 - 1) == 0)
        {
            value4->vf0(1);
        }
    }
    --apArg1->m10;
    BSTBinaryHeap_MoveDown_WaitingTimer(apArg1, 0);
    return true;
}
}   // namespace ns_BSTBinaryHeap_PopImpl_WaitingTimer

// @f4 0x141474390  bscore/bstbinaryheap.inl:106
namespace ns_BSTBinaryHeap_PopImpl_BSTSmartPointer {
// The reference-count policy of BSTSmartPointer: the count lives in the pointed-to object.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

namespace GameScript
{
    namespace Internal
    {
        // A timer waiting on the script timer heap.  src: PDB 2019-10-20
        class ScriptTimer
        {
        public:
            volatile long m_lRefCount; // 0x00
            uint32_t m_uiFireTime;     // 0x04

            ~ScriptTimer();
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// The deleting destructor of ScriptTimer, bound at the address the game calls.  src: PC_PDB_2019
void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(GameScript::Internal::ScriptTimer* apTimer, unsigned int auiFlags);

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }

    ~BSTSmartPointer()
    {
        T* const pObject = m_pObject;
        if (pObject == nullptr)
            return;
        if (_InterlockedDecrement(&pObject->m_lRefCount) == 0)
            GameScript_Internal_ScriptTimer_scalar_deleting_dtor(pObject, 1);
    }
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> ScriptTimerPtr;

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t auiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00

protected:
    bool PopImpl();
};

// Takes the top timer off the heap: the last timer replaces it, the popped timer is released and the replacement sinks
// to where it belongs.  src: PC_PDB_2019 0x141474390
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PopImpl()
{
    if (HeapArray.size == 0)
        return false;

    if (HeapArray.size == 1)
    {
        HeapArray.RemoveFast(0, 1);
        return true;
    }

    ScriptTimerPtr* const pRoot = &HeapArray[0];
    ScriptTimerPtr* const pLast = &HeapArray[HeapArray.size - 1];

    GameScript::Internal::ScriptTimer* const pFirst = pRoot->m_pObject;
    pRoot->m_pObject = pLast->m_pObject;
    pLast->m_pObject = pFirst;

    HeapArray[HeapArray.size - 1].~ScriptTimerPtr();
    --HeapArray.size;

    MoveDown(0);
    return true;
}

template bool BSTBinaryHeap<ScriptTimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PopImpl();
}   // namespace ns_BSTBinaryHeap_PopImpl_BSTSmartPointer

// @f4 0x141474410  bscore/bstpriorityqueue.h:109
namespace ns_BSTPriorityQueue_Push {
// The array the entry is pushed into; only passed through to the helpers here.
struct Array;

int BSTArray_Add_TimerEventHandler(Array* self, const void* value);
void BSTBinaryHeap_MoveUp_WaitingTimer(Array* self, int index);

// Appends a value to the array and reorders the heap when the insertion landed.
bool BSTPriorityQueue_Push(Array* self, const void* arElement)
{
    int index = BSTArray_Add_TimerEventHandler(self, arElement);
    bool inserted = index != -1;
    if (inserted)
        BSTBinaryHeap_MoveUp_WaitingTimer(self, index);
    return inserted;
}
}   // namespace ns_BSTPriorityQueue_Push

// @f4 0x141474460  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_WaitingTimer {
int BSTArray_Add_TimerEventHandler(void* list);
void BSTBinaryHeap_MoveUp_WaitingTimer(void* list, int index);

// src: reasoned; finds the index (BSTArray_Add_TimerEventHandler) and removes it (BSTBinaryHeap_MoveUp_WaitingTimer); true when it was found. Name unknown.
bool BSTBinaryHeap_PushImpl_WaitingTimer(void* list)
{
    int index = BSTArray_Add_TimerEventHandler(list);
    bool found = index != -1;
    if (found) {
        BSTBinaryHeap_MoveUp_WaitingTimer(list, index);
    }
    return found;
}
}   // namespace ns_BSTBinaryHeap_PushImpl_WaitingTimer

// @f4 0x1414744a0  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_BSTSmartPointer {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// MoveUp restores heap order after an insertion  // src: PDB 1.10.155
extern void BSTBinaryHeap_MoveUp_BSTSmartPointer(void* heap, uint32_t index);

namespace {

struct ScriptTimerRef {
    void* pPtr;
};

struct TimerHeapArray {
    ScriptTimerRef* pBuffer;
    uint32_t iAllocSize;
    uint32_t reserved;
    BSTArrayBase base;
};

struct TimerHeap {
    TimerHeapArray heapArray;
};

struct AllocatorFunctorStorage {
    const void* vftable;
    TimerHeap* allocator;
};

}  // namespace

// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PushImpl  // src: PDB 1.10.155
bool BSTBinaryHeap_PushImpl_BSTSmartPointer(TimerHeap* this_, const ScriptTimerRef* arElement)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t index = this_->heapArray.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor),
        this_->heapArray.iAllocSize, 8);
    arFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu) {
        ScriptTimerRef* element = &this_->heapArray.pBuffer[index];
        if (element != nullptr) {
            element->pPtr = arElement->pPtr;
            if (arElement->pPtr != nullptr)
                _InterlockedIncrement(reinterpret_cast<long*>(arElement->pPtr));
        }
    }
    bool ok = (index != 0xFFFFFFFFu);
    if (ok)
        BSTBinaryHeap_MoveUp_BSTSmartPointer(this_, index);
    return ok;
}
}   // namespace ns_BSTBinaryHeap_PushImpl_BSTSmartPointer

// @f4 0x141474590  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TimerEventHandler {
// Reference-counted script VM a waiting timer keeps alive.  src: PDB 1.10.155
struct IVirtualMachine {
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// One timer queue entry: target time, stack id and the VM handle.  src: PDB 1.10.155
struct WaitingTimer {
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    IVirtualMachine* pVM;  // offset 8
};

// BSTArray<WaitingTimer, BSTArrayHeapAllocator>: allocator then array base.  src: PDB 1.10.155
struct WaitingTimerArray {
    BSTArrayHeapAllocator allocator;  // offset 0: data, capacity
    BSTArrayBase base;                // offset 0x10: size
};

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast_TimerEventHandler(WaitingTimerArray* arr, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t auiCount = aiHowMany;
    if (arr->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = arr->base.size - aiIndex - aiHowMany;

    WaitingTimer* elem = (WaitingTimer*)arr->allocator.data + aiIndex;
    if (aiHowMany != 0) {
        int64_t i = aiHowMany;
        do {
            IVirtualMachine* vm = elem->pVM;
            if (vm && _InterlockedDecrement(&vm->refCount) == 0)
                vm->Release(1);
            ++elem;
        } while (--i != 0);
    }

    arr->base.MoveItems(arr->allocator.data, aiIndex, arr->base.size - auiCount, auiCount, sizeof(WaitingTimer));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TimerEventHandler

// @f4 0x141474650  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ScriptTimer {
struct Arr {
    RefObj** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(RefObj* obj, uint32_t flag);

void BSTArray_RemoveFast_ScriptTimer(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t rem = arr->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = aiHowMany;
    if (rem < aiHowMany) {
        moveCount = rem;
    }
    RefObj** it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            RefObj* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    GameScript_Internal_ScriptTimer_scalar_deleting_dtor(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, aiIndex, arr->base.size - moveCount, moveCount, sizeof(RefObj*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ScriptTimer

// @f4 0x141474710  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_TimerEventHandler {
struct Object;
struct Object2;
struct IVirtualMachine;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    IVirtualMachine* m8; // +0x8
};

struct IVirtualMachine
{
    virtual void unk0(int);
    int m8; // +0x8
};

void BSTArray_RemoveLast_TimerEventHandler(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        IVirtualMachine* value2 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value2->unk0(1);
        }
    }
    --apArg1->m10;
}
}   // namespace ns_BSTArray_RemoveLast_TimerEventHandler

// @f4 0x141474750  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_ScriptTimer {
struct Counted {
    volatile long refCount;  // 00
};

void GameScript_Internal_ScriptTimer_scalar_deleting_dtor(Counted* object, unsigned int flags);

struct Array {
    Counted** items;  // 00
    void* unk08;                // 08
    unsigned int count;         // 10
};

// src: reasoned; drops the last item (releasing its reference through GameScript_Internal_ScriptTimer_scalar_deleting_dtor). Name unknown.
void BSTArray_RemoveLast_ScriptTimer(Array* array)
{
    Counted* object = array->items[array->count - 1];
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        GameScript_Internal_ScriptTimer_scalar_deleting_dtor(object, 1);
    }
    --array->count;
}
}   // namespace ns_BSTArray_RemoveLast_ScriptTimer

// @f4 0x141474790  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_GameScript {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap_GameScript(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_Swap_GameScript

// @f4 0x1414747f0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_Swap_GameScript {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap_GameScript(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_GameScript

// @f4 0x142adeaf0  bscore/bscoremath.h:47
extern float DEG_1_BGSGameScriptTimerEventHandler;
extern float DEG_15_BGSGameScriptTimerEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptTimerEventHandler()
{
    DEG_15_BGSGameScriptTimerEventHandler = DEG_1_BGSGameScriptTimerEventHandler * 15.0f;
}

// @f4 0x142adeb10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptTimerEventHandler {
extern float DEG_TO_RAD_BGSGameScriptTimerEventHandler;
extern float DEG_1_BGSGameScriptTimerEventHandler;

void init_DEG_1_BGSGameScriptTimerEventHandler()
{
    DEG_1_BGSGameScriptTimerEventHandler = DEG_TO_RAD_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptTimerEventHandler

// @f4 0x142adeb30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptTimerEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptTimerEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptTimerEventHandler, 0);
}

// @f4 0x142adeb40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTimerEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptTimerEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTimerEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptTimerEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptTimerEventHandler

// @f4 0x142adeb60  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptTimerEventHandler {
extern float DEG_15_BGSGameScriptTimerEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptTimerEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptTimerEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptTimerEventHandler = DEG_15_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptTimerEventHandler

// @f4 0x142adeb80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptTimerEventHandler {
extern float DEG_1_BGSGameScriptTimerEventHandler;
extern float fSmallAngleS_BGSGameScriptTimerEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptTimerEventHandler()
{
    fSmallAngleS_BGSGameScriptTimerEventHandler = DEG_1_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptTimerEventHandler

// @f4 0x142adeba0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptTimerEventHandler {
extern float DEG_1_BGSGameScriptTimerEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptTimerEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptTimerEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptTimerEventHandler = DEG_1_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptTimerEventHandler

// @f4 0x142adebc0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptTimerEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptTimerEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTimerEventHandler

// @f4 0x142adebf0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptTimerEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTimerEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTimerEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptTimerEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTimerEventHandler);
}

// @f4 0x142adec20  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:25
namespace ns_init_sOnTimerEventC {
class BSFixedString;
extern BSFixedString sOnTimerEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTimerEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTimer" event literal.
void InitializeOnTimerFixedString()
{
    BSFixedString_ctor_char(&sOnTimerEventC, "OnTimer");
    atexit_atonexit(atexit_sOnTimerEventC);
}
}   // namespace ns_init_sOnTimerEventC

// @f4 0x142adec50  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:26
namespace ns_init_sOnTimerGameTimeEventC {
class BSFixedString;
extern BSFixedString sOnTimerGameTimeEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTimerGameTimeEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTimerGameTime" event literal.
void InitializeOnTimerGameTimeFixedString()
{
    BSFixedString_ctor_char(&sOnTimerGameTimeEventC, "OnTimerGameTime");
    atexit_atonexit(atexit_sOnTimerGameTimeEventC);
}
}   // namespace ns_init_sOnTimerGameTimeEventC

// @f4 0x142adec80  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptTimerEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptTimerEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTimerEventHandler

// @f4 0x142adecb0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptTimerEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptTimerEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTimerEventHandler

// @f4 0x142adece0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTimerEventHandler

// @f4 0x142aded10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTimerEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptTimerEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptTimerEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptTimerEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptTimerEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTimerEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptTimerEventHandler = fBS2HkScaleSC_BGSGameScriptTimerEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptTimerEventHandler = fBS2HkScaleSC_BGSGameScriptTimerEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptTimerEventHandler = fBS2HkScaleSC_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptTimerEventHandler

// @f4 0x142aded40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTimerEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptTimerEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptTimerEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptTimerEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTimerEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptTimerEventHandler = fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptTimerEventHandler = fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptTimerEventHandler = fHk2BSScaleSC_BGSGameScriptTimerEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptTimerEventHandler
