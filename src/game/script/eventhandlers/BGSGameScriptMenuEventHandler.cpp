// Functions of game/script/eventhandlers/BGSGameScriptMenuEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/FixedStr.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/Provider.h"
#include "shared/RefObj.h"
#include "shared/ScatterTable.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/ScatterEntry.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSScrapArray.h"
#include "shared/ScatterTableEntry.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/LooksMenuEvent.h"
#include "types/TutorialEvent.h"
#include "types/BGSMessage.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x141336580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptMenuEventHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptMenuEventHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3917b636_operator_call

// @f4 0x1413365d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptMenuEventHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptMenuEventHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_4b841932_operator_call

// @f4 0x141336740  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:271
namespace ns_GameScript_MenuEventHandler_dtor {
// Forward declarations for callees
void BSTScatterTableBase_KillTable_EventRegistrationObjectList(void* a1, void* a2, char a3);
void BSTArray_Clear_BSScript_Object(void* a1, char a2);
void BSTArrayBase_dtor(void* a1);
void BSTArrayHeapAllocator_dtor(void* a1);

// Data symbols (vtables) - arrays so the name decays to the address
extern const void* BSTEventSink_MenuOpenCloseEvent_vftable[];
extern const void* BSTEventSink_LooksMenuEvent_vftable[];
extern const void* BSTEventSink_TutorialEvent_vftable[];
extern const void* GameScript_MenuEventHandler_vftable_MenuOpenCloseEvent[];
extern const void* GameScript_MenuEventHandler_vftable_LooksMenuEvent[];
extern const void* GameScript_MenuEventHandler_vftable_TutorialEvent[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MenuEventHandler;

// The NoOpFunctor static struct
extern void* BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList[];

struct BSIntrusiveRefCounted {
    void** vtable;
    volatile long refCount;
};

// MenuEventHandler destructor // src: PDB 1.10.155
void __fastcall GameScript_MenuEventHandler_dtor(void* thisptr)
{
    // Set vtable for MenuOpenCloseEvent subobject
    *(const void**)thisptr = GameScript_MenuEventHandler_vftable_MenuOpenCloseEvent;

    // Set vtables for LooksMenuEvent and TutorialEvent subobjects
    *(const void**)((char*)thisptr + 8) = GameScript_MenuEventHandler_vftable_LooksMenuEvent;
    *(const void**)((char*)thisptr + 0x10) = GameScript_MenuEventHandler_vftable_TutorialEvent;

    // Kill TutorialEventListeners scatter table at offset 0x90
    BSTScatterTableBase_KillTable_EventRegistrationObjectList((char*)thisptr + 0x90, BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList, 1);

    // Clear LooksMenuEventListeners BSTArray at offset 0x68
    BSTArray_Clear_BSScript_Object((char*)thisptr + 0x68, 1);

    // Destroy BSTArrayBase at offset 0x78
    BSTArrayBase_dtor((char*)thisptr + 0x78);

    // Destroy BSTArrayHeapAllocator at offset 0x68
    BSTArrayHeapAllocator_dtor((char*)thisptr + 0x68);

    // Kill MenuOpenCloseEvents scatter table at offset 0x38
    BSTScatterTableBase_KillTable_EventRegistrationObjectList((char*)thisptr + 0x38, BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList, 1);

    // Release pVM reference at offset 0x20
    BSIntrusiveRefCounted* pVM = *(BSIntrusiveRefCounted**)((char*)thisptr + 0x20);
    if (pVM != nullptr) {
        if (_InterlockedDecrement(&pVM->refCount) == 0) {
            ((void(__fastcall*)(BSIntrusiveRefCounted*, int))pVM->vtable[0])(pVM, 1);
        }
    }

    // Restore remaining vtables
    *(const void**)((char*)thisptr + 0x10) = BSTEventSink_TutorialEvent_vftable;
    *(const void**)((char*)thisptr + 8) = BSTEventSink_LooksMenuEvent_vftable;
    *(const void**)thisptr = BSTEventSink_MenuOpenCloseEvent_vftable;

    // Clear singleton pointer
    BSTSingletonSDMBase_pinstanceS_MenuEventHandler = 0;
}
}   // namespace ns_GameScript_MenuEventHandler_dtor

// @f4 0x141336810  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:277
namespace ns_GameScript_MenuEventHandler_RegisterForAllGameEvents {
struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Base {
    char unknown0[8];
};

struct MenuEventHandler {
    char unknown0[8];
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base sinkA;
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base sinkB;

    void GameScript_MenuEventHandler_RegisterForAllGameEvents();
};

struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Manager {
    char unknown0[0x18];
    char registry[0x108];
    char listeners[8];
};

struct GameScript_MenuEventHandler_RegisterForAllGameEvents_Other {
    char unknown0[8];
    char listeners[8];
};

void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* registry, MenuEventHandler* object);
void BSTEventSource_TutorialEvent_RegisterSink(void* listeners, GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink);
void BSTEventSource_LooksMenuEvent_RegisterSink(void* listeners, GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink);

extern GameScript_MenuEventHandler_RegisterForAllGameEvents_Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern GameScript_MenuEventHandler_RegisterForAllGameEvents_Other* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;

// Removes the object from the manager's registry and from both listener lists.
void MenuEventHandler::GameScript_MenuEventHandler_RegisterForAllGameEvents()
{
    GameScript_MenuEventHandler_RegisterForAllGameEvents_Base* sink = 0;
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) {
        BSTEventSource_MenuOpenCloseEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->registry, this);
        BSTEventSource_TutorialEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->listeners, this ? &sinkB : 0);
    }
    if (BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper) {
        if (this) {
            sink = &sinkA;
        }
        BSTEventSource_LooksMenuEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper->listeners, sink);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForAllGameEvents

// @f4 0x141336890  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:289
namespace ns_GameScript_MenuEventHandler_UnregisterForAllGameEvents {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern "C" void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, void*);
extern "C" void BSTEventSource_TutorialEvent_UnregisterSink(void*, void*);
extern "C" void BSTEventSource_LooksMenuEvent_UnregisterSink(void*, void*);
void GameScript_MenuEventHandler_UnregisterForAllGameEvents(const void* self) {

    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) {
        BSTEventSource_MenuOpenCloseEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer + 0x18, (void*)self);
        void* sink = self ? (void*)((const char*)self + 0x10) : 0;
        BSTEventSource_TutorialEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer + 0x120, sink);
    }
    if (BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper) {
        void* sink = self ? (void*)((const char*)self + 8) : 0;
        BSTEventSource_LooksMenuEvent_UnregisterSink((char*)BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper + 8, sink);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllGameEvents

// @f4 0x141336f50  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:445
namespace ns_GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Context
{
    void* source;
};

struct Table
{
    void GameScript_AddToMapAndCall_lambda_e1d84dfa(void* arg, Context* context) throw();
};

struct MenuEventHandler
{
    char pad00[0x28];
    BSSpinLock lock;                  // 0x28
    Table table;            // 0x30

    void GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arg);
};

void MenuEventHandler::GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(void** source, void* arMenuName)
{
    if (*source)
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock guard(&lock);
        Context context = { source };
        table.GameScript_AddToMapAndCall_lambda_e1d84dfa(arMenuName, &context);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent

// @f4 0x1413370d0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:476
namespace ns_GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

extern void GameScript_UnregisterForAllEvents_EventRegistrationObjectList(void* apObject, const void* pEmptyString, void* pMenuOpenCloseEvents);
extern void BSFixedString_ctor_char(void* dst, const void* src);
extern __int64 atexit_atonexit(void (*destructor)(void*));
extern void atexit_BSFixedString_QEmptyString_empty(void* p);

extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern const unsigned char str_empty[];

// src: PDB 1.10.155
struct MenuEventHandler
{
    char pad0[0x28];
    BSSpinLock MenuOpenCloseLock;    // 0x28
    void* MenuOpenCloseEvents;       // 0x30
};

// src: PDB 1.10.155
struct BSTSmartPointer
{
    void* pPtr;
};

// Saves the thread-local load marker on entry.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 18; }
};

// Holds the spin lock pointer.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MenuEventHandler* apHandler) : lock(&apHandler->MenuOpenCloseLock) {}
};

// GameScript::MenuEventHandler::UnregisterForAllMenuOpenCloseEvents  // src: PDB 1.10.155
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(MenuEventHandler* apHandler, BSTSmartPointer* apObject)
{
    if (apObject->pPtr != nullptr)
    {
        GuardHolder guard;
        LockHolder holder(apHandler);

        BSSpinLock_Lock(holder.lock, nullptr);

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1u;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }

        GameScript_UnregisterForAllEvents_EventRegistrationObjectList(apObject, BSFixedString_QEmptyString_empty, &apHandler->MenuOpenCloseEvents);

        if (holder.lock != nullptr)
        {
            holder.lock->Unlock();
        }

        etMemContextS = guard.saved;
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents

// @f4 0x141337270  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:581
namespace ns_GameScript_MenuEventHandler_UnregisterForLooksMenuEvent {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<T*>(data)[i] == item)
                index = i;
        }
        return index;
    }
};

void BSTArray_Remove_BSScript_Object(BSTArray<void*>* array, uint32_t index, uint32_t count) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct ListenerRegistry {
    char pad[0x60];
    BSSpinLock lock;
    BSTArray<void*> listeners;
};

// src: reasoned name (removes an entry from a lock-guarded pointer array)
void RemoveRegisteredListener(ListenerRegistry* registry, void** apObject)
{
    if (*apObject) {
        ScopedThreadContext context(0x12);
        BSAutoLock guard(&registry->lock);
        int index = registry->listeners.Find(*apObject);
        if (index != -1)
            BSTArray_Remove_BSScript_Object(&registry->listeners, index, 1);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForLooksMenuEvent

// @f4 0x141337360  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:598
namespace ns_GameScript_MenuEventHandler_RegisterForTutorialEvent {
extern __declspec(thread) int etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();
void GameScript_AddToMapAndCall_lambda_c69930f6(void* a, void* c, void* const& b) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct MenuEventHandler {
    uint8_t pad0[0x80];
    BSSpinLock lock;
};

struct B {
    void* ptr;
};

void GameScript_MenuEventHandler_RegisterForTutorialEvent(MenuEventHandler* a, B* apObject, void* arEventName)
{
    if (apObject->ptr != 0)
    {
        ContextGuard guard(0x12);
        AutoLock lock(&a->lock);
        GameScript_AddToMapAndCall_lambda_c69930f6((uint8_t*)a + 0x88, arEventName, apObject);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_RegisterForTutorialEvent

// @f4 0x1413374e0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:631
namespace ns_GameScript_MenuEventHandler_UnregisterForAllTutorialEvents {
// src: PC_PDB_2019 0x1413374e0
// GameScript::MenuEventHandler::UnregisterForAllTutorialEvents (Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp):
// drops every tutorial-event registration of a script object, under the tutorial lock and the script memory context.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};




namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList;
    }

    // BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList>> (scatter table).
    struct EventRegistrationMap
    {
        uint64_t uiHashPad;
        uint32_t uiPad08;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiGood;
        void* pSentinel;
        uint64_t uiAllocatorPad;
        void* pEntries;
    };

    class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                             public BSTEventSink<LooksMenuEvent>,
                             public BSTEventSink<TutorialEvent>,
                             public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock MenuOpenCloseLock;
        EventRegistrationMap MenuOpenCloseEvents;
        BSSpinLock LooksMenuEventLock;
        BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
        BSSpinLock TutorialEventLock;
        EventRegistrationMap TutorialEvents;
    };
}

// The function-local `static BSFixedString empty("")` of UnregisterForAllTutorialEvents, its init guard and its
// atexit destructor thunk (spelled out so they bind to the game's data).
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::EventRegistrationObjectList>
void GameScript_UnregisterForAllEvents_EventRegistrationObjectList(const BSTSmartPointer<BSScript::Object>& apObject, const BSFixedString& aEventName,
                   GameScript::EventRegistrationMap& arEvents) throw();

void GameScript::MenuEventHandler::UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw()
{
    if (apObject)
    {
        MemoryContextScope context(0x12);
        BSAutoLock<BSSpinLock> locker(TutorialEventLock);
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        GameScript_UnregisterForAllEvents_EventRegistrationObjectList(apObject, BSFixedString_QEmptyString_empty, TutorialEvents);
    }
}
}   // namespace ns_GameScript_MenuEventHandler_UnregisterForAllTutorialEvents

// @f4 0x1413375d0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:489
namespace ns_GameScript_MenuEventHandler_ValidMenuName {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

uint8_t UI_IsMenuRegistered(void*);

bool GameScript_MenuEventHandler_ValidMenuName()
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer != 0) {
        if (UI_IsMenuRegistered(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_MenuEventHandler_ValidMenuName

// @f4 0x1413377a0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:544
namespace ns_GameScript_MenuEventHandler_ProcessEvent_TutorialEvent {
extern __declspec(thread) int etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, int unk) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct TutorialEvent {
    uint64_t EventName_pData;
    BGSMessage* msg;
};

struct DispatchFunctor {
    void* handler;
    const TutorialEvent* arEvent;
    void** passocMessage;
};

void GameScript_GetFromMapCallAndClear_lambda_b84938bd(void* listeners, const TutorialEvent& arEvent, DispatchFunctor& dispatchFunctor) throw();

uint32_t GameScript_MenuEventHandler_ProcessEvent_TutorialEvent(uint8_t* self, const TutorialEvent& arEvent, void* __formal)
{
    ContextGuard guard(0x12);
    void* passocMessage = arEvent.msg;
    DispatchFunctor dispatchFunctor;
    dispatchFunctor.handler = self - 0x10;
    dispatchFunctor.arEvent = &arEvent;
    dispatchFunctor.passocMessage = &passocMessage;
    AutoLock lock((BSSpinLock*)(self + 0x70));
    GameScript_GetFromMapCallAndClear_lambda_b84938bd(self + 0x78, arEvent, dispatchFunctor);
    return Continue;
}
}   // namespace ns_GameScript_MenuEventHandler_ProcessEvent_TutorialEvent

// @f4 0x141337ae0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:114
namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveRegistration {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct EventRegistrationObjectList
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
    bool RemoveRegistration(const uint64_t* key);
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool EventRegistrationObjectList::RemoveRegistration(const uint64_t* apObjToUnregister)
{
    Table* table = &this->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *apObjToUnregister, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(table, table->entries, hash, apObjToUnregister, &removed);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveRegistration

// @f4 0x141337b30  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:123
namespace ns_GameScript_Internal_EventRegistrationObjectList_HandleEvent_bool {
class BSFixedString;
namespace BSScript {
class IVirtualMachine;
class Object;
}


struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultHashPolicy;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
};

// src: reasoned names for the hash table's slot metadata and storage.
template <class T, class HashPolicy>
struct BSTSet {
    struct Entry {
        T value;
        Entry* next;
    };

    class const_iterator {
    public:
        const_iterator(const BSTSet& table, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            const Entry* entries = table.allocator.entries;
            if (entries) {
                limit = entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    while (CanSkipEntry())
                        ++current;
                }
            }
        }

        const T& operator*() const { return current->value; }
        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }

        const_iterator& operator++()
        {
            do {
                ++current;
            } while (CanSkipEntry());
            return *this;
        }

    private:
        bool CanSkipEntry() const { return current < limit ? current->next == nullptr : false; }

        const Entry* current;
        const Entry* limit;
    };

    const_iterator begin() const { return const_iterator(*this, false); }
    const_iterator end() const { return const_iterator(*this, true); }

    uint64_t hashState;
    uint32_t tableSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;

    struct {
        uint64_t allocatorState;
        Entry* entries;
    } allocator;
};

namespace GameScript {
namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
public:
    void HandleEvent(BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening);

private:
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
           BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}
}

namespace {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> RegisteredObject;
typedef BSTSet<RegisteredObject, BSTScatterTableDefaultHashPolicy> RegistrationTable;

// src: reasoned names for the event dispatch captures and visitation results.
struct MenuEventDispatch {
    BSScript::IVirtualMachine& vm;
    const BSFixedString& menuName;
    bool& opening;
};

enum VisitResult { Stop, Continue };
const uint32_t MenuEventMemoryContext = 18;

// src: reasoned name for the scoped thread allocation context override.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

}

extern "C" VisitResult BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(const MenuEventDispatch* dispatch, const RegisteredObject& object);

// src: PC_PDB_2019 0x141337b30
void GameScript::Internal::EventRegistrationObjectList::HandleEvent(
    BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening)
{
    ScopedMemoryContext memoryContext(MenuEventMemoryContext);
    const MenuEventDispatch dispatch = {aVM, arMenuName, abOpening};

    RegistrationTable::const_iterator current = RegistrationSet.begin();
    const RegistrationTable::const_iterator end = RegistrationSet.end();
    VisitResult result = Continue;
    for (; current != end && result == Continue; ++current)
        result = BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(&dispatch, *current);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_HandleEvent_bool

// @f4 0x141337da0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:182
namespace ns_GameScript_Internal_EventRegistrationObjectList_Save {
// src: reasoned (buffered write cursor used by BSStorage)
struct StreamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor; // 0x10
};

// src: reasoned (BSStorage stream with optional write buffer and virtual Write at slot 5)
class BSStorage
{
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int32_t Write(uint32_t numBytes, const void* data); // slot 5

    uint64_t unk08;
    StreamBuffer* upStreamBuffer; // 0x10
    bool UseStreamBuffer;          // 0x18
};

int32_t BSStorage_PrepareStreamBuffer(BSStorage* stream, uint32_t numBytes);

// Writes a 32-bit value to the stream, using the direct buffer when enabled.
inline int32_t WriteUInt32(BSStorage* stream, const uint32_t& value)
{
    int32_t error;
    if (stream->UseStreamBuffer && stream->upStreamBuffer)
    {
        error = BSStorage_PrepareStreamBuffer(stream, 4);
        if (error == 0)
        {
            StreamBuffer* buf = stream->upStreamBuffer;
            memcpy(buf->cursor, &value, 4);
            buf->cursor += 4;
        }
    }
    else
    {
        error = stream->Write(4, &value);
    }
    return error;
}

// src: reasoned (serialization context passed to the entry writer)
struct ScriptEventSaveContext
{
    BSStorage* stream;
    void* owner;
};

// src: reasoned (counted entry range stored at +0x10)
struct ScriptEventEntryList
{
    uint32_t unk00;
    uint32_t end;   // 0x04
    uint32_t begin; // 0x08
};

void BSTScatterTableBase_ForEachImpl_lambda_641fe83a(ScriptEventEntryList* list, ScriptEventSaveContext** context);

// src: reasoned (GameScript event list owner that serializes its entry count and items)
struct EventRegistrationObjectList
{
    bool SaveEventList(void* owner, void*, BSStorage* stream); // src: reasoned

    uint64_t unk00;
    uint64_t unk08;
    ScriptEventEntryList list; // 0x10
};

// src: reasoned (writes the entry count to the stream and serializes each entry on success)
bool EventRegistrationObjectList::SaveEventList(void* owner, void*, BSStorage* arStorage)
{
    ScriptEventSaveContext context;
    context.stream = arStorage;
    context.owner = owner;
    ScriptEventEntryList* entries = &list;
    uint32_t count = entries->end - entries->begin;
    bool ok = WriteUInt32(arStorage, count) == 0;
    if (ok)
    {
        ScriptEventSaveContext* contextPtr = &context;
        BSTScatterTableBase_ForEachImpl_lambda_641fe83a(entries, &contextPtr);
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_Save

// @f4 0x141337e50  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:205
namespace ns_GameScript_Internal_EventRegistrationObjectList_Load {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Args
{
    void* second;
    void* first;
};

struct EventRegistrationObjectList
{
    uint8_t pad00[8];
    uint8_t sub[1];             // 0x08

    void GameScript_Internal_EventRegistrationObjectList_Load(void* a, void* unused, void* b, void* c);
};

void GameScript_LoadSet_lambda_fe3797e5(void* sub, Args* args, void* b, void* c) throw();

void EventRegistrationObjectList::GameScript_Internal_EventRegistrationObjectList_Load(void* aSaveLoadInterface, void* unused, void* aStorage, void* arDataValid)
{
    ScopedMemoryContext context(0x12);
    Args args;
    args.second = aStorage;
    args.first = aSaveLoadInterface;
    GameScript_LoadSet_lambda_fe3797e5(sub, &args, aStorage, arDataValid);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_Load

// @f4 0x141337ec0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:239
namespace ns_GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog {
struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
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
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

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

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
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

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class ErrorLogger;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            // The DumpEventInformationToLog lambda's captures; its call operator is out of line (a lambda type cannot be named here).
            struct DumpObjectFunctor
            {
                BSContainer::ForEachResult BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(const BSTSmartPointer<BSScript::Object>& arspObject) const;
                BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& arspObject) const { return BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(arspObject); }
                const char* pLinePrefix;
                const char* pEventMessage;
                const char* pEventData;
                unsigned __int64 uiObject;
                const BSFixedString& rScriptName;
                BSScript::ErrorLogger& rLogger;
            };

            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData, unsigned __int64 aObject,
                                           const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

            BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
        };

        // src: PC_PDB_2019 0x141337ec0
        void EventRegistrationObjectList::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData,
                                                                    unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                                    BSScript::ErrorLogger& arLogger) const
        {
            DumpObjectFunctor kFunctor = {apLinePrefix, apEventMessage, apEventData, aObject, aScriptName, arLogger};
            RegistrationSet.ForEach(kFunctor);
        }
    }
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog

// @f4 0x1413380f0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:131
namespace ns_BGSGameScriptMenuEventHandler_lambda_3f5623e4_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Variable_FromString(void* var, const void* s);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    const void* f00;
    uint64_t f08;
    const bool* f10;
};

// src: PC_PDB_2019 0x1413380f0
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        Variable tmp(TypeInfo(2));
        BSScript_Variable_FromString(&tmp, src.f00);
        tmp.Swap(arArgs.data[0]);
    }
    {
        bool b1 = *src.f10;
        Variable tmp(TypeInfo(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3f5623e4_operator_call

// @f4 0x141338390  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:158
namespace ns_BGSGameScriptMenuEventHandler_lambda_756bd238_operator_call {
// src: PC_PDB_2019 0x141338390

extern "C" __declspec(thread) unsigned int etMemContextS;

namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    TypeInfo() {}
    TypeInfo(unsigned int t) { raw = 0; type = t; }
};
class Variable {
public:
    TypeInfo m_type;
    unsigned __int64 m_data;
    void FromString(BSFixedString const&);
private:
    void Cleanup();
    friend struct VarAccess;
};
struct VarAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
}
template<class T, class A>
class BSTArray {
public:
    bool SetSize(unsigned int);
    char pad00[8];
    T* data;
};
extern "C" void BSScript_Internal_CreateVarFromValue_BGSMessage(BSScript::Variable&, void*, void*);
struct Captures { void* string; void* second; void* message; };
struct Saved { unsigned int v; };
struct ArgsRef { BSTArray<BSScript::Variable,BSScrapArrayAllocator>* p; };
struct U64W { unsigned __int64 v; };

static inline void swap64(unsigned __int64& a, unsigned __int64& b)
{
    unsigned __int64 tmp = a;
    a = b;
    b = tmp;
}

extern "C" bool BGSGameScriptMenuEventHandler_lambda_756bd238_operator_call(Captures* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    ArgsRef ar = { arArgs };
    Saved sv = { etMemContextS };
    etMemContextS = 0x12;

    ar.p->SetSize(2);

    BSScript::Variable temp;
    temp.m_type = BSScript::TypeInfo(2);
    temp.m_data = 0;
    temp.FromString(*(BSFixedString*)self->string);

    BSScript::Variable* vars = ar.p->data;
    U64W keep = { temp.m_type.raw };
    temp.m_type.raw = vars[0].m_type.raw;
    vars[0].m_type.raw = keep.v;
    swap64(temp.m_data, vars[0].m_data);
    BSScript::VarAccess::cleanup(temp);

    BSScript_Internal_CreateVarFromValue_BGSMessage(temp, *(void**)self->message, self->second);
    BSScript::Variable* vars2 = ar.p->data;
    U64W keep2 = { temp.m_type.raw };
    temp.m_type.raw = vars2[1].m_type.raw;
    vars2[1].m_type.raw = keep2.v;
    swap64(temp.m_data, vars2[1].m_data);
    BSScript::VarAccess::cleanup(temp);

    etMemContextS = sv.v;
    return true;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_756bd238_operator_call

// @f4 0x1413384d0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:184
namespace ns_BGSGameScriptMenuEventHandler_lambda_641fe83a_operator_call {
struct Object;
struct Object2;
struct IVMSaveLoadInterface;
struct BSStorage;
struct StreamBuffer;
struct Object6;

struct Object
{
    void* m0;
};

struct Object2
{
    BSStorage* m0;
    IVMSaveLoadInterface* m8;
};

struct IVMSaveLoadInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct BSStorage
{
    virtual void vf0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int, void*);
    uint8_t pad8[0x8];
    StreamBuffer* upStreamBuffer;
    unsigned char UseStreamBuffer;
};

struct StreamBuffer
{
    uint8_t pad0[0x10];
    Object6* m10;
};

struct Object6
{
    void* m0;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

unsigned int BGSGameScriptMenuEventHandler_lambda_641fe83a_operator_call(Object2* apArg1, Object* apObj)
{
    void* tmp = apArg1->m8->vf8(apObj->m0);
    BSStorage* storage = apArg1->m0;
    int result;
    if (storage->UseStreamBuffer != 0 && storage->upStreamBuffer != 0)
    {
        result = BSStorage_PrepareStreamBuffer(storage, 8);
        if (result == 0)
        {
            StreamBuffer* buffer = storage->upStreamBuffer;
            Object6* ptr = buffer->m10;
            ptr->m0 = tmp;
            ++buffer->m10;
        }
    }
    else
    {
        result = storage->Write(8, &tmp);
    }
    return result == 0;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_641fe83a_operator_call

// @f4 0x141338580  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:208
namespace ns_BGSGameScriptMenuEventHandler_lambda_fe3797e5_operator_call {
struct IVMSaveLoadInterface {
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
    virtual bool check(void* captured, void* arg);
};

struct Context {
    Provider* provider;
    IVMSaveLoadInterface* validator;
};

struct ErrorCapture {
    void* vtable;
    void** capturedPtr;
};

struct Message {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString {
    void* data;
};

struct IVirtualMachine {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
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
    virtual void report(ErrorCapture* capture, uint32_t flags);
    long refCount;
};

struct Global {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    IVirtualMachine* handler;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture* capture);
void BSFixedString_ctor(ErrorString* message);
void BSFixedString_dtor(ErrorString* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture* capture);

bool BGSGameScriptMenuEventHandler_lambda_fe3797e5_operator_call(Context* self, void* arpObj, bool* arValueValid)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arpObj))
    {
        *arValueValid = false;

        IVirtualMachine* handler = 0;
        IVirtualMachine* candidate = BSTSingletonSDMBase_pinstanceS_GameVM->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture*)&msg.m_vtable);
        msg.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString*)&msg.m_msg);

        handler->report((ErrorCapture*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_fe3797e5_operator_call

// @f4 0x1413386b0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:219
extern "C" {
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_9[];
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
void FormatLabel(void*** a, void* dst) {
    FmtBuf b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Object_with_save_ID_0x_016I64X_is_missin_9, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}

// @f4 0x141338750  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:241
namespace ns_BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    int BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(Object* apArg2);
};

struct StackObj30
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
int BSFixedString_QLength(void*);
void* BSScript_Object_GetHandle(void*);
void BSScript_ICachedErrorMessage_ctor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, unsigned int);
bool BSScript_IsTypeOrParentType(void*, void*);

int Object2::BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(Object* aspTargetObj)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    if (aspTargetObj->m0 != 0 && BSScript_Object_GetHandle(aspTargetObj->m0) == this->m18)
    {
        if (BSFixedString_QLength(this->m20) == 0 || BSScript_IsTypeOrParentType(this->m20, aspTargetObj->m0) != 0)
        {
            (&tmp2.m20)[0] = aspTargetObj;
            (&tmp2.m8)[0] = this->m0;
            (&tmp2.m10)[0] = this->m8;
            (&tmp2.m18)[0] = this->m10;
            void* value2 = this->m28;
            BSScript_ICachedErrorMessage_ctor(&tmp);
            tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
            tmp.m8 = &tmp2.m8;
            BSFixedString_ctor(&tmp2.m0);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value2, &tmp, 0);
            BSFixedString_dtor(&tmp2.m0);
            BSScript_ICachedErrorMessage_dtor(&tmp);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call

// @f4 0x141338850  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:247
namespace ns_BGSGameScriptMenuEventHandler_lambda_87334e7a_operator_call {
class BSFixedString
{
public:
    BSFixedString &operator=(const char *text);
};

struct Source
{
    void *object;
};

struct Registration
{
    const char *prefix;
    const char *name;
    const char *event;
    Source *source;
};

struct TextBuffer
{
    char data[1024];
    const char *text;
    uint32_t length;
};

void BSScript_Object_CastToString(void *object, char *buffer, uint32_t size, int flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer *buffer, const char *format, ...);
extern char str_empty;

void BGSGameScriptMenuEventHandler_lambda_87334e7a_operator_call(Registration *registration, BSFixedString *arMessage)
{
    char objectName[1024];
    BSScript_Object_CastToString(registration->source->object, objectName, 1024, 0);
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s is registered for %s \"%s\"", registration->prefix,
                  objectName, registration->name, registration->event);
    *arMessage = buffer.text ? buffer.text : &str_empty;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_87334e7a_operator_call

// @f4 0x141338900  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:324
namespace ns_BGSGameScriptMenuEventHandler_lambda_8714908a_operator_call {
uint64_t BSFixedString_QString(uint64_t);

int64_t BGSGameScriptMenuEventHandler_lambda_8714908a_operator_call(uint64_t self, uint64_t arString1, uint64_t arString2)
{
    const uint64_t callResult161 = BSFixedString_QString(arString2);
    const uint64_t callResult271 = BSFixedString_QString(arString1);
    const uint32_t callResult381 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(callResult271), reinterpret_cast<const char*>(callResult161)));
    return static_cast<int64_t>(static_cast<int32_t>(callResult381));
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_8714908a_operator_call

// @f4 0x141338940  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:326
namespace ns_BGSGameScriptMenuEventHandler_lambda_8714908a_helper_func_cdecl {
extern "C" const char* BSFixedString_QString(void* object);

// src: reasoned name — compares two objects' names case-insensitively.
int64_t BGSGameScriptMenuEventHandler_lambda_8714908a_helper_func_cdecl(void* arString1, void* arString2)
{
    const char* otherName = BSFixedString_QString(arString2);
    const char* ownName = BSFixedString_QString(arString1);
    return _stricmp(ownName, otherName);
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_8714908a_helper_func_cdecl

// @f4 0x1413389a0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:328
namespace ns_BGSGameScriptMenuEventHandler_lambda_68cc1dcd_operator_call {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSStorage_WriteString(uint64_t, uint64_t, uint8_t);

bool BGSGameScriptMenuEventHandler_lambda_68cc1dcd_operator_call(uint64_t self, uint64_t arString)
{
    const uint64_t callResult1 = BSFixedString_QString(arString);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = BSStorage_WriteString(value2, callResult1, 1);
    return static_cast<uint32_t>(callResult2) == 0;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_68cc1dcd_operator_call

// @f4 0x141338b00  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:369
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadGameHelper_LoadListeners {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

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
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = (T*)QBuffer() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            arRhs.pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }

    bool operator==(const BSTSmartPointer& arRhs) const { return pObject == arRhs.pObject; }

    T* pObject;
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();

        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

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
        virtual void GetSize();
        virtual void GetPosition();
        virtual void Seek();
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
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void GetSize();
        virtual void GetPosition();
        virtual void Seek();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual bool GetObjectFromHandle(uint64_t aHandle, BSTSmartPointer<Object>& arspObject) const;    // 0x0b
    };
}

namespace GameScript
{
    namespace LoadGameHelper
    {
        // src: PC_PDB_2019 0x141338b00
        bool LoadListeners(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator>& arListenerArray, bool& arDataValid) throw()
        {
            uint32_t uiCount = 0;
            bool bResult = aStorage.ReadValue(uiCount) == BSStorageDefs::kSuccess;
            for (uint32_t i = 0; i < uiCount && bResult; ++i)
            {
                uint64_t hObject;
                if (aStorage.Read(sizeof(hObject), &hObject) == BSStorageDefs::kSuccess)
                {
                    bResult = true;
                    BSTSmartPointer<BSScript::Object> pobj;
                    if (aSaveLoadInterface.GetObjectFromHandle(hObject, pobj))
                        arListenerArray.Add(pobj);
                    else
                        arDataValid = false;
                }
                else
                    bResult = false;
            }
            return bResult;
        }
    }
}
}   // namespace ns_GameScript_LoadGameHelper_LoadListeners
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141338cb0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:406
uint64_t BSStorage_ReadString_BSFixedString(uint64_t, uint64_t, uint8_t);

bool BGSGameScriptMenuEventHandler_lambda_7acb2a14_operator_call(uint64_t self, uint64_t arString)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = BSStorage_ReadString_BSFixedString(value1, arString, 1);
    return static_cast<uint32_t>(callResult1) == 0;
}

// @f4 0x141338d10  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:467
namespace ns_BGSGameScriptMenuEventHandler_lambda_d1eaaa89_operator_call {

struct ScatterTable {
    uint8_t reserved[0x10];
    uint8_t buckets[0x20];
    ScatterTableEntry* entry;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& out, uint64_t data, uint32_t len);
}

bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(ScatterTable* table,
                   ScatterTableEntry* entry,
                   uint32_t crc,
                   const uint64_t* key,
                   uint64_t* scratch);

struct Closure {
    const uint64_t* key;
};

struct Argument {
    ScatterTable* table;
};

bool BGSGameScriptMenuEventHandler_lambda_d1eaaa89_operator_call(Closure* self, Argument* arg) {
    const uint64_t* key = self->key;
    ScatterTable* table = arg->table;
    uint32_t crc;
    uint8_t scratch;
    BSCRC32::GenerateCRC(crc, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(
        reinterpret_cast<ScatterTable*>(table->buckets),
        table->entry, crc, key, reinterpret_cast<uint64_t*>(&scratch));
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_d1eaaa89_operator_call

// @f4 0x141338f40  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:526
namespace ns_BGSGameScriptMenuEventHandler_lambda_55872eda_operator_call {
namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }

    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator: scrap heap, block, capacity)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    uint32_t uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, BSScrapArrayAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// The lambda from BGSGameScriptMenuEventHandler.cpp that packs the captured int as the event's only script argument.
struct PackMenuEventIntArgFunctor
{
    const unsigned int& ruiValue;

    bool operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw();
};

// src: PC_PDB_2019 0x141338f40
bool PackMenuEventIntArgFunctor::operator()(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const throw()
{
    MemoryContextScope kScope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = ruiValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_55872eda_operator_call

// @f4 0x1413390b0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:622
namespace ns_BGSGameScriptMenuEventHandler_lambda_12aeae8b_operator_call {
// The hash of a key.  src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The key holder.  src: reasoned name
struct Obj
{
    void* m_p0;   // 0x00
};

// The map.  src: reasoned name
struct Map
{
    char pad000[0x10];
    char m_x10[0x20];
    void* m_p30;   // 0x30
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// The argument.  src: reasoned name
struct Some
{
    Map* m_p0;   // 0x00
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_uint64(Hash* aOut, void* aKey, unsigned int aSeed);

// Removes the entry for the key.  src: reasoned name
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void* aMap, void* aEntry, unsigned int aHash, void* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
void BGSGameScriptMenuEventHandler_lambda_12aeae8b_operator_call(Self* self, Some* apEffectList)
{
    Obj* p = self->m_p0;
    Map* m = apEffectList->m_p0;

    Hash h;
    BSCRC32_GenerateCRC_uint64(&h, p->m_p0, 0);

    Iter it;
    BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy((char*)m + 0x10, m->m_p30, h.value, p, &it);
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_12aeae8b_operator_call

// @f4 0x141339110  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:652
namespace ns_BGSGameScriptMenuEventHandler_lambda_cf9010ab_operator_call {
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
void BGSGameScriptMenuEventHandler_lambda_cf9010ab_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sMenu Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_cf9010ab_operator_call

// @f4 0x1413391a0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:661
namespace ns_BGSGameScriptMenuEventHandler_lambda_f544f7e4_operator_call {
const char* BSFixedString_QString(const void* name) throw();
void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(void* target, const char* a, const char* b, const char* c, void* d, void* e, void* f);

struct Named
{
    char pad[0x40];
    const char* name;
};

struct Owner
{
    void* f0;
    void* f8;
    void* f10;
    Named* source;
};

int BGSGameScriptMenuEventHandler_lambda_f544f7e4_operator_call(Owner* self, void* aMenuName, void** aspList)
{
    if (*aspList)
    {
        const char* c = BSFixedString_QString(aMenuName);
        const char* n = self->source->name;
        GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(*aspList, n ? n : "", "menu open/close events for", c, self->f0, self->f8, self->f10);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_f544f7e4_operator_call

// @f4 0x141339250  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:673
namespace ns_BGSGameScriptMenuEventHandler_lambda_ff8660c1_operator_call {
struct RefHolder
{
    void* handle;
    void* name;
    void* logger;
    void* source;
};

struct RefOwner
{
    void* object;
};

struct ErrorContext
{
    void* source;
    void* owner;
};

struct CachedError
{
    void* vt;
    void* context;
};

struct ErrorFrame
{
    ErrorContext context;
    CachedError error;
    BSFixedString text;
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable[];

void* BSScript_Object_GetHandle(void*);
int BSFixedString_QLength(void*);
bool BSScript_IsTypeOrParentType(void*, void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor(void*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, unsigned int);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

int BGSGameScriptMenuEventHandler_lambda_ff8660c1_operator_call(RefHolder* apArg1, RefOwner* aspTargetObj)
{
    if (aspTargetObj->object != 0 && BSScript_Object_GetHandle(aspTargetObj->object) == apArg1->handle)
    {
        if (BSFixedString_QLength(apArg1->name) == 0 || BSScript_IsTypeOrParentType(apArg1->name, aspTargetObj->object))
        {
            ErrorFrame frame;
            frame.context.source = apArg1->source;
            void* logger = apArg1->logger;
            frame.context.owner = aspTargetObj;
            BSScript_ICachedErrorMessage_ctor(&frame.error);
            frame.error.vt = BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
            frame.error.context = &frame.context;
            BSFixedString_ctor(&frame.text);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &frame.error, 0);
            BSFixedString_dtor(&frame.text);
            BSScript_ICachedErrorMessage_dtor(&frame.error);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_ff8660c1_operator_call

// @f4 0x141339340  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:697
namespace ns_BGSGameScriptMenuEventHandler_lambda_3a36554d_operator_call {
char* BSFixedString_QString(char*);
void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(char*, char*, const char*, char*, char*, char*, char*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptMenuEventHandler_lambda_3a36554d_operator_call(char* self, char* aTutorialEvent, char* aspList)
{
    char* value1 = *reinterpret_cast<char**>(aspList);
    if (value1 != 0) {
        char* result2 = BSFixedString_QString(aTutorialEvent);
        char* value3 = *reinterpret_cast<char**>((self + 0x10));
        char* value4 = *reinterpret_cast<char**>((self + 0x18));
        char* value5 = *reinterpret_cast<char**>((value4 + 0x40));
        char* value6 = *reinterpret_cast<char**>((self + 0x8));
        char* value7 = *reinterpret_cast<char**>(self);
        char* value8 = *reinterpret_cast<char**>(aspList);
        char* value9 = value5 != 0 ? value5 : str_empty;
        GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(value8, value9, "tutorial event", result2, value7, value6, value3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3a36554d_operator_call

// @f4 0x1413393e0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:679
namespace ns_BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* value);
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};


template <class CharT, uint32_t Size, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
    const char* Get() const { return pData ? pData : ""; }

    CharT staticBuffer[Size];
    CharT* pData;
    uint32_t lengthInfo;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* buffer, uint32_t length, bool flag) const;
    };
}

struct ScriptObjectRef
{
    BSScript::Object* object;
};

struct MenuEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pVM_pPtr;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString prefix;
};

struct MenuEventLogFunctor
{
    MenuEventHandler* handler;
    ScriptObjectRef* objectRef;

    void BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call(BSFixedString& arMessage) const;
};

void MenuEventLogFunctor::BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call(BSFixedString& arMessage) const
{
    char objectName[1024];
    objectRef->object->CastToString(objectName, sizeof(objectName), false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.pData = 0;
    buffer.lengthInfo = 0;
    buffer.SPrintF("%s%s is registered for looks menu events", handler->prefix.c_str(), objectName);

    arMessage = buffer.Get();
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call

// @f4 0x1413394a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptMenuEventHandler_lambda_3a3c1c96_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptMenuEventHandler_lambda_3a3c1c96_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3a3c1c96_operator_call

// @f4 0x141339520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptMenuEventHandler_lambda_ea62e13a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptMenuEventHandler_lambda_ea62e13a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_ea62e13a_operator_call

// @f4 0x141339590  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSMessage {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_BGSMessage(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x6c: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSMessage(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x6c, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x6c, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_BGSMessage(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSMessage

// @f4 0x1413397e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptMenuEventHandler_lambda_3b9bc070_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptMenuEventHandler_lambda_3b9bc070_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3b9bc070_operator_call

// @f4 0x141339830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptMenuEventHandler_lambda_3b9bc070_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptMenuEventHandler_lambda_3b9bc070_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_3b9bc070_helper_func_cdecl

// @f4 0x1413398b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptMenuEventHandler_lambda_98746db9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSGameScriptMenuEventHandler_lambda_98746db9_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_98746db9_operator_call

// @f4 0x1413398d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptMenuEventHandler_lambda_98746db9_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSGameScriptMenuEventHandler_lambda_98746db9_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_98746db9_helper_func_cdecl

// @f4 0x141339930  game/script/BGSGameScriptUtils.h:178
namespace ns_BGSGameScriptMenuEventHandler_lambda_fb16b42b_operator_call {
namespace BSStorageDefs {
enum ErrorCode { E_NO_ERROR = 0 };
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSStorage {
public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abTerminate);
};

struct SaveStorageWrapper {
    BSStorage* mpStorage;
    BSStorageDefs::ErrorCode WriteString(const BSFixedString& aKey, bool abTerminate) const {
        return mpStorage->WriteString(aKey.QString(), abTerminate);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
bool SaveEmptySet(BSStorage& arStorage);

namespace Internal {
class EventRegistrationObjectList {
public:
    bool Save(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
              const BSScript::IHandleReaderWriter& arHandleReaderWriter,
              BSStorage& arStorage) const;
};
}
}

struct Lambda_fb16b42b9f66e88dc3caf2fc1338de59 {
    bool* pbSuccess;
    SaveStorageWrapper* pWrapper;
    const BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    const BSScript::IHandleReaderWriter* pHandleReaderWriter;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue) const;
};

// src: PC_PDB_2019 0x141339930
BSContainer::ForEachResult Lambda_fb16b42b9f66e88dc3caf2fc1338de59::operator()(
    const BSFixedString& aKey,
    GameScript::Internal::EventRegistrationObjectList* const& apValue) const
{
    *pbSuccess = *pbSuccess && (pWrapper->WriteString(aKey, true) == BSStorageDefs::E_NO_ERROR);
    if (apValue) {
        *pbSuccess = *pbSuccess && apValue->Save(*pSaveLoadInterface, *pHandleReaderWriter, *pStorage);
    } else {
        *pbSuccess = *pbSuccess && GameScript::SaveEmptySet(*pStorage);
    }
    return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_fb16b42b_operator_call

// @f4 0x141339a10  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:53
namespace ns_BGSGameScriptMenuEventHandler_lambda_d8beac9d_operator_call {
// src: PC_PDB_2019 0x141339a10

struct ScatterTable {
    uint32_t pad00;
    uint32_t freeCount;
    uint32_t capacity;
    bool empty() const { return (freeCount - capacity) == 0; }
};

struct List {
    char pad_00[0x10];
    ScatterTable table;
    char pad_1C[0x14];
    void* entries;
};

struct MatchFunctor {};
void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 key, unsigned int seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void* table, void* entries, unsigned int crc, void* key, void* functor);

uint32_t BGSGameScriptMenuEventHandler_lambda_d8beac9d_operator_call(void* a_this, void* a_formal, List*& apList, bool& arbRemove)
{
    arbRemove = true;
    List* list = apList;
    if (list)
    {
        uint32_t crc;
        void* key = *(void**)a_this;
        BSCRC32_GenerateCRC_uint64(&crc, *(unsigned __int64*)key, 0);

        MatchFunctor functor;
        BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(&list->table, list->entries, crc, key, &functor);

        arbRemove = apList->table.empty();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptMenuEventHandler_lambda_d8beac9d_operator_call

// @f4 0x141339a90  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSMessage {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0x6c, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSMessage

// @f4 0x14133a1b0  bssystem/BSTSmartPointer.h:152
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler(RefPtr* self, const RefPtr* aRhs)
{
    self->pointee = aRhs->pointee;
    if (aRhs->pointee)
        BSScript_Object_IncRef(aRhs->pointee);
    return self;
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptMenuEventHandler

// @f4 0x14133a600  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const ScatterTableKey* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList

// @f4 0x14133aab0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_5fa9d02a {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_5fa9d02a(Table* table, void* arFunctor) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5fa9d02a

// @f4 0x14133ab50  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_641fe83a(void* self, void** value);

void BSTSetBase_ForEach_lambda_641fe83a(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_641fe83a((uint8_t*)self + 8, &saved);
}

// @f4 0x14133ab70  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_74e9058b {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int BGSGameScriptMenuEventHandler_lambda_74e9058b_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_74e9058b(Table* table, void* arFunctor) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptMenuEventHandler_lambda_74e9058b_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_74e9058b

// @f4 0x14133ac10  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_lambda_dab78333 {
struct Object;
void BSScript_Object_IncRef(Object* object);

struct ObjectPointer {
    __forceinline ObjectPointer(Object* object) : object(object) {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ObjectPointer(const ObjectPointer& other);
    Object* object;
};

struct Visitor;
uint32_t BGSGameScriptMenuEventHandler_lambda_dab78333_operator_call(Visitor* visitor, ObjectPointer object);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t BSTArray_ForEach_lambda_dab78333(Visitor* visitor) const;

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

// Visits every object until the visitor stops.
template <>
uint32_t Array<Object*>::BSTArray_ForEach_lambda_dab78333(Visitor* functor) const {
    uint32_t result = 1;
    for (It it = begin(), last = end(); it != last; ++it) {
        result = BGSGameScriptMenuEventHandler_lambda_dab78333_operator_call(functor, ObjectPointer(*it));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_dab78333

// @f4 0x14133acb0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_f9f22f9d {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_f9f22f9d(Table* table, void* arFunctor) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_f9f22f9d

// @f4 0x14133ad50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_fa07bce2 {
struct ScriptObject;

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ObjectArray
{
    void* pBuffer;          // +0x00
    unsigned __int64 cap;   // +0x08
    unsigned int iSize;     // +0x10
};

extern "C" void BSScript_Object_IncRef(ScriptObject* object);
extern "C" int BGSGameScriptMenuEventHandler_lambda_fa07bce2_operator_call(void* functor, ScriptObject** item);

extern "C" int BSTArray_ForEach_lambda_fa07bce2(ObjectArray* array, void* functor)
{
    ScriptObject** pBuffer;
    if (array->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = (ScriptObject**)array->pBuffer;

    ScriptObject** end;
    if (array->iSize == 0)
        end = nullptr;
    else
        end = (ScriptObject**)array->pBuffer + array->iSize;

    if (pBuffer != end)
    {
        int result;
        do
        {
            ScriptObject* object = *pBuffer;
            ScriptObject** item = &object;
            if (object != nullptr)
                BSScript_Object_IncRef(object);
            result = BGSGameScriptMenuEventHandler_lambda_fa07bce2_operator_call(functor, item);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_fa07bce2

// @f4 0x14133adf0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_ff8660c1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BGSGameScriptMenuEventHandler_lambda_ff8660c1_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_ff8660c1(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BGSGameScriptMenuEventHandler_lambda_ff8660c1_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ff8660c1

// @f4 0x14133ae60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3a36554d {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char str_tutorial_event[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}


// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	unsigned char gap00[0x40];   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	BSScript::Object* aObject;                       // 00
	BSFixedString aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned char gap00[4];            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	unsigned char gap08[0x18];         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_lambda_3a36554d(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	BSScript::Object* aObject,
	BSFixedString aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133ae60 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_lambda_3a36554d(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, str_tutorial_event, pEventName,
				aFunctor.aObject, aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3a36554d

// @f4 0x14133af40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f544f7e4 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char str_tutorial_event[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}


// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	uint64_t field00,field08,field10,field18,field20,field28,field30,field38;   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	uint64_t aObject;                       // 00
	const BSFixedString* aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned int field00;            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	uint64_t field08,field10,field18;         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_lambda_f544f7e4(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	uint64_t aObject,
	const BSFixedString& aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133af40 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_lambda_f544f7e4(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			GameScript_Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, "menu open/close events for", pEventName,
				aFunctor.aObject, *aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f544f7e4

// @f4 0x14133b020  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fb16b42b {
int BGSGameScriptMenuEventHandler_lambda_fb16b42b_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_fb16b42b(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptMenuEventHandler_lambda_fb16b42b_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fb16b42b

// @f4 0x14133b0c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5fa9d02a {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_5fa9d02a(SlotTable* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptMenuEventHandler_lambda_5fa9d02a_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5fa9d02a

// @f4 0x14133b160  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_641fe83a {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct StreamBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    StreamBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                StreamBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct lambda_641fe83ae00fadf93497ef97a39c3a2f {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<lambda_641fe83ae00fadf93497ef97a39c3a2f> SaveFunctor;

// src: PC_PDB_2019 0x14133b160
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const lambda_641fe83ae00fadf93497ef97a39c3a2f& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_641fe83a

// @f4 0x14133b2e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_74e9058b {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptMenuEventHandler_lambda_74e9058b_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_74e9058b(SlotTable* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptMenuEventHandler_lambda_74e9058b_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_74e9058b

// @f4 0x14133b380  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f9f22f9d {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_f9f22f9d(SlotTable* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptMenuEventHandler_lambda_f9f22f9d_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f9f22f9d

// @f4 0x14133b420  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler {
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler

// @f4 0x14133ba10  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_EventRegistrationObjectList {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct EventRegistrationObjectList {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    EventRegistrationObjectList* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, EventRegistrationObjectList** value);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable_EventRegistrationObjectList(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    aFunctor(entries, &entries->value);
                    EventRegistrationObjectList* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&value->field_10, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_EventRegistrationObjectList

// @f4 0x14133bea0  game/script/BGSGameScriptUtils.h:295
namespace ns_GameScript_LoadSet_lambda_fe3797e5 {
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool BGSGameScriptMenuEventHandler_lambda_fe3797e5_operator_call(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = BGSGameScriptMenuEventHandler_lambda_fe3797e5_operator_call(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x14133bea0, GameScript::LoadSet for script object keys
bool GameScript_LoadSet_lambda_fe3797e5(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace ns_GameScript_LoadSet_lambda_fe3797e5

// @f4 0x14133c170  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_87334e7a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_87334e7a(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_87334e7a

// @f4 0x14133c1f0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_911f8ecd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_911f8ecd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_911f8ecd

// @f4 0x14133c270  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_cf9010ab {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_cf9010ab(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_cf9010ab

// @f4 0x14133c2f0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4cddb4c3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4cddb4c3

// @f4 0x14133c370  game/script/BGSGameScriptUtils.h:172
namespace ns_GameScript_SaveMap_EventRegistrationObjectList {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    struct StreamBuffer
    {
        char* pBuffer;
        unsigned __int64 uiSize;
        char* pCurrent;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const char* apData) throw();

    BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(unsigned __int64 auiBytes) throw();
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abWriteLength) throw();

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteData(const T& aData) throw()
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eError;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    class IHandleReaderWriter;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList
        {
        public:
            bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw();
        };
    }

    bool SaveEmptySet(BSStorage& arStorage) throw();
}

struct RegistrationMapEntry
{
    BSFixedString kKey;
    GameScript::Internal::EventRegistrationObjectList* pValue;
    RegistrationMapEntry* pNext;
};

class RegistrationMap
{
public:
    typedef RegistrationMapEntry entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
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

        entry_type* pEntry;
        entry_type* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it.pEntry->kKey, it.pEntry->pValue);
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct CompareFunctor
{
};

struct SaveKeyFunctor
{
    bool operator()(const BSFixedString& aKey) const throw()
    {
        return pStorage->WriteString(aKey.QString(), true) == BSStorageDefs::kSuccess;
    }

    BSStorage* pStorage;
};

bool GameScript_SaveMap_EventRegistrationObjectList(const RegistrationMap& aMapToSave, const CompareFunctor& aCompareFunctor,
                   const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw()
{
    unsigned int uiCount = aMapToSave.size();
    bool bSuccess = arStorage.WriteData(uiCount) == BSStorageDefs::kSuccess;
    if (bSuccess)
    {
        auto saveEntry = [&](const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue)
            -> BSContainer::ForEachResult
        {
            bSuccess = bSuccess && aSaveKeyFunctor(aKey);
            if (apValue)
                bSuccess = bSuccess && apValue->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
            else
                bSuccess = bSuccess && GameScript::SaveEmptySet(arStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        };
        aMapToSave.ForEach(saveEntry);
    }
    return bSuccess;
}
}   // namespace ns_GameScript_SaveMap_EventRegistrationObjectList

// @f4 0x14133c510  game/script/BGSGameScriptUtils.h:258
namespace ns_GameScript_SaveSet_lambda_641fe83a {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct StreamBuffer
{
	void* Capacity;
	void* Buffer;
	char* pHead;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct BSStorage
{
	virtual void Unk00();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	StreamBuffer* upStreamBuffer;
	bool UseStreamBuffer;

	template <class T>
	int Write(const T& a_value);
};

int BSStorage_PrepareStreamBuffer(BSStorage* a_stream, uint32_t a_size);

template <class T>
int BSStorage::Write(const T& a_value)
{
	int result;
	if (UseStreamBuffer && upStreamBuffer)
	{
		result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (result == 0)
		{
			StreamBuffer* out = upStreamBuffer;
			*reinterpret_cast<T*>(out->pHead) = a_value;
			out->pHead += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner
{
	void* unk00;
	EntryPool pool;

	bool GameScript_SaveSet_lambda_641fe83a(void* a_unused, void* a_entry, BSStorage* a_stream);
};

struct Entry;

void BSTScatterTableBase_ForEachImpl_lambda_641fe83a(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to BSTScatterTableBase_ForEachImpl_lambda_641fe83a.
bool PoolOwner::GameScript_SaveSet_lambda_641fe83a(void* aCompareFunctor, void* aSaveKeyFunctor, BSStorage* arStorage)
{
	bool ok = arStorage->Write(pool.FreeCount()) == 0;
	if (ok)
		BSTScatterTableBase_ForEachImpl_lambda_641fe83a(&pool, static_cast<Entry*>(aSaveKeyFunctor));
	return ok;
}
}   // namespace ns_GameScript_SaveSet_lambda_641fe83a

// @f4 0x14133c5b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler {
struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(SmartPtr* dst, const SmartPtr* src);
}

extern "C" void BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);


struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) {
        BSFixedString_ctor_2((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    BSFixedString key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_EventRegistrationObjectList(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool SetAt(ScatterEntryB* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable::SetAt(ScatterEntryB* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_EventRegistrationObjectList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler

// @f4 0x14133c730  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler {
void BSTScatterTableBase_Rehash_EventRegistrationObjectList(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_EventRegistrationObjectList(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler

// @f4 0x14133c960  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_3f5623e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3f5623e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_3f5623e4), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_3f5623e4

// @f4 0x14133caa0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_756bd238 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_756bd238;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_756bd238), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_756bd238

// @f4 0x14133cb40  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_3f5623e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3f5623e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_3f5623e4), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_3f5623e4

// @f4 0x14133cc80  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_756bd238 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_756bd238;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_756bd238), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_756bd238

// @f4 0x14133cee0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_EventRegistrationObjectList {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_EventRegistrationObjectList(TargetObject* object, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_EventRegistrationObjectList

// @f4 0x14133cf20  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_EventRegistrationObjectList {
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source);

// An object whose reference count is its first field.
struct EventRegistrationObjectList {
    volatile long refCount;
};

// A counted reference to such an object.
struct RefCountedPointer {
    EventRegistrationObjectList* object;
};

struct NamedReference {
    NamedReference* BSTScatterTableEntry_ctor_EventRegistrationObjectList(void* owner, const BSFixedString& name, const RefCountedPointer& reference);

    BSFixedString name;
    RefCountedPointer reference;
    void* owner;
};

// Sets the entry up with a copy of the name, a new reference to the object, and the owner; returns the entry.
NamedReference* NamedReference::BSTScatterTableEntry_ctor_EventRegistrationObjectList(void* apNext, const BSFixedString& aKey,
                                              const RefCountedPointer& aValue)
{
    BSFixedString_ctor_2(&this->name, &aKey);
    this->reference.object = aValue.object;
    if (aValue.object) {
        _InterlockedIncrement(&aValue.object->refCount);
    }
    this->owner = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_EventRegistrationObjectList

// @f4 0x14133d0b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_ctor

// @f4 0x14133d0f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_ctor

// @f4 0x14133d130  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_ctor

// @f4 0x14133d170  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_ctor

// @f4 0x14133d3b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList {
// Detached reference-counted payload released by its owning handle.
struct EventRegistrationObjectList
{
    volatile long refCount; // +0x00
    int unk04;
    int unk08;
    int unk0C;
    int unk10; // +0x10: argument passed to the destroy helper
};

struct OwnerHandle
{
    void* unk00;
    EventRegistrationObjectList* payload; // +0x08
};

extern "C"
{
    void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* object, void (*destroy)(), bool flag);
    void MemoryManager_Deallocate(void* pool, void* object, bool flag);
    void MemoryManager_UpdateInitState(void* pool, void* target);
    void BSFixedString_dtor(void* owner);
    void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
}

// BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList: 110 bytes.
void BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(OwnerHandle* owner)
{
    EventRegistrationObjectList* payload = owner->payload;
    if (payload)
    {
        if (_InterlockedDecrement(&payload->refCount) == 0)
        {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&payload->unk10, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, payload, false);
        }
    }
    BSFixedString_dtor(owner);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList

// @f4 0x14133d480  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_EventRegistrationObjectList {

struct EventRegistrationObjectList
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    EventRegistrationObjectList* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_EventRegistrationObjectList(Reference* reference)
{
    EventRegistrationObjectList* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_EventRegistrationObjectList

// @f4 0x14133d510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_dtor

// @f4 0x14133d530
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_dtor

// @f4 0x14133d550
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_dtor

// @f4 0x14133d570
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_dtor

// @f4 0x14133d600  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_EventRegistrationObjectList {
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(char*, char*);
void BSFixedString_operator_assign(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_operator_assign_EventRegistrationObjectList(char* self, char* aRhs)
{
    BSFixedString_operator_assign(self);
    BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler((self + 0x8), (aRhs + 0x8));
    char* v3 = *reinterpret_cast<char**>((aRhs + 0x10));
    *reinterpret_cast<char**>((self + 0x10)) = v3;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_EventRegistrationObjectList

// @f4 0x14133d640  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(previous->payload, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler

// @f4 0x14133d6c0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler_2 {
struct MemoryManager;
struct ScriptValue;
struct ScriptValueArray
{
    ScriptValue* values;
    uint32_t capacity;
    uint32_t size;
};

struct SharedScriptValues
{
    long references;
    uint32_t flags;
    void* owner;
    ScriptValueArray elements;
};

struct ScriptValueHandle
{
    SharedScriptValues* values;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(ScriptValue*);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ScriptValueArray* array, void (*destroy)(ScriptValue*), bool releaseStorage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptValueHandle& BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler_2(ScriptValueHandle& handle, SharedScriptValues* apRhs)
{
    SharedScriptValues* old = handle.values;
    if (apRhs != old)
    {
        if (apRhs)
            _InterlockedIncrement(&apRhs->references);

        handle.values = apRhs;
        if (old && !_InterlockedDecrement(&old->references))
        {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&old->elements, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler_2

// @f4 0x14133d870
namespace ns_BSTEventSink_LooksMenuEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class LooksMenuEvent;

// src: RTTI (BSTEventSink<LooksMenuEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_LooksMenuEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<LooksMenuEvent>::BSTEventSink_LooksMenuEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_LooksMenuEvent_scalar_deleting_dtor

// @f4 0x14133d8c0
namespace ns_BSTEventSink_TutorialEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class TutorialEvent;

// src: RTTI (BSTEventSink<TutorialEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TutorialEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TutorialEvent>::BSTEventSink_TutorialEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TutorialEvent_scalar_deleting_dtor

// @f4 0x14133d910
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_EventRegistrationObjectList {
struct ScriptRegistryEntry {
    void** dispatch;
    void* owner;
    void* registration;
    ScriptRegistryEntry* BSTScatterTableEntry_scalar_deleting_dtor_EventRegistrationObjectList(unsigned int deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern void BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(ScriptRegistryEntry* entry);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ScriptRegistryEntry* ScriptRegistryEntry::BSTScatterTableEntry_scalar_deleting_dtor_EventRegistrationObjectList(unsigned int deleteFlags)
{
    registration = nullptr;
    BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(this);
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_EventRegistrationObjectList

// @f4 0x14133d970
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4cddb4c3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4cddb4c3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4cddb4c3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4cddb4c3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4cddb4c3* CachedErrorMessageImpl_4cddb4c3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4cddb4c3

// @f4 0x14133d9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87334e7a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87334e7a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87334e7a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_87334e7a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87334e7a* CachedErrorMessageImpl_87334e7a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87334e7a

// @f4 0x14133da50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_911f8ecd {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_911f8ecd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_911f8ecd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_911f8ecd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_911f8ecd* CachedErrorMessageImpl_911f8ecd::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_911f8ecd

// @f4 0x14133dac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf9010ab {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_cf9010ab {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_cf9010ab* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_cf9010ab* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_cf9010ab* CachedErrorMessageImpl_cf9010ab::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf9010ab

// @f4 0x14133db30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3f5623e4 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_3f5623e4(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_3f5623e4(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3f5623e4

// @f4 0x14133db80
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_55872eda {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_55872eda(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_55872eda(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_55872eda

// @f4 0x14133dbd0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_756bd238 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_756bd238(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_756bd238(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_756bd238

// @f4 0x14133dc20
namespace ns_GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor {
struct EventRegistrationObjectList {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* member);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor(EventRegistrationObjectList* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(object->members, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_scalar_deleting_dtor

// @f4 0x14133dc90
namespace ns_GameScript_MenuEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_MenuEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_MenuEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_MenuEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_MenuEventHandler_scalar_deleting_dtor

// @f4 0x14133dd00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_EventRegistrationObjectList {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_EventRegistrationObjectList(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_EventRegistrationObjectList

// @f4 0x14133de00  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList(TargetObject* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_EventRegistrationObjectList

// @f4 0x14133de50  bsscript/bsscripttypetraitsobject.inl:433
namespace ns_BSScript_TypeTraits_BGSMessage_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSMessage(void* apThis);

void* BSScript_TypeTraits_BGSMessage_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSMessage(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_CreateVarFromValue

// @f4 0x14133de70  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_EventRegistrationObjectList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_EventRegistrationObjectList(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_EventRegistrationObjectList

// @f4 0x14133df30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptMenuEventHandler_2

// @f4 0x14133df90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_EventRegistrationObjectList {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_EventRegistrationObjectList(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_EventRegistrationObjectList

// @f4 0x14133e030  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg {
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
extern char str_Object_with_save_ID_0x_016I64X_is_missin_9[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg(CachedErrorMessageStandIn* self, void* arMessage) {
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
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Object_with_save_ID_0x_016I64X_is_missin_9, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(arMessage, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4cddb4c3_GetErrorMsg

// @f4 0x14133e100  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptMenuEventHandler_lambda_87334e7a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptMenuEventHandler_lambda_87334e7a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87334e7a_GetErrorMsg

// @f4 0x14133e180  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptMenuEventHandler_lambda_911f8ecd_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_911f8ecd_GetErrorMsg

// @f4 0x14133e200  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg {
extern "C" int atexit(void (*)());

class BSFixedString {
public:
    const char* pData;   // +0x00
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    BSFixedString& operator=(char const* aText) throw();
};



typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> Buffer;

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" char str_empty[];
extern "C" char str_sMenu_Events[];
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct Self {
    void* vtable;                // +0x00
    void* pLambda;               // +0x08
    BSFixedString sMessage;      // +0x10
};

// src: PC_PDB_2019 0x14133e200
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg(Self* self, BSFixedString& arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->sMessage.pData == BSFixedString_QEmptyString_empty.pData)
    {
        const char* pName = *(const char**)self->pLambda;
        {
            Buffer buffer;
            buffer.SPrintF(str_sMenu_Events, pName);
            self->sMessage = (buffer.pString ? buffer.pString : str_empty);
        }
    }
    arMessage = self->sMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf9010ab_GetErrorMsg

// @f4 0x14133e2d0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_EventRegistrationObjectListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x14133e3c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_EventRegistrationObjectList

// @f4 0x14133e470  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo() {}
    volatile long refCount;     // 0x08
};

struct Result
{
    Result() {}
    Result(const Result& o) : raw(o.raw) {}

    union
    {
        struct
        {
            int code;
            int pad;
        };
        uint64_t raw;
    };
};

class IVirtualMachine
{
public:
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool Fetch(int id, ObjectTypeInfo** out);     // slot 9 (+0x48)
};

Result* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(Result* result, ObjectTypeInfo** input, int flags);

Result* BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler(Result* out, IVirtualMachine* source)
{
    ObjectTypeInfo* held = 0;
    Result failed;
    Result fetched;
    Result* result;
    if (source->Fetch(0x6c, &held))
        result = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&fetched, &held, 0);
    else
    {
        failed.raw = 0;
        failed.code = 1;
        result = &failed;
    }
    *out = *result;
    ObjectTypeInfo* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSGameScriptMenuEventHandler

// @f4 0x14133e870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_EventRegistrationObjectList {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_EventRegistrationObjectList(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_EventRegistrationObjectList

// @f4 0x14133e980  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_EventRegistrationObjectList {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* item);

// A BSIntrusiveRefCounted container.
struct EventRegistrationObjectList {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_EventRegistrationObjectList(EventRegistrationObjectList* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_EventRegistrationObjectList

// @f4 0x14133e9e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSScript_Object {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_DestructItems_BSScript_Object();

class Shared_BSScript_Object_dtor
{
public:
    ~Shared_BSScript_Object_dtor() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

class SharedArray
{
public:
    Shared_BSScript_Object_dtor** data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove_BSScript_Object(uint32_t index, uint32_t count);
};

void SharedArray::BSTArray_Remove_BSScript_Object(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (data)
        {
            Shared_BSScript_Object_dtor** it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    Shared_BSScript_Object_dtor* shared = *it;
                    if (shared && shared->BSScript_Object_DecRef() == 0)
                        delete shared;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems_BSScript_Object();
    base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 8);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BSScript_Object

// @f4 0x14133eac0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_EventRegistrationObjectList {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_EventRegistrationObjectList(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_EventRegistrationObjectList

// @f4 0x14133eb10  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_EventRegistrationObjectList {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_EventRegistrationObjectList(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_EventRegistrationObjectList(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_EventRegistrationObjectList

// @f4 0x14133eb30  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:79
namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveAllRegistrations {
struct TableEntry;
struct Table;

struct LocalTableEntry;

// A hash table keyed by 64-bit values.
struct LocalTable
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    LocalTableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct EventRegistrationObjectList
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    LocalTable table;           // 0x10
    bool RemoveAllRegistrations(const uint64_t* key);
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(Table*,TableEntry*,uint32_t,const uint64_t*,uint8_t*);

// Removes key from the owner's table.
bool EventRegistrationObjectList::RemoveAllRegistrations(const uint64_t* apObjToUnregister)
{
    LocalTable* table = &this->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *apObjToUnregister, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy((Table*)table, (TableEntry*)table->entries, hash, apObjToUnregister, &removed);
}
}   // namespace ns_GameScript_Internal_EventRegistrationObjectList_RemoveAllRegistrations

// @f4 0x14133eb80  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_EventRegistrationObjectList {
// One 24-byte slot of the scatter table: key, value, chain link (null when the slot is free).
struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(Entry* dest, Entry* src);
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(uint64_t* dest, uint64_t* src);
void BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(Entry* entry);

struct Iterator {
    Entry* entry;
    Entry* end;
};

// A BSTScatterTable: hashed slots with chained collisions.
class ScatterTable {
public:
    Iterator BSTScatterTableBase_RemoveAtImpl_EventRegistrationObjectList(Iterator where);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

// Erases the entry the iterator points at and returns an iterator to the next used slot.
Iterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_EventRegistrationObjectList(Iterator aWhere)
{
    Entry* entry = aWhere.entry;
    if (entry) {
        Entry* removed = entry->next;
        if (removed) {
            if (removed == sentinel) {
                // Last link of its chain: unlink it from its predecessor and free the slot itself.
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                Entry* prev = &entries[hash & (capacity - 1)];
                if (prev != entry) {
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = sentinel;
                }
                removed = entry;
                ++entry;
            } else {
                // Pull the next link of the chain into this slot and free that one instead.
                BSFixedString_operator_assign(entry, removed);
                BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(&entry->value, &removed->value);
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = 0;
            BSTScatterTableDefaultKVStorage_dtor_EventRegistrationObjectList(removed);
            ++freeCount;
        }
        // Skip forward to the next used slot.
        bool found = false;
        while (!found && entry < aWhere.end) {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    Iterator result;
    result.entry = entry;
    result.end = aWhere.end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_EventRegistrationObjectList

// @f4 0x14133ec80  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_EventRegistrationObjectList {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_EventRegistrationObjectList(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_EventRegistrationObjectList(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_EventRegistrationObjectList

// @f4 0x14133ece0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_EventRegistrationObjectList {

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void BSTScatterTableBase_ReserveImpl_EventRegistrationObjectList(ScatterTable* table, uint32_t auiSize)
{
    if (!auiSize)
        return;
    if (table->entries || table->capacity)
        return;

    uint32_t capacity = 1;
    uint32_t shiftsRemaining = 31;
    while (capacity < auiSize && shiftsRemaining--)
        capacity *= 2;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScatterEntry* entry = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ScatterEntry) * static_cast<size_t>(capacity), 0, false));
    table->entries = entry;
    if (entry) {
        table->capacity = capacity;
        table->freeCount = capacity;
        table->freeHint = capacity;
        if (capacity) {
            do {
                entry->next = 0;
                ++entry;
            } while (--capacity);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_EventRegistrationObjectList

// @f4 0x14133edd0  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler {
void BSFixedString_operator_assign(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler(char* apThis, char* aRhs)
{
	BSFixedString_operator_assign(apThis, aRhs);
	BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(apThis + 8, aRhs + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler

// @f4 0x14133ee00  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler_2 {
void BSFixedString_operator_assign(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler_2(char* apThis, void* aKey, void* aValue)
{
	BSFixedString_operator_assign(apThis, aKey);
	BSTSmartPointer_operator_assign_GameScript_Internal_EventRegistrationObjectList_BGSGameScriptMenuEventHandler(apThis + 8, aValue);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_BSTSmartPointer_GameScript_BGSGameScriptMenuEventHandler_2

// @f4 0x14133ee40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_EventRegistrationObjectList(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_EventRegistrationObjectList(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler_2

// @f4 0x14133ef90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_EventRegistrationObjectList(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptMenuEventHandler(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_EventRegistrationObjectList(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptMenuEventHandler_2

// @f4 0x14133f390  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_3f5623e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3f5623e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3f5623e4;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_3f5623e4

// @f4 0x14133f420  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_55872eda {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_55872eda;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_55872eda7971030057a292dfb64e1621>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_55872eda_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_55872eda;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_55872eda

// @f4 0x14133f4a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_756bd238 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_756bd238;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_756bd238;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_756bd238

// @f4 0x14133f530  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_3f5623e4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3f5623e4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda3f5623e4FuncImpl
{
    virtual Lambda3f5623e4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda3f5623e4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda3f5623e4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda3f5623e4FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_3f5623e4

// @f4 0x14133f590  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_55872eda {
struct ManagedObject;
struct ObjectDispatch
{
    void* baseMethods[5];
    void (*destroy)(ManagedObject* object, uint32_t flags);
};
struct ManagedObject
{
    ObjectDispatch* dispatch;
};

struct ObjectHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ObjectHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ObjectHeap* heap, ManagedObject* object);

void std_Func_impl_Delete_this_lambda_55872eda(ManagedObject* object, bool _Deallocate)
{
    object->dispatch->destroy(object, 0);
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_55872eda

// @f4 0x14133f5f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_756bd238 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_756bd238...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda756bd238FuncImpl
{
    virtual Lambda756bd238FuncImpl* _Copy(void* where) = 0;
    virtual Lambda756bd238FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda756bd238FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda756bd238FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_756bd238

// @f4 0x14133f650  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_3f5623e4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptMenuEventHandler_lambda_3f5623e4_operator_call(void*);

void std_Func_impl_Do_call_lambda_3f5623e4(Object* apArg1)
{
    BGSGameScriptMenuEventHandler_lambda_3f5623e4_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_3f5623e4

// @f4 0x14133f660  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_55872eda {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptMenuEventHandler_lambda_55872eda_operator_call(void*);

void std_Func_impl_Do_call_lambda_55872eda(Object* apArg1)
{
    BGSGameScriptMenuEventHandler_lambda_55872eda_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_55872eda

// @f4 0x14133f670  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_756bd238 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptMenuEventHandler_lambda_756bd238_operator_call(void*);

void std_Func_impl_Do_call_lambda_756bd238(Object* apArg1)
{
    BGSGameScriptMenuEventHandler_lambda_756bd238_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_756bd238

// @f4 0x14133f680  VC/xrefwrap:326
void* std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}

// @f4 0x14133f690  VC/xrefwrap:321
void* std_Callable_base_lambda_3f5623e4_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14133f6a0  VC/xrefwrap:326
void* std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}

// @f4 0x14133f6b0  VC/xrefwrap:321
void* std_Callable_base_lambda_55872eda_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14133f6c0  VC/xrefwrap:326
void* std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler(void* value)
{
    return value;
}

// @f4 0x14133f6d0  VC/xrefwrap:321
void* std_Callable_base_lambda_756bd238_0_Get_BGSGameScriptMenuEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14133f6e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_3f5623e4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_3f5623e4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_3f5623e4

// @f4 0x14133f6f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_55872eda {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_55872eda(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_55872eda

// @f4 0x14133f700  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_756bd238 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_756bd238(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_756bd238

// @f4 0x14133f710  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_3f5623e4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3f5623e4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3f5623e4_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3f5623e4;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_3f5623e4

// @f4 0x14133f7a0  VC/functional:239
// src: RTTI -- std::_Func_impl<lambda_55872eda7971030057a292dfb64e1621,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_55872eda[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable0;
    uint64_t callable1;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* FuncImpl_Copy(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = std_Func_impl_vftable_lambda_55872eda;
        where->callable0 = self->callable0;
        where->callable1 = self->callable1;
    }
    (void)scratch;
    return where;
}

// @f4 0x14133f820  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_756bd238 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_756bd238;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_756bd238_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_756bd238;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_756bd238

// @f4 0x14133f8b0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_3f5623e4_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_3f5623e4()
{
    return lambda_3f5623e4_RTTI_Type_Descriptor;
}

// @f4 0x14133f8c0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_55872eda_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_55872eda()
{
    return lambda_55872eda_RTTI_Type_Descriptor;
}

// @f4 0x14133f8d0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_756bd238_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_756bd238()
{
    return lambda_756bd238_RTTI_Type_Descriptor;
}

// @f4 0x14133f8e0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3f5623e4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_3f5623e4(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3f5623e4

// @f4 0x14133f930  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_55872eda {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_55872eda(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_55872eda

// @f4 0x14133f980  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_756bd238 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_756bd238(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_756bd238

// @f4 0x14133f9f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3f5623e4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_3f5623e4(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3f5623e4

// @f4 0x14133fa40  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_55872eda {
struct MemoryManager;
struct ThreadScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScratchHeap* heap, void* allocation);

struct ScratchAllocator
{
    void BSTThreadScrapSTLAllocator_deallocate_lambda_55872eda(void* allocation);
};

void ScratchAllocator::BSTThreadScrapSTLAllocator_deallocate_lambda_55872eda(void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ThreadScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_55872eda

// @f4 0x14133fa90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_756bd238 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_756bd238(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_756bd238

// @f4 0x142ad3c70  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ad3cc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler

// @f4 0x142ad3cd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler

// @f4 0x142ad3ce0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptMenuEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptMenuEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptMenuEventHandler);
}

// @f4 0x142ad3cf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptMenuEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptMenuEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptMenuEventHandler, 0);
}

// @f4 0x142ad3d00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptMenuEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptMenuEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d20  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptMenuEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d50  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptMenuEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptMenuEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3d80  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:24
namespace ns_init_GameScript_sOnLooksMenuEventC {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnLooksMenuEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnLooksMenuEventC()
{
    BSFixedString_ctor_char(&sOnLooksMenuEventC, "OnLooksMenuEvent");
    atexit_atonexit(atexit_GameScript_sOnLooksMenuEventC);
}
}   // namespace ns_init_GameScript_sOnLooksMenuEventC

// @f4 0x142ad3db0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:23
namespace ns_init_GameScript_sOnMenuOpenCloseEventC {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnMenuOpenCloseEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnMenuOpenCloseEventC()
{
    BSFixedString_ctor_char(&sOnMenuOpenCloseEventC, "OnMenuOpenCloseEvent");
    atexit_atonexit(atexit_GameScript_sOnMenuOpenCloseEventC);
}
}   // namespace ns_init_GameScript_sOnMenuOpenCloseEventC

// @f4 0x142ad3de0  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:25
namespace ns_init_GameScript_sOnTutorialEventC {
class BSFixedString;
extern BSFixedString sOnTutorialEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnTutorialEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnTutorialEventC()
{
    BSFixedString_ctor_char(&sOnTutorialEventC, "OnTutorialEvent");
    atexit_atonexit(atexit_GameScript_sOnTutorialEventC);
}
}   // namespace ns_init_GameScript_sOnTutorialEventC

// @f4 0x142ad3e10  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptMenuEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3e40  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptMenuEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3e70  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3ea0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptMenuEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptMenuEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler

// @f4 0x142ad3ed0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler = fBS2HkScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142ad3f00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptMenuEventHandler = fHk2BSScaleSC_BGSGameScriptMenuEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptMenuEventHandler

// @f4 0x142bf7780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptMenuEventHandler

// @f4 0x142bf7790
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptMenuEventHandler()
{
}

// @f4 0x142bf77a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf77b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptMenuEventHandler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf77c0
namespace ns_atexit_GameScript_sOnLooksMenuEventC {
class BSFixedString;
extern BSFixedString sOnLooksMenuEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnLooksMenuEventC destroys the static string. The paired initializer constructs the "OnLooksMenuEvent" fixed string.
void DestroyOnLooksMenuEventString()
{
    BSFixedString_dtor(&sOnLooksMenuEventC);
}
}   // namespace ns_atexit_GameScript_sOnLooksMenuEventC

// @f4 0x142bf77d0
namespace ns_atexit_GameScript_sOnMenuOpenCloseEventC {
class BSFixedString;
extern BSFixedString sOnMenuOpenCloseEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnMenuOpenCloseEventC destroys the static string. The paired initializer constructs the "OnMenuOpenCloseEvent" fixed string.
void DestroyOnMenuOpenCloseEventString()
{
    BSFixedString_dtor(&sOnMenuOpenCloseEventC);
}
}   // namespace ns_atexit_GameScript_sOnMenuOpenCloseEventC

// @f4 0x142bf77e0
namespace ns_atexit_GameScript_sOnTutorialEventC {
class BSFixedString;
extern BSFixedString sOnTutorialEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnTutorialEventC destroys the static string. The paired initializer constructs the "OnTutorialEvent" fixed string.
void DestroyOnTutorialEventString()
{
    BSFixedString_dtor(&sOnTutorialEventC);
}
}   // namespace ns_atexit_GameScript_sOnTutorialEventC

// @f4 0x142bf77f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7800
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7810
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptMenuEventHandler

// @f4 0x142bf7820
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptMenuEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptMenuEventHandler);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptMenuEventHandler
