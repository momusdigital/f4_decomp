// src/f4staging/f4blk_141ca0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141ca0080
namespace f4m_141ca0080 {
// FUN_141ca0080: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141ca0080 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141ca0080 {
    void FUN_141ca0080();

    uint64_t       table[0x4000];  // 0
    Bucket_141ca0080 buckets[4];    // 20000
};

void Object_141ca0080::FUN_141ca0080()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141ca0080

// @f4 0x141ca00c0
namespace f4m_141ca00c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_141ca00c0(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_141ca00c0

// @f4 0x141ca01a0
namespace f4m_141ca01a0 {
// A block of queued pointers; the link to the next block follows the items.
struct QueueBlock
{
    void* items[128];  // 000
    QueueBlock* next;  // 400
};

// Block-linked FIFO of pointers: items are read from the head block and
// written to the tail block.
struct BlockQueue
{
    void* allocator;          // 00
    QueueBlock* head;         // 08
    QueueBlock** tailLink;    // 10
    QueueBlock* tail;         // 18
    QueueBlock* freeBlocks;   // 20
    void** writePos;          // 28
    void** readPos;           // 30
    int32_t count;            // 38

    void FUN_141b138c0(QueueBlock* block);
    void FUN_141ca01a0(bool releaseBlock);
};

// Drops the front item; once the head block is used up it is released to the
// allocator or kept on the free list.
void BlockQueue::FUN_141ca01a0(bool releaseBlock)
{
    ++readPos;
    if (readPos >= head->items + 128) {
        QueueBlock* next = head->next;
        if (head == tail) {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (releaseBlock) {
            FUN_141b138c0(head);
        } else {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141ca01a0

// @f4 0x141ca0240
namespace f4m_141ca0240 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_141ca0240(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_141ca0240

// @f4 0x141ca02c0
namespace f4m_141ca02c0 {
// The owner whose +0x100 list is forwarded.  src: reasoned name
struct Owner {
    char pad00[0x100];
};

extern "C" void FUN_141ca02f0(void* self, uint32_t zero, void* a, void* b, uint8_t c, uint64_t d);

// Forwards the call to the +0x100 sub-object with a zero second argument.
// src: reasoned name
void FUN_141ca02c0(Owner* self, void* a, void* b, uint8_t c, uint64_t d)
{
    FUN_141ca02f0((char*)self + 0x100, 0, a, b, c, d);
}
}   // namespace f4m_141ca02c0

// @f4 0x141ca02f0
namespace f4m_141ca02f0 {
struct FUN_141ca02f0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_141c9da50(void* table, void* key, void* create);
void* FUN_141c9f820(void* table, void* key);
void* FUN_141c9dde0(void* table, void* key, void* args);
void  DAT_141ca0a70();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_141c9f140(void** slot, void* value);
int   FUN_141ca0430(FUN_141ca02f0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_141ca02f0(FUN_141ca02f0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_141c9da50(&owner->table, key, (void*)&DAT_141ca0a70);
    }
    else
    {
        entry = FUN_141c9f820(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_141c9dde0(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_141c9f140(slot, 0);
    return FUN_141ca0430(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_141ca02f0

// @f4 0x141ca0400
namespace f4m_141ca0400 {
void FUN_141ca02f0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_141ca0400(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_141ca02f0(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141ca0400

// @f4 0x141ca0430
namespace f4m_141ca0430 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int FUN_141b6da10(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int FUN_141c9f140(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_141c9c950(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_141ca0430(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_141c9f140(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_141c9c950(&found, name, extra, &second->field_20);
        FUN_141b6dca0(second);
        FUN_141b41e60(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_141ca0430

// @f4 0x141ca05f0
namespace f4m_141ca05f0 {
void FUN_141c9fe60(void*, bool);

void FUN_141ca05f0(void* apArg1)
{
    FUN_141c9fe60((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_141ca05f0

// @f4 0x141ca0600
namespace f4m_141ca0600 {
void FUN_141c9e3a0(void* apThis, void* apOut);

void FUN_141ca0600(char* apThis)
{
	char acBuffer[8];
	FUN_141c9e3a0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141ca0600

// @f4 0x141ca0620
namespace f4m_141ca0620 {
struct UnkTarget_141ca0620
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_141ca0620
{
    UnkTarget_141ca0620* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_141ca0620
{
    unsigned int capacity;  // 0x00
    UnkSlot_141ca0620* heapSlots;     // 0x08

    UnkSlot_141ca0620* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_141ca0620*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_141ca0620
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_141ca0620 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_141ca0620(UnkSlotList_141ca0620* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_141ca0620* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_141ca0620

// @f4 0x141ca06c0
namespace f4m_141ca06c0 {
extern "C" void FUN_141ca0c60(char*, int, unsigned char);
void FUN_141ca06c0(char* self, int a) { FUN_141ca0c60(self + 0x100, a, 1); }
}   // namespace f4m_141ca06c0

// @f4 0x141ca06d0
namespace f4m_141ca06d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141ca1960(void*);

void FUN_141ca06d0(Object* apArg1)
{
    FUN_141ca1960(&apArg1->m200);
}
}   // namespace f4m_141ca06d0

// @f4 0x141ca06e0
namespace f4m_141ca06e0 {
void FUN_141c9e280(void* apThis, int* apValue);

void FUN_141ca06e0(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_141c9e280(apThis, &iValue);
}
}   // namespace f4m_141ca06e0

// @f4 0x141ca0700
namespace f4m_141ca0700 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458cf070;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_141ca0700(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458cf070, field, object->unknown00f);
}
}   // namespace f4m_141ca0700

// @f4 0x141ca0810
namespace f4m_141ca0810 {
void FUN_141c9e190(void* object, char** base);

struct Object_141ca0810 {
    char unk00[0x100];
    char data[0x100600];  // 100
    char tail[8];         // 100700
};

// src: reasoned; runs FUN_141c9e190 on the +0x100700 part with the address of the +0x100 base. Name unknown.
void FUN_141ca0810(Object_141ca0810* object)
{
    char* base = object->data;
    FUN_141c9e190(base + 0x100600, &base);
}
}   // namespace f4m_141ca0810

// @f4 0x141ca0840
namespace f4m_141ca0840 {
void FUN_141c9e3a0(void* apThis, void* apOut);

void FUN_141ca0840(char* apThis)
{
	char acBuffer[8];
	FUN_141c9e3a0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141ca0840

// @f4 0x141ca0860
namespace f4m_141ca0860 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_141ca11e0(unsigned __int64, unsigned __int64);
void FUN_141c9f140(Arg1*, unsigned int);

void FUN_141ca0860(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	FUN_141ca11e0(auiArg0 + 0x180, v0);
	FUN_141c9f140(apArg1, 0);
}
}   // namespace f4m_141ca0860

// @f4 0x141ca0890
namespace f4m_141ca0890 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca0890
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ca0890

// @f4 0x141ca08e0
namespace f4m_141ca08e0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_141c9da50(char* table, void* key, void (*callback)());
extern void DAT_141ca0a70();
extern void* FUN_141c9f820(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_141c9dde0(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_141ca08e0(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_141c9da50(&owner->table, key, DAT_141ca0a70);
    } else {
        entry = FUN_141c9f820(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_141c9dde0(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_141ca08e0

// @f4 0x141ca09a0
namespace f4m_141ca09a0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* FUN_141c9e710(void*);

void FUN_141ca09a0()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = FUN_141c9e710(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09a0

// @f4 0x141ca09d0
namespace f4m_141ca09d0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* FUN_141c9e710(void*);

void FUN_141ca09d0()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = FUN_141c9e710(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09d0

// @f4 0x141ca0a00
namespace f4m_141ca0a00 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDM::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a00

// @f4 0x141ca0a30
namespace f4m_141ca0a30 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a30

// @f4 0x141ca0a70
namespace f4m_141ca0a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141ca0a70()
{
}
}   // namespace f4m_141ca0a70

// @f4 0x141ca0a80
namespace f4m_141ca0a80 {
// Does nothing (an empty override or callback).
void FUN_141ca0a80()
{
}
}   // namespace f4m_141ca0a80

// @f4 0x141ca0a90
namespace f4m_141ca0a90 {
void* FUN_141ca0a90(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141ca0a90

// @f4 0x141ca0aa0
namespace f4m_141ca0aa0 {
void* FUN_141ca0aa0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141ca0aa0

// @f4 0x141ca0f30
namespace f4m_141ca0f30 {
struct TrackedTreeObj_141ca0f30 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_141ca0f30 {
    uint64_t fields0[2];
    TaggedRBNode_141ca0f30* left;
    TaggedRBNode_141ca0f30* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_141ca0f30* obj;

    TaggedRBNode_141ca0f30* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141ca0f30*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_141ca0f30 {
    uint8_t headerData[0x100490];
    TaggedRBNode_141ca0f30* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_14010c950(TaggedRBNode_141ca0f30* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_141ca0f30* PruneExpiredTreeNodes_141ca0f30(RBTreeOwner_141ca0f30* owner, TaggedRBNode_141ca0f30** freeList) {
    TaggedRBNode_141ca0f30* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_141ca0f30* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_141ca0f30* child = cur;
        TaggedRBNode_141ca0f30* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_141ca0f30* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_14010c950(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_141ca0f30
