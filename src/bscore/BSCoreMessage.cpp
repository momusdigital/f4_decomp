// Functions of bscore/BSCoreMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"
#include "BSTEventSink.h"

// @f4 0x141b15ca0  bscore/BSCoreMessage.cpp:95
namespace ns_BSCoreMessage_RegisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(Object* object);
void BSTEventSource_BSCoreMessage_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_RegisterSink(Object* apSink)
{
    BSTEventSource_BSCoreMessage_Event_RegisterSink(BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(apSink), apSink);
}
}   // namespace ns_BSCoreMessage_RegisterSink

// @f4 0x141b15cd0  bscore/BSCoreMessage.cpp:96
namespace ns_BSCoreMessage_UnregisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(Object* object);
void BSTEventSource_BSCoreMessage_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_UnregisterSink(Object* apSink)
{
    BSTEventSource_BSCoreMessage_Event_UnregisterSink(BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(apSink), apSink);
}
}   // namespace ns_BSCoreMessage_UnregisterSink

// @f4 0x141b15d70  bscore/BSCoreMessage.cpp:281
// Does nothing (an empty override or callback).
void BSCoreMessage_DoWarning()
{
}

// @f4 0x141b15d80  bscore/BSCoreMessage.cpp:351
void BSCoreMessage_Warning(const char* apFormat, ...)
{
}

// @f4 0x141b15da0  bscore/BSCoreMessage.cpp:371
// BSCoreMessage_Warning_WARNING_TYPES: a variadic function that does nothing with its arguments.  src: reasoned name (placeholder kept)
void BSCoreMessage_Warning_WARNING_TYPES(void* first, void* second, ...)
{
}

// @f4 0x141b15dc0  bscore/BSCoreMessage.cpp:391
void BSCoreMessage_Assert(const char* apFormat, ...)
{
}

// @f4 0x141b15de0  bscore/BSCoreMessage.cpp:412
void BSCoreMessage_Assert_uint(int a, int b, int c, ...)
{
}

// @f4 0x141b15df0  bscore/BSCoreMessage.cpp:321
// Does nothing (an empty override or callback).
void BSCoreMessage_DoAssert()
{
}

// @f4 0x141b15e00  bscore/BSCoreMessage.cpp:433
void BSCoreMessage_Error(const char* apFormat, ...)
{
}

// @f4 0x141b15e20  bscore/BSCoreMessage.cpp:461
void BSCoreMessage_MemWarning(const char* apFormat, ...)
{
}

// @f4 0x141b15e40  bscore/BSCoreMessage.cpp:480
void BSCoreMessage_ProgramFlow(const char* apFormat, ...)
{
}

// @f4 0x141b15e60  bscore/BSCoreMessage.cpp:541
void BSCoreMessage_InitializationFlow(const char* apFormat, ...)
{
}

// @f4 0x141b15e80  bscore/BSCoreMessage.cpp:564
void BSCoreMessage_CrashTrace(const char* apFormat, ...)
{
}

// @f4 0x141b15ea0  bscore/BSCoreMessage.cpp:587
void BSCoreMessage_DebugString(const char* apFormat, ...)
{
}

// @f4 0x141b15ec0  bscore/BSCoreMessage.cpp:517
// Reasoned: a logging function compiled out (its arguments are ignored).
void BSCoreMessage_Message(void* context, const char* format, ...)
{
}

// @f4 0x141b15ee0  bscore/BSCoreMessage.cpp:612
// Does nothing (an empty override or callback).
void BSCoreMessage_Command()
{
}

// @f4 0x141b15ef0  bscore/BSCoreMessage.cpp:102
namespace ns_BSCoreMessage_SetWarningDisabled {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Stores a_value in slot a_slot of the table.
void BSCoreMessage_SetWarningDisabled(int aeType, bool abTF)
{
	BSCoreMessage_bWarningDisabledA[aeType] = abTF;
}
}   // namespace ns_BSCoreMessage_SetWarningDisabled

// @f4 0x141b15f10  bscore/BSCoreMessage.cpp:107
namespace ns_BSCoreMessage_QWarningDisabled {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Returns the byte in slot a_slot of the table.
unsigned char BSCoreMessage_QWarningDisabled(int aeType)
{
	return BSCoreMessage_bWarningDisabledA[aeType];
}
}   // namespace ns_BSCoreMessage_QWarningDisabled

// @f4 0x141b15f30  bscore/BSCoreMessage.cpp:115
extern uint8_t BSCoreMessage_bConvertMessageNewlines;

// Sets the global value.
void BSCoreMessage_SetConvertNewlineMessages(uint8_t value)
{
    BSCoreMessage_bConvertMessageNewlines = value;
}

// @f4 0x141b15f40  bscore/BSCoreMessage.cpp:633
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; stores the thread-local value. Name unknown.
void BSCoreMessage_SetWarningContext(unsigned int value)
{
    BSCoreMessage_sCurrentWarningContext = value;
}

// @f4 0x141b15f70  bscore/BSCoreMessage.cpp:641
namespace ns_BSCoreMessage_QWarningContext {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; the thread-local value. Name unknown.
unsigned int BSCoreMessage_QWarningContext()
{
    return BSCoreMessage_sCurrentWarningContext;
}
}   // namespace ns_BSCoreMessage_QWarningContext

// @f4 0x141b15fa0  bscore/BSCoreMessage.cpp:650
namespace ns_BSCoreMessage_GetWarningContextName {
extern void* BSCoreMessage_WarningContextStrings[];

void* BSCoreMessage_GetWarningContextName(int32_t aeType)
{
    return BSCoreMessage_WarningContextStrings[aeType];
}
}   // namespace ns_BSCoreMessage_GetWarningContextName

// @f4 0x141b15fc0  bscore/BSCoreMessage.cpp:249
namespace ns_BSCoreMessage_GetWarningContextFromName {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" char* BSCoreMessage_WarningContextStrings;

extern "C" uint32_t BSCoreMessage_GetWarningContextFromName(const char* apName)
{
    uint32_t index = 0;
    char** table = &BSCoreMessage_WarningContextStrings;
    do {
        if (_stricmp(*table, apName) == 0) {
            break;
        }
        ++index;
        ++table;
    } while (index < 0x22);
    return index;
}
}   // namespace ns_BSCoreMessage_GetWarningContextFromName

// @f4 0x141b16060  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSCoreMessage_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b160b0  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSCoreMessage_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b16100  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSCoreMessage_Event_ArrayEqualFunctor {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event>*, BSTEventSink<BSCoreMessage::Event>*>: tells whether two items are the same.
struct BSTEventSinkBSCoreMessage_EventEqualFunctor {
    bool operator()(const BSTEventSinkBSCoreMessage_Event* a, const BSTEventSinkBSCoreMessage_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& arArray, BSTEventSinkBSCoreMessage_Event*& arValue, BSTEventSinkBSCoreMessage_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSCoreMessage_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSCoreMessage_Event_ArrayEqualFunctor

// @f4 0x141b16160  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSCoreMessage_Event {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& arArray, BSTEventSinkBSCoreMessage_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSCoreMessage_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSCoreMessage_Event

// @f4 0x141b161c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_ctor {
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
RecordArray* BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_ctor

// @f4 0x141b161e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSCoreMessage_Event_ctor {
// src: PC_PDB_2019 0x141b161e0

// kernel32 InitializeCriticalSection, through its import slot
extern void (__stdcall* imp_InitializeCriticalSection)(void* pCriticalSection);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

// A Win32 critical section (40 bytes).
class BSCriticalSection
{
public:
    BSCriticalSection() { imp_InitializeCriticalSection(&kCriticalSection); }

    struct CriticalSection
    {
        void* pDebugInfo;
        long lLockCount;
        long lRecursionCount;
        void* hOwningThread;
        void* hLockSemaphore;
        unsigned __int64 uiSpinCount;
    } kCriticalSection;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};


namespace BSCoreMessage
{
    struct Event;
}

template <class Event>
class BSTEventSource
{
public:
    BSTEventSource();

    BSCriticalSection mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <>
BSTEventSource<BSCoreMessage::Event>::BSTEventSource() : cNotifying(0)
{
}
}   // namespace ns_BSTEventSource_BSCoreMessage_Event_ctor

// @f4 0x141b16250  bscore/BSCoreMessage.cpp:85
namespace ns_BSCoreMessage_MessageSource_ctor {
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

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// The message handlers and which kinds are on.  src: reasoned (.data)
extern void* BSCoreMessage_bWarningDisabledA[4];
extern bool BSCoreMessage_bWarningDisabledA_32[2];
extern bool BSCoreMessage_bMessageEnabledA[10];

namespace BSCoreMessage {
// Sends the engine's core messages.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MessageSource {
public:
    MessageSource();

    BSCriticalSection section;
    BSTArray handlers;
    BSTArray pending;
    BSTArray queued;
    bool sending;
};

// src: modding community (Buffout 4 PDB)
MessageSource::MessageSource() : sending(false)
{
    BSCoreMessage_bWarningDisabledA[0] = 0;
    BSCoreMessage_bWarningDisabledA[1] = 0;
    BSCoreMessage_bWarningDisabledA[2] = 0;
    BSCoreMessage_bWarningDisabledA[3] = 0;
    BSCoreMessage_bWarningDisabledA_32[0] = false;
    BSCoreMessage_bWarningDisabledA_32[1] = false;
    for (int i = 0; i < 10; ++i) {
        BSCoreMessage_bMessageEnabledA[i] = true;
    }
}
}
}   // namespace ns_BSCoreMessage_MessageSource_ctor

// @f4 0x141b162f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSCoreMessage_EventPtrArray::BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_dtor

// @f4 0x141b16330
namespace ns_BSTEventSource_BSCoreMessage_Event_dtor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedArrays
{
    uint8_t unk00[0x28];
    HeapArray first;
    HeapArray second;
    HeapArray third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void BSTEventSource_BSCoreMessage_Event_dtor(LockedArrays* object)
{
    ClearArray(&object->third);
    ClearArray(&object->second);
    ClearArray(&object->first);
    DeleteCriticalSection((CRITICAL_SECTION*)object);
}
}   // namespace ns_BSTEventSource_BSCoreMessage_Event_dtor

// @f4 0x141b16410  bscore/BSTArray.inl:584
struct BSTHeapPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// src: reasoned name from adding an uninitialized pointer slot and copying the supplied pointer.
uint32_t AppendBSTHeapPointer(BSTHeapPointerArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->elements.AddUninitialized(allocator, array->allocator.capacity, sizeof(value));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}

// @f4 0x141b16470  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSCoreMessage {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSCoreMessage_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSCoreMessage

// @f4 0x141b164b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSCoreMessage_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSCoreMessage_Event_BSTArrayHeapAllocator_Clear

// @f4 0x141b164f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSCoreMessage {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSCoreMessage_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace ns_BSTArray_MoveItems_BSCoreMessage

// @f4 0x141b16520  bscore/bstsingleton.h:412
extern "C" {
extern uint32_t BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSCoreMessage;
extern char BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance[];
extern char atexit_BSTSingletonImplicit_instance_BSCoreMessage[];
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void BSCoreMessage_MessageSource_ctor(void* arg);
void atexit_atonexit(void* arg);
}

// Initializes the global object on first use and returns it.
char* BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance()
{
    uint32_t prev = BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_initBarrier;
    if (prev != 2) {
        prev = static_cast<uint32_t>(_InterlockedCompareExchange(
            &BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_initBarrier, 1, 0));
        if (prev == 1) {
            uint32_t spins = 0;
            do {
                unsigned long ms;
                if (spins < 10000) {
                    ++spins;
                    ms = 0;
                } else {
                    ms = 1;
                }
                Sleep(ms);
                prev = BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_initBarrier;
            } while (prev == 1);
        }
    }
    uint32_t flag = BSTSingletonImplicit_local_static_guard_BSCoreMessage;
    if (!(flag & 1)) {
        BSTSingletonImplicit_local_static_guard_BSCoreMessage = flag | 1;
        BSCoreMessage_MessageSource_ctor(BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BSCoreMessage);
    }
    if (prev == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance;
}

// @f4 0x141b165d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSCoreMessage_Event_RegisterSink {
struct Listener;

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Listener** Items() { return (Listener**)data; }

    __forceinline uint32_t Find(Listener* item)
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i) {
            if (found != 0xffffffff)
                break;
            if (Items()[i] == item)
                found = i;
        }
        return found;
    }

    __forceinline void AddUnique(Listener* item)
    {
        if (Find(item) != 0xffffffff)
            return;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff) {
            Listener** slot = &Items()[index];
            if (slot)
                *slot = item;
        }
    }

    __forceinline void Remove(Listener* item)
    {
        uint32_t index = 0xffffffff;
        uint32_t total = size;
        for (uint32_t i = 0; i < total; ++i) {
            if (index != 0xffffffff)
                break;
            if (Items()[i] == item)
                index = i;
        }
        if (index == 0xffffffff)
            return;
        uint32_t count = 1;
        uint32_t remaining = total - index - 1;
        if (remaining < count)
            count = remaining;
        MoveItems(data, index, total - count, count, 8);
        --size;
    }
};

struct ListenerHub {
    CRITICAL_SECTION cs;
    ListenerArray primary;
    ListenerArray pending;
    ListenerArray registered;
    uint8_t usePending;
    char pad[7];

    void BSTEventSource_BSCoreMessage_Event_RegisterSink(Listener* listener);
};

void ListenerHub::BSTEventSource_BSCoreMessage_Event_RegisterSink(Listener* pSink)
{
    if (!pSink)
        return;
    EnterCriticalSection(&cs);
    if (usePending > 0)
        pending.AddUnique(pSink);
    else
        primary.AddUnique(pSink);
    registered.Remove(pSink);
    LeaveCriticalSection(&cs);
}
}   // namespace ns_BSTEventSource_BSCoreMessage_Event_RegisterSink

// @f4 0x141b16750  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSCoreMessage {
void BSTArray_RemoveFast_BSCoreMessage(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSCoreMessage

// @f4 0x141b167b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSCoreMessage_Event_UnregisterSink {
struct TrackedPointerArray {  // src: reasoned name from the stored pointer entries
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct TrackedPointerLists {  // src: reasoned name from the synchronized pointer arrays
    CRITICAL_SECTION lock;
    TrackedPointerArray active;
    TrackedPointerArray pending;
    TrackedPointerArray deferred;
    uint8_t deferRemoval;
};

void BSTArray_RemoveFast_BSCoreMessage(TrackedPointerArray* entries, uint32_t index, uint32_t count);

// src: reasoned name from the pointer removal and deferral operations
void RemoveTrackedPointer(TrackedPointerLists* lists, void* pSink)
{
    if (!pSink)
        return;

    EnterCriticalSection(&lists->lock);

    uint32_t index = UINT32_MAX;
    if (lists->deferRemoval > 0) {
        TrackedPointerArray& entries = lists->deferred;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == pSink)
                index = i;
        }

        if (index == UINT32_MAX) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
            const uint32_t slot = entries.array.AddUninitialized(
                allocator, entries.allocator.capacity, sizeof(pSink));
            if (slot != UINT32_MAX)
                new (&static_cast<void**>(entries.allocator.data)[slot]) void*(pSink);
        }
    } else {
        TrackedPointerArray& entries = lists->active;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == pSink)
                index = i;
        }

        if (index != UINT32_MAX)
            BSTArray_RemoveFast_BSCoreMessage(&entries, index, 1);
    }

    TrackedPointerArray& entries = lists->pending;
    index = UINT32_MAX;
    size_t position = 0;
    for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i, ++position) {
        if (static_cast<void**>(entries.allocator.data)[position] == pSink)
            index = i;
    }

    if (index != UINT32_MAX) {
        const uint32_t remaining = entries.array.size - index - 1;
        const uint32_t moveCount = remaining < 1 ? remaining : 1;
        entries.array.MoveItems(entries.allocator.data, index, entries.array.size - moveCount,
                               moveCount, sizeof(pSink));
        --entries.array.size;
    }

    LeaveCriticalSection(&lists->lock);
}
}   // namespace ns_BSTEventSource_BSCoreMessage_Event_UnregisterSink

// @f4 0x142bfd3a0
namespace ns_atexit_BSTSingletonImplicit_instance_BSCoreMessage {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance;
void BSTEventSource_BSCoreMessage_Event_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSCoreMessage() { BSTEventSource_BSCoreMessage_Event_dtor(&BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSCoreMessage
