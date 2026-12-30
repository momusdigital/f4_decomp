// Functions of game/script/eventhandlers/BGSGameScriptBasicEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include <memory>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <utility>
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "shared/CallbackObj.h"
#include "shared/FuncBase.h"
#include "shared/ScrapFunc.h"
#include "shared/SmallBufGuard.h"
#include "shared/SmartPtr.h"
#include "shared/VarType.h"
#include "shared/Form.h"
#include "shared/FixedString.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "types/TESLoadGameEvent.h"
#include "types/BGSLocation.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "types/TESFurnitureEvent.h"

// @f4 0x141458a60  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:271
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSLocationLoadedEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLocationLoadedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct BGSLocationLoadedEvent {
    Form* pLocation;
};

struct BasicEventHandler {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const BGSLocationLoadedEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458a60
uint32_t BasicEventHandler::ProcessEvent(const BGSLocationLoadedEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.pLocation;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationLoadedEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSLocationLoadedEvent

// @f4 0x141458b90  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:283
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerCompanionDismiss {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCompanionDismissEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct BGSOnPlayerCompanionDismiss {
    Form* hRef;
};

struct BasicEventHandler {
    uint8_t pad00[0x1f0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const BGSOnPlayerCompanionDismiss& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458b90
uint32_t BasicEventHandler::ProcessEvent(const BGSOnPlayerCompanionDismiss& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hRef;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCompanionDismissEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerCompanionDismiss

// @f4 0x141458e40  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:323
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerEnterVertibirdEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer_2;
    extern void* sOnPlayerEnterVertibirdEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* pArg;
    void* rVM;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = pArg;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct BasicEventHandler {
    uint8_t pad00[0x1e8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141458e40
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141458e40
uint32_t BasicEventHandler::ProcessEvent(const void* arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, arEvt, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerEnterVertibirdEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerEnterVertibirdEvent

// @f4 0x1414592b0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:375
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerHealTeammateEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer_2;
    extern void* sOnPlayerHealTeammateEventC;
    extern SingleArg* GameScript_SingleActorArgument_ctor_NiPointer(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleActorArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct BasicEventHandler {
    uint8_t pad00[0x1d0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414592b0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414592b0
uint32_t BasicEventHandler::ProcessEvent(const void* arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleActorArgument(GameScript_SingleActorArgument_ctor_NiPointer(&arg, arEvt, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerHealTeammateEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerHealTeammateEvent

// @f4 0x141459720  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:439
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerSwimmingEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerSwimmingEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer_2;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct BGSOnPlayerSwimmingEvent {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x1b0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const BGSOnPlayerSwimmingEvent& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141459720
uint32_t BasicEventHandler::ProcessEvent(const BGSOnPlayerSwimmingEvent& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerSwimmingEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerSwimmingEvent

// @f4 0x141459860  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:451
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerUseWorkBenchEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer_2;
    extern void* sOnPlayerUseWorkBenchEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* pArg;
    void* rVM;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = pArg;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct BasicEventHandler {
    uint8_t pad00[0x1a8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459860
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141459860
uint32_t BasicEventHandler::ProcessEvent(const void* arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, arEvt, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerUseWorkBenchEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnPlayerUseWorkBenchEvent

// @f4 0x1414599d0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:463
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnSpeechChallengeAvailable {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer_2;
    extern void* sOnSpeechChallengeAvailableC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* pArg;
    void* rVM;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = pArg;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct BasicEventHandler {
    uint8_t pad00[0x1a0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414599d0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414599d0
uint32_t BasicEventHandler::ProcessEvent(const void* arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, arEvt, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnSpeechChallengeAvailableC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSOnSpeechChallengeAvailable

// @f4 0x141459cc0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:475
namespace ns_GameScript_BasicEventHandler_ProcessEvent_RadioManager {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char sOnPipboyRadioDetectionEventC;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment) throw();

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (pointer)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

namespace GameScript
{
    template <class T>
    class SingleSimpleArgument
    {
    public:
        SingleSimpleArgument(T value, void* context) : value(value), context(context) {}
        SingleSimpleArgument(const SingleSimpleArgument& other) : value(other.value), context(other.context) {}
        bool operator()(BSScrapArray<BSScript::Variable>& args);

        T value;
        void* context;
    };
}

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor() throw();

    volatile long refCount;   // 0x08
};

struct ResultPtr
{
    ResultPtr() throw() : ptr(0) {}
    ~ResultPtr() throw()
    {
        IStackCallbackFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    IStackCallbackFunctor* ptr;
};


void GameVM_SendEventToObjectAndRelated(void* vm, void* object, void* eventName, const ScriptArgumentFunction& args,
                   const ScriptArgumentFunction& callback, ResultPtr* result) throw();

class TESObjectREFR
{
public:
    uint8_t GetFormType() const { return formType; }

    char pad00[0x1a];
    uint8_t formType;   // 0x1a
};

struct PipboyTransmitterDetectionEvent
{
    TESObjectREFR* rTransmitter;   // 0x00
    bool Detected;              // 0x08
};

class HandlePolicy
{
public:
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void* GetObject(uint8_t type, TESObjectREFR* form) throw();
};

class BasicEventHandler
{
public:
    int GameScript_BasicEventHandler_ProcessEvent_RadioManager(const PipboyTransmitterDetectionEvent& event);

    char pad000[0x190];
    void* vm;                           // 0x190
    char pad198[0x1a0 - 0x198];
    HandlePolicy* policy;     // 0x1a0
    char pad1a8[0x1b0 - 0x1a8];
    void* context;                      // 0x1b0
};

// Sets the thread's memory context for the lifetime of the object.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

int BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_RadioManager(const PipboyTransmitterDetectionEvent& arEvt)
{
    ScopedMemoryContext memoryContext(0x12);
    {
        void* object = policy->GetObject(arEvt.rTransmitter->GetFormType(), arEvt.rTransmitter);
        ScriptArgumentFunction callback;
        GameScript::SingleSimpleArgument<bool> argument(arEvt.Detected, context);
        ScriptArgumentFunction args(argument, BSTThreadScrapSTLAllocator<void>());
        ResultPtr result;
        GameVM_SendEventToObjectAndRelated(vm, object, &sOnPipboyRadioDetectionEventC, args, callback, &result);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_RadioManager

// @f4 0x141459e50  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:487
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESActivateEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnActivateEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* pArg;
    void* rVM;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = pArg;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


class TESObjectREFR;
struct TESActivateEvent {
    Form* hObjectActivated;
    TESObjectREFR* hActionRef;
};
struct BasicEventHandler {
    uint8_t pad00[0x180];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459e50
    uint32_t ProcessEvent(const TESActivateEvent& ev, void* source);
};

// src: PC_PDB_2019 0x141459e50
uint32_t BasicEventHandler::ProcessEvent(const TESActivateEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hObjectActivated;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.hActionRef, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnActivateEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESActivateEvent

// @f4 0x14145a140  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:592
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent {
class TESFileArray;
struct TESForm {
  void *methods;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESBookReadEvent {
  TESForm *reference;
  unsigned ownerID;
  unsigned short uniqueID;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct BookReadEventSink {
  void *eventSinks[46];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
extern FixedString sOnReadEventC;
extern bool BSScript_ZeroFunctionArguments(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
inline ScrapHeap *currentScrapHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  volatile long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    IStackCallbackFunctor *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern void GameVM_SendEventToRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
struct VirtualMachineMethods {
  void (*precedingMethods[43])();
  void (*sendEvent)(VirtualMachine *, uint64_t, const FixedString &,
                    const ArgumentBuilder &, const EventFilter &,
                    const CallbackPtr &);
};
struct VirtualMachine {
  VirtualMachineMethods *methods;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, event string "OnRead".
BSEventNotifyControl GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent(BookReadEventSink *sink,
                                   const TESBookReadEvent &arEvt,
                                   BSTEventSource<TESBookReadEvent> *) {
  MemoryContext context(18);
  bool hasInstance = arEvt.uniqueID != 0;
  if (hasInstance) {
    uint64_t instanceHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.uniqueID, arEvt.ownerID);
    EventFilter filter;
    ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
    sink->vm->methods->sendEvent(sink->vm, instanceHandle, sOnReadEventC,
                                 arguments, filter, CallbackPtr());
  }
  if (arEvt.reference) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, arEvt.reference->formType, arEvt.reference);
    if (hasInstance) {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToRelated(sink->gameVM, handle, sOnReadEventC, arguments, filter,
                    CallbackPtr());
    } else {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnReadEventC, arguments, filter,
                    CallbackPtr());
    }
  }
  context.restore();
  return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent

// @f4 0x14145a3e0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:619
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCellAttachDetachEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCellDetachEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnCellAttachEventC;
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESCellAttachDetachEvent {
    Form* hObj;
    uint8_t bAttached;
};

struct BasicEventHandler {
    uint8_t pad00[0x168];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESCellAttachDetachEvent& ev, void* source);
};

// Dispatches a cell attach or detach Papyrus event and updates policy on detach.
// src: PC_PDB_2019 0x14145a3e0
uint32_t BasicEventHandler::ProcessEvent(const TESCellAttachDetachEvent& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.hObj;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        {
            const void* evName = ev.bAttached ? &sOnCellAttachEventC : &sOnCellDetachEventC;
            ScrapFunc filterFunc;
            ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments_address);
            SmartPtr callback;
            GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
        }
        if (!ev.bAttached) {
            GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
        }
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCellAttachDetachEvent

// @f4 0x14145a910  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:716
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeEnterEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCommandModeEnterEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESCommandModeEnterEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x148];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESCommandModeEnterEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145a910
uint32_t BasicEventHandler::ProcessEvent(const TESCommandModeEnterEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments_address);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeEnterEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeEnterEvent

// @f4 0x14145aa40  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:728
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeExitEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCommandModeExitEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESCommandModeExitEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x140];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESCommandModeExitEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145aa40
uint32_t BasicEventHandler::ProcessEvent(const TESCommandModeExitEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments_address);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeExitEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeExitEvent

// @f4 0x14145b020  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:789
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeferredKillEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnDeferredKill;
    extern SingleArg* GameScript_SingleActorArgument_ctor_NiPointer(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleActorArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


class TESObjectREFR;
struct TESDeferredKillEvent {
    Form* hActorDying;
    TESObjectREFR* hActorKiller;
};
struct BasicEventHandler {
    uint8_t pad00[0x128];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b020
    uint32_t ProcessEvent(const TESDeferredKillEvent& ev, void* source);
};

// src: PC_PDB_2019 0x14145b020
uint32_t BasicEventHandler::ProcessEvent(const TESDeferredKillEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hActorDying;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleActorArgument(GameScript_SingleActorArgument_ctor_NiPointer(&arg, &arEvt.hActorKiller, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnDeferredKill, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeferredKillEvent

// @f4 0x14145b310  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:825
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterBleedoutEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEnterBleedoutEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESEnterBleedoutEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x118];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESEnterBleedoutEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b310
uint32_t BasicEventHandler::ProcessEvent(const TESEnterBleedoutEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterBleedoutEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterBleedoutEvent

// @f4 0x14145b440  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:837
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterSneakingEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEnterSneakingEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESEnterSneakingEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x110];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESEnterSneakingEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b440
uint32_t BasicEventHandler::ProcessEvent(const TESEnterSneakingEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterSneakingEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterSneakingEvent

// @f4 0x14145b570  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:849
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStartEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEscortWaitStartEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESEscortWaitStartEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x108];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESEscortWaitStartEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b570
uint32_t BasicEventHandler::ProcessEvent(const TESEscortWaitStartEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStartEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStartEvent

// @f4 0x14145b6a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:861
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStopEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEscortWaitStopEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESEscortWaitStopEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x100];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESEscortWaitStopEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b6a0
uint32_t BasicEventHandler::ProcessEvent(const TESEscortWaitStopEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStopEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStopEvent

// @f4 0x14145b7d0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:499
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESExitFurnitureEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnExitFurnitureEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* refr;
    void* ivm;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


class TESObjectREFR;
struct TESExitFurnitureEvent {
    Form* spFurnitureExited;
    TESObjectREFR* spActionRef;
};
struct BasicEventHandler {
    uint8_t pad00[0xf8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b7d0
    uint32_t ProcessEvent(const TESExitFurnitureEvent& ev, void* source);
};

// src: PC_PDB_2019 0x14145b7d0
uint32_t BasicEventHandler::ProcessEvent(const TESExitFurnitureEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.spFurnitureExited;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.spActionRef, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnExitFurnitureEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESExitFurnitureEvent

// @f4 0x14145b940  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:873
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESFurnitureEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnSitEventC;
    extern uint64_t sOnGetUpEventC;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* refr;
    void* ivm;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};



struct TESFurnitureEvent {
    Form* hActor;
    TESObjectREFR* hTargetFurniture;
    uint32_t eType;
};

struct BasicEventHandler {
    uint8_t pad00[0xf0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const TESFurnitureEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const TESFurnitureEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    {
        Form* obj = arEvt.hActor;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        SingleObjectRefrHandleArgument arg;
        ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.hTargetFurniture, ivm));
        SmartPtr callback;
        const uint64_t* evName = (arEvt.eType == ::TESFurnitureEvent::FURNITURE_EVENT_ENTER) ? &sOnSitEventC : &sOnGetUpEventC;
        GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    }
    if (arEvt.eType == ::TESFurnitureEvent::FURNITURE_EVENT_EXIT) {
        GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESFurnitureEvent

// @f4 0x14145bad0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:892
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESGrabReleaseEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnReleaseEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnGrabEventC;
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESGrabReleaseEvent {
    Form* pRef;
    uint8_t bGrabbed;
};

struct BasicEventHandler {
    uint8_t pad00[0xe8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESGrabReleaseEvent& ev, void* source);
};

// Dispatches a conditional Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bad0
uint32_t BasicEventHandler::ProcessEvent(const TESGrabReleaseEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.pRef;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    const void* evName = arEvt.bGrabbed ? &sOnGrabEventC : &sOnReleaseEventC;
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESGrabReleaseEvent

// @f4 0x14145bda0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:924
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLimbCrippleEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class ActorValueInfo;
struct TESLimbCrippleEvent {
  TESForm *pActor;
  ActorValueInfo* pLimbValue;
  unsigned char eLimb;
  bool bCrippled;
};

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_lambda_00842126;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T *>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct CrippleCaptures {
  const TESLimbCrippleEvent *pEvt;
  GameScript::BasicEventHandler *pHandler;
};
static inline FunctionMethods *tableOf(const CrippleCaptures &) { return &std_Func_impl_vftable_lambda_00842126; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnPartialCrippleEventC, sOnCrippleEventC;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[0x118];
};
struct LaterEventSinks {
  virtual ~LaterEventSinks();
  char sinks[0xc0];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<TESLimbCrippleEvent>,
                          public LaterEventSinks {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                            BSTEventSource<TESLimbCrippleEvent> *);
};

// src: PC_PDB_2019 0x14145bda0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                                     BSTEventSource<TESLimbCrippleEvent> *) {
  ScriptContext context;
  VMHandle handle = rHandlePolicy.GetHandle(arEvt.pActor->formType, arEvt.pActor);
  {
    Filter filter;
    CrippleCaptures captures = {&arEvt, this};
    Arguments args(captures);
    GameVM_SendEventToObjectAndRelated(&rGameVM, handle, arEvt.bCrippled ? sOnPartialCrippleEventC : sOnCrippleEventC, args, filter, Callback());
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLimbCrippleEvent

// @f4 0x14145bf30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:947
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLoadGameEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerLoadGameEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer_2;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};



struct BasicEventHandler {
    uint8_t pad00[0xd0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESLoadGameEvent& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bf30
uint32_t BasicEventHandler::ProcessEvent(const TESLoadGameEvent& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerLoadGameEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLoadGameEvent

// @f4 0x14145c070  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:962
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLocationClearedEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLocationClearedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESLocationClearedEvent {
    BGSLocation* pLoc;
};

struct BasicEventHandler {
    uint8_t pad00[0xc8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESLocationClearedEvent& ev, void* source);
};

// Dispatches a location cleared Papyrus event when the location flag is set.
// src: PC_PDB_2019 0x14145c070
uint32_t BasicEventHandler::ProcessEvent(const TESLocationClearedEvent& ev, void* source) {
    (void)source;
    if (ev.pLoc->bCleared != 0) {
        MemoryContextTracker tracker(0x12);
        BGSLocation* obj = ev.pLoc;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->cFormType, obj);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationClearedEventC, &argFunc, &filterFunc, &callback);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLocationClearedEvent

// @f4 0x14145c1c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:977
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLockChangedEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLockStateChangedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESLockChangedEvent {
    Form* hLockedObject;
};

struct BasicEventHandler {
    uint8_t pad00[0xc0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESLockChangedEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c1c0
uint32_t BasicEventHandler::ProcessEvent(const TESLockChangedEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hLockedObject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLockStateChangedEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLockChangedEvent

// @f4 0x14145c750  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1035
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOnPCDialogueTargetEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerDialogueTargetEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESOnPCDialogueTargetEvent {
    Form* hRef;
};

struct BasicEventHandler {
    uint8_t pad00[0xa8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESOnPCDialogueTargetEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c750
uint32_t BasicEventHandler::ProcessEvent(const TESOnPCDialogueTargetEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hRef;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerDialogueTargetEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOnPCDialogueTargetEvent

// @f4 0x14145c880  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1049
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOpenCloseEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnOpenEventC;
    extern uint64_t sOnCloseEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* refr;
    void* ivm;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};



struct TESOpenCloseEvent {
    Form* pRef;
    TESObjectREFR* pActiveRef;
    uint8_t bOpened;
};

struct BasicEventHandler {
    uint8_t pad00[0xa0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const TESOpenCloseEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const TESOpenCloseEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.pRef;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.pActiveRef, ivm));
    SmartPtr callback;
    const uint64_t* evName = arEvt.bOpened ? &sOnOpenEventC : &sOnCloseEventC;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOpenCloseEvent

// @f4 0x14145ca00  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1061
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESPickpocketFailedEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* PickPocketFailedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESPickpocketFailedEvent {
    Form* spVictimRef;
};

struct BasicEventHandler {
    uint8_t pad00[0x98];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESPickpocketFailedEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145ca00
uint32_t BasicEventHandler::ProcessEvent(const TESPickpocketFailedEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.spVictimRef;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &PickPocketFailedEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESPickpocketFailedEvent

// @f4 0x14145ce60  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1122
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESResetEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnResetEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct IVirtualMachine {
    virtual void v0() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void CreateStruct() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void OnReset(uint64_t handle) = 0;
};

struct TESObjectREFR {
    uint8_t pad00[0x10];
    uint32_t iFormFlags;
    uint8_t pad14[6];
    uint8_t cFormType;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct TESResetEvent {
    TESObjectREFR* hObject;
};

struct BasicEventHandler {
    uint8_t pad00[0x88];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    IVirtualMachine* ivm;

    uint32_t ProcessEvent(const TESResetEvent& ev, void* source);
};

// Notifies the VM and dispatches a reset Papyrus event for non-deleted forms.
// src: PC_PDB_2019 0x14145ce60
uint32_t BasicEventHandler::ProcessEvent(const TESResetEvent& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    TESObjectREFR* obj = ev.hObject;
    if (!obj->IsDeleted()) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->cFormType, obj);
        ivm->OnReset(handle);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnResetEventC, &argFunc, &filterFunc, &callback);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESResetEvent

// @f4 0x14145cfc0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1143
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSellEvent {
extern __declspec(thread) uint32_t etMemContextS;

struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The callable held by an Unknown_Function; slot 4 destroys it.
class Unknown_Callable {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20(bool deallocate);
};

// A function object with small inline storage; the callable lives in the storage or on the heap.
struct Unknown_Function {
    ~Unknown_Function()
    {
        if (unk18) {
            unk18->Unk20(unk18 != reinterpret_cast<Unknown_Callable*>(this));
            unk18 = nullptr;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_Callable* unk18;
};

struct Unknown_EmptyFunction : Unknown_Function {
    Unknown_EmptyFunction() { unk18 = nullptr; }
};

class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;

    void Release()
    {
        uint32_t count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if (!(count & 0x3ff)) {
            DeleteThis();
        }
    }
};

class Unknown_ObjectBase {
public:
    virtual ~Unknown_ObjectBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Unknown_Object : public Unknown_ObjectBase, public NiRefObject {
};

struct Unknown_ObjectPtr {
    ~Unknown_ObjectPtr()
    {
        if (unk00) {
            unk00->Release();
        }
    }

    Unknown_Object* unk00;
    uint64_t unk08;
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();

    uint32_t unk08;
};

struct Unknown_ResultPtr {
    Unknown_ResultPtr() : unk00(nullptr) {}
    ~Unknown_ResultPtr()
    {
        IStackCallbackFunctor* result = unk00;
        if (result && !_InterlockedDecrement(reinterpret_cast<long*>(&result->unk08))) {
            delete result;
        }
    }

    IStackCallbackFunctor* unk00;
};

struct TESSellEvent {
    uint64_t hSellerActor;
    uint32_t uiBuyerID;
    uint16_t usUniqueID;
};

class Unknown_Type;
class Unknown_Source;
class Unknown_Handler;
class LocalUnknown;
extern LocalUnknown sOnSellEventC;

Unknown_Type* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t kind, uint32_t id);
Unknown_ObjectPtr* GameScript_SingleActorArgument_ctor_NiPointer(Unknown_ObjectPtr* result, TESSellEvent* arg, Unknown_Source* source);
void BSCore_CreateThreadScrapFunction_SingleActorArgument(Unknown_Function* function, Unknown_ObjectPtr* object);
void GameVM_SendEventToObjectAndRelated(Unknown_Handler* handler, Unknown_Type* type, LocalUnknown* name, Unknown_Function* function, Unknown_Function* callback, Unknown_ResultPtr* result);

class BasicEventHandler {
public:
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Unknown_Handler* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    Unknown_Source* unkA0;

    uint32_t GameScript_BasicEventHandler_ProcessEvent_TESSellEvent(TESSellEvent* arg);
};

uint32_t BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_TESSellEvent(TESSellEvent* arEvt)
{
    Unknown_ContextScope context(0x12);
    Unknown_Type* type = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt->usUniqueID, arEvt->uiBuyerID);
    Unknown_EmptyFunction callback;
    Unknown_ObjectPtr object;
    Unknown_Function function;
    BSCore_CreateThreadScrapFunction_SingleActorArgument(&function, GameScript_SingleActorArgument_ctor_NiPointer(&object, arEvt, unkA0));
    Unknown_ResultPtr result;
    GameVM_SendEventToObjectAndRelated(unk80, type, &sOnSellEventC, &function, &callback, &result);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSellEvent

// @f4 0x14145d2a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1188
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSwitchRaceCompleteEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnRaceSwitchCompleteEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct TESSwitchRaceCompleteEvent {
    Form* hSubject;
};

struct BasicEventHandler {
    uint8_t pad00[0x70];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const TESSwitchRaceCompleteEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145d2a0
uint32_t BasicEventHandler::ProcessEvent(const TESSwitchRaceCompleteEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hSubject;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnRaceSwitchCompleteEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSwitchRaceCompleteEvent

// @f4 0x14145d660  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1260
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerEnterEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnTriggerEnterEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* refr;
    void* ivm;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct TESTriggerEnterEvent {
    Form* hTrigger;
    TESObjectREFR* hActionRef;
};
struct BasicEventHandler {
    uint8_t pad00[0x60];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d660
    uint32_t ProcessEvent(const TESTriggerEnterEvent& ev, void* source);
};

// src: PC_PDB_2019 0x14145d660
uint32_t BasicEventHandler::ProcessEvent(const TESTriggerEnterEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hTrigger;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.hActionRef, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerEnterEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerEnterEvent

// @f4 0x14145d7c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1272
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerLeaveEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnTriggerLeaveEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* refr;
    void* ivm;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = refr;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};


struct TESTriggerLeaveEvent {
    Form* hTrigger;
    TESObjectREFR* hActionRef;
};
struct BasicEventHandler {
    uint8_t pad00[0x58];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d7c0
    uint32_t ProcessEvent(const TESTriggerLeaveEvent& ev, void* source);
};

// src: PC_PDB_2019 0x14145d7c0
uint32_t BasicEventHandler::ProcessEvent(const TESTriggerLeaveEvent& arEvt, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = arEvt.hTrigger;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleObjectRefrHandleArgument arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &arEvt.hActionRef, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerLeaveEventC, &argFunc, &filterFunc, &callback);
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerLeaveEvent

// @f4 0x14145d920  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1284
namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemDestroyedEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  NiRefObject handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void GameScript_HandlePolicy_UpdatePersistence(void *self);
extern BSFixedString sOnWorkshopObjectDestroyedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145d920
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
                                BSTEventSource<Workshop::ItemDestroyedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectDestroyedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectDestroyedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
    GameScript_HandlePolicy_UpdatePersistence(&rHandlePolicy);
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemDestroyedEvent

// @f4 0x14145db70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1305
namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemMovedEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  NiRefObject handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectMovedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145db70
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
                                BSTEventSource<Workshop::ItemMovedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectMovedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectMovedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemMovedEvent

// @f4 0x14145ddb0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1324
namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemPlacedEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  NiRefObject handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectPlacedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145ddb0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
                                BSTEventSource<Workshop::ItemPlacedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectPlacedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectPlacedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemPlacedEvent

// @f4 0x14145dff0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1345
namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemRepairedEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  NiRefObject handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectRepairedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145dff0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
                                BSTEventSource<Workshop::ItemRepairedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectRepairedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectRepairedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemRepairedEvent

// @f4 0x14145e230  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1366
namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemGrabbedEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  NiRefObject handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      NiRefObject *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectGrabbedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemGrabbedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145e230
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
                                BSTEventSource<Workshop::ItemGrabbedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_ItemGrabbedEvent

// @f4 0x14145e470  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1385
namespace ns_GameScript_BasicEventHandler_ProcessEvent_PowerOffEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPowerOffEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};


struct PowerOffEvent {
    Form* spItem;
};

struct BasicEventHandler {
    uint8_t pad00[0x28];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const PowerOffEvent& ev, void* source);
};

// Dispatches a Papyrus basic event when the target form is non-null.
// src: PC_PDB_2019 0x14145e470
uint32_t BasicEventHandler::ProcessEvent(const PowerOffEvent& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.spItem;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOffEventC, &argFunc, &filterFunc, &callback);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_PowerOffEvent

// @f4 0x14145e5b0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1400
namespace ns_GameScript_BasicEventHandler_ProcessEvent_PowerOnEvent {

struct NiRefObject {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleObjectRefrHandleArgument;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnPowerOnEventC;
    extern SingleObjectRefrHandleArgument* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(SingleObjectRefrHandleArgument* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleObjectRefrHandleArgument {
    uint8_t* pArg;
    void* rVM;

    ~SingleObjectRefrHandleArgument() {
        uint8_t* p = pArg;
        if (p) {
            NiRefObject* rc = reinterpret_cast<NiRefObject*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};



struct PowerOnEvent {
    Form* spItem;
    void* spPowerSource;
};

struct BasicEventHandler {
    uint8_t pad00[0x20];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const PowerOnEvent& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const PowerOnEvent& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.spItem;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        SingleObjectRefrHandleArgument arg;
        ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(&arg, &ev.spPowerSource, ivm));
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOnEventC, &argFunc, &filterFunc, &callback);
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_PowerOnEvent

// @f4 0x14145e8a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1439
namespace ns_GameScript_BasicEventHandler_ProcessEvent_WorkshopModeEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
namespace Workshop {
struct WorkshopModeEvent {
  TESForm *pWorkshop;
  bool bStarting;
};
}

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_GameScript_SingleSimpleArgument;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T *>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct BoolArgument {
  BoolArgument(bool v, void *machine) : value(v), pVM(machine) {}
  BoolArgument(const BoolArgument &other) : value(other.value), pVM(other.pVM) {}
  bool value;
  void *pVM;
};
static inline FunctionMethods *tableOf(const BoolArgument &) { return &std_Func_impl_vftable_GameScript_SingleSimpleArgument; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> __forceinline void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnWorkshopModeEvent;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[480];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks, public BSTEventSink<Workshop::WorkshopModeEvent> {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                            BSTEventSource<Workshop::WorkshopModeEvent> *);
};

// src: PC_PDB_2019 0x14145e8a0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                                     BSTEventSource<Workshop::WorkshopModeEvent> *) {
  ScriptContext context;
  if (arEvt.pWorkshop) {
    VMHandle handle = rHandlePolicy.GetHandle(arEvt.pWorkshop->formType, arEvt.pWorkshop);
    {
      Filter filter;
      BoolArgument captures(arEvt.bStarting, pVM);
      Arguments args(captures);
      GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sOnWorkshopModeEvent, args, filter, Callback());
    }
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_WorkshopModeEvent

// @f4 0x14145eb90  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:340
namespace ns_BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call {
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};


namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(float afValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&afValue);
    }

    Variable& operator=(Variable& arRHS)
    {
        TypeInfo kType = arRHS.varType;
        arRHS.varType = varType;
        varType = kType;
        unsigned __int64 uiValue = arRHS.value.u;
        arRHS.value.u = value.u;
        value.u = uiValue;
        return *this;
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTArray<BSScript::Variable,BSScrapArrayAllocator>)
template <class T, class Allocator> class BSTArray
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    void* pAllocator;
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

// Packs one float argument for a script event.  src: reasoned (lambda in BGSGameScriptBasicEventHandler.cpp)
struct PackFloatArgFunctor
{
    bool BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const float* pfValue;
};

// src: PC_PDB_2019 0x14145eb90
bool PackFloatArgFunctor::BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    MemoryContextTracker tracker(0x12);
    arArgs.SetSize(1);
    float fValue = *pfValue;
    BSScript::Variable kArg(BSScript::TypeInfo::kFloat);
    kArg.SetFloat(fValue);
    arArgs[0] = kArg;
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call

// @f4 0x14145eea0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:413
namespace ns_BGSGameScriptBasicEventHandler_lambda_a7f34831_operator_call {
extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// BSScript::Internal::CreateVarFromValue<Actor> / <BGSMod::Attachment::Mod> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Actor* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(BGSMod::Attachment::Mod* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

// stand-in for the event the handler forwards (the actor and the mod)
struct ModEvent
{
    TESObjectREFR* pActor;              // 00
    BGSMod::Attachment::Mod* pMod;      // 08
};

// stand-in for BGSGameScriptBasicEventHandler (only the VM it keeps)
struct Handler
{
    uint8_t pad00[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// closure of <lambda_a7f34831f1a4f8719fb3c49ce8627133> (captures &aEvent, this)
struct Closure
{
    const ModEvent* pEvent;
    Handler* pThis;
};

// src: PC_PDB_2019 0x14145eea0
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool BGSGameScriptBasicEventHandler_lambda_a7f34831_operator_call(const Closure* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[0] = GetNoneVar();
    }
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(apClosure->pEvent->pMod, *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_a7f34831_operator_call

// @f4 0x14145f030  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:523
namespace ns_BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

// BSScript::Internal::CreateVarFromValue<Actor>
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// stand-in for the event the handler forwards (two references)
struct ActorPairEvent
{
    TESObjectREFR* pRef00;   // 00
    TESObjectREFR* pRef08;   // 08
};

// stand-in for the owner whose virtual machine the lambda uses
struct EventHandlerOwner
{
    uint8_t pad000[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// the lambda's closure: captures the event and the owner by reference
struct EventArgsLambda
{
    bool BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const ActorPairEvent& rEvent;
    EventHandlerOwner& rOwner;
};

// src: PC_PDB_2019 0x14145f030 (lambda in BGSGameScriptBasicEventHandler.cpp)
bool EventArgsLambda::BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);

    TESObjectREFR* pRef0 = rEvent.pRef08;
    if (pRef0 && AsActor(pRef0))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef0), *rOwner.pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arArgs[0] = BSScript_Variable_QNoneValue_noneVar;
    }

    TESObjectREFR* pRef1 = rEvent.pRef00;
    if (pRef1 && AsActor(pRef1))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef1), *rOwner.pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arArgs[1] = BSScript_Variable_QNoneValue_noneVar;
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call

// @f4 0x14145f220  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:575
namespace ns_BGSGameScriptBasicEventHandler_lambda_2111e863_operator_call {
struct LocalVM;
struct Variable;

struct TypeInfo
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct LocalVariable
{
    void Swap(LocalVariable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots
{
    LocalVariable first;    // 0x00
    LocalVariable second;   // 0x10
};

struct ResultBuffer
{
    uint64_t unk00;
    ResultSlots* slots;   // 0x08
};

struct VMOwner
{
    uint8_t pad00[0x218];
    LocalVM* vm;              // 0x218
};

struct Sources
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor
{
    Sources* sources;     // 0x00
    VMOwner* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ResultBuffer* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
LocalVariable* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(LocalVariable* out, void* object, LocalVM* vm);

struct ContextScope
{
    ContextScope(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~ContextScope() { etMemContextS = previous; }

    int32_t previous;
};

bool BGSGameScriptBasicEventHandler_lambda_2111e863_operator_call(Functor* functor, ResultBuffer* arArgs)
{
    ContextScope scope(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

    LocalVariable bound;
    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(arArgs->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(arArgs->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_2111e863_operator_call

// @f4 0x14145f340  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:642
namespace ns_BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call {
extern "C" {
    extern void* sOnCellLoadEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_Callable_fun_BSScrapArray;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct Form {
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
};

struct Inner {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad200[0x08];
    HandlePolicy* handlePolicy;
};

struct Visitor {
    Inner* owner;

    uint32_t Visit(Form* form);
};

// Dispatches a Papyrus event for non-deleted forms visited during iteration.
// src: PC_PDB_2019 0x14145f340
uint32_t Visitor::Visit(Form* form) {
    if (form && !((uint8_t)(form->formFlags >> 5) & 1)) {
        uint64_t handle = owner->handlePolicy->GetHandleForObject(form->formType, form);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_Callable_fun_BSScrapArray, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(owner->vm, handle, &sOnCellLoadEventC, &argFunc, &filterFunc, &callback);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call

// @f4 0x14145fec0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1159
#pragma push_macro("EVENT_STATE_SLOTS")
namespace ns_BGSGameScriptBasicEventHandler_lambda_ebb41638_operator_call {
namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (class), reasoned name (raw type field)
class TypeInfo
{
    uint64_t rawType;
};

// src: PC_PDB_2019 (class and Cleanup), reasoned names (fields)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& other)
    {
        std::swap(other.type, type);
        std::swap(other.data, data);
        return *this;
    }

private:
    void Cleanup();

    TypeInfo type;
    uint64_t data;
};
}

// src: PC_PDB_2019 (class and SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: RTTI
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: RTTI (form factory types and their numeric IDs)
enum FormType : uint8_t
{
    kEnchantment = 24,
    kSpell = 25,
    kIngredient = 33,
    kAlchemyItem = 48
};

// src: modding community (form layout), PC_PDB_2019 (lookup)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formID);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    FormType formType;
};


// src: RTTI (event type), reasoned names (fields)
struct TESSpellCastEvent
{
    TESObjectREFR* caster;
    uint32_t spellFormID;
};

// src: RTTI (class), reasoned name (script virtual machine field)
class GameVM
{
#define EVENT_STATE_SLOTS uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
#undef EVENT_STATE_SLOTS
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    BSScript::IVirtualMachine* virtualMachine;
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(TESForm* form, BSScript::IVirtualMachine& vm);

// src: PC_PDB_2019 (class), reasoned name (saved context field)
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: RTTI (closure class), reasoned names (captures)
class lambda_ebb4163806b7c3891829b7867c6fae15
{
public:
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

private:
    const TESSpellCastEvent& event;
    GameVM* gameVM;
};

// src: PC_PDB_2019 0x14145fec0
bool lambda_ebb4163806b7c3891829b7867c6fae15::operator()(
    BSScrapArray<BSScript::Variable>& arArgs) const
{
    AutoMemContext context(18);

    TESForm* spell = nullptr;
    if (event.spellFormID != 0)
    {
        spell = TESForm::GetFormByNumericID(event.spellFormID);
        switch (spell->formType)
        {
        case kEnchantment:
        case kSpell:
        case kIngredient:
        case kAlchemyItem:
            break;
        default:
            spell = nullptr;
            break;
        }
    }

    arArgs.SetSize(1);
    BSScript::Variable argument = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(spell, *gameVM->virtualMachine);
    arArgs[0] = std::move(argument);

    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_ebb41638_operator_call
#pragma pop_macro("EVENT_STATE_SLOTS")

// @f4 0x141460460  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1419
namespace ns_BGSGameScriptBasicEventHandler_lambda_88f19725_operator_call {
struct LocalVM;
struct Variable;

struct TypeInfo
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct LocalVariable
{
    void Swap(LocalVariable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots
{
    LocalVariable first;    // 0x00
    LocalVariable second;   // 0x10
};

struct ResultBuffer
{
    uint64_t unk00;
    ResultSlots* slots;   // 0x08
};

struct VMOwner
{
    uint8_t pad00[0x218];
    LocalVM* vm;              // 0x218
};

struct Sources
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor
{
    Sources* sources;     // 0x00
    VMOwner* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ResultBuffer* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
LocalVariable* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(LocalVariable* out, void* object, LocalVM* vm);
LocalVariable* BindScriptObject(LocalVariable* out, void* object, LocalVM* vm);

struct ContextScope
{
    ContextScope(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~ContextScope() { etMemContextS = previous; }

    int32_t previous;
};

bool BGSGameScriptBasicEventHandler_lambda_88f19725_operator_call(Functor* functor, ResultBuffer* arArgs)
{
    ContextScope scope(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

    LocalVariable bound;
    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(arArgs->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BindScriptObject(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(arArgs->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_88f19725_operator_call

// @f4 0x141460a70  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler

// @f4 0x141461100  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler

// @f4 0x141461330  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x62 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x62, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x62, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler

// @f4 0x141461560  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x4, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptBasicEventHandler

// @f4 0x141464ee0  shared/tesforms/world/TESObjectCELL.h:780
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_lambda_cf63525a(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call(context, item);
    }
    return result;
}

// @f4 0x141467c50  game/script/BGSGameScriptArgumentHelpers.h:51
namespace ns_GameScript_SingleSimpleArgument_bool_operator_call {
// src: PDB 1.10.155
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;

extern unsigned int BSScript_TypeInfo_GetRawType(const void* typeInfo);
extern void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* array, unsigned int newSize);
extern void BSScript_Variable_Cleanup(void* variable);

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(etMemContextS) { etMemContextS = tag; }
    ~AllocationTagScope() throw() { etMemContextS = saved; }
};

struct BSScript_TypeInfo {
    union {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    } uData;

    BSScript_TypeInfo(uint32_t rawType = 0) {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = rawType;
    }

    uint32_t GetRawType() const {
        return BSScript_TypeInfo_GetRawType(this);
    }
};

struct BSScript_Variable {
    BSScript_TypeInfo VarType;
    uint64_t uiValue;

    void Swap(BSScript_Variable& other) {
        BSScript_TypeInfo tempType = VarType;
        VarType = other.VarType;
        other.VarType = tempType;

        uint64_t tempVal = uiValue;
        uiValue = other.uiValue;
        other.uiValue = tempVal;
    }
};

template <typename T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static BSScript_Variable* CreateVarFromValue(BSScript_Variable* result, bool value) {
        result->VarType = BSScript_TypeInfo(5);
        result->uiValue = 0;
        if (result->VarType.GetRawType() == 5) {
            result->uiValue = value ? 1 : 0;
        }
        return result;
    }
};

struct BSScrapArray_Variable {
    void* pScrapHeap;
    BSScript_Variable* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t size;
};

namespace GameScript {
    template <typename T>
    struct SingleSimpleArgument {
        const T TheValue;
        void* rVM;

        bool operator()(BSScrapArray_Variable& arArgs);
    };
}

// GameScript::SingleSimpleArgument<bool>::operator()  // src: PDB 1.10.155
bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray_Variable& arArgs)
{
    AllocationTagScope scope(18);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 1);

    BSScript_Variable var;
    TypeTraits<bool>::CreateVarFromValue(&var, TheValue);

    var.Swap(arArgs.pBuffer[0]);

    BSScript_Variable_Cleanup(&var);

    return true;
}
}   // namespace ns_GameScript_SingleSimpleArgument_bool_operator_call
