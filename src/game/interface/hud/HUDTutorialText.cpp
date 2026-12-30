// Functions of game/interface/hud/HUDTutorialText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/BSTOptional.h"
#include "MemoryManager.h"

// @f4 0x140ae0090  game/interface/hud/HUDTutorialText.cpp:24
struct Object;

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
};

extern void* HUDTutorialText_vftable_BSGFxDisplayObject[];
extern void* HUDTutorialText_vftable_BSTEventSink[];
unsigned __int64 nsHUDModes_QTutorialTextModesA();
void HUDComponentBase_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTValueEventSink_HUDTutorialTextEvent_ctor(void*);

Object* HUDTutorialText_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 tutorialTextModesA = nsHUDModes_QTutorialTextModesA();
	unsigned __int64 v0 = tutorialTextModesA;
	HUDComponentBase_ctor(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = HUDTutorialText_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = HUDTutorialText_vftable_BSTEventSink;
	BSTValueEventSink_HUDTutorialTextEvent_ctor(&apThis->kf8);
	return apThis;
}

// @f4 0x140ae0240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDTutorialText_lambda_4951d418_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDTutorialText_lambda_4951d418_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDTutorialText_lambda_4951d418_operator_call

// @f4 0x140ae02c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDTutorialText_lambda_da44cb76_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // pinstanceS

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(__int64, __int64, int);  // Streamer<...>::RescheduleEntry

// lambda operator(): reschedule the entry held by the handle, then report handled=false.  // src: PDB 1.10.155
char HUDTutorialText_lambda_da44cb76_operator_call(const unsigned int* aHandle, __int64* entrySlot)
{
    __int64 entry = *entrySlot;
    if (entry)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((__int64)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, *aHandle);
    return 0;
}
}   // namespace ns_HUDTutorialText_lambda_da44cb76_operator_call

// @f4 0x140ae0350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTutorialText_lambda_69ae872f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDTutorialText_lambda_69ae872f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDTutorialText_lambda_69ae872f_operator_call

// @f4 0x140ae03a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTutorialText_lambda_69ae872f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDTutorialText_lambda_69ae872f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDTutorialText_lambda_69ae872f_helper_func_cdecl

// @f4 0x140ae0420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTutorialText_lambda_925c1a3c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDTutorialText_lambda_925c1a3c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDTutorialText_lambda_925c1a3c_operator_call

// @f4 0x140ae0440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTutorialText_lambda_925c1a3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDTutorialText_lambda_925c1a3c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDTutorialText_lambda_925c1a3c_helper_func_cdecl

// @f4 0x140ae0470  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDTutorialTextEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDTutorialTextEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDTutorialTextEvent

// @f4 0x140ae0560  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDTutorialTextEvent_ctor {
// vtable of BSTValueEventSink<HUDTutorialTextEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDTutorialTextEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDTutorialTextEvent_vftable) {}
};

// BSTValueEventSink<HUDTutorialTextEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDTutorialTextEvent {
public: // members
    BSTValueEventSink_HUDTutorialTextEvent();

    SinkVtableSlot vtable;
    uint8_t value[8];
    SinkFlag hasValue;
    uint8_t pad11[7];
    SinkFlag pending;
    uint8_t pad19[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDTutorialTextEvent_RegisterSink(void* source, BSTValueEventSink_HUDTutorialTextEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(void* source, BSTValueEventSink_HUDTutorialTextEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDTutorialTextEvent> (registers with the value event source)
BSTValueEventSink_HUDTutorialTextEvent::BSTValueEventSink_HUDTutorialTextEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDTutorialTextEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDTutorialTextEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent = source;
    }
    BSTEventSource_HUDTutorialTextEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDTutorialTextEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDTutorialTextEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDTutorialTextEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDTutorialTextEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDTutorialTextEvent_ctor

// @f4 0x140ae0620
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDTutorialTextEvent {
// src: reasoned name. An optional 0x8-byte value (flag at +0x8) followed by a byte at +0x10.
struct OptionalWithByte_8_10 {
    char value[0x8];      // 00
    bool present;           // 8
    char unk9[0x7];  // 9
    uint8_t trailing;       // 10
};

void BSFixedString_ctor_2(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_8_10* BSTValueEventSink_BSTEventValueData_ctor_HUDTutorialTextEvent(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedString_ctor_2(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDTutorialTextEvent

// @f4 0x140ae06a0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDTutorialTextEvent_dtor {
// src: RTTI (.?AVHUDTutorialTextEvent@@), seen only as the 0x8 bytes the sink keeps a copy of.
class HUDTutorialTextEvent;
void BSFixedString_dtor(HUDTutorialTextEvent* value) throw();  // destroys the value's name

class HUDTutorialTextEvent {
public:
    ~HUDTutorialTextEvent() { BSFixedString_dtor(this); }

    void* name;  // 00
};

// src: RTTI (.?AV?$BSTEventSink@VHUDTutorialTextEvent@@@@)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source) = 0;
};

class ValueEventSourceOfHUDTutorialTextEvent;
extern ValueEventSourceOfHUDTutorialTextEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;  // the global source of the value, when it exists

void BSTEventSource_HUDTutorialTextEvent_UnregisterSink(void* sinks, void* sink) throw();  // removes the sink

// src: reasoned name. A value that may be absent.
template <class T>
struct OptionalValue {
    ~OptionalValue()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: RTTI (.?AV?$BSTValueEventSink@VHUDTutorialTextEvent@@@@)
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    virtual ~BSTValueEventSink()
    {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent) {
            BSTEventSource_HUDTutorialTextEvent_UnregisterSink(reinterpret_cast<char*>(BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent) + 0x10, this);
        }
    }
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    OptionalValue<Event> value;  // 08
};

// src: RTTI (BSTValueEventSink<HUDTutorialTextEvent>'s destructor, written out as a free function). Leaves the
// global source, destroys the kept value when present, then restores the BSTEventSink vtable.
void BSTValueEventSink_HUDTutorialTextEvent_dtor(BSTValueEventSink<HUDTutorialTextEvent>* sink)
{
    sink->BSTValueEventSink<HUDTutorialTextEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_HUDTutorialTextEvent_dtor

// @f4 0x140ae0700
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDTutorialTextEvent {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor_HUDTutorialTextEvent(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDTutorialTextEvent

// @f4 0x140ae0720
namespace ns_HUDTutorialText_dtor {
// Destructor of a record holding a value event sink for HUDTutorialTextEvent (+0xf8) after another part (+0, destroyed by
// HUDComponentBase_dtor). The sink unregisters from the global HUDTutorialTextEvent source (BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent, sink list at +0x10,
// BSTEventSource_HUDTutorialTextEvent_UnregisterSink) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<HUDTutorialTextEvent>, BSTValueEventSink<HUDTutorialTextEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDTutorialTextEvent)
class HUDTutorialTextEvent
{
public:
    BSFixedString text;
};

struct EventSource
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;   // the HUDTutorialTextEvent source
void BSTEventSource_HUDTutorialTextEvent_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};


// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDTutorialTextEvent;
        if (source)
            BSTEventSource_HUDTutorialTextEvent_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart
{
    ~FirstPart() throw() { HUDComponentBase_dtor(); }
    void HUDComponentBase_dtor() throw();

    char unk00[0xf8];
};

struct LocalRecord
{
    ~LocalRecord();

    FirstPart first;                        // 00
    BSTValueEventSink<HUDTutorialTextEvent> tutorialSink;   // f8
};

LocalRecord::~LocalRecord()
{
}
}   // namespace ns_HUDTutorialText_dtor

// @f4 0x140ae07d0
namespace ns_BSTEventSink_HUDTutorialTextEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDTutorialTextEvent;

// src: RTTI (BSTEventSink<HUDTutorialTextEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDTutorialTextEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDTutorialTextEvent>::BSTEventSink_HUDTutorialTextEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDTutorialTextEvent_scalar_deleting_dtor

// @f4 0x140ae08c0
namespace ns_HUDTutorialText_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDTutorialText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDTutorialText_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDTutorialText_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDTutorialText_scalar_deleting_dtor

// @f4 0x140ae09e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDTutorialTextEvent_Notify

// @f4 0x140ae0ce0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDTutorialTextEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional BSFixedString value: the string and whether there is one.
struct OptionalOneString {
    void* string;   // 00 (a BSFixedString)
    bool present;   // 08
    char pad09[7];  // 09
};

// src: reasoned name. A value-event sink holding one optional string, seen as its fields.
struct OneStringSinkFields {
    void* vtable;             // 00
    OptionalOneString value;  // 08
    bool changed;             // 18
    char pad19[7];            // 19
    BSSpinLock lock;          // 20
};

void BSFixedString_operator_assign(void* string, const void* other) throw();  // the string's assignment
void BSFixedString_ctor_2(void* string, const void* other) throw();  // the string's copy constructor
void BSFixedString_dtor(void* string) throw();                     // the string's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_HUDTutorialTextEvent_OnEventReceived(OneStringSinkFields* sink, const OptionalOneString* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalOneString* held = &sink->value;
    if (arRHS != held) {
        if (arRHS->present) {
            if (held->present) {
                BSFixedString_operator_assign(held, arRHS);
            } else {
                BSFixedString_ctor_2(held, arRHS);
                held->present = true;
            }
        } else if (held->present) {
            BSFixedString_dtor(held);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDTutorialTextEvent_OnEventReceived

// @f4 0x140ae0d80  bscore/BSTValueEvent.h:210
void BSTValueEventSink_HUDTutorialTextEvent_OnEventReceived();

int BSTValueEventSink_HUDTutorialTextEvent_ProcessEvent()
{
    BSTValueEventSink_HUDTutorialTextEvent_OnEventReceived();
    return 0;
}

// @f4 0x140ae0dc0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDTutorialTextEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_HUDTutorialTextEvent_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_HUDTutorialTextEvent_RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDTutorialTextEvent_RegisterSink

// @f4 0x140ae0f70  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDTutorialTextEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDTutorialTextEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_HUDTutorialTextEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_HUDTutorialTextEvent_UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_HUDTutorialTextEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDTutorialTextEvent_UnregisterSink

// @f4 0x142a81d40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDTutorialText {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDTutorialText();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDTutorialText() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDTutorialText);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDTutorialText

// @f4 0x142a81d70  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDTutorialText()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a81d80  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a81dd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText

// @f4 0x142a81de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText

// @f4 0x142a81df0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDTutorialText[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDTutorialText()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDTutorialText, 0);
}

// @f4 0x142bcb440
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bcb4a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDTutorialText()
{
}

// @f4 0x142bcb4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDTutorialText
