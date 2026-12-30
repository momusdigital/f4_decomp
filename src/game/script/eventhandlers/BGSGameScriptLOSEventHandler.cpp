// Functions of game/script/eventhandlers/BGSGameScriptLOSEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"
#include "shared/BSStringT.h"
#include "shared/EntryManager.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/RefStub.h"
#include "shared/SavedContext.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/FixedString.h"
#include "types/BSStorage.h"
#include "enums/BSContainer.h"

// @f4 0x14132fd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptLOSEventHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptLOSEventHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_3917b636_operator_call

// @f4 0x14132fd50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptLOSEventHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptLOSEventHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_4b841932_operator_call

// @f4 0x14132fda0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:605
namespace ns_GameScript_LOSEventHandler_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator {
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase {
    BSTArrayBase_ctor_() throw();
};

// The handler's lock, created unlocked.
struct HandlerLock : BSSpinLock {
    HandlerLock() throw() { owningThread = 0; lockCount = 0; }
};

struct EventArray : BSTArrayHeapAllocator_ctor_, BSTArrayBase_ctor_ {};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine() throw();
    long uiRefCount;
};

struct EventSource {
    char prefix[0xb0];
    IVirtualMachine* object;
};
extern EventSource* BSTSingletonSDMBase_pinstanceS_GameVM;

// Intrusive smart pointer to a RefObject.
struct RefObjectPtr {
    RefObjectPtr() throw() : object(0) {}

    RefObjectPtr& operator=(IVirtualMachine* other)
    {
        IVirtualMachine* previous = object;
        if (other != previous) {
            if (other)
                _InterlockedIncrement(&other->uiRefCount);
            object = other;
            if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
                delete previous;
        }
        return *this;
    }

    IVirtualMachine* object;
};

namespace GameScript {

class LOSEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern LOSEventHandler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

class LOSEventHandler : public EventSink, public SingletonRegistration<LOSEventHandler> {
public:
    LOSEventHandler() throw();
    virtual ~LOSEventHandler() throw();

private:
    RefObjectPtr source;
    HandlerLock lock;
    EventArray events;
};

LOSEventHandler::LOSEventHandler() throw()
    : SingletonRegistration<LOSEventHandler>(BSTSingletonSDMBase_pinstanceS_LOSEventHandler)
{
    source = BSTSingletonSDMBase_pinstanceS_GameVM->object;
}

}
}   // namespace ns_GameScript_LOSEventHandler_ctor

// @f4 0x14132fe50  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:611
namespace ns_GameScript_LOSEventHandler_dtor {
void BSTArray_dtor_LOSEventData(char*);
extern char GameScript_LOSEventHandler_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LOSEventHandler_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x20) - 0x20)) = GameScript_LOSEventHandler_vftable;
    BSTArray_dtor_LOSEventData((self + 0x20));
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    if (value2 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value4 = *reinterpret_cast<char**>(value2);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_LOSEventHandler = 0;
}
}   // namespace ns_GameScript_LOSEventHandler_dtor

// @f4 0x141330810  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:778
namespace ns_GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent {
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

struct LOSEventHandler
{
    void GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* a, void* b, void* c, void* d, void* e);
    void GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(void* a, void* b, void* c, void* d, void* e, bool flag) throw();

    char pad00[0x18];
    BSSpinLock lock;            // 0x18
};

void LOSEventHandler::GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(void* apObject, void* aViewer, void* asSourceNode, void* aTarget, void* asTargetNode)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(apObject, aViewer, asSourceNode, aTarget, asTargetNode, false);
}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent

// @f4 0x1413309d0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:802
namespace ns_GameScript_LOSEventHandler_UnregisterForLOSEvents {
extern __declspec(thread) uint32_t etMemContextS;
void BSSpinLock_Lock(BSSpinLock* lock, const char* owner);

struct Entry;

struct EntryVisitor
{
    Entry* const& entry;
    void*& first;
    void*& second;
};

struct EntryArray
{
    Entry** data;      // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10

    void BSTArray_ConditionalRemove_lambda_b33633b4(const EntryVisitor& visitor, bool arg2);
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct LOSEventHandler
{
    uint8_t unk00[0x18];
    BSSpinLock lock;     // 18
    EntryArray entries;  // 20

    void GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& entry, void* first, void* second);
};

// Visits the entry list under the owner's spin lock with the memory context set to 0x12.
void LOSEventHandler::GameScript_LOSEventHandler_UnregisterForLOSEvents(Entry* const& apObject, void* aViewer, void* aTarget)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    SpinLockScope scope = { &lock };
    BSSpinLock_Lock(scope.lock, 0);
    EntryVisitor visitor = { apObject, aViewer, aTarget };
    entries.BSTArray_ConditionalRemove_lambda_b33633b4(visitor, true);
    if (scope.lock)
    {
        scope.lock->Unlock();
    }
    etMemContextS = saved.value;
}
}   // namespace ns_GameScript_LOSEventHandler_UnregisterForLOSEvents

// @f4 0x1413311d0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:949
namespace ns_GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl {
namespace BSScript {
struct Object;
}

namespace GameScript {

// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    BSScript::Object* pPtr;
};

// GameScript::Internal::LOSEventData: the intrusive count follows the vftable.  // src: PDB 1.10.155
struct LOSEventData {
    void** __vftable;  // 0x00
    long uiRefCount;   // 0x08
};

// GameScript::Internal::LOSDirectEventData  // src: PDB 1.10.155
struct LOSDirectEventData : LOSEventData {
};

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct LOSEventArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The match arguments of the conditional remove.  // src: PDB 1.10.155
struct LOSEventMatch {
    const ObjectSmartPointer* apObject;     // 0x00
    const unsigned __int64* aViewer;        // 0x08
    const unsigned __int64* aTarget;        // 0x10
    unsigned __int8* aeType;                // 0x18
    const BSFixedString* asSourceNode;      // 0x20
    const BSFixedString* asTargetNode;      // 0x28
    bool* bfound;                           // 0x30
};

// BSTArray<...>::ConditionalRemove<...>  // src: PDB 1.10.155
extern "C" void BSTArray_ConditionalRemove_lambda_2dc86873(LOSEventArray* array, const LOSEventMatch* predicate, bool bRemoveAll);
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData  // src: PDB 1.10.155
extern "C" LOSDirectEventData* GameScript_Internal_LOSDirectEventData_ctor_BSTSmartPointer(void* memory, const ObjectSmartPointer* apObject,
                                              unsigned __int64 aViewer, unsigned __int64 aTarget, int eType,
                                              const BSFixedString* asSourceNode, const BSFixedString* asTargetNode);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned int size, unsigned int align, bool zeroed);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// MemoryManager singleton buffer and init fence  // src: PDB 1.10.155
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// GameScript::LOSEventHandler  // src: PDB 1.10.155
struct LOSEventHandler {
    void** __vftable;         // 0x00
    char pad_08[0x08];        // 0x08 (singleton base)
    void* pVM;                // 0x10
    BSSpinLock LOSLock;       // 0x18
    LOSEventArray LOSEventA;  // 0x20

    void RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                        const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                        const BSFixedString* asTargetNode, unsigned __int8 aeType);
};

void LOSEventHandler::RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                                     const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                                     const BSFixedString* asTargetNode, unsigned __int8 aeType)
{
    if (aeType < 2u) {
        LOSEventArray* pArray = &LOSEventA;
        bool bfound = false;
        LOSEventMatch predicate;
        predicate.apObject = apObject;
        predicate.aViewer = &aViewer;
        predicate.aTarget = &aTarget;
        predicate.aeType = &aeType;
        predicate.asSourceNode = asSourceNode;
        predicate.asTargetNode = asTargetNode;
        predicate.bfound = &bfound;

        BSTArray_ConditionalRemove_lambda_2dc86873(pArray, &predicate, true);
        if (!bfound) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            LOSDirectEventData* pNew = (LOSDirectEventData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
            LOSEventData* pEvent =
                pNew != nullptr
                    ? GameScript_Internal_LOSDirectEventData_ctor_BSTSmartPointer(pNew, apObject, aViewer, aTarget, aeType, asSourceNode, asTargetNode)
                    : nullptr;

            if (pEvent != nullptr)
                _InterlockedIncrement(&pEvent->uiRefCount);

            unsigned int capacity = pArray->allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
            unsigned int index = pArray->base.AddUninitialized(functor, capacity, 8u);
            if (index != 0xFFFFFFFFu) {
                LOSEventData** buffer = (LOSEventData**)pArray->allocator.data;
                LOSEventData** slot = &buffer[index];
                if (slot != nullptr) {
                    *slot = pEvent;
                    if (pEvent == nullptr)
                        return;
                    _InterlockedIncrement(&pEvent->uiRefCount);
                }
            }

            if (pEvent != nullptr && _InterlockedDecrement(&pEvent->uiRefCount) == 0)
                ((void(__fastcall*)(LOSEventData*, int))pEvent->__vftable[0])(pEvent, 1);
        }
    }
}

}  // namespace GameScript
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl

// @f4 0x141331360  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:260
namespace ns_GameScript_Internal_LOSEventData_PreSave {
// Does nothing (an empty override or callback).
void GameScript_Internal_LOSEventData_PreSave()
{
}
}   // namespace ns_GameScript_Internal_LOSEventData_PreSave

// @f4 0x141331370  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:270
namespace ns_GameScript_Internal_LOSEventData_Save {
struct StreamBuffer;
struct BSStorage;
struct IVMSaveLoadInterface;
struct IHandleReaderWriter;
struct LOSEventData;

struct StreamBuffer
{
    uint8_t pad0[0x10];
    unsigned char* pHead;
};

struct BSStorage
{
    void** vtbl;
    uint8_t pad8[0x8];
    StreamBuffer* upStreamBuffer;
    unsigned char UseStreamBuffer;
};

struct IVMSaveLoadInterface
{
    void** vtbl;
};

struct IHandleReaderWriter
{
    void** vtbl;
};

struct LOSEventData
{
    void** vtbl;
    uint8_t pad8[0x8];
    StreamBuffer* pObject;
    unsigned __int64 ViewerHandle;
    unsigned __int64 TargetHandle;
    unsigned char eEventType;
};

extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);

bool GameScript_Internal_LOSEventData_Save(LOSEventData* apThis, BSStorage& arStorage, IVMSaveLoadInterface* aSaveLoadInterface, IHandleReaderWriter* aHandleReaderWriter)
{
    union
    {
        unsigned char b;
        unsigned __int64 q;
    } tmp;
    bool ok;
    tmp.b = ((unsigned char(*)(LOSEventData*))apThis->vtbl[2])(apThis);
    if (arStorage.UseStreamBuffer != 0 && arStorage.upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arStorage, 1) != 0)
        {
            goto fail;
        }
        StreamBuffer* buf = arStorage.upStreamBuffer;
        *buf->pHead = tmp.b;
        buf->pHead = buf->pHead + 1;
    }
    else
    {
        if (((int(*)(BSStorage*, unsigned __int64, unsigned char*))arStorage.vtbl[5])(&arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
    }
    tmp.q = ((unsigned __int64(*)(IVMSaveLoadInterface*, StreamBuffer*))aSaveLoadInterface->vtbl[8])(aSaveLoadInterface, apThis->pObject);
    if (arStorage.UseStreamBuffer != 0 && arStorage.upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arStorage, 8) != 0)
        {
            goto fail;
        }
        StreamBuffer* buf = arStorage.upStreamBuffer;
        *(unsigned __int64*)buf->pHead = tmp.q;
        buf->pHead = buf->pHead + 8;
    }
    else
    {
        if (((int(*)(BSStorage*, unsigned __int64, unsigned __int64*))arStorage.vtbl[5])(&arStorage, 8, &tmp.q) != 0)
        {
            goto fail;
        }
    }
    if (((bool(*)(IHandleReaderWriter*, BSStorage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, &arStorage, (void*)apThis->ViewerHandle) == false)
    {
        goto fail;
    }
    if (((bool(*)(IHandleReaderWriter*, BSStorage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, &arStorage, (void*)apThis->TargetHandle) == false)
    {
        goto fail;
    }
    tmp.b = apThis->eEventType;
    if (arStorage.UseStreamBuffer != 0 && arStorage.upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(&arStorage, 1) != 0)
        {
            goto fail;
        }
        StreamBuffer* buf = arStorage.upStreamBuffer;
        *buf->pHead = tmp.b;
        buf->pHead = buf->pHead + 1;
        ok = true;
    }
    else
    {
        if (((int(*)(BSStorage*, unsigned __int64, unsigned char*))arStorage.vtbl[5])(&arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
        ok = true;
    }
    return ok;
fail:
    return false;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Save

// @f4 0x141331950  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:399
namespace ns_GameScript_Internal_LOSDetectionEventData_Update {

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

namespace BSScript {
// src: RTTI (class); slot order from the modding community
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, uint32_t& type) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(uint32_t type, const void* object) const = 0;
    virtual bool HasParent(uint64_t childHandle) const = 0;
    virtual uint64_t GetParentHandle(uint64_t childHandle) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t newHandle) const = 0;
    virtual uint64_t GetSaveLoadHandle(uint64_t handle) const = 0;
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle) const = 0;
};
}

bool GameScript_DetectionLOSToTarget(Actor* viewer, TESForm* target, void* context);

namespace GameScript {
namespace Internal {

struct LOSEventKey {
    uint64_t value;
};

// src: RTTI (class name); fields from this function
class LOSDetectionEventData {
public:
    typedef std::function<void(const LOSEventKey&, bool, Actor*, TESForm*)> Callback;

    virtual ~LOSDetectionEventData();
    virtual bool Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback);

    uint64_t unk08;
    LOSEventKey key;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    uint32_t losType;
};

// src: reasoned name (resolves the viewer actor and target, tests line of sight, fires the callback when the
// result is the one this registration waits for: 0 = gained, 1 = lost)
bool LOSDetectionEventData::Process(void* arPerformedLOSCheck, BSScript::IObjectHandlePolicy* aHandlePolicy, const Callback& aSendEventFunctor)
{
    TESForm* viewerForm = aHandlePolicy->GetObjectForHandle(0x40, viewerHandle);
    TESForm* target = aHandlePolicy->GetObjectForHandle(0x40, targetHandle);
    Actor* viewer = 0;
    if (viewerForm && viewerForm->formType == 0x41)
        viewer = (Actor*)viewerForm;
    bool handled = false;
    if (viewer && target) {
        bool hasLOS = GameScript_DetectionLOSToTarget(viewer, target, arPerformedLOSCheck);
        if ((hasLOS && losType == 0) || (!hasLOS && losType == 1)) {
            aSendEventFunctor(key, hasLOS, viewer, target);
            handled = true;
        }
    }
    return handled;
}

}
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_Update

// @f4 0x141331bb0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:450
namespace ns_GameScript_Internal_LOSDetectionEventData_DumpToLogIfMatches {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_DumpToLogIfMatches

// @f4 0x141331ca0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:482
namespace ns_GameScript_Internal_LOSDirectEventData_Update {
class TESObjectREFR;
template<class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCount>
class BSTSmartPointer { T* ptr; };

namespace BSScript {
class Object;
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int, uint64_t) const = 0;
    virtual bool GetHandleType(uint64_t, unsigned int&) const = 0;
    virtual bool IsHandleLoaded(uint64_t) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(unsigned int, const void*) const = 0;
    virtual bool HasParent(uint64_t) const = 0;
    virtual uint64_t GetParentHandle(uint64_t) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t) const = 0;
    virtual uint64_t GetSaveRemappedHandle(uint64_t) const = 0;
    virtual void* GetObjectForHandle(unsigned int, uint64_t) const = 0;
};
}

namespace GameScript {
bool DirectLOSToTarget(const TESObjectREFR*, const BSFixedString&, TESObjectREFR*, const BSFixedString&, bool&);

namespace Internal {
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTThreadScrapFunction<void(const ScriptObjectPtr&, bool, TESObjectREFR*, TESObjectREFR*)> SendLOSEvent;

class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&) = 0;
protected:
    enum EventType { kGainLOS, kLoseLOS };
    uint32_t refCount;
    ScriptObjectPtr receiver;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    EventType eventType;
};

class LOSDirectEventData : public LOSEventData {
public:
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&);
    BSFixedString sViewerNode;
    BSFixedString sTargetNode;
};

// src: PC_PDB_2019 0x141331ca0
bool LOSDirectEventData::Update(bool& arPerformedLOSCheck, const BSScript::IObjectHandlePolicy& aHandlePolicy,
                                const SendLOSEvent& aSendEventFunctor)
{
    const unsigned int referenceType = 0x40;
    TESObjectREFR* viewer = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, viewerHandle));
    TESObjectREFR* target = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, targetHandle));
    bool sent = false;
    if (viewer && target) {
        bool hasLOS = DirectLOSToTarget(viewer, sViewerNode, target, sTargetNode, arPerformedLOSCheck);
        if ((hasLOS && eventType == kGainLOS) || (!hasLOS && eventType == kLoseLOS)) {
            aSendEventFunctor(receiver, hasLOS, viewer, target);
            sent = true;
        }
    }
    return sent;
}
}
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Update

// @f4 0x141331d80  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:563
namespace ns_GameScript_Internal_LOSDirectEventData_PreSave {
// The save string table.  src: PC_PDB_2019
class WritableStringTable
{
public:
    void AddToStringTable(BSFixedString const& str);
};

// The save/load interface.  src: PC_PDB_2019
class IVMSaveLoadInterface
{
public:
    virtual void V00(); virtual void SaveGame(); virtual void LoadGame(); virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion(); virtual void CleanupSave(); virtual void CleanupLoad(); virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject(); virtual void SetSaveHandleForObject(); virtual void V10(); virtual void V11();
    virtual void GetSaveHandleForStruct(); virtual void SetSaveHandleForStruct(); virtual void GetStructBySaveHandle(); virtual void GetSaveHandleForArray();
    virtual void SetSaveHandleForArray(); virtual void GetArrayBySaveHandle(); virtual void GetStackByID(); virtual void V19();
    virtual WritableStringTable* V20();
};

// The LOS event data base.  src: PC_PDB_2019
class LOSEventData
{
public:
    virtual void Unknown00();
    char pad008[0x28];   // 0x08..0x2f
};

// The direct LOS event data.  src: PC_PDB_2019
class LOSDirectEventData : public LOSEventData
{
public:
    BSFixedString sViewerNode;   // 0x30
    BSFixedString sTargetNode;   // 0x38

    virtual void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

// The save string table append.  src: PC_PDB_2019
extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(WritableStringTable* self, BSFixedString const& str);

// src: PC_PDB_2019 0x141331d80
void LOSDirectEventData::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    BSScript_Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sViewerNode);
    BSScript_Internal_WritableStringTable_AddToStringTable(arSaveLoadInterface.V20(), sTargetNode);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_PreSave

// @f4 0x141331de0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:575
namespace ns_GameScript_Internal_LOSDirectEventData_Save {

struct WritableStringTable
{
    uint64_t spStringTable;
};

struct IVMSaveLoadInterface
{
    virtual void unk00();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject();
    virtual void SetSaveHandleForObject();
    virtual void unk50();
    virtual void unk58();
    virtual void GetSaveHandleForStruct();
    virtual void SetSaveHandleForStruct();
    virtual void GetStructBySaveHandle();
    virtual void GetSaveHandleForArray();
    virtual void SetSaveHandleForArray();
    virtual void GetArrayBySaveHandle();
    virtual void GetStackByID();
    virtual WritableStringTable* unk98();
};

struct LOSDirectEventData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t first;
    uint64_t second;
};

bool GameScript_Internal_LOSEventData_Save(LOSDirectEventData* holder, BSStorage* context, IVMSaveLoadInterface* source);
bool BSScript_Internal_WritableStringTable_WriteString(WritableStringTable* target, BSStorage* context, void* out);

bool GameScript_Internal_LOSDirectEventData_Save(LOSDirectEventData* holder, BSStorage* arStorage, IVMSaveLoadInterface* aSaveLoadInterface)
{
    if (GameScript_Internal_LOSEventData_Save(holder, arStorage, aSaveLoadInterface))
    {
        if (BSScript_Internal_WritableStringTable_WriteString(aSaveLoadInterface->unk98(), arStorage, &holder->first))
        {
            if (BSScript_Internal_WritableStringTable_WriteString(aSaveLoadInterface->unk98(), arStorage, &holder->second))
                return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Save

// @f4 0x141332010  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:533
namespace ns_GameScript_Internal_LOSDirectEventData_DumpToLogIfMatches {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool BSScript_IsTypeOrParentType(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || BSScript_IsTypeOrParentType(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_DumpToLogIfMatches

// @f4 0x141332100  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:593
namespace ns_GameScript_Internal_LOSDirectEventData_Load {
// Serialization context that hands out the underlying storage interface.  src: reasoned name
class IVMSaveLoadInterface {
public:
    virtual void Slot00();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
    virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject();
    virtual void SetSaveHandleForObject();
    virtual void Slot10();
    virtual void Slot11();
    virtual void GetSaveHandleForStruct();
    virtual void SetSaveHandleForStruct();
    virtual void GetStructBySaveHandle();
    virtual void GetSaveHandleForArray();
    virtual void SetSaveHandleForArray();
    virtual void GetArrayBySaveHandle();
    virtual void GetStackByID();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* GetStorage();
};

// Object that saves two handles after its base class data.  src: reasoned name
struct LOSDirectEventData {
    char base[0x30];
    uint64_t sViewerNode;
    uint64_t sTargetNode;
};

bool GameScript_Internal_LOSEventData_Load(LOSDirectEventData* object, void* stream, IVMSaveLoadInterface* context, void* extra,
    uint16_t version, void* owner);
bool BSScript_Internal_ReadableStringTable_ReadString(void* storage, void* stream, uint64_t* value);

// Saves the base class data, then both handles; fails as soon as one write fails.  src: reasoned name
bool GameScript_Internal_LOSDirectEventData_Load(LOSDirectEventData* object, void* aStorage, IVMSaveLoadInterface* aSaveLoadInterface, void* aHandleReaderWriter,
    uint16_t aLoadedVersion, void* arVM)
{
    return GameScript_Internal_LOSEventData_Load(object, aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, arVM)
        && BSScript_Internal_ReadableStringTable_ReadString(aSaveLoadInterface->GetStorage(), aStorage, &object->sViewerNode)
        && BSScript_Internal_ReadableStringTable_ReadString(aSaveLoadInterface->GetStorage(), aStorage, &object->sTargetNode);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_Load

// @f4 0x1413321b0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:297
namespace ns_BGSGameScriptLOSEventHandler_lambda_4713f507_operator_call {
extern uint8_t str_Unknown_LOS_event_type_u[];
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BGSGameScriptLOSEventHandler_lambda_4713f507_operator_call(uint64_t *self,uint64_t arsError)

{
  uint8_t sbuffer [1024];

  BSsprintf_char_uint64((uint64_t)(sbuffer),(uint64_t)(0x400),(uint64_t)(str_Unknown_LOS_event_type_u),(uint64_t)(*(uint8_t *)*self));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(sbuffer));
  return;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_4713f507_operator_call

// @f4 0x141332210  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:367
namespace ns_BGSGameScriptLOSEventHandler_lambda_89635543_operator_call {
extern char str_Object_with_save_ID_0x_016I64X_is_missin_8[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BGSGameScriptLOSEventHandler_lambda_89635543_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char sbuffer[1024];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), str_Object_with_save_ID_0x_016I64X_is_missin_8, v2);
    BSFixedString_operator_shl(arsError, sbuffer);
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_89635543_operator_call

// @f4 0x1413322d0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:457
namespace ns_BGSGameScriptLOSEventHandler_lambda_30da130d_operator_call {
// Formats a cached line-of-sight detection error message.  // src: PDB 1.10.155
// <lambda_30da130d6d128b27909b9e97e0c6bf55>::operator()

// Inline 1024-byte character buffer followed by its string header.  // src: PDB 1.10.155
struct BSStringBuffer
{
    char text[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A script-side argument holder; the object at +0x18 supplies the string arguments.  // src: PDB 1.10.155
struct MessageEntry
{
    char reserved[0x18];
    void* viewerValue;
    void* targetValue;
    unsigned int detectionFlags;
};

// Script object whose virtual slot 15 takes a string argument.  // src: PDB 1.10.155
struct IObjectHandlePolicy
{
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void SetStringArgument(void* value, BSFixedString* text) = 0;
};

struct ObjectHolder
{
    void* object;
};

// Captured script arguments of the message handler.  // src: PDB 1.10.155
struct MessageArgs
{
    const char* firstName;
    ObjectHolder* castHolder;
    IObjectHandlePolicy* scriptObject;
    MessageEntry* targetEntry;
};

extern const char str_empty[];
extern const char str_gained[];  // "gained"
extern const char str_lost[];  // "lost"
extern const char str_s_s_registered_for_detection_LOS_s_betwe[];  // format string

void BSScript_Object_CastToString(void* scriptObject, char* buffer, unsigned int size, bool flag);
void BSFixedString_ctor(BSFixedString* self);
void BSFixedString_dtor(BSFixedString* self);
const char* BSFixedString_QString(BSFixedString* self);
void BSFixedString_operator_shl(BSFixedString* self, const char* text);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringBuffer* buffer, const char* format, const char* arg1,
                   const char* arg2, const char* arg3, const char* arg4, const char* arg5);

// The lambda that builds a cached line-of-sight detection error message.  // src: PDB 1.10.155
void FormatLOSDetectionMessage(MessageArgs* args, BSFixedString* arMessage)
{
    BSStringBuffer buffer;
    char objectName[1024];
    BSFixedString targetString;
    BSFixedString viewerString;

    BSScript_Object_CastToString(args->castHolder->object, objectName, 0x400, false);
    BSFixedString_ctor(&viewerString);
    BSFixedString_ctor(&targetString);

    args->scriptObject->SetStringArgument(args->targetEntry->viewerValue, &viewerString);
    args->scriptObject->SetStringArgument(args->targetEntry->targetValue, &targetString);

    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* targetText = BSFixedString_QString(&targetString);
    const char* viewerText = BSFixedString_QString(&viewerString);

    const char* detection = args->targetEntry->detectionFlags == 0 ? str_gained : str_lost;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_s_s_registered_for_detection_LOS_s_betwe, args->firstName, objectName, detection, viewerText, targetText);

    const char* text = str_empty;
    if (buffer.pString != nullptr)
        text = buffer.pString;
    BSFixedString_operator_shl(arMessage, text);

    buffer.pString = nullptr;
    BSFixedString_dtor(&targetString);
    BSFixedString_dtor(&viewerString);
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_30da130d_operator_call

// @f4 0x141332450  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:540
namespace ns_BGSGameScriptLOSEventHandler_lambda_148b56cf_operator_call {
class BSFixedString {
public:
    const char* data;
    __declspec(nothrow) BSFixedString();
    __declspec(nothrow) ~BSFixedString();
    __declspec(nothrow) BSFixedString& operator=(const char* str);
    __declspec(nothrow) const char* QString() const;
};

template <typename T, unsigned N, typename P>
struct BSStringT {
    char buffer[N];
    char* heapData;
    unsigned short length;
    unsigned short maxLength;
    BSStringT() : heapData(nullptr), length(0), maxLength(0) {}
    ~BSStringT() { heapData = nullptr; }
    __declspec(nothrow) int SPrintF(const char* fmt, ...);
};

namespace BSScript {
struct Object {
    __declspec(nothrow) void CastToString(char* out, unsigned size, bool flag) const;
};
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    __declspec(nothrow) virtual void GetName(void* handle, BSFixedString* out);
};

struct LOSHandle {
    char pad0[1];
};

struct LOSEvent {
    void* pad0;
    void* pad1;
    void* pad2;
    void* handleA;
    void* handleB;
    int lost;
    BSFixedString targetString;
    BSFixedString viewerString;
};

struct LOSMessageLambda {
    const char* formatArg;
    BSScript::Object** object;
    IObjectHandlePolicy* vm;
    LOSEvent* event;
    void operator()(BSFixedString& arMessage) const throw();
};

extern const char str_s_s_registered_for_direct_LOS_s_between[];
extern const char str_empty[];
extern const char str_lost[];  // "lost"
extern const char str_gained[];  // "gained"

// src: PC_PDB_2019 0x141332450
void LOSMessageLambda::operator()(BSFixedString& arMessage) const throw()
{
    char objectName[0x400];
    (*object)->CastToString(objectName, 0x400, false);
    BSFixedString viewerString;
    BSFixedString targetString;
    vm->GetName(event->handleA, &viewerString);
    vm->GetName(event->handleB, &targetString);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(str_s_s_registered_for_direct_LOS_s_between, formatArg, objectName, event->lost == 0 ? str_gained : str_lost,
                 viewerString.QString(), event->targetString.QString(), targetString.QString(),
                 event->viewerString.QString());
    const char* result = buffer.heapData;
    arMessage = result ? result : str_empty;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_148b56cf_operator_call

// @f4 0x141332940  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:862
namespace ns_BGSGameScriptLOSEventHandler_lambda_5ae089e4_operator_call {
class Result;

class IVirtualMachine
{
public:
    virtual void unknown000();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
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
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void CreateStruct();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void BindNativeMethod();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unknown128();
    virtual void unknown130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unknown168();
    virtual void unknown170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual Result* unknown198();
};

class LOSEventData
{
public:
    virtual void unknown000();
    virtual void Update();
    virtual void LOSType();
    virtual void PreSave();
    virtual void Save();
    virtual Result* ConvertToLogMessage(void* source, Result* result);
};

struct SubA
{
    uint8_t unknown000[0x10];
    IVirtualMachine* unknown010;
};

struct SubB
{
    LOSEventData* unknown000;
};

struct Wrapper
{
    SubB* unknown000;
    SubA* unknown008;
};

Result* BGSGameScriptLOSEventHandler_lambda_5ae089e4_operator_call(Wrapper* object, void* arsMessage)
{
    IVirtualMachine* objectA = object->unknown008->unknown010;
    LOSEventData* objectB = object->unknown000->unknown000;
    return objectB->ConvertToLogMessage(arsMessage, objectA->unknown198());
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_5ae089e4_operator_call

// @f4 0x1413329b0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:881
namespace ns_BGSGameScriptLOSEventHandler_lambda_072ca50f_operator_call {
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
void BGSGameScriptLOSEventHandler_lambda_072ca50f_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sLOS Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_072ca50f_operator_call

// @f4 0x141332a40  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:908
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptLOSEventHandler_lambda_c89ef14c_operator_call(char* self, char* apCurEvent, char* arbRemove)
{
    *arbRemove = 0;
    char* value1 = *reinterpret_cast<char**>(apCurEvent);
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = *reinterpret_cast<char**>(value2);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x10));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((self + 0x8));
        char* value6 = *reinterpret_cast<char**>(value5);
        char* value7 = *reinterpret_cast<char**>((value1 + 0x18));
        if (value7 == value6) {
            char* value8 = *reinterpret_cast<char**>((self + 0x10));
            char* value9 = *reinterpret_cast<char**>(value8);
            char* value10 = *reinterpret_cast<char**>((value1 + 0x20));
            if (value10 == value9) {
                char* value11 = *reinterpret_cast<char**>(value1);
                uint32_t result12 = (*reinterpret_cast<uint32_t (***)(char*, char*, char*, char*)>(value1))[2](value1, value9, arbRemove, value6);
                if (result12 == 0) {
                    char* value13 = *reinterpret_cast<char**>((self + 0x18));
                    uint8_t value14 = *value13;
                    char* value15 = *reinterpret_cast<char**>(apCurEvent);
                    *reinterpret_cast<uint32_t*>((value15 + 0x28)) = value14;
                    char* value16 = *reinterpret_cast<char**>((self + 0x20));
                    *value16 = 1;
                    return 0;
                }
                *arbRemove = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

// @f4 0x141332b30  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:954
namespace ns_BGSGameScriptLOSEventHandler_lambda_2dc86873_operator_call {
class LOSEventData {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t LOSType(uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t BSFixedString_operator_assign(uint64_t, uint64_t);

uint32_t BGSGameScriptLOSEventHandler_lambda_2dc86873_operator_call(uint64_t self, uint64_t apCurEvent, uint64_t arbRemove)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apCurEvent);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    if (!(value4 != value3)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        if (!(value7 != value6)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x10);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
            if (!(value10 != value9)) {
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value1);
                const uint64_t callResult1 = reinterpret_cast<LOSEventData*>(value1)->LOSType(value9, arbRemove, value6);
                if (!(static_cast<uint32_t>(callResult1) != 1)) {
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(self + 0x18);
                    const uint8_t value14 = *reinterpret_cast<const uint8_t*>(value13);
                    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(apCurEvent);
                    *reinterpret_cast<uint32_t*>(value15 + 0x28) = static_cast<uint32_t>(value14);
                    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(apCurEvent);
                    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(self + 0x20);
                    const uint64_t value19 = *reinterpret_cast<const uint64_t*>(self + 0x28);
                    BSFixedString_operator_assign(value17 + 0x30, value18);
                    BSFixedString_operator_assign(value17 + 0x38, value19);
                    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(self + 0x30);
                    *reinterpret_cast<uint8_t*>(value22) = 1;
                    return BSContainer::Stop;
                }
                *reinterpret_cast<uint8_t*>(arbRemove) = 1;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_2dc86873_operator_call

// @f4 0x141332c10  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptLOSEventHandler_lambda_5d1cd3e5_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x141332c90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptLOSEventHandler_lambda_8a37982f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptLOSEventHandler_lambda_8a37982f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_8a37982f_operator_call

// @f4 0x141332f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptLOSEventHandler_lambda_00a70da8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptLOSEventHandler_lambda_00a70da8_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_00a70da8_operator_call

// @f4 0x141332fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptLOSEventHandler_lambda_00a70da8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptLOSEventHandler_lambda_00a70da8_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_00a70da8_helper_func_cdecl

// @f4 0x141333020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptLOSEventHandler_lambda_eabdc631_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSGameScriptLOSEventHandler_lambda_eabdc631_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_eabdc631_operator_call

// @f4 0x141333040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptLOSEventHandler_lambda_eabdc631_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSGameScriptLOSEventHandler_lambda_eabdc631_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_eabdc631_helper_func_cdecl

// @f4 0x141333070  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler

// @f4 0x141333660  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_2dc86873 {
struct BSFixedString {
  const char *pData;
  void BSFixedString_operator_assign(const BSFixedString &other);
};

struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  BSFixedString firstName, secondName;
  void setNames(const BSFixedString &first, const BSFixedString &second) {
    firstName.BSFixedString_operator_assign(first);
    secondName.BSFixedString_operator_assign(second);
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove_LOSEventData(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  const BSFixedString &firstName, &secondName;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 1) {
        entry->state = visible;
        entry->setNames(firstName, secondName);
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_lambda_2dc86873(EventList &list, const LOSVisitor &aFunctor, bool abRemoveFast) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*it.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_LOSEventData(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2dc86873

// @f4 0x141333a70  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_c89ef14c {
struct LOSEventData {
  virtual ~LOSEventData();
  virtual void Reserved();
  virtual unsigned kind() const;
  long references;
  unsigned __int64 receiver, observer, target;
  unsigned state;
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};

struct EventList;
struct EventIterator {
  LOSEventData **entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
struct EventList {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  LOSEventData **data() { return static_cast<LOSEventData **>(allocator.data); }
  void BSTArray_Remove_LOSEventData(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct LOSVisitor {
  const unsigned __int64 &receiver, &observer, &target;
  const bool &visible;
  bool &updated;
  VisitAction operator()(LOSEventData *const &entry, bool &remove) const {
    VisitAction result = Continue;
    remove = false;
    if (entry->receiver == receiver && entry->observer == observer &&
        entry->target == target) {
      if (entry->kind() == 0) {
        entry->state = visible;
        updated = true;
        result = Stop;
      } else {
        remove = true;
        result = Stop;
      }
    }
    return result;
  }
};

void BSTArray_ConditionalRemove_lambda_c89ef14c(EventList &list, const LOSVisitor &aFunctor, bool abRemoveFast) {
  EventIterator it(list, 0u);
  VisitAction action = Continue;
  while (it != EventIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*it.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        LOSEventData *event = list.data()[index];
        if (event)
          event->release();
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_LOSEventData(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c89ef14c

// @f4 0x141333f10  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_072ca50f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_072ca50f(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_072ca50f

// @f4 0x141333f90  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_148b56cf {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_148b56cf(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_148b56cf

// @f4 0x141334010  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_30da130d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_30da130d(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_30da130d

// @f4 0x141334090  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_19 {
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
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_19

// @f4 0x141334110  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4713f507 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4713f507

// @f4 0x141334190  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5ae089e4 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5ae089e4

// @f4 0x141334210  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_89635543 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_89635543

// @f4 0x1413342c0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_5016f41b {
// A stored callback target keeps its callable and allocator in a heap block taken
// from the engine's per-thread scrap memory.  src: RTTI (the block's vtable is
// std::_Func_impl with BSTThreadScrapSTLAllocator and a BSScrapArray argument).

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_5016f41b[];

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The three words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
    void* third;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&std_Func_impl_vftable_lambda_5016f41b), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Do_alloc_lambda_5016f41b(ScrapFunctionHolder* holder, const ScrapFunctionTarget* _Val, ScrapFunctionAllocator<void> _Ax)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*_Val, _Ax);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = _Ax;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*_Val, allocator);
    }
    holder->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_5016f41b

// @f4 0x141334390  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_5016f41b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_5016f41b;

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
struct ScriptArrayCallbackImpl_5016f41b {
    explicit ScriptArrayCallbackImpl_5016f41b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_5016f41b), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_5016f41b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_5016f41b));
    function->impl = new (block) ScriptArrayCallbackImpl_5016f41b(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_5016f41b

// @f4 0x141334500  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LOSEventData {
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
RecordArray* BSTArray_ctor_LOSEventData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_LOSEventData

// @f4 0x141334640  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_ctor

// @f4 0x141334680  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_ctor

// @f4 0x1413346c0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_ctor

// @f4 0x141334700  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_ctor

// @f4 0x141334740  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_ctor

// @f4 0x141334780  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_ctor

// @f4 0x141334830  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:174
namespace ns_GameScript_Internal_LOSDetectionEventData_ctor {
struct LOSDetectionEventData;
struct Object2;

struct LOSDetectionEventData
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char GameScript_Internal_LOSEventData_vftable[];
extern unsigned char GameScript_Internal_LOSDetectionEventData_vftable[];
void BSScript_Object_IncRef(void*, Object2*, void*, void*);

LOSDetectionEventData* GameScript_Internal_LOSDetectionEventData_ctor(LOSDetectionEventData* apArg1, Object2* apObject, void* aViewer, void* aTarget, int aeEventType)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = GameScript_Internal_LOSEventData_vftable;
    apArg1->m10 = apObject->m0;
    if (apObject->m0 != 0)
    {
        BSScript_Object_IncRef(apObject->m0, apObject, aViewer, aTarget);
    }
    apArg1->m18 = aViewer;
    apArg1->m28 = aeEventType;
    apArg1->m20 = aTarget;
    apArg1->m0 = GameScript_Internal_LOSDetectionEventData_vftable;
    return apArg1;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_ctor

// @f4 0x1413348d0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:218
namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BSTSmartPointer {
// src: RTTI / vtable symbols in the executable
extern void* GameScript_Internal_LOSEventData_vftable;
extern void* GameScript_Internal_LOSDirectEventData_vftable;

extern "C" void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* src);
extern "C" void BSScript_Object_IncRef(void* object);

struct LOSDirectEventData {
    void*    vtable;
    uint32_t uiRefCount;
    uint8_t  unk0c[4];
    void*    pObject;
    void*    ViewerHandle;
    void*    TargetHandle;
    uint32_t eEventType;
    uint8_t  unk2c[4];
    BSFixedString name;
    BSFixedString value;
};

LOSDirectEventData* GameScript_Internal_LOSDirectEventData_ctor_BSTSmartPointer(LOSDirectEventData* self, void** apObject, void* aViewer, void* aTarget,
                         uint32_t aeEventType, const BSFixedString* asViewerNode, const BSFixedString* asTargetNode)
{
    uint32_t* p = (uint32_t*)self + 2;
    *p = 0;
    self->vtable = &GameScript_Internal_LOSEventData_vftable;
    self->pObject = *apObject;
    if (*apObject)
        BSScript_Object_IncRef(*apObject);
    self->eEventType = aeEventType;
    self->ViewerHandle = aViewer;
    self->vtable = &GameScript_Internal_LOSDirectEventData_vftable;
    self->TargetHandle = aTarget;
    BSFixedString_ctor_2(&self->name, asViewerNode);
    BSFixedString_ctor_2(&self->value, asTargetNode);
    return self;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BSTSmartPointer

// @f4 0x141334960  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:204
namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler {
void BSFixedString_ctor(char*);
extern char GameScript_Internal_LOSDirectEventData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler(char* self)
{
    *reinterpret_cast<uint32_t*>(((self + 0x30) - 0x28)) = 0;
    *reinterpret_cast<char**>(((self + 0x30) - 0x20)) = 0;
    *reinterpret_cast<char**>(((self + 0x30) - 0x18)) = 0;
    *reinterpret_cast<char**>(((self + 0x30) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((self + 0x30) - 0x8)) = 0;
    *reinterpret_cast<char**>(((self + 0x30) - 0x30)) = GameScript_Internal_LOSDirectEventData_vftable;
    BSFixedString_ctor((self + 0x30));
    BSFixedString_ctor((self + 0x38));
    return self;
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ctor_BGSGameScriptLOSEventHandler

// @f4 0x1413349e0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:56
namespace ns_GameScript_Internal_LOSEventData_ctor {
// The event-data vtable.  src: RTTI (??_7LOSEventData@Internal@GameScript@@6B@)
extern "C" uint8_t GameScript_Internal_LOSEventData_vftable[];

// Locks the referenced object while the event is built.  src: traced callee
extern "C" void BSScript_Object_IncRef(void* object);

// The reference holder passed by the caller.  src: reasoned name
struct ObjectRef {
    void* m_pObject00;  // +0x00
};

// The line-of-sight event data.  src: RTTI (LOSEventData)
struct LOSEventData {
    void* m_pVtable;      // 0x00
    uint32_t m_field08;   // 0x08
    uint32_t m_pad0c;     // 0x0c
    void* m_pField10;     // 0x10
    void* m_pField18;     // 0x18
    void* m_pField20;     // 0x20
    uint32_t m_field28;   // 0x28
};

// src: reasoned name — initialises a line-of-sight event from its arguments.
LOSEventData* GameScript_Internal_LOSEventData_ctor(LOSEventData* self, ObjectRef* apObject, void* aViewer, void* aTarget,
                            uint32_t aeEventType)
{
    uint32_t& field08 = self->m_field08;
    field08 = 0;

    self->m_pVtable = GameScript_Internal_LOSEventData_vftable;

    self->m_pField10 = apObject->m_pObject00;
    if (apObject->m_pObject00 != NULL)
        BSScript_Object_IncRef(apObject->m_pObject00);

    self->m_pField18 = aViewer;
    self->m_pField20 = aTarget;
    self->m_field28 = aeEventType;
    return self;
}
}   // namespace ns_GameScript_Internal_LOSEventData_ctor

// @f4 0x141334a40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LOSEventData {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct LOSEventData {
    virtual ~LOSEventData();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_LOSEventData(RefCountedItemArray* array)
{
    LOSEventData** items = static_cast<LOSEventData**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                LOSEventData* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_LOSEventData

// @f4 0x141334b30  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_dtor_bool_TESObjectREFR {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_bool_TESObjectREFR();
};

void ObjectStub::BSTThreadScrapFunction_dtor_bool_TESObjectREFR()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_dtor_bool_TESObjectREFR

// @f4 0x141334ba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_dtor

// @f4 0x141334bc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_dtor

// @f4 0x141334be0
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}

// @f4 0x141334c00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_dtor

// @f4 0x141334c20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_dtor

// @f4 0x141334c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_dtor

// @f4 0x141334c70  VC/functional:516
namespace ns_std_Func_class_dtor_Object_TESObjectREFR {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_Object_TESObjectREFR(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Object_TESObjectREFR

// @f4 0x141334cc0  VC/functional:637
namespace ns_std_function_dtor_bool_TESObjectREFR {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_bool_TESObjectREFR();
};

void ObjectStub::std_function_dtor_bool_TESObjectREFR()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_bool_TESObjectREFR

// @f4 0x141334d20
namespace ns_GameScript_Internal_LOSDirectEventData_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t GameScript_Internal_LOSEventData_dtor(uint64_t);

uint64_t GameScript_Internal_LOSDirectEventData_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x38));
    BSFixedString_dtor(self + 0x30);
    return GameScript_Internal_LOSEventData_dtor(self);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_dtor

// @f4 0x141334d50  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:62
namespace ns_GameScript_Internal_LOSEventData_dtor {
extern uint8_t GameScript_Internal_LOSEventData_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint32_t BSScript_Object_DecRef(uint64_t);

void GameScript_Internal_LOSEventData_dtor(uint64_t *self)
{
  int64_t value1;
  int decRef;

  value1 = self[2];
  *self = reinterpret_cast<uint64_t>(GameScript_Internal_LOSEventData_vftable);
  if (value1 != 0) {
    decRef = BSScript_Object_DecRef((uint64_t)(value1));
    if (decRef == 0) {
      BSScript_Object_dtor((uint64_t)(value1));
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
      }
      MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
      return;
    }
  }
  return;
}
}   // namespace ns_GameScript_Internal_LOSEventData_dtor

// @f4 0x141334dd0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_LOSEventData {
struct LOSEventData
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

LOSEventData** BSTSmartPointer_operator_assign_LOSEventData(LOSEventData** apThis, LOSEventData* apRhs)
{
	LOSEventData* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->uiRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_LOSEventData

// @f4 0x141334e10  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptLOSEventHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_Object_IncRef(char*);
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_operator_assign_BGSGameScriptLOSEventHandler(char* self, char* apRhs)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (apRhs != value1) {
        if (apRhs != 0) {
            BSScript_Object_IncRef(apRhs);
        }
        *reinterpret_cast<char**>(self) = apRhs;
        if (value1 != 0) {
            uint32_t result3 = BSScript_Object_DecRef(value1);
            if (result3 == 0) {
                BSScript_Object_dtor(value1);
                int value5 = MemoryManager_Instance_uiinitFence;
                if (value5 != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(value1, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptLOSEventHandler

// @f4 0x141334f30  VC/functional:516
namespace ns_std_Func_class_operator_call_Object_TESObjectREFR {
namespace std
{
    // The standard bad-function-call handler.  src: CRT
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

// The stored callback object.  src: reasoned name
struct Callback
{
    virtual void _Copy();  // 0x00
    virtual void _Move();  // 0x08
    virtual void _Do_call(int a2, unsigned char& a3, void*& a4, void*& a5);  // 0x10
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callback* m_p18;  // 0x18
};

// Invokes the stored callback with the forwarded arguments.
// src: reasoned name
void std_Func_class_operator_call_Object_TESObjectREFR(Self* self, int _Vx0, unsigned char _Vx1, void* _Vx2, void* _Vx3)
{
    if (self->m_p18 == NULL)
        std::_Xbad_function_call();

    self->m_p18->_Do_call(_Vx0, _Vx1, _Vx2, _Vx3);
}
}   // namespace ns_std_Func_class_operator_call_Object_TESObjectREFR

// @f4 0x141334f70
namespace ns_BSTSmartPointer_scalar_deleting_dtor_LOSEventData {
struct ObjectPool;

struct RefCounted
{
    void** vtable;
    long count;
};

struct Holder
{
    uint64_t value;
};
extern int32_t MemoryManager_Instance_uiinitFence;
extern ObjectPool MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);

Holder* BSTSmartPointer_scalar_deleting_dtor_LOSEventData(Holder* holder, int flags)
{
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, holder, false);
    }

    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_LOSEventData

// @f4 0x141334fe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_072ca50f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_072ca50f

// @f4 0x141335050
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_148b56cf {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_148b56cf

// @f4 0x1413350c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_30da130d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_30da130d

// @f4 0x141335130
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4713f507 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedValue
{
    const void* operations;
    void* value;
    FixedString name;
};

void BSFixedString_dtor(FixedString* name);
void BSScript_ICachedErrorMessage_dtor(NamedValue* object);

NamedValue* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4713f507(NamedValue* object, uint32_t deleteFlags)
{
    BSFixedString_dtor(&object->name);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4713f507

// @f4 0x1413351a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5ae089e4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5ae089e4

// @f4 0x141335210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_89635543 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_89635543

// @f4 0x141335280
namespace ns_std_Func_base_scalar_deleting_dtor_Object_TESObjectREFR {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_Object_TESObjectREFR[];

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

    EventSink* std_Func_base_scalar_deleting_dtor_Object_TESObjectREFR(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_Object_TESObjectREFR(uint32_t flags)
{
    vftable = std_Func_base_vftable_Object_TESObjectREFR;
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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Object_TESObjectREFR

// @f4 0x1413352d0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5016f41b {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_5016f41b(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_5016f41b(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5016f41b

// @f4 0x141335320
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ec6ecb62 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_Object_TESObjectREFR[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_ec6ecb62(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_ec6ecb62(uint32_t flags)
{
    vftable = std_Func_base_vftable_Object_TESObjectREFR;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ec6ecb62

// @f4 0x141335370
namespace ns_GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;      // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void GameScript_Internal_LOSEventData_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    GameScript_Internal_LOSEventData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_scalar_deleting_dtor

// @f4 0x1413353d0
namespace ns_GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor {
struct LOSDirectEventData;

struct LOSDirectEventData
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* GameScript_Internal_LOSEventData_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor(LOSDirectEventData* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m38);
    BSFixedString_dtor(&apArg1->m30);
    GameScript_Internal_LOSEventData_dtor(apArg1);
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
}   // namespace ns_GameScript_Internal_LOSDirectEventData_scalar_deleting_dtor

// @f4 0x141335440
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Internal_LOSEventData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Internal_LOSEventData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Internal_LOSEventData_dtor(apArg1, apArg2);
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

// @f4 0x1413354a0
namespace ns_GameScript_LOSEventHandler_scalar_deleting_dtor {
struct LOSEventHandler;
struct IVirtualMachine;

struct LOSEventHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    IVirtualMachine* pVM; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_LOSEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
void* BSTArray_dtor_LOSEventData(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LOSEventHandler_scalar_deleting_dtor(LOSEventHandler* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_LOSEventHandler_vftable;
    BSTArray_dtor_LOSEventData(&apArg1->m20, apArg2);
    if (apArg1->pVM != 0)
    {
        IVirtualMachine* value2 = apArg1->pVM;
        if (_InterlockedDecrement((long*)&apArg1->pVM->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_LOSEventHandler = 0;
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
}   // namespace ns_GameScript_LOSEventHandler_scalar_deleting_dtor

// @f4 0x141335560  bscore/BSTArray.inl:584
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_LOSEventData(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}

// @f4 0x1413355d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LOSEventData {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_LOSEventData

// @f4 0x141335620  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:225
namespace ns_GameScript_Internal_LOSDirectEventData_ChangeNodes {
// Assigns one fixed string to another.  src: traced callee
extern "C" void BSFixedString_operator_assign(void* pDestination, void* pSource);

// The object holding the two fixed strings.  src: reasoned name
struct LOSDirectEventData {
    uint8_t m_pad000[0x30];
    uint8_t m_kField30[8];   // +0x30
    uint8_t m_kField38[8];   // +0x38
    void ChangeNodes(void* pFirst, void* pSecond);
};

// Copies the two fixed strings into the object.  src: reasoned name
//
// The second source is saved in rdi across the first assignment, and the
// second assignment becomes the tail `lea rcx,[rbx+0x38]; mov rdx,rdi; jmp`.
void LOSDirectEventData::ChangeNodes(void* asViewerNode, void* asTargetNode)
{
    BSFixedString_operator_assign(&m_kField30, asViewerNode);
    BSFixedString_operator_assign(&m_kField38, asTargetNode);
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ChangeNodes

// @f4 0x141335650  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LOSEventData {
struct LOSEventData {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_LOSEventData(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            LOSEventData** entry = static_cast<LOSEventData**>(array->allocator.data);
            do {
                LOSEventData* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LOSEventData

// @f4 0x1413356d0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler(void* apThis);

void* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptLOSEventHandler(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler(apThis);
	return apThis;
}

// @f4 0x1413356f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LOSEventData {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_LOSEventData(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_LOSEventData

// @f4 0x141335740  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_GetErrorMsg {
// src: PC_PDB_2019 0x141335740
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the line-of-sight events message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};


typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct LineOfSightEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sLOS Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedLineOfSightEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    LineOfSightEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedLineOfSightEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_GetErrorMsg

// @f4 0x141335810  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg {
// BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*a_function)());
void BGSGameScriptLOSEventHandler_lambda_148b56cf_operator_call(void* a_capture, BSFixedString* a_message);
void BSFixedString_operator_assign(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData) {
        BGSGameScriptLOSEventHandler_lambda_148b56cf_operator_call(capture, &message);
    }
    BSFixedString_operator_assign(arMessage, message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_148b56cf_GetErrorMsg

// @f4 0x141335890  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptLOSEventHandler_lambda_30da130d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptLOSEventHandler_lambda_30da130d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_30da130d_GetErrorMsg

// @f4 0x141335910  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Unknown LOS event type %u", apArg1->m8->m0->m0);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_GetErrorMsg

// @f4 0x1413359c0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg {
// src: PC_PDB_2019 0x1413359c0

extern "C" int atexit(void (*)());
extern "C" char str_empty[];
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;

class BSFixedString {
public:
    void* m_data;
    BSFixedString();
    BSFixedString(char const*);
    BSFixedString& operator=(BSFixedString const&);
};
extern "C" BSFixedString BSFixedString_QEmptyString_empty;

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

struct ObjB { void** vtable; };
struct ObjD { void** vtable; };
struct A { char pad[0x10]; ObjB* p10; };
struct C { ObjD* p0; };
struct LambdaCtx { C* p0; A* p8; };
struct Result { void* value; };

struct Impl {
    void** vtable;
    LambdaCtx* m_functor;
    BSFixedString m_msg;
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg(Impl* self, BSFixedString& arMessage) throw()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->m_msg.m_data == BSFixedString_QEmptyString_empty.m_data)
    {
        LambdaCtx* ctx = self->m_functor;
        ObjB* b = ctx->p8->p10;
        ObjD* d = ctx->p0->p0;
        void** vD = *(void***)d;
        void** vB = *(void***)b;
        Result r = ((Result (*)(ObjB*))vB[0x198 / 8])(b);
        ((void (*)(ObjD*, BSFixedString&, Result))vD[0x28 / 8])(d, self->m_msg, r);
    }
    arMessage = self->m_msg;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_GetErrorMsg

// @f4 0x141335a70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg {
// Stand-in for the engine's interned string.  The members below are the ctor, the
// C-string assignment and the copy assignment (src: symbol map / RTTI).
struct BSFixedString {
    void BSFixedString_ctor_char(const char* text);
    void BSFixedString_operator_shl(const char* text);
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);
    const char* data;
};

extern "C" {
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty_address;
extern const char str_Object_with_save_ID_0x_016I64X_is_missin_8[];
bool atexit_atonexit(const void* callback);
}

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

struct CachedErrorMessageImpl {
    void* vtable;
    uint64_t** saveIdPtr;
    BSFixedString message;
};

// Builds the cached "missing object" message on first use and copies it to the caller.
BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg(CachedErrorMessageImpl* self, BSFixedString& arMessage)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1)) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char(str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->message.data == BSFixedString_QEmptyString_empty.data) {
        char text[0x400];
        uint64_t saveId = **self->saveIdPtr;
        FormatTextBuffer(text, sizeof(text), str_Object_with_save_ID_0x_016I64X_is_missin_8, saveId);
        self->message.BSFixedString_operator_shl(text);
    }
    return arMessage.BSFixedString_operator_assign(self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_GetErrorMsg

// @f4 0x141335b80  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:183
namespace ns_GameScript_Internal_LOSDetectionEventData_LOSType {
// src: RTTI (GameScript::Internal::LOSDetectionEventData)
namespace GameScript {
namespace Internal {

class LOSDetectionEventData {
public:
    virtual int LOSType();
};

}
}

// Virtual slot 2 of the event data vtable; always reports zero.
int GameScript::Internal::LOSDetectionEventData::LOSType()
{
    return 0;
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_LOSType

// @f4 0x141335b90  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:232
// src: reasoned - constant getter
int GameScript_Internal_LOSDirectEventData_LOSType()
{
    return 1;
}

// @f4 0x141335ba0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:68
namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler {
// A value holder: the pointer at 0x10.  src: reasoned name
struct LOSEventData {
    uint8_t pad000[0x10];
    void* pObject;  // 0x10
};

// The compared value record: its pointer first.  src: reasoned name
struct ValueRecord {
    void* value;  // 0x00
};

// Tells whether the holder holds the same pointer as the record.  src: reasoned name
bool GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler(LOSEventData* self, ValueRecord* apObject)
{
    return self->pObject == apObject->value;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Matches_BGSGameScriptLOSEventHandler

// @f4 0x141335bb0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:78
namespace ns_GameScript_Internal_LOSEventData_Matches_uint64 {
struct Arg1;
struct LOSEventData;

struct Arg1
{
	unsigned __int64 u0;
};

struct LOSEventData
{
	char pad00[0x10];
	unsigned __int64 pObject;
	unsigned __int64 ViewerHandle;
	unsigned __int64 TargetHandle;
    unsigned char Matches(Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3);
};

unsigned char LOSEventData::Matches(Arg1* apObject, unsigned __int64 aViewer, unsigned __int64 aTarget)
{
	unsigned __int64 v0 = apObject->u0;
	if (pObject == v0)
	{
	if (ViewerHandle == aViewer)
	{
	if (TargetHandle == aTarget)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Matches_uint64

// @f4 0x141335bd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LOSEventData {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_LOSEventData

// @f4 0x141335c80  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_LOSEventData {
struct LOSEventData {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    LOSEventData** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(LOSEventData* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_LOSEventData(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        LOSEventData** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        LOSEventData** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_LOSEventData

// @f4 0x141335d70  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_LOSEventData {
namespace GameScript {
namespace Internal {
class LOSEventData;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141335d70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_LOSEventData

// @f4 0x141335de0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_LOSEventData_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_LOSEventData(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_GameScript_Internal_LOSEventData_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_GameScript_Internal_LOSEventData_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_LOSEventData(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_LOSEventData_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator

// @f4 0x141335e50  bscore/BSTArray.inl:1146
struct Ref {
    void* vtbl;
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

// @f4 0x141335f30  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_5016f41b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_5016f41b;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_5016f41b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_5016f41b

// @f4 0x141335fc0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ec6ecb62 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ec6ecb62;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ec6ecb62;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ec6ecb62

// @f4 0x141336040  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_5016f41b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5016f41b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5016f41bFuncImpl
{
    virtual Lambda5016f41bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5016f41bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5016f41bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5016f41bFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_5016f41b

// @f4 0x1413360a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ec6ecb62 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ec6ecb62...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaec6ecb62FuncImpl
{
    virtual Lambdaec6ecb62FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaec6ecb62FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaec6ecb62FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaec6ecb62FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ec6ecb62

// @f4 0x141336100  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_5016f41b {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptLOSEventHandler_lambda_5016f41b_operator_call(void*);

void std_Func_impl_Do_call_lambda_5016f41b(Object* apArg1)
{
    BGSGameScriptLOSEventHandler_lambda_5016f41b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_5016f41b

// @f4 0x141336110  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ec6ecb62 {
void BGSGameScriptLOSEventHandler_lambda_ec6ecb62_operator_call(void*, void*, uint8_t, void*, void*);

void std_Func_impl_Do_call_lambda_ec6ecb62(void* apObj, void* _V0, uint8_t* _V1, void** _V2, void** _V3)
{
    BGSGameScriptLOSEventHandler_lambda_ec6ecb62_operator_call((uint8_t*)apObj + 8, _V0, *_V1, *_V2, *_V3);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ec6ecb62

// @f4 0x141336130  VC/xrefwrap:326
void* std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler(void* value)
{
    return value;
}

// @f4 0x141336140  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2 {
void* std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5016f41b_0_Get_BGSGameScriptLOSEventHandler_2

// @f4 0x141336150  VC/xrefwrap:326
void* std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler(void* value)
{
    return value;
}

// @f4 0x141336160  VC/xrefwrap:321
void* std_Callable_base_lambda_ec6ecb62_0_Get_BGSGameScriptLOSEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141336170  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_5016f41b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_5016f41b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_5016f41b

// @f4 0x141336180  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ec6ecb62 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ec6ecb62(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ec6ecb62

// @f4 0x141336190  VC/functional:516
namespace ns_std_Func_class_Local_Object_TESObjectREFR {
class NiPointer {
public:
    bool std_Func_class_Local_Object_TESObjectREFR();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_Object_TESObjectREFR()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_Object_TESObjectREFR

// @f4 0x1413361a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_5016f41b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_5016f41b;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_5016f41b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_5016f41b

// @f4 0x141336230  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ec6ecb62 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ec6ecb62;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ec6ecb62;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ec6ecb62

// @f4 0x1413362c0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_5016f41b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_5016f41b()
{
    return lambda_5016f41b_RTTI_Type_Descriptor;
}

// @f4 0x1413362d0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_ec6ecb62 {
// src: reasoned name

extern unsigned char lambda_ec6ecb62_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ec6ecb62()
{
    return lambda_ec6ecb62_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_ec6ecb62

// @f4 0x1413362e0  VC/functional:516
namespace ns_std_Func_class_Tidy_Object_TESObjectREFR {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Object_TESObjectREFR(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Object_TESObjectREFR

// @f4 0x141336310  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_5016f41b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_5016f41b(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_5016f41b

// @f4 0x141336360  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ec6ecb62 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ec6ecb62(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ec6ecb62

// @f4 0x1413363f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_5016f41b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_5016f41b(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_5016f41b

// @f4 0x141336440  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ec6ecb62 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ec6ecb62(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ec6ecb62

// @f4 0x142ad3950  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler

// @f4 0x142ad3980  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptLOSEventHandler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad3990  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler

// @f4 0x142ad39a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler

// @f4 0x142ad39b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler

// @f4 0x142ad39c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float DEG_15_BGSGameScriptLOSEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptLOSEventHandler()
{
    DEG_15_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptLOSEventHandler

// @f4 0x142ad39e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptLOSEventHandler {
extern float DEG_TO_RAD_BGSGameScriptLOSEventHandler;
extern float DEG_1_BGSGameScriptLOSEventHandler;

void init_DEG_1_BGSGameScriptLOSEventHandler()
{
    DEG_1_BGSGameScriptLOSEventHandler = DEG_TO_RAD_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptLOSEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptLOSEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptLOSEventHandler, 0);
}

// @f4 0x142ad3a10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptLOSEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptLOSEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a30  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSGameScriptLOSEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptLOSEventHandler = DEG_15_BGSGameScriptLOSEventHandler;
}

// @f4 0x142ad3a50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float fSmallAngleS_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler()
{
    fSmallAngleS_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler {
extern float DEG_1_BGSGameScriptLOSEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptLOSEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptLOSEventHandler = DEG_1_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptLOSEventHandler

// @f4 0x142ad3a90  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptLOSEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptLOSEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3ac0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptLOSEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptLOSEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3af0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:19
namespace ns_init_sOnGainLOSEvent {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnGainLOSEvent();
int atexit_atonexit(void (*cleanup)());

void init_sOnGainLOSEvent()
{
    BSFixedString_ctor_char(&sOnGainLOSEvent, "OnGainLOS");
    atexit_atonexit(atexit_sOnGainLOSEvent);
}
}   // namespace ns_init_sOnGainLOSEvent

// @f4 0x142ad3b20  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:20
namespace ns_init_sOnLostLOSEvent {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLostLOSEvent();
int atexit_atonexit(void (*cleanup)());

void init_sOnLostLOSEvent()
{
    BSFixedString_ctor_char(&sOnLostLOSEvent, "OnLostLOS");
    atexit_atonexit(atexit_sOnLostLOSEvent);
}
}   // namespace ns_init_sOnLostLOSEvent

// @f4 0x142ad3b50  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptLOSEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3b80  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptLOSEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler);
}

// @f4 0x142ad3bb0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3be0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptLOSEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptLOSEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler

// @f4 0x142ad3c10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler = fBS2HkScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142ad3c40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptLOSEventHandler = fHk2BSScaleSC_BGSGameScriptLOSEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptLOSEventHandler

// @f4 0x142bf76c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptLOSEventHandler

// @f4 0x142bf76d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptLOSEventHandler

// @f4 0x142bf76e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptLOSEventHandler()
{
}

// @f4 0x142bf76f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptLOSEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7700
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptLOSEventHandler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7710
namespace ns_atexit_sOnGainLOSEvent {
class BSFixedString;
extern BSFixedString sOnGainLOSEvent;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnGainLOSEvent destroys the static string. The paired initializer constructs the "OnGainLOS" fixed string.
void DestroyOnGainLOSString()
{
    BSFixedString_dtor(&sOnGainLOSEvent);
}
}   // namespace ns_atexit_sOnGainLOSEvent

// @f4 0x142bf7720
namespace ns_atexit_sOnLostLOSEvent {
class BSFixedString;
extern BSFixedString sOnLostLOSEvent;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnLostLOSEvent destroys the static string. The paired initializer constructs the "OnLostLOS" fixed string.
void DestroyOnLostLOSString()
{
    BSFixedString_dtor(&sOnLostLOSEvent);
}
}   // namespace ns_atexit_sOnLostLOSEvent

// @f4 0x142bf7730
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7740
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7750
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptLOSEventHandler

// @f4 0x142bf7760
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptLOSEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptLOSEventHandler()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptLOSEventHandler);
}
