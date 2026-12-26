// src/f4staging/f4blk_140ed0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ed8210
namespace f4m_140ed8210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140ed8210(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ed8210

// @f4 0x140ed8250
namespace f4m_140ed8250 {
void FUN_140ed7de0(void*);

void* FUN_140ed8250(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140ed7de0(ptr);
    return apArg1;
}
}   // namespace f4m_140ed8250

// @f4 0x140ed8270
namespace f4m_140ed8270 {
void FUN_141b10d00(void*);

void* FUN_140ed8270(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140ed8270

// @f4 0x140ed8380
namespace f4m_140ed8380 {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct EventSource_140ed8400;

extern "C" {
extern EventSource_140ed8400* DAT_145a64318;
extern char* DAT_1458cec18;
extern char DAT_145a645c0[];
extern void* DAT_142d438d0[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern EventSource_140ed8400* FUN_140a57220(void* self, void* arg);
extern void FUN_140ef1d10(void* source, void* sink);
extern void FUN_140ee1170(void* self);

enum COMMAND_TYPE_140ed8400 {
    COMMAND_TYPE_NONE_140ed8400 = 0
};

template <class T>
struct BSTOptional_140ed8400 {
    T value;
    bool hasValue;
};

struct BSTValueEventSource_140ed8400 {
    void** vtable;
    BSTOptional_140ed8400<COMMAND_TYPE_140ed8400> Option;
    BSSpinLock DataLock;
};

BSTValueEventSource_140ed8400* FUN_140ed8380(BSTValueEventSource_140ed8400* self, const COMMAND_TYPE_140ed8400& arValue) {
    self->vtable = DAT_142d438d0;
    BSTOptional_140ed8400<COMMAND_TYPE_140ed8400>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    EventSource_140ed8400* source = DAT_145a64318;
    if (!source) {
        source = FUN_140a57220(DAT_145a645c0, DAT_1458cec18 + 0x10);
        DAT_145a64318 = source;
    }
    FUN_140ef1d10((char*)source + 0x10, self);
    FUN_140ee1170(self);
    return self;
}
}   // namespace f4m_140ed8380

// @f4 0x140ed8400
namespace f4m_140ed8400 {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct EventSource_140ed8400;

extern "C" {
extern EventSource_140ed8400* DAT_145a66348;
extern char* DAT_1458cec18;
extern char DAT_145a66420[];
extern void* DAT_142d438a0[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern EventSource_140ed8400* FUN_140ac3220(void* self, void* arg);
extern void FUN_140ef1ec0(void* source, void* sink);
extern void FUN_140de9150(void* self);

enum COMMAND_TYPE_140ed8400 {
    COMMAND_TYPE_NONE_140ed8400 = 0
};

template <class T>
struct BSTOptional_140ed8400 {
    T value;
    bool hasValue;
};

struct BSTValueEventSource_140ed8400 {
    void** vtable;
    BSTOptional_140ed8400<COMMAND_TYPE_140ed8400> Option;
    BSSpinLock DataLock;
};

BSTValueEventSource_140ed8400* FUN_140ed8400(BSTValueEventSource_140ed8400* self, const COMMAND_TYPE_140ed8400& arValue) {
    self->vtable = DAT_142d438a0;
    BSTOptional_140ed8400<COMMAND_TYPE_140ed8400>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    EventSource_140ed8400* source = DAT_145a66348;
    if (!source) {
        source = FUN_140ac3220(DAT_145a66420, DAT_1458cec18 + 0x10);
        DAT_145a66348 = source;
    }
    FUN_140ef1ec0((char*)source + 0x10, self);
    FUN_140de9150(self);
    return self;
}
}   // namespace f4m_140ed8400

// @f4 0x140ed84f0
namespace f4m_140ed84f0 {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@IE@@6B@)
template <>
NiTMap<unsigned int, unsigned char>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char> >, unsigned int, unsigned char>(hashSize)
{
}
}   // namespace f4m_140ed84f0

// @f4 0x140ed8550
namespace f4m_140ed8550 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142d43808;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_140ed8550(unsigned int buckets_);
};

MapStub *MapStub::FUN_140ed8550(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142d43808;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140ed8550

// @f4 0x140ed8660
namespace f4m_140ed8660 {
void FUN_14072a720(void* self) throw();

struct Holder_140ed8660
{
    void* object;       // 0x00
    uint32_t valid;     // 0x08
    uint32_t pad0c;
    char member[0x20];  // 0x10
};

Holder_140ed8660* FUN_140ed8660(Holder_140ed8660* self, void* object)
{
    self->object = object;
    FUN_14072a720(&self->member);
    self->valid = self->object != 0;
    return self;
}
}   // namespace f4m_140ed8660

// @f4 0x140ed8d00
namespace f4m_140ed8d00 {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct RefCountedData_140ed8d00 {
    volatile long refCount;
};

void FUN_1401e7e60(RefCountedData_140ed8d00* data);

struct RefHolder_140ed8d00 {
    uint64_t unk00;
    RefCountedData_140ed8d00* data;
};

void FUN_140ed8d00(RefHolder_140ed8d00* holder)
{
    RefCountedData_140ed8d00* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        FUN_1401e7e60(data);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_140ed8d00

// @f4 0x140ed8d60
namespace f4m_140ed8d60 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ed8d60();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ed8d60()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ed8d60

// @f4 0x140ed8d90
namespace f4m_140ed8d90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ed8d90();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ed8d90()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ed8d90

// @f4 0x140ed8dc0
namespace f4m_140ed8dc0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ed8dc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ed8dc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ed8dc0

// @f4 0x140ed8e10
namespace f4m_140ed8e10 {
extern "C" {
    void FUN_140f63ee0(void* param);
    void FUN_141b41e60(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void FUN_140ed8e10(void* param) {
    FUN_140f63ee0((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    FUN_141b41e60((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8e10

// @f4 0x140ed8e80
namespace f4m_140ed8e80 {
extern "C" {
    void FUN_140f63de0(void* param);
    void FUN_141b41e60(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void FUN_140ed8e80(void* param) {
    FUN_140f63de0((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    FUN_141b41e60((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8e80

// @f4 0x140ed8ef0
namespace f4m_140ed8ef0 {
extern "C" {
    void FUN_140f63810(void* param);
    void FUN_141b41e60(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void FUN_140ed8ef0(void* param) {
    FUN_140f63810((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    FUN_141b41e60((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8ef0

// @f4 0x140ed8f20
namespace f4m_140ed8f20 {
extern const unsigned char DAT_142d2d850[];

extern "C" void FUN_140f639a0(void* pChannel);
extern "C" void FUN_141b41e60(void* pString);

struct PlayerPitchDeltaChannel {
	char data[8];
};

struct AnimGraphDataChannel {
	void* vftable;
	char reserved08[8];
	BSFixedString channelName;
	char reserved18[8];
	PlayerPitchDeltaChannel pitchDelta;
};

// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::~BSTAnimationGraphDataChannel
// src: PDB 1.10.155
void FUN_140ed8f20(AnimGraphDataChannel* thisChannel)
{
	FUN_140f639a0(&thisChannel->pitchDelta);
	thisChannel->vftable = (void*)DAT_142d2d850;
	FUN_141b41e60(&thisChannel->channelName);
}
}   // namespace f4m_140ed8f20

// @f4 0x140ed8f50
namespace f4m_140ed8f50 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ed8f50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorCellEventPtrArray::FUN_140ed8f50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ed8f50

// @f4 0x140ed8f90
namespace f4m_140ed8f90 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ed8f90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorDeathEventPtrArray::FUN_140ed8f90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ed8f90

// @f4 0x140ed8fd0
namespace f4m_140ed8fd0 {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ed8fd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBobbleheadCollected_EventPtrArray::FUN_140ed8fd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ed8fd0
