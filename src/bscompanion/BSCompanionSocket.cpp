// Functions of bscompanion/BSCompanionSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "types/BSSocketError.h"

// @f4 0x141b0d020  bscompanion/BSCompanionSocket.cpp:26
namespace ns_BSCompanionSocket_dtor {
// The class vtable.  src: symbol (??_7BSCompanionSocket@@6B@)
extern "C" char BSCompanionSocket_vftable[];

// Closes the socket.  src: traced callee
extern "C" void BSSocket_Disconnect(void* self);

// Destroys the array sub-object at +0x10.  src: traced callee
extern "C" void BSTEventSource_OnCompanionDisconnected_Event_dtor(void* pBase);

// The companion socket.  src: RTTI (BSCompanionSocket)
struct BSCompanionSocket {
    void* m_pVTable;               // +0x00
    uint8_t m_pad08[0x08];         // +0x08
    uint8_t m_kBase10[0x58];       // +0x10
    volatile bool m_bFlag68;       // +0x68
};

// Destroys the companion socket.  src: RTTI (BSCompanionSocket)
//
// The flag is volatile so cl materializes the bool with `movzx eax, byte ptr
// [rcx+0x68]; test al, al` after the vtable store, instead of hoisting a
// `cmp byte ptr [rcx+0x68], 0` above it.
void BSCompanionSocket_dtor(BSCompanionSocket* self)
{
    self->m_pVTable = BSCompanionSocket_vftable;

    if (self->m_bFlag68)
        BSSocket_Disconnect(self);

    BSTEventSource_OnCompanionDisconnected_Event_dtor(&self->m_kBase10);
}
}   // namespace ns_BSCompanionSocket_dtor

// @f4 0x141b0d060  bscompanion/BSCompanionSocket.cpp:36
namespace ns_BSCompanionSocket_RegisterOnDisconnect {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void RegisterOnDisconnect();
};

void BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(void*);

void BSCompanionSocket::RegisterOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(&m10);
}
}   // namespace ns_BSCompanionSocket_RegisterOnDisconnect

// @f4 0x141b0d070  bscompanion/BSCompanionSocket.cpp:43
namespace ns_BSCompanionSocket_UnregisterOnDisconnect {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void UnregisterOnDisconnect();
};

void BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink(void*);

void BSCompanionSocket::UnregisterOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink(&m10);
}
}   // namespace ns_BSCompanionSocket_UnregisterOnDisconnect

// @f4 0x141b0d080  bscompanion/BSCompanionSocket.cpp:95
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;
extern uint32_t BSSocketError_TIMEDOUT;

bool BSCompanionSocket_IsDisconnectionError(uint32_t type, bool flag)
{
    if (BSSocketError_NOTCONN == type || BSSocketError_CONNRESET == type || (BSSocketError_TIMEDOUT == type && flag))
        return true;
    return false;
}

// @f4 0x141b0d0b0  bscompanion/BSCompanionSocket.cpp:64
namespace ns_BSCompanionSocket_Send {

// The base socket.  src: PC_PDB_2019
class BSSocket
{
public:
    char pad008[8];
    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnected event.  src: reasoned
struct OnCompanionDisconnectedEvent
{
    bool m_bFlag;
};

// The disconnect event source.  src: reasoned
class EventSource
{
public:
    char pad000[0x58];
};
extern "C" void BSTEventSource_OnCompanionDisconnected_Event_Notify(EventSource* self, const OnCompanionDisconnectedEvent* ev);

// The companion socket.  src: PC_PDB_2019
class BSCompanionSocket : public BSSocket
{
public:
    EventSource onDisconnectedEventSource;   // 0x10 (size 0x58)
    volatile bool bisConnected;              // 0x68

    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnect error codes.  src: reasoned
extern "C" int BSSocketError_NOTCONN;
extern "C" int BSSocketError_CONNRESET;
extern "C" int BSSocketError_TIMEDOUT;

// src: PC_PDB_2019 0x141b0d0b0
BSSocketError BSCompanionSocket::Send(const unsigned char* apBufferC, unsigned long long auiBufferSize)
{
    BSSocketError err = BSSocket::Send(apBufferC, auiBufferSize);
    if (BSSocketError_NOTCONN == err.PlatformCode
        || BSSocketError_CONNRESET == err.PlatformCode
        || BSSocketError_TIMEDOUT == err.PlatformCode)
    {
        bisConnected = false;
        OnCompanionDisconnectedEvent ev;
        memset(&ev, 0, sizeof(ev));
        BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, &ev);
    }
    return err;
}
}   // namespace ns_BSCompanionSocket_Send

// @f4 0x141b0d110  bscompanion/BSCompanionSocket.cpp:78
namespace ns_BSCompanionSocket_Receive {
// src: modding community (BSResource::ErrorCode-style result: a 32-bit code, returned through the caller's buffer)
struct CompanionSocketResult {
    uint32_t code;

    CompanionSocketResult(const CompanionSocketResult& other) : code(other.code) {}
};

extern uint32_t BSSocketError_NONE;  // the codes that mean the companion lost its connection
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;

// src: reasoned layout: the connection-state event (one bool)
struct CompanionConnectionEvent {
    bool connected;

};

void BSTEventSource_OnCompanionDisconnected_Event_Notify(void* connection, const CompanionConnectionEvent& event);  // sends the connection-state event

// src: RTTI (.?AVBSCompanionSocket@@); fields from this function
class BSCompanionSocket {
public:
    CompanionSocketResult BSCompanionSocket_Receive(void* buffer, void* size, uint64_t* transferred);
    CompanionSocketResult BSSocket_Receive(void* buffer, void* size, uint64_t* transferred);  // the base socket's slot 1

    void* vtable;
    void* Socket;
    uint8_t connection[0x58];  // 10
    bool bisConnected;            // 68
};

// src: RTTI (slot 1 of BSCompanionSocket's vtable); the function's name is not known. Runs the base socket's
// transfer and, when nothing moved and the result is one of the disconnect codes, marks the companion disconnected.
CompanionSocketResult BSCompanionSocket::BSCompanionSocket_Receive(void* apBuffer, void* auiBufferSize, uint64_t* transferred)
{
    CompanionSocketResult result = BSSocket_Receive(apBuffer, auiBufferSize, transferred);
    if (*transferred == 0 && (BSSocketError_NONE == result.code || BSSocketError_NOTCONN == result.code || BSSocketError_CONNRESET == result.code)) {
        bisConnected = false;
        CompanionConnectionEvent event = CompanionConnectionEvent();
        BSTEventSource_OnCompanionDisconnected_Event_Notify(connection, event);
    }
    return result;
}
}   // namespace ns_BSCompanionSocket_Receive

// @f4 0x141b0d190  bscompanion/BSCompanionSocket.cpp:55
namespace ns_BSCompanionSocket_DoDisconnect {
struct OnCompanionDisconnected
{
    struct Event
    {
        uint8_t dummy;
    };
};

struct BSTEventSourceOnCompanionDisconnected
{
    void* listener0;
    void* listener8;
    void* listener10;
    void* listener18;
    void* listener20;
    void* listener28;
    void* listener30;
    void* listener38;
    void* listener40;
    void* listener48;
    void* listener50;
};

void BSTEventSource_OnCompanionDisconnected_Event_Notify(BSTEventSourceOnCompanionDisconnected*, const OnCompanionDisconnected::Event&);

struct BSSocket
{
    void* vtable;
    void* socketData;
};

struct BSCompanionSocket : BSSocket
{
    BSTEventSourceOnCompanionDisconnected onDisconnectedEventSource;
    volatile bool bisConnected;

    void DoDisconnect();
};

void BSCompanionSocket::DoDisconnect()
{
    bisConnected = false;
    BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, OnCompanionDisconnected::Event());
}
}   // namespace ns_BSCompanionSocket_DoDisconnect

// @f4 0x141b0d1c0  bscompanion/BSCompanionSocket.cpp:49
namespace ns_BSCompanionSocket_NotifyOnDisconnect {
// An empty tag object.
struct Tag {
};
struct Member {
    uint64_t value;
};
struct BSCompanionSocket {
    uint8_t pad00[0x10];
    Member onDisconnectedEventSource;   // 10
    void NotifyOnDisconnect();
};
void BSTEventSource_OnCompanionDisconnected_Event_Notify(Member* member, const Tag& tag);

void BSCompanionSocket::NotifyOnDisconnect()
{
    BSTEventSource_OnCompanionDisconnected_Event_Notify(&onDisconnectedEventSource, Tag());
}
}   // namespace ns_BSCompanionSocket_NotifyOnDisconnect

// @f4 0x141b0d210  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_OnCompanionDisconnected_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b0d260  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_OnCompanionDisconnected_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b0d2b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_OnCompanionDisconnected_Event_ArrayEqualFunctor {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event>*, BSTEventSink<OnCompanionDisconnected::Event>*>: tells whether two items are the same.
struct BSTEventSinkOnCompanionDisconnected_EventEqualFunctor {
    bool operator()(const BSTEventSinkOnCompanionDisconnected_Event* a, const BSTEventSinkOnCompanionDisconnected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& arArray, BSTEventSinkOnCompanionDisconnected_Event*& arValue, BSTEventSinkOnCompanionDisconnected_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_OnCompanionDisconnected_Event_ArrayEqualFunctor

// @f4 0x141b0d310  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_OnCompanionDisconnected_Event {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& arArray, BSTEventSinkOnCompanionDisconnected_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_OnCompanionDisconnected_Event

// @f4 0x141b0d370  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_OnCompanionDisconnected {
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
RecordArray* BSTArray_ctor_OnCompanionDisconnected(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_OnCompanionDisconnected

// @f4 0x141b0d3b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_OnCompanionDisconnected_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B0D3B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B0D3B0();
};

// Starts unlocked with empty lists.
LockedLists141B0D3B0::LockedLists141B0D3B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_OnCompanionDisconnected_Event_ctor

// @f4 0x141b0d420  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_OnCompanionDisconnected {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_OnCompanionDisconnected();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::BSTArray_dtor_OnCompanionDisconnected()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_OnCompanionDisconnected

// @f4 0x141b0d480
namespace ns_BSTEventSource_OnCompanionDisconnected_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_OnCompanionDisconnected_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_OnCompanionDisconnected_Event_dtor

// @f4 0x141b0d570
namespace ns_BSCompanionSocket_scalar_deleting_dtor {
struct BSCompanionSocket;

struct BSCompanionSocket
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t onDisconnectedEventSource_mLock_OwningThread;
    uint8_t pad14[0x54];
    volatile unsigned char m68;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSCompanionSocket_vftable[];
void BSTEventSource_OnCompanionDisconnected_Event_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSocket_Disconnect(void*);

void* BSCompanionSocket_scalar_deleting_dtor(BSCompanionSocket* apArg1, uint32_t apArg2)
{
    apArg1->m0 = BSCompanionSocket_vftable;
    if (apArg1->m68 != 0)
    {
        BSSocket_Disconnect(apArg1);
    }
    BSTEventSource_OnCompanionDisconnected_Event_dtor((uint8_t*)apArg1 + 0x10);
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
}   // namespace ns_BSCompanionSocket_scalar_deleting_dtor

// @f4 0x141b0d5f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_OnCompanionDisconnected {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkOnCompanionDisconnected_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkOnCompanionDisconnected_EventPtrArray::Add(BSTEventSinkOnCompanionDisconnected_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(data)[index]) BSTEventSinkOnCompanionDisconnected_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_OnCompanionDisconnected

// @f4 0x141b0d650  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_OnCompanionDisconnected {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOnCompanionDisconnected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_OnCompanionDisconnected

// @f4 0x141b0d690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_OnCompanionDisconnected {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_OnCompanionDisconnected

// @f4 0x141b0d6d0  bssystem/BSSocket.h:49
class BSCompanionSocket;

void BSSocket_DoClose(BSCompanionSocket*)
{
}

// @f4 0x141b0d6e0  bssystem/BSSocket.h:48
class BSSocket;

void BSSocket_DoDisconnect(BSSocket*)
{
}

// @f4 0x141b0d6f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_OnCompanionDisconnected {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
}
}   // namespace ns_BSTArray_MoveItems_OnCompanionDisconnected

// @f4 0x141b0d720  bscore/bstevent.h:207
namespace ns_BSTEventSource_OnCompanionDisconnected_Event_Notify {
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

    void BSTEventSource_OnCompanionDisconnected_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_OnCompanionDisconnected_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_OnCompanionDisconnected_Event_Notify

// @f4 0x141b0da20  bscore/bstevent.h:131
namespace ns_BSTEventSource_OnCompanionDisconnected_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    void BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_OnCompanionDisconnected_Event_RegisterSink(BSTEventSink* pSink) {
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
}   // namespace ns_BSTEventSource_OnCompanionDisconnected_Event_RegisterSink

// @f4 0x141b0dbd0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_OnCompanionDisconnected(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x141b0dc30  bscore/bstevent.h:166
namespace ns_BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_OnCompanionDisconnected(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_OnCompanionDisconnected(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_OnCompanionDisconnected_Event_UnregisterSink
