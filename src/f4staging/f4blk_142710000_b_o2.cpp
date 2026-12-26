// src/f4staging/f4blk_142710000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14271b030
namespace f4m_14271b030 {
extern "C" {
    void FUN_141b41e60(void* param);
    void FUN_1426f0960(void* param);
}

void FUN_14271b030(void* param) {
    FUN_141b41e60((uint8_t*)param + 0x18);
    FUN_1426f0960(param);
}
}   // namespace f4m_14271b030

// @f4 0x14271b060
namespace f4m_14271b060 {
extern "C" void FUN_1426f0fb0(void* self, void* other);
extern "C" void FUN_141b41ed0(void* self, void* other);

extern "C" void* FUN_14271b060(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    FUN_1426f0fb0(self, other);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    FUN_141b41ed0(dst + 0x18, src + 0x18);
    *reinterpret_cast<uint32_t*>(dst + 0x20) = *reinterpret_cast<uint32_t*>(src + 0x20);
    dst[0x24] = src[0x24];
    return self;
}
}   // namespace f4m_14271b060

// @f4 0x14271b0f0
namespace f4m_14271b0f0 {
void FUN_1426fc680(void*);

int FUN_14271b0f0(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_1426fc680(v1);
    return 1;
}
}   // namespace f4m_14271b0f0

// @f4 0x14271b110
namespace f4m_14271b110 {
// Reference: saved FNV nimaterialcolorcontroller.cpp scalar-deleting retained-member teardown; target member sequence independently resolved.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct BSFixedString {void* data;~BSFixedString();};
struct Member20 {void* field0;void* field8;void* field10;void* field18;void FUN_14271afb0();};
struct Member40 {void* field0;void FUN_141b4a410();};
struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_14307bf38[];
namespace BSScript {
// src: original RTTI StructTypeInfo under BSScript. ABI storage prefix; member40 extent not asserted.
struct StructTypeInfo {const void* vtable;void* field8;BSFixedString name;Child* child;Member20 member20;Member40 member40;void FUN_1426fcdc0();StructTypeInfo* FUN_14271b110(unsigned);};
StructTypeInfo* StructTypeInfo::FUN_14271b110(unsigned flags){vtable=DAT_14307bf38;member40.FUN_141b4a410();member20.FUN_14271afb0();Release(child);name.~BSFixedString();FUN_1426fcdc0();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}
}   // namespace f4m_14271b110

// @f4 0x14271b1b0
namespace f4m_14271b1b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_1426f0960(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14271b1b0(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 24);
    FUN_1426f0960(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14271b1b0

// @f4 0x14271b220
namespace f4m_14271b220 {
struct Variable {
    void* unk0;
    void* unk8;
};

struct StructVar {
    Variable value;
    void* unk10;
    BSFixedString name;
    int unk20;
    uint8_t unk24;
};

class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142c496c8[];
void FUN_1426f0fb0(Variable*, const Variable*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
int32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* vftable;
    void* allocator;
};

uint32_t FUN_14271b220(Array* a, StructVar* value)
{
    Functor functor;
    functor.allocator = a;
    functor.vftable = DAT_142c4a948;
    auto t1 = a->capacity;
    uint32_t index = FUN_141b10d80(&a->size, &functor, t1, 0x28);
    Functor* dead = (Functor*)&functor;
    dead->vftable = DAT_142c496c8;
    StructVar* __restrict item = (StructVar*)((uint8_t*)a->data + (uint64_t)index * 40);
    if (item)
    {
        Variable* var = &item->value;
        *(void**)var = 0;
        *(void**)((uint8_t*)var + 8) = 0;
        *(uint32_t*)var = 0;
        FUN_1426f0fb0(var, &value->value);
        item->unk10 = value->unk10;
        FUN_141b41d70(&item->name, &value->name);
        item->unk20 = value->unk20;
        item->unk24 = value->unk24;
    }
    return index;
}
}   // namespace f4m_14271b220

// @f4 0x14271b2d0
namespace f4m_14271b2d0 {
struct BSScript_StructTypeInfo_StructVar;  // BSScript::StructTypeInfo::StructVar

// BSTArray<BSScript::StructTypeInfo::StructVar, BSTArrayHeapAllocator>
struct BSScript_StructTypeInfo_StructVarArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_StructTypeInfo_StructVarArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSScript::StructTypeInfo::StructVar) */);
}
}   // namespace f4m_14271b2d0

// @f4 0x14271b310
namespace f4m_14271b310 {
struct ScriptValue
{
    uint64_t type;
    uintptr_t payload;
};
struct StringHandle
{
    const char* text;
};
struct ScriptEntry
{
    ScriptValue value;
    uint64_t nameHash;
    StringHandle name;
    uint64_t attributes;
};

void FUN_141b41e60(StringHandle* name);
void FUN_1426f0960(ScriptValue* value);


struct ScriptEntryArray;
void FUN_141b111f0(ScriptEntryArray* array);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    size_t capacity;
    uint32_t count;

    void FUN_14271b310(bool releaseStorage);
};

void ScriptEntryArray::FUN_14271b310(bool releaseStorage)
{
    ScriptEntry* entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141b41e60(&entry->name);
                FUN_1426f0960(&entry->value);
                ++entry;
            }
            while (--remaining);
        }
        if (releaseStorage)
            FUN_141b111f0(this);
        count = 0;
    }
}
}   // namespace f4m_14271b310

// @f4 0x14271b3a0
namespace f4m_14271b3a0 {
extern "C" void FUN_142709680(void* self, void* ptr);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_14271b3a0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Elem_14271b3a0 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t FUN_14271b3a0(Cls_14271b3a0* self, uint8_t flag)
{
    Elem_14271b3a0* elem = static_cast<Elem_14271b3a0*>(self->unk20);
    uint32_t result = 0;
    if (elem != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (elem->unk10 != nullptr) {
                    FUN_142709680(elem, &elem->unk08);
                    elem->unk10 = nullptr;
                    FUN_141b41e60(elem);
                }
                elem = reinterpret_cast<Elem_14271b3a0*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            } while (n != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_14271b3a0

// @f4 0x14271b440
namespace f4m_14271b440 {
struct ScriptValue
{
    uint64_t type;
    uintptr_t payload;
};
struct StringHandle
{
    const char* text;
};
struct ScriptEntry
{
    ScriptValue value;
    uint64_t nameHash;
    StringHandle name;
    uint64_t attributes;
};

void FUN_141b41e60(StringHandle* name);
void FUN_1426f0960(ScriptValue* value);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    void FUN_14271b440(uint32_t start, uint32_t count);
};

void ScriptEntryArray::FUN_14271b440(uint32_t start, uint32_t count)
{
    ScriptEntry* entry = entries + start;
    if (!count)
        return;

    size_t remaining = count;
    do
    {
        FUN_141b41e60(&entry->name);
        FUN_1426f0960(&entry->value);
        ++entry;
    }
    while (--remaining);
}
}   // namespace f4m_14271b440

// @f4 0x14271b4a0
namespace f4m_14271b4a0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14271b4a0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14271b4a0(HashTableHeader_14271b4a0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14271b4a0

// @f4 0x14271b510
namespace f4m_14271b510 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14271b510 { uint64_t key; void* value; ScatterEntry_14271b510* next; };

struct ScatterTable_14271b510 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14271b510* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14271b510* entries;

    __forceinline ScatterEntry_14271b510* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_14271b510* result = 0;
        if (entries) {
            ScatterEntry_14271b510* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14271b510(ScatterTable_14271b510* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14271b510

// @f4 0x14271b5c0
namespace f4m_14271b5c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);


// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    void FUN_14271b5c0(uint32_t count);
};

// Allocates the first bucket block, sized to the next power of two that holds count entries.
void HashMap::FUN_14271b5c0(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t shiftsLeft = 31;
        while (newCapacity < count && shiftsLeft--)
            newCapacity *= 2;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<MapEntry*>(FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(MapEntry), 0, false));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            lastFree = newCapacity;
            MapEntry* entry = entries;
            for (uint32_t i = newCapacity; i; --i)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_14271b5c0

// @f4 0x14271b6b0
namespace f4m_14271b6b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14271b6b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14271b6b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_14271b6b0

// @f4 0x14271b700
namespace f4m_14271b700 {
struct HashMap_14271b700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14271acb0(HashMap_14271b700* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141b4c7d0(HashMap_14271b700* map);

void FUN_14271b700(HashMap_14271b700* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14271acb0(map, map->entries, keyHash, key, value, &result))
        FUN_141b4c7d0(map);
}
}   // namespace f4m_14271b700

// @f4 0x14271b7e0
namespace f4m_14271b7e0 {
extern void FUN_1426f0960(void* var);

namespace BSScript {

class StructTypeInfo {
public:
    virtual ~StructTypeInfo();

    volatile long refCount;
    void* name;
    void* containingObjType;
    BSTArrayHeapAllocator varAlloc;
    BSTArrayBase variables;
};

struct Variable {
    uint64_t type;
    uint64_t value;
};

// src: modding community
class Struct {
public:
    ~Struct();

    BSSpinLock structLock;
    uint32_t refCount;
    StructTypeInfo* type;
    bool constructed;
    bool valid;
    Variable variables[1];
};

// src: modding community
Struct::~Struct() {
    if (constructed) {
        uint32_t count = type->variables.size;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_1426f0960(&variables[i]);
        }
        constructed = false;
    }

    StructTypeInfo* t = type;
    if (t && _InterlockedDecrement(&t->refCount) == 0) {
        delete t;
    }
}

} // namespace BSScript
}   // namespace f4m_14271b7e0

// @f4 0x14271baf0
namespace f4m_14271baf0 {
struct Stream;
struct TypeInfo;

// Serialization interface; slot 23 gives the stream the object writes through.
class Serializer
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
    virtual void Function13();
    virtual void Function14();
    virtual void Function15();
    virtual void Function16();
    virtual void Function17();
    virtual void Function18();
    virtual void Function19();
    virtual void Function20();
    virtual void Function21();
    virtual void Function22();
    virtual Stream* GetStream();
};

// Type description: the number of value slots at 0x30.
struct TypeInfo
{
    uint8_t pad00[0x30];
    uint32_t slotCount;  // 0x30
};

// One 16-byte value slot.
struct ValueSlot
{
    uint64_t data[2];
};

// Typed object: its type, a flag saying the slots are valid, and the slots inline.
struct TypedObject
{
    uint8_t pad00[0x10];
    TypeInfo* type;      // 0x10
    bool hasSlots;       // 0x18
    ValueSlot slots[1];  // 0x20

    void FUN_14271baf0(Serializer* serializer);
};

void FUN_14270fcf0(Stream* stream, TypeInfo** type, Serializer* serializer);
void FUN_1426ef530(ValueSlot* slot, Serializer* serializer);

// Serializes the type, then every value slot when the object has them.
void TypedObject::FUN_14271baf0(Serializer* serializer)
{
    FUN_14270fcf0(serializer->GetStream(), &type, serializer);
    if (hasSlots)
    {
        uint32_t count = type->slotCount;
        for (uint32_t i = 0; i < count; ++i)
        {
            FUN_1426ef530(&slots[i], serializer);
        }
    }
}
}   // namespace f4m_14271baf0

// @f4 0x14271be00
namespace f4m_14271be00 {
struct StreamBuffer_14271be00
{
    char pad00[0x10];
    char* cursor;               // 0x10
};

// Output stream: writes go straight into the buffer when direct access is on, else through Write.
class OutputStream_14271be00
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(uint32_t size, const void* data);    // 0x28

    int FUN_140466520(uint32_t size);                      // makes room for size bytes

    template <class T>
    int WriteValue(T value)
    {
        if (direct && buffer)
        {
            int error = FUN_140466520(sizeof(T));
            if (error)
                return error;
            StreamBuffer_14271be00* target = buffer;
            *(T*)target->cursor = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    bool FUN_14271be00();

    char pad08[0x10 - 0x8];
    StreamBuffer_14271be00* buffer;    // 0x10
    bool direct;                       // 0x18
};

// Writes an empty record: a zero byte and a zero count.
bool OutputStream_14271be00::FUN_14271be00()
{
    if (WriteValue<char>(0) == 0 && WriteValue<uint32_t>(0) == 0)
        return true;
    return false;
}
}   // namespace f4m_14271be00
