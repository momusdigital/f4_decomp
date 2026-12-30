// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <memory>
#include <type_traits>
#include <typeinfo>
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include <atomic>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/RefObj.h"
#include "shared/RefStub.h"
#include "shared/StringHandle.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptObjectRef.h"
#include "BSFixedString.h"
#include "shared/FixedString.h"
#include "enums/BSContainer.h"

// @f4 0x14147a360  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptDistanceEventHandler_lambda_a734f8ba_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14147a390  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptDistanceEventHandler_lambda_a734f8ba_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14147a3c0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:346
namespace ns_GameScript_DistanceEventHandler_ctor {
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

class DistanceEventHandler; // src: RTTI

class __declspec(novtable) EventSink {
public:
    virtual ~EventSink() throw();
};

template<class T>
struct SingletonRegistration {
    SingletonRegistration(T*& target) throw() { target = static_cast<T*>(this); }
    char unused;
};

extern DistanceEventHandler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

class DistanceEventHandler : public EventSink, public SingletonRegistration<DistanceEventHandler> {
public:
    DistanceEventHandler() throw();
    virtual ~DistanceEventHandler() throw();

private:
    RefObjectPtr source;
    HandlerLock lock;
    EventArray events;
};

DistanceEventHandler::DistanceEventHandler() throw()
    : SingletonRegistration<DistanceEventHandler>(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler)
{
    source = BSTSingletonSDMBase_pinstanceS_GameVM->object;
}

}
}   // namespace ns_GameScript_DistanceEventHandler_ctor

// @f4 0x14147a470  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:352
namespace ns_GameScript_DistanceEventHandler_dtor {
extern "C" void* GameScript_DistanceEventHandler_vftable;
extern "C" void BSTArray_dtor_DistanceEventData(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

struct IVirtualMachine {
    void* vtable;
    volatile long refCount;
};

struct DistanceEventHandler {
    void* vtable;
    uint64_t unk08;
    IVirtualMachine* ptr10;
    uint8_t unk18[8];
};

extern "C" void GameScript_DistanceEventHandler_dtor(DistanceEventHandler* self)
{
    self->vtable = &GameScript_DistanceEventHandler_vftable;
    BSTArray_dtor_DistanceEventData(reinterpret_cast<uint8_t*>(self) + 0x20);
    IVirtualMachine* p = self->ptr10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(IVirtualMachine*, int);
            Fn fn = reinterpret_cast<Fn>(vt[0]);
            fn(p, 1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_DistanceEventHandler = nullptr;
}
}   // namespace ns_GameScript_DistanceEventHandler_dtor

// @f4 0x14147a590  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:401
namespace ns_GameScript_DistanceEventHandler_DropAllRunningData {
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

struct Counted
{
    volatile long refCount;     // 0x00
};

void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(Counted* object, uint32_t flags) throw();

struct Table
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Clear() throw()
    {
        Counted** items = (Counted**)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count != 0)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    Counted* item = *items;
                    if (item && _InterlockedDecrement(&item->refCount) == 0)
                        GameScript_Internal_DistanceEventData_scalar_deleting_dtor(item, 1);
                    ++items;
                }
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

class DistanceEventHandler
{
public:
    void GameScript_DistanceEventHandler_DropAllRunningData();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;          // 0x20
};

void DistanceEventHandler::GameScript_DistanceEventHandler_DropAllRunningData()
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    table.Clear();
}
}   // namespace ns_GameScript_DistanceEventHandler_DropAllRunningData

// @f4 0x14147a9f0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:472
namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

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

class DistanceEventHandler
{
public:
    void GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(void* a, void* b, void* c, float d) throw();
    void GameScript_DistanceEventHandler_RegisterForDistanceEventImpl(void* a, void* b, void* c, bool e, float d) throw();

    char pad00[0x18];
    BSSpinLock lock;                // 0x18
};

void DistanceEventHandler::GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(void* apObject, void* ahObj1, void* ahObj2, float afDistance) throw()
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    GameScript_DistanceEventHandler_RegisterForDistanceEventImpl(apObject, ahObj1, ahObj2, false, afDistance);
}
}   // namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent

// @f4 0x14147ab90  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:495
namespace ns_GameScript_DistanceEventHandler_UnregisterForDistanceEvents {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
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
    void* event;
    void** arg1;
    void** arg2;
};

struct Table
{
    void BSTArray_ConditionalRemove_lambda_5e08f067(Context* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class DistanceEventHandler
{
public:
    void GameScript_DistanceEventHandler_UnregisterForDistanceEvents(void* event, void* arg1, void* arg2);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;          // 0x20
};

void DistanceEventHandler::GameScript_DistanceEventHandler_UnregisterForDistanceEvents(void* apObject, void* ahObj1, void* ahObj2)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    Context context = { apObject, &ahObj1, &ahObj2 };
    table.BSTArray_ConditionalRemove_lambda_5e08f067(&context, true);
}
}   // namespace ns_GameScript_DistanceEventHandler_UnregisterForDistanceEvents

// @f4 0x14147ac50  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:508
namespace ns_GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents {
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

struct Context
{
    void* event;
};

struct Table
{
    void BSTArray_ConditionalRemove_lambda_a1e88d93(Context* context, bool flag) throw();
};

// neutral stand-in name (no RTTI name known)
class DistanceEventHandler
{
public:
    void GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(void* event);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;          // 0x20
};

void DistanceEventHandler::GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents(void* apObject)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    Context context = { apObject };
    table.BSTArray_ConditionalRemove_lambda_a1e88d93(&context, true);
}
}   // namespace ns_GameScript_DistanceEventHandler_UnregisterForAllDistanceEvents

// @f4 0x14147acf0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:522
namespace ns_GameScript_DistanceEventHandler_ValidDistanceObject {
struct IObjectHandlePolicy
{
    virtual void v0();
    virtual bool Query(uint32_t code, void* arg);   // 0x08
    virtual void a0();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* GetTarget();                      // 0x30
};

struct IVirtualMachine
{
    virtual void m0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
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
    virtual void m22();
    virtual void m23();
    virtual void CreateStruct();
    virtual void m25();
    virtual void m26();
    virtual void BindNativeMethod();
    virtual void m28();
    virtual void m29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void m37();
    virtual void m38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void m45();
    virtual void m46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetInner();            // 0x198
};

struct DistanceEventHandler
{
    char pad00[0x10];
    IVirtualMachine* mid;                             // 0x10

    bool GameScript_DistanceEventHandler_ValidDistanceObject(void* target);
};

bool DistanceEventHandler::GameScript_DistanceEventHandler_ValidDistanceObject(void* ahObj)
{
    IObjectHandlePolicy* inner = mid->GetInner();
    bool different = ahObj != inner->GetTarget();
    if (different)
        different = inner->Query(0x40, ahObj) || inner->Query(0xa1, ahObj);
    return different;
}
}   // namespace ns_GameScript_DistanceEventHandler_ValidDistanceObject

// @f4 0x14147b520  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:180
namespace ns_GameScript_Internal_DistanceEventData_Save {
namespace BSScript
{
	class Object;

	// The interface the VM hands to handlers while a game is saved.  src: PDB 1.10.155
	struct IVMSaveLoadInterface
	{
	public:
		virtual ~IVMSaveLoadInterface() {}
		virtual void Unk_01() {}                                                      // 0x08
		virtual void Unk_02() {}                                                      // 0x10
		virtual void Unk_03() {}                                                      // 0x18
		virtual void Unk_04() {}                                                      // 0x20
		virtual void Unk_05() {}                                                      // 0x28
		virtual void Unk_06() {}                                                      // 0x30
		virtual void Unk_07() {}                                                      // 0x38
		virtual unsigned __int64 GetSaveHandleForObject(const Object* apObject) = 0;  // 0x40
	};

	// Converts object handles to and from their serialised form.  src: PDB 1.10.155
	struct IHandleReaderWriter
	{
	public:
		virtual ~IHandleReaderWriter() {}
		virtual unsigned __int64 ReadHandle() const = 0;                                  // 0x08
		virtual bool WriteHandle(void* apStorage, unsigned __int64 auiHandle) const = 0;  // 0x10
	};
}

// A refcounted smart pointer to a VM object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
	T* pPtr;  // 0x00
};

namespace MemoryManager
{
	// A block handed out by the memory manager.  src: PDB 1.10.155
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
}

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kOK = 0
	};

	// The scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		unsigned __int64 Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}


class BSStorage;

// Makes room in (or appends to) the stream buffer.  src: PDB 1.10.155
BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* apStorage, unsigned int auiSize);

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual unsigned __int64 GetSize() = 0;
	virtual unsigned __int64 GetPosition() = 0;
	virtual int Seek(__int64 aiOffset, int aeMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

	// Serialises one value, straight into the stream buffer when there is one.  src: PDB 1.10.155
	template <class T>
	BSStorageDefs::ErrorCode Write(T arValue);

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T>
BSStorageDefs::ErrorCode BSStorage::Write(T arValue)
{
	if (UseStreamBuffer && upStreamBuffer.get() != nullptr) {
		BSStorageDefs::ErrorCode eError = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (eError != 0) {
			return eError;
		}
		BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
		*reinterpret_cast<T*>(pStreamBuffer->pHead) = arValue;
		pStreamBuffer->pHead += sizeof(T);
		return BSStorageDefs::kOK;
	}

	return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arValue));
}

namespace GameScript
{
	namespace Internal
	{
		// What happened to the watched object.  src: PDB 1.10.155
		enum EventType : __int32
		{
			kNone = 0,
			kEntered,
			kLeft
		};

		// One pending distance event: the watched object, both parties and the distance.  src: PDB 1.10.155
		struct DistanceEventData : BSIntrusiveRefCounted
		{
			BSTSmartPointer<BSScript::Object> pObject;  // 0x08
			unsigned __int64 hObj1;                     // 0x10
			unsigned __int64 hObj2;                     // 0x18
			float fDistanceSq;                          // 0x20
			EventType eEventType;                       // 0x24
		};
	}
}

// src: PDB 1.10.155 -- GameScript::Internal::DistanceEventData::Save
bool GameScript_Internal_DistanceEventData_Save(
	GameScript::Internal::DistanceEventData* apEvent,
	BSStorage& arStorage,
	BSScript::IVMSaveLoadInterface* aSaveLoadInterface,
	const BSScript::IHandleReaderWriter* aHandleReaderWriter)
{
	if (arStorage.Write(aSaveLoadInterface->GetSaveHandleForObject(apEvent->pObject.pPtr)) != 0) {
		return false;
	}

	if (!aHandleReaderWriter->WriteHandle(&arStorage, apEvent->hObj1)) {
		return false;
	}
	if (!aHandleReaderWriter->WriteHandle(&arStorage, apEvent->hObj2)) {
		return false;
	}

	if (arStorage.Write(static_cast<unsigned char>(apEvent->eEventType)) != 0) {
		return false;
	}

	if (arStorage.Write(apEvent->fDistanceSq) == 0) {
		return true;
	}

	return false;
}
}   // namespace ns_GameScript_Internal_DistanceEventData_Save

// @f4 0x14147bae0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:288
namespace ns_GameScript_Internal_DistanceEventData_DumpToLogIfMatches {
struct IVirtualMachine {
    virtual void Unk_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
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
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void CreateStruct();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void BindNativeMethod();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual __int64 GetErrorLogger();
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

void GameScript_Internal_DistanceEventData_DumpToLogIfMatches(__int64 obj, __int64 apLinePrefix, unsigned __int64 aObject, __int64 aScriptName, __int64 aVM)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
    } locals;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 fourth2;
    __int64 third2;
    value4 = *(__int64*)(obj + 8);
    if (value4 != 0) {
        if (BSScript_Object_GetHandle(value4) == aObject) {
            if ((unsigned int)BSFixedString_QLength(aScriptName) != 0) {
                if (BSScript_IsTypeOrParentType(aScriptName, *(__int64*)(obj + 8)) == 0) return;
            }
            locals.fourth = apLinePrefix;
            locals.fifth = aScriptName;
            locals.sixth = aVM;
            locals.seventh = obj;
            value5 = ((IVirtualMachine*)aVM)->GetErrorLogger();
            value6 = (__int64)&locals;
            value7 = value5;
            BSScript_ICachedErrorMessage_ctor(value6);
            locals.first = (__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable;
            fourth2 = (__int64)&locals.fourth;
            third2 = (__int64)&locals.third;
            locals.second = fourth2;
            BSFixedString_ctor(third2);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value7, (__int64)&locals, 0);
            BSFixedString_dtor((__int64)&locals.third);
            BSScript_ICachedErrorMessage_dtor((__int64)&locals);
        }
    }
    return;
}
}   // namespace ns_GameScript_Internal_DistanceEventData_DumpToLogIfMatches

// @f4 0x14147bcc0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:229
namespace ns_BGSGameScriptDistanceEventHandler_lambda_7bc3597f_operator_call {
extern char str_Object_with_save_ID_0x_016I64X_is_missin_12[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BGSGameScriptDistanceEventHandler_lambda_7bc3597f_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char sbuffer[1024];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), str_Object_with_save_ID_0x_016I64X_is_missin_12, v2);
    BSFixedString_operator_shl(arsError, sbuffer);
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_7bc3597f_operator_call

// @f4 0x14147c070  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:390
namespace ns_BGSGameScriptDistanceEventHandler_lambda_0364a2bf_operator_call {
// src: PC_PDB_2019 0x14147b410
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator!() const { return pointer == nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

class TESObjectREFR;
template <class Signature> class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14147b410
class DistanceEventData {
public:
    enum EventType : int;
    typedef void EventCallback(const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*, TESObjectREFR*, float, EventType);

    bool Update(const BSScript::IObjectHandlePolicy& handlePolicy,
                const BSTThreadScrapFunction<EventCallback>& sendEvent) const throw(); // Q14: Preserve normal-path cleanup of the conditional callback.
};
}
}

// src: reasoned names for the distance event dispatch closure and its erased operations
struct SendDistanceEvent {
    void* eventDispatcher;
};

struct ErasedDistanceCallback;
struct DistanceCallbackOperations {
    ErasedDistanceCallback* (*copy)(const ErasedDistanceCallback*, void*);
    ErasedDistanceCallback* (*move)(ErasedDistanceCallback*, void*);
    void (*invoke)(ErasedDistanceCallback*, const BSTSmartPointer<BSScript::Object>&, TESObjectREFR*,
                   TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType);
    const std::type_info& (*targetType)(const ErasedDistanceCallback*);
    void (*destroy)(ErasedDistanceCallback*, bool);
};

// src: PC_PDB_2019 0x142db5f88
extern const DistanceCallbackOperations std_Func_impl_vftable_DistanceEventData;

struct ErasedDistanceCallback {
    const DistanceCallbackOperations* operations;
    SendDistanceEvent callback;
};

// src: PC_PDB_2019 0x14147b410
template <>
class BSTThreadScrapFunction<GameScript::Internal::DistanceEventData::EventCallback> {
public:
    BSTThreadScrapFunction(SendDistanceEvent callback) throw()
        : storage(&std_Func_impl_vftable_DistanceEventData, callback), target(&storage.callback)
    {
    }

    ~BSTThreadScrapFunction()
    {
        if (target) {
            target->operations->destroy(target, target != &storage.callback);
        }
    }

private:
    union InlineStorage {
        InlineStorage(const DistanceCallbackOperations* operations, SendDistanceEvent sendEvent) throw()
        {
            callback.operations = operations;
            callback.callback = sendEvent;
        }

        ErasedDistanceCallback callback;
        std::aligned_storage<3 * sizeof(void*), __alignof(void*)>::type capacity;
    } storage;

    ErasedDistanceCallback* target;
};

// src: reasoned name for the distance event data visitor
struct UpdateDistanceEvent {
    const BSScript::IObjectHandlePolicy& handlePolicy;
    const SendDistanceEvent& sendEvent;

    int BGSGameScriptDistanceEventHandler_lambda_0364a2bf_operator_call(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x14147c070
int UpdateDistanceEvent::BGSGameScriptDistanceEventHandler_lambda_0364a2bf_operator_call(const BSTSmartPointer<GameScript::Internal::DistanceEventData>& apData,
                                     bool& arbRemove) const
{
    const bool noData = !apData;
    arbRemove = noData;
    if (!noData) {
        // Q14: Keep the conditional callback conversion in the guarded update.
        arbRemove = noData ? true : apData->Update(handlePolicy, sendEvent);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_0364a2bf_operator_call

// @f4 0x14147c120  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:373
namespace ns_BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call {
// Thread-local memory context id.
extern __declspec(thread) int etMemContextS;


struct ScriptVariable;
// Returns the variable's raw type id.
uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* variable);

// A script variable: its type and its 8-byte value.
struct ScriptVariable {
    union Value {
        uint64_t raw;
        float f;
        void* p;
    };

    // Stores the float's bits when the variable holds a float.
    void SetFloat(float f)
    {
        if (BSScript_TypeInfo_GetRawType(this) == 4)
            value.raw = *reinterpret_cast<const uint32_t*>(&f);
    }

    ScriptTypeInfo type;
    Value value;
};

// Releases whatever the variable holds.
void BSScript_Variable_Cleanup(ScriptVariable* variable);

class IVirtualMachine;

// Packs an object reference into a script variable.
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler(ScriptVariable* out, ScriptObjectRef* object, IVirtualMachine* vm);

// The scrap array of call arguments.
struct ScriptArgumentArray : BSScrapArrayAllocator, BSTArrayBase {
    bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(uint32_t count);  // resize
    ScriptVariable* Items() const { return static_cast<ScriptVariable*>(data); }
};

struct EventSource {
    void* unk00;
    void* unk08;
    IVirtualMachine* vm;
};

inline void SwapRaw(uint64_t& a, uint64_t& b)
{
    uint64_t t = a;
    a = b;
    b = t;
}

inline void SwapVariable(ScriptVariable& a, ScriptVariable& b)
{
    ScriptTypeInfo t = a.type;
    a.type = b.type;
    b.type = t;
    SwapRaw(a.value.raw, b.value.raw);
}

// The memory context saved for the duration of the call.
struct SavedContext {
    int context;
};

// Fills the three event arguments: two objects and a float.
struct EventArgumentPacker {
    ScriptObjectRef** first;
    EventSource** source;
    ScriptObjectRef** second;
    const float* value;

    bool BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call(ScriptArgumentArray& args);
};

bool EventArgumentPacker::BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call(ScriptArgumentArray& arArgs)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    arArgs.BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(3);
    {
        ScriptVariable packed;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler(&packed, *first, (*source)->vm);
        SwapVariable(packed, arArgs.Items()[0]);
        BSScript_Variable_Cleanup(&packed);
    }
    {
        ScriptVariable packed;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler(&packed, *second, (*source)->vm);
        SwapVariable(packed, arArgs.Items()[1]);
        BSScript_Variable_Cleanup(&packed);
    }
    {
        float number = *value;
        ScriptVariable packed;
        packed.type = ScriptTypeInfo(4);
        packed.value.raw = 0;
        packed.SetFloat(number);
        SwapVariable(packed, arArgs.Items()[2]);
        BSScript_Variable_Cleanup(&packed);
    }
    etMemContextS = saved.context;
    return true;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call

// @f4 0x14147c3e0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:591
namespace ns_BGSGameScriptDistanceEventHandler_lambda_6706071d_operator_call {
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
void BGSGameScriptDistanceEventHandler_lambda_6706071d_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sDistance Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_6706071d_operator_call

// @f4 0x14147c450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptDistanceEventHandler_lambda_c5bcb1cb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptDistanceEventHandler_lambda_c5bcb1cb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_c5bcb1cb_operator_call

// @f4 0x14147c4d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptDistanceEventHandler_lambda_0c70862c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptDistanceEventHandler_lambda_0c70862c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_0c70862c_operator_call

// @f4 0x14147c540  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler {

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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptDistanceEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler(const void* form, IVirtualMachine* arVM)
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
            if (arVM->GetScriptObjectType(0x40, typeInfo))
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
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptDistanceEventHandler(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptDistanceEventHandler

// @f4 0x14147c790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptDistanceEventHandler_lambda_f533da2b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptDistanceEventHandler_lambda_f533da2b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_f533da2b_operator_call

// @f4 0x14147c7e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptDistanceEventHandler_lambda_f533da2b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptDistanceEventHandler_lambda_f533da2b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_f533da2b_helper_func_cdecl

// @f4 0x14147c860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptDistanceEventHandler_lambda_8bdc900f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptDistanceEventHandler_lambda_8bdc900f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_8bdc900f_operator_call

// @f4 0x14147c880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptDistanceEventHandler_lambda_8bdc900f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptDistanceEventHandler_lambda_8bdc900f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_8bdc900f_helper_func_cdecl

// @f4 0x14147c8b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptDistanceEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptDistanceEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(&shared->uiRefCount);
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptDistanceEventHandler

// @f4 0x14147cf90  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_4d5d4499 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
};
struct EventList;
struct EventIterator {
  Registration **entry;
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
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove_DistanceEventData(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct HandleVisitor {
  unsigned __int64 handle;
  VisitAction operator()(Registration *const &event, bool &remove) const {
    remove = event && (event->first == handle || event->second == handle);
    return Continue;
  }
};
void BSTArray_ConditionalRemove_lambda_4d5d4499(EventList &list, const HandleVisitor &aFunctor,
                   bool abRemoveFast) {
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
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_DistanceEventData(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_4d5d4499

// @f4 0x14147d1e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_5e08f067 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
  bool matches(ScriptObject *object, unsigned __int64 a,
               unsigned __int64 b) const {
    return receiver == object &&
           ((a == first && b == second) || (a == second && b == first));
  }
};
struct EventList;
struct EventIterator {
  Registration **entry;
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
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove_DistanceEventData(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct PairVisitor {
  ScriptObject *const &receiver;
  const unsigned __int64 &first, &second;
  VisitAction operator()(Registration *const &registration,
                         bool &remove) const {
    remove = registration->matches(receiver, first, second);
    return Continue;
  }
};
void BSTArray_ConditionalRemove_lambda_5e08f067(EventList &list, const PairVisitor &aFunctor, bool abRemoveFast) {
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
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_DistanceEventData(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5e08f067

// @f4 0x14147d440  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_a1e88d93 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
struct ScriptObject {
  unsigned BSScript_Object_DecRef();
  void BSScript_Object_dtor();
};
struct Registration {
  long references;
  ScriptObject *receiver;
  unsigned __int64 first, second;
};
struct EventList;
struct EventIterator {
  Registration **entry;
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
  Registration **data() { return static_cast<Registration **>(allocator.data); }
  void BSTArray_Remove_DistanceEventData(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.data() + index;
}

enum VisitAction { Stop, Continue };
struct ReceiverVisitor {
  ScriptObject *const &receiver;
  VisitAction operator()(Registration *const &event, bool &remove) const {
    remove = event->receiver == receiver;
    return Continue;
  }
};
void BSTArray_ConditionalRemove_lambda_a1e88d93(EventList &list, const ReceiverVisitor &aFunctor,
                   bool abRemoveFast) {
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
        Registration *event = list.data()[index];
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            ScriptObject *object = event->receiver;
            if (object && !object->BSScript_Object_DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.data(), index, source, moved, sizeof(event));
        --list.count.size;
        it = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.data());
        list.BSTArray_Remove_DistanceEventData(index, 1);
        it = EventIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_a1e88d93

// @f4 0x14147d6f0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_a3690e09 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_lambda_a3690e09[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Captured state of the script callback lambda.
struct CallbackCapture
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Allocator that takes memory from the calling thread's scrap heap.
struct ScrapAllocator
{
    ScrapAllocator() {}
    ~ScrapAllocator() {}

    void* Allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), size, 8);
    }
};

// Heap-held callable: vtable, the lambda capture and its allocator.
struct CallbackImpl
{
    CallbackImpl(const CallbackCapture& capture, const ScrapAllocator& alloc = ScrapAllocator())
        : vtable(std_Func_impl_vftable_lambda_a3690e09), callee(capture), allocator(alloc)
    {
    }

    const void* const* vtable;
    CallbackCapture callee;
    ScrapAllocator allocator;
};

// Function wrapper for a script callback taking a scrap array of variables: inline storage, then the
// pointer to the heap-held callable.
struct ScriptCallback
{
    uint64_t space[3];
    CallbackImpl* impl;

    void DoAlloc(CallbackCapture value, ScrapAllocator allocator)
    {
        void* memory = allocator.Allocate(sizeof(CallbackImpl));
        impl = memory ? ::new (memory) CallbackImpl(value) : 0;
    }

    void Reset(CallbackCapture value) { DoAlloc(value, ScrapAllocator()); }

    ScriptCallback* BSCore_CreateThreadScrapFunction_lambda_a3690e09(CallbackCapture capture);
};

// Builds the wrapper from a lambda: the callable is allocated from the thread's scrap heap.
ScriptCallback* ScriptCallback::BSCore_CreateThreadScrapFunction_lambda_a3690e09(CallbackCapture arFunctor)
{
    Reset(arFunctor);
    return this;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_a3690e09

// @f4 0x14147d790  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_47fb9cba {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_47fb9cba(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_47fb9cba

// @f4 0x14147d810  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_6706071d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_6706071d(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6706071d

// @f4 0x14147d890  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_24_BGSGameScriptDistanceEventHandler {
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
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_24_BGSGameScriptDistanceEventHandler

// @f4 0x14147d910  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_97_BGSGameScriptDistanceEventHandler {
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
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_97_BGSGameScriptDistanceEventHandler

// @f4 0x14147d990  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_403c2f17 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_403c2f17

// @f4 0x14147da10  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7bc3597f {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7bc3597f

// @f4 0x14147dd40  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_DistanceEventData: construct the array allocator and base, then return it.
void* BSTArray_ctor_DistanceEventData(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14147de90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_ctor {
struct ErrorContext;
struct CachedErrorMessage;


extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_ctor(const ErrorContext* source);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_ctor(const ErrorContext* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    context = aFunctor;
    dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable;
    BSFixedString_ctor(&cachedText);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_ctor

// @f4 0x14147ded0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_ctor

// @f4 0x14147df10  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_ctor

// @f4 0x14147df50  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_ctor

// @f4 0x14147e040  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:52
struct Resource;
void BSScript_Object_IncRef(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            BSScript_Object_IncRef(source.resource);
    }
};

struct EffectInstance
{
    uint32_t state;
    ResourceRef resource;
    void* owner;
    void* target;
    float rangeSquared;
    uint32_t flags;
};

EffectInstance* GameScript_Internal_DistanceEventData_ctor(EffectInstance* effect, const ResourceRef& resource,
                             void* owner, void* target, uint32_t flags, float range)
{
    effect->state = 0;
    effect->resource.CopyFrom(resource);
    effect->owner = owner;
    effect->flags = flags;
    effect->target = target;
    effect->rangeSquared = range * range;
    return effect;
}

// @f4 0x14147e0b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DistanceEventData {
extern "C" {
void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(void* aObject, uint32_t aFlag);
void BSTArrayBase_dtor(void* aBase);
void BSTArrayHeapAllocator_dtor(void* aSelf);
}

struct RefCountedObject {
    volatile long refCount;
};

// src: reasoned from layout and callees — BSTArray<T*>::Release, drops each element's intrusive reference.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseElements();
};

void PointerArray::ReleaseElements()
{
    RefCountedObject** items = static_cast<RefCountedObject**>(this->data);
    if (items) {
        uint32_t count = this->size;
        if (count) {
            size_t n = count;
            do {
                RefCountedObject* obj = *items;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0)
                    GameScript_Internal_DistanceEventData_scalar_deleting_dtor(obj, 1);
                ++items;
            } while (--n);
        }
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(&this->size);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_DistanceEventData

// @f4 0x14147e1a0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_dtor_DistanceEventData {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_DistanceEventData();
};

void ObjectStub::BSTThreadScrapFunction_dtor_DistanceEventData()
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
}   // namespace ns_BSTThreadScrapFunction_dtor_DistanceEventData

// @f4 0x14147e210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_dtor

// @f4 0x14147e230
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_dtor

// @f4 0x14147e250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_dtor

// @f4 0x14147e270
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_dtor

// @f4 0x14147e2a0  VC/functional:516
namespace ns_std_Func_class_dtor_DistanceEventData {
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
void std_Func_class_dtor_DistanceEventData(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_DistanceEventData

// @f4 0x14147e2f0  VC/functional:637
namespace ns_std_function_dtor_float {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_float();
};

void ObjectStub::std_function_dtor_float()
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
}   // namespace ns_std_function_dtor_float

// @f4 0x14147e340
namespace ns_GameScript_Internal_DistanceEventData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct HeldObject;
int32_t BSScript_Object_DecRef(HeldObject* object);
void BSScript_Object_dtor(HeldObject* object);

struct DistanceEventData {
    void GameScript_Internal_DistanceEventData_dtor();

    uint64_t unk00;
    HeldObject* object;
};

// Destroys and frees the held object when it is no longer in use.
void DistanceEventData::GameScript_Internal_DistanceEventData_dtor() {
    HeldObject* held = object;
    if (held && BSScript_Object_DecRef(held) == 0) {
        BSScript_Object_dtor(held);
        GetMemoryManager().Deallocate(held, false);
    }
}
}   // namespace ns_GameScript_Internal_DistanceEventData_dtor

// @f4 0x14147e3b0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler(RefPointer* target, RefPointer* aRhs)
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
                GameScript_Internal_DistanceEventData_scalar_deleting_dtor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler

// @f4 0x14147e3f0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler_2 {
extern "C" void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(void* self, uint32_t flag);

struct RefCounted {
    long refCount;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler_2(RefCounted** self, RefCounted* apRhs)
{
    RefCounted* old = *self;
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        *self = apRhs;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_Internal_DistanceEventData_scalar_deleting_dtor(old, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_DistanceEventData_BGSGameScriptDistanceEventHandler_2

// @f4 0x14147e4b0  VC/functional:516
// A stored callable keeps its three inline words first and the allocated target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a std::function-style holder.
struct CallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint64_t&, uint64_t&&, uint64_t&&, uint64_t&&, uint64_t&&) = 0;
};

class ScriptEventCallback {
    void* inlineStorage[3];
    CallbackTarget* target;

public:
    // src: reasoned name — forwards one referenced argument and four 64-bit values to the stored target.
    void Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const;
};

void ScriptEventCallback::Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(context, std::forward<uint64_t>(a), std::forward<uint64_t>(b),
                   std::forward<uint64_t>(c), std::forward<uint64_t>(d));
}

// @f4 0x14147e500
namespace ns_BSTSmartPointer_scalar_deleting_dtor_DistanceEventData {
extern "C" void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct
{
    long* refCount;
};

extern "C" BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct* BSTSmartPointer_scalar_deleting_dtor_DistanceEventData(BSTSmartPointer_scalar_deleting_dtor_ScriptTimer_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            GameScript_Internal_DistanceEventData_scalar_deleting_dtor(rc, 1);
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_DistanceEventData

// @f4 0x14147e570
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_403c2f17 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_403c2f17 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_403c2f17* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_403c2f17* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_403c2f17* CachedErrorMessageImpl_403c2f17::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_403c2f17

// @f4 0x14147e5e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_47fb9cba {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_47fb9cba {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_47fb9cba* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_47fb9cba* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_47fb9cba* CachedErrorMessageImpl_47fb9cba::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_47fb9cba

// @f4 0x14147e650
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6706071d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6706071d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6706071d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6706071d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6706071d* CachedErrorMessageImpl_6706071d::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6706071d

// @f4 0x14147e6c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7bc3597f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7bc3597f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7bc3597f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7bc3597f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7bc3597f* CachedErrorMessageImpl_7bc3597f::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7bc3597f

// @f4 0x14147e730
namespace ns_std_Func_base_scalar_deleting_dtor_DistanceEventData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_DistanceEventData[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_DistanceEventData(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_DistanceEventData;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_DistanceEventData

// @f4 0x14147e780
namespace ns_std_Func_impl_scalar_deleting_dtor_DistanceEventData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_DistanceEventData[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_DistanceEventData(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_DistanceEventData;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_DistanceEventData

// @f4 0x14147e7d0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a3690e09 {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_a3690e09(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_a3690e09(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a3690e09

// @f4 0x14147e820
namespace ns_GameScript_Internal_DistanceEventData_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct Object
{
    int32_t BSScript_Object_DecRef(); // drops a reference; returns the count left
    void    BSScript_Object_dtor(); // destructor
};

struct DistanceEventData
{
    void* GameScript_Internal_DistanceEventData_scalar_deleting_dtor(uint32_t flags);

    uint64_t          unk00;
    Object* shared; // 0x08
};

// The deleting destructor, written out by hand: releases the shared object, then frees this one when asked to.
void* DistanceEventData::GameScript_Internal_DistanceEventData_scalar_deleting_dtor(uint32_t flags)
{
    Object* object = shared;
    if (object && object->BSScript_Object_DecRef() == 0)
    {
        object->BSScript_Object_dtor();
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), object, false);
    }
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_GameScript_Internal_DistanceEventData_scalar_deleting_dtor

// @f4 0x14147e8d0
namespace ns_GameScript_DistanceEventHandler_scalar_deleting_dtor {
extern "C" {
void BSTArray_dtor_DistanceEventData(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
long _InterlockedDecrement(long*);

extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char GameScript_DistanceEventHandler_vftable;
}

struct RefCounted {
    void** vtbl;
    long refs;
};

struct DistanceEventHandler {
    void* vptr;
    char pad0[8];
    RefCounted* ref;
    char pad1[8];
    char arr[0x10];
};

namespace GameScript {

// Scalar deleting destructor of DistanceEventHandler: install the vftable, destroy the
// owned array, release the intrusive pointer, then free the object when the flag asks for it.
// src: RTTI
DistanceEventHandler* Destroy(DistanceEventHandler* self, unsigned int flags)
{
    self->vptr = (void*)&GameScript_DistanceEventHandler_vftable;
    BSTArray_dtor_DistanceEventData(&self->arr);

    RefCounted* p = self->ref;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            ((void(*)(RefCounted*, int))p->vtbl[0])(p, 1);
        }
    }

    BSTSingletonSDMBase_pinstanceS_DistanceEventHandler = 0;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

}
}   // namespace ns_GameScript_DistanceEventHandler_scalar_deleting_dtor

// @f4 0x14147e970  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DistanceEventData {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class DistanceEventData : public BSIntrusiveRefCounted {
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

typedef BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_DistanceEventDataPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_DistanceEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_DistanceEventDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_DistanceEventDataPtrArray::Add(const GameScript_Internal_DistanceEventDataPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_DistanceEventDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_DistanceEventDataPtr*>(data)[index]) GameScript_Internal_DistanceEventDataPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DistanceEventData

// @f4 0x14147e9e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DistanceEventData {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DistanceEventData

// @f4 0x14147ea30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DistanceEventData {
// Ref-counted distance event payload; the intrusive count sits at offset 0 // src: PDB 1.10.155
struct DistanceEventData
{
    long uiRefCount;                   // src: PDB 1.10.155
};

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct DistanceEventArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// GameScript::Internal::DistanceEventData::`scalar deleting destructor' // src: PDB 1.10.155
void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(DistanceEventData* apData, int abFreeMemory);

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear
// src: PDB 1.10.155
void BSTArray_Clear_DistanceEventData(DistanceEventArray* this_, bool abFreeMemory)
{
    DistanceEventData** pBuffer = static_cast<DistanceEventData**>(this_->allocator.data);
    if (pBuffer)
    {
        unsigned int iSize = this_->base.size;
        if (iSize != 0)
        {
            for (unsigned __int64 i = iSize; i != 0; --i)
            {
                DistanceEventData* pData = *pBuffer;
                if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
                    GameScript_Internal_DistanceEventData_scalar_deleting_dtor(pData, 1);
                ++pBuffer;
            }
        }
        if (abFreeMemory)
            this_->allocator.Deallocate();
        this_->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DistanceEventData

// @f4 0x14147eab0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DistanceEventData {
struct RefCounted
{
    long refCount;
};

void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(RefCounted* object, int flags);

struct RefArray
{
    RefCounted** items;
};

void BSTArray_DestructItems_DistanceEventData(RefArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    RefCounted** slot = &array->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCounted* object = *slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            GameScript_Internal_DistanceEventData_scalar_deleting_dtor(object, 1);
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_DistanceEventData

// @f4 0x14147eb00  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_GetErrorMsg {
extern uint64_t BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char atexit_BSFixedString_QEmptyString_empty_address;

void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void*);
void GameScript_Internal_DistanceEventData_ConvertToLogMessage(void*, void*, void*);
void BSFixedString_operator_assign(void*, void*);

// The message node the resolved pair points at (stand-in, Q5 flagged until include/ has it).
struct Node {
    void* head;                 // +0x00
};

// The resolved link: message node plus the follow-up element.
struct Pair {
    Node* node;       // +0x00
    void* tail;                 // +0x08
};

// CachedErrorMessageImpl's element view (RTTI, virtual slot 1); stand-in layout (Q5 flagged).
struct Impl {
    void* vtbl;                 // +0x00
    Pair* link;       // +0x08
    uint64_t message;           // +0x10

    void BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_GetErrorMsg(void* out);
};

void Impl::BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_GetErrorMsg(void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        Pair* p = link;
        Node* n = p->node;
        void* t = p->tail;
        GameScript_Internal_DistanceEventData_ConvertToLogMessage(n->head, t, &message);
    }
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_GetErrorMsg

// @f4 0x14147eb90  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptDistanceEventHandler_lambda_47fb9cba_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptDistanceEventHandler_lambda_47fb9cba_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_47fb9cba_GetErrorMsg

// @f4 0x14147ec10  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_sDistance_Events[];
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

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14147ec10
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
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_sDistance_Events, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_GetErrorMsg

// @f4 0x14147ee20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DistanceEventData {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_DistanceEventData

// @f4 0x14147ee70  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_DistanceEventData {
struct Arr {
    RefObj** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(RefObj* obj, uint32_t flag);

void BSTArray_Remove_DistanceEventData(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        RefObj** p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    RefObj* obj = *p;
                    if (obj) {
                        if (_InterlockedDecrement(&obj->refCount) == 0) {
                            GameScript_Internal_DistanceEventData_scalar_deleting_dtor(obj, 1);
                        }
                    }
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        RefObj** p = arr->data + aiIndex;
        if (aiHowMany) {
            size_t i = aiHowMany;
            do {
                RefObj* obj = *p;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        GameScript_Internal_DistanceEventData_scalar_deleting_dtor(obj, 1);
                    }
                }
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, arr->base.size - aiIndex - aiHowMany, sizeof(RefObj*));
        arr->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_DistanceEventData

// @f4 0x14147ef60  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_DistanceEventData {
namespace GameScript {
namespace Internal {
class DistanceEventData;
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
// src: PC_PDB_2019 0x14147ef60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_DistanceEventData

// @f4 0x14147efd0  bscore/BSTArray.inl:1121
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

    void BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_DistanceEventData(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_GameScript_Internal_DistanceEventData_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_GameScript_Internal_DistanceEventData_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_DistanceEventData(uiIndex, 1);
    return At(uiIndex);
}

// @f4 0x14147f040  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_DistanceEventData_BSTSmartPointerIntrusiveRefCount_uint {
struct Arr {
    RefObj** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void GameScript_Internal_DistanceEventData_scalar_deleting_dtor(RefObj* obj, uint32_t flag);

void BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_DistanceEventData(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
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
                    GameScript_Internal_DistanceEventData_scalar_deleting_dtor(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, aiIndex, arr->base.size - moveCount, moveCount, sizeof(RefObj*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_GameScript_Internal_DistanceEventData_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x14147f120  VC/functional:239
namespace ns_std_Func_impl_Copy_DistanceEventData {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_DistanceEventData;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_DistanceEventData;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_DistanceEventData

// @f4 0x14147f1a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a3690e09 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_a3690e09;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_a3690e09;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a3690e09

// @f4 0x14147f230  VC/functional:239
namespace ns_std_Func_impl_Delete_this_DistanceEventData {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80a2a17f...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda80a2a17fFuncImpl
{
    virtual Lambda80a2a17fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda80a2a17fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80a2a17fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80a2a17fFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_DistanceEventData

// @f4 0x14147f290  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a3690e09 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3690e09...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaa3690e09FuncImpl
{
    virtual Lambdaa3690e09FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3690e09FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3690e09FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa3690e09FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a3690e09

// @f4 0x14147f2f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_DistanceEventData {
struct Target;
struct Source;

struct Inner {
    void BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call(void* context, Target* target, Source* source, float weight, uint32_t flags);
};

struct Outer {
    void std_Func_impl_Do_call_DistanceEventData(void* context, Target* const& target, Source* const& source, const float& weight, const uint32_t& flags);

    uint64_t unk00;
    Inner inner;
};

// Forwards to the inner object.
void Outer::std_Func_impl_Do_call_DistanceEventData(void* _V0, Target* const& _V1, Source* const& _V2, const float& _V3, const uint32_t& _V4) {
    inner.BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call(_V0, _V1, _V2, _V3, _V4);
}
}   // namespace ns_std_Func_impl_Do_call_DistanceEventData

// @f4 0x14147f320  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a3690e09 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call(void*);

void std_Func_impl_Do_call_lambda_a3690e09(Object* apArg1)
{
    BGSGameScriptDistanceEventHandler_lambda_a3690e09_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a3690e09

// @f4 0x14147f330  VC/xrefwrap:326
void* std_Callable_base_lambda_80a2a17f_0_Get_BGSGameScriptDistanceEventHandler(void* value)
{
    return value;
}

// @f4 0x14147f340  VC/xrefwrap:321
void* std_Callable_base_lambda_80a2a17f_0_Get_BGSGameScriptDistanceEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14147f350  VC/xrefwrap:326
void* std_Callable_base_lambda_a3690e09_0_Get_BGSGameScriptDistanceEventHandler(void* value)
{
    return value;
}

// @f4 0x14147f360  VC/xrefwrap:321
void* std_Callable_base_lambda_a3690e09_0_Get_BGSGameScriptDistanceEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14147f370  VC/functional:239
namespace ns_std_Func_impl_Get_DistanceEventData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_DistanceEventData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_DistanceEventData

// @f4 0x14147f380  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a3690e09 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a3690e09(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a3690e09

// @f4 0x14147f390  VC/functional:516
class NiPointer {
public:
    bool std_Func_class_Local_DistanceEventData();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_DistanceEventData()
{
    return pointer == this;
}

// @f4 0x14147f3a0  VC/functional:239
namespace ns_std_Func_impl_Move_DistanceEventData {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_DistanceEventData;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_80a2a17f893f4b761fa7dc30420eeb9f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_80a2a17f_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_DistanceEventData;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_DistanceEventData

// @f4 0x14147f420  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a3690e09 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_a3690e09;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a3690e0998d05cccf6e570d26a24dd84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_a3690e09_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_a3690e09;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_a3690e09

// @f4 0x14147f4c0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_80a2a17f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_DistanceEventData()
{
    return lambda_80a2a17f_RTTI_Type_Descriptor;
}

// @f4 0x14147f4d0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a3690e09_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a3690e09()
{
    return lambda_a3690e09_RTTI_Type_Descriptor;
}

// @f4 0x14147f4e0  VC/functional:516
namespace ns_std_Func_class_Tidy_DistanceEventData {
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
void std_Func_class_Tidy_DistanceEventData(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_DistanceEventData

// @f4 0x14147f510  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_DistanceEventData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_DistanceEventData(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_DistanceEventData

// @f4 0x14147f560  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a3690e09 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_a3690e09(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a3690e09

// @f4 0x14147f5f0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_DistanceEventData(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x14147f640  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a3690e09 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_a3690e09(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a3690e09

// @f4 0x142adef70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler

// @f4 0x142adefa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler

// @f4 0x142adefb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler

// @f4 0x142adefc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptDistanceEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptDistanceEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptDistanceEventHandler, 0);
}

// @f4 0x142adefd0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptDistanceEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf000  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptDistanceEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptDistanceEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf030  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:21
class BSFixedString;
extern BSFixedString sOnDistanceGreaterThanEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDistanceGreaterThanEvent();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDistanceGreaterThan" event literal.
void InitializeOnDistanceGreaterThanFixedString()
{
    BSFixedString_ctor_char(&sOnDistanceGreaterThanEvent, "OnDistanceGreaterThan");
    atexit_atonexit(atexit_sOnDistanceGreaterThanEvent);
}

// @f4 0x142adf060  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:20
namespace ns_init_sOnDistanceLessThanEvent {
class BSFixedString;
extern BSFixedString sOnDistanceLessThanEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDistanceLessThanEvent();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDistanceLessThan" event literal.
void InitializeOnDistanceLessThanFixedString()
{
    BSFixedString_ctor_char(&sOnDistanceLessThanEvent, "OnDistanceLessThan");
    atexit_atonexit(atexit_sOnDistanceLessThanEvent);
}
}   // namespace ns_init_sOnDistanceLessThanEvent

// @f4 0x142adf090  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptDistanceEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf0c0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptDistanceEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf0f0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf120  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptDistanceEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbbf0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptDistanceEventHandler()
{
}

// @f4 0x142bfbc70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc90
namespace ns_atexit_sOnDistanceGreaterThanEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceGreaterThanEvent;
void BSFixedString_dtor(void *object);

void atexit_sOnDistanceGreaterThanEvent() { BSFixedString_dtor(&sOnDistanceGreaterThanEvent); }
}   // namespace ns_atexit_sOnDistanceGreaterThanEvent

// @f4 0x142bfbca0
namespace ns_atexit_sOnDistanceLessThanEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceLessThanEvent;
void BSFixedString_dtor(void *object);

void atexit_sOnDistanceLessThanEvent() { BSFixedString_dtor(&sOnDistanceLessThanEvent); }
}   // namespace ns_atexit_sOnDistanceLessThanEvent

// @f4 0x142bfbcb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbcc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbcd0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbce0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptDistanceEventHandler); }
