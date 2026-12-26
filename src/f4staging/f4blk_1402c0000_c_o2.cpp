// src/f4staging/f4blk_1402c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1402cc030
namespace f4m_1402cc030 {
void FUN_141b10d00(void*);

void* FUN_1402cc030(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402cc030

// @f4 0x1402cc100
namespace f4m_1402cc100 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_1402cc100(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "sound\\");
	return apThis;
}
}   // namespace f4m_1402cc100

// @f4 0x1402cc160
namespace f4m_1402cc160 {
extern "C" uint32_t DAT_1458d4178;
extern "C" uint8_t DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" uint8_t DAT_142b57d10;

extern "C" void FUN_141b41d40(void* object, const char* text);
extern "C" void FUN_142936bcc(void* target);
extern "C" void* FUN_141b41fe0(void* text);

struct Pair1402cc160_1402cc160
{
    uint32_t low;                        
    uint32_t high;                       
};

struct InitializedObject1402cc160_1402cc160
{
    uint64_t unk00;                      
    uint32_t unk08;                      
    Pair1402cc160_1402cc160 unk0c;                 
    uint32_t unk14;                      
    Pair1402cc160_1402cc160 unk18;                 
    Pair1402cc160_1402cc160 unk20;                 
    Pair1402cc160_1402cc160 unk28;                 
    uint32_t unk30;                      
    uint32_t unk34;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    BSTArrayBase array;                  
};

extern "C" void FUN_141b6f0e0(InitializedObject1402cc160_1402cc160* object, void* value);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

InitializedObject1402cc160_1402cc160* FUN_1402cc160(InitializedObject1402cc160_1402cc160* object)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    void* value = FUN_141b41fe0(&DAT_1458d4170);
    FUN_141b6f0e0(object, value);
    uint64_t zero = 0;
    *(uint64_t*)&object->unk0c = zero;
    object->unk14 = (uint32_t)zero;
    *(uint64_t*)&object->unk18 = zero;
    *(uint64_t*)&object->unk20 = zero;
    *(uint64_t*)&object->unk28 = zero;
    object->unk30 = 0x80000000;
    FUN_141b10d00(&object->array);
    return object;
}
}   // namespace f4m_1402cc160

// @f4 0x1402cc200
namespace f4m_1402cc200 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402cc200();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::FUN_1402cc200()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402cc200

// @f4 0x1402cc240
namespace f4m_1402cc240 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x10];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_1402cc240(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_1402cc240

// @f4 0x1402cc2d0
namespace f4m_1402cc2d0 {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void FUN_1402ccd10(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void FUN_1402cc2d0(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    FUN_1402ccd10(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace f4m_1402cc2d0

// @f4 0x1402cc390
namespace f4m_1402cc390 {
// FUN_1402cc390: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1402cc390 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1402cc390 {
    void FUN_1402cc390();

    SmallArrayAllocator_1402cc390 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1402cc390::FUN_1402cc390()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1402cc390

// @f4 0x1402cc420
namespace f4m_1402cc420 {
// Destroys the small-buffer array member at +0x30: frees its storage when it has any, clears the count, then runs
// the BSTArrayBase destructor. The top bit of the array's first field selects its inline storage.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray1402cc420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x18];
    } storage;
    BSTArrayBase base;
};

void FUN_141b11be0(SmallArray1402cc420* array);   // frees the storage
void FUN_141b10fc0(BSTArrayBase* base);           // BSTArrayBase's destructor

struct Owner1402cc420 {
    uint8_t unk00[0x30];
    SmallArray1402cc420 array;
};

void FUN_1402cc420(Owner1402cc420* owner)
{
    SmallArray1402cc420* array = &owner->array;
    void* data = (array->flags & 0x80000000) ? static_cast<void*>(array->storage.local) : array->storage.heap;
    if (data) {
        FUN_141b11be0(array);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_1402cc420

// @f4 0x1402cc490
namespace f4m_1402cc490 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAutoWeaponSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc490

// @f4 0x1402cc4e0
namespace f4m_1402cc4e0 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterFactory_BSTDerivedCreator_BGSAutoWeaponSoundDef_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* object, uint32_t flags)
{
    object->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cc4e0

// @f4 0x1402cc530
namespace f4m_1402cc530 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSAutoWeaponSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc530

// @f4 0x1402cc580
namespace f4m_1402cc580 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* FUN_1402cc580(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntry::FUN_1402cc580(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402cc580

// @f4 0x1402cc5d0
namespace f4m_1402cc5d0 {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* IBSTCreator_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1402cc5d0

// @f4 0x1402cc620
namespace f4m_1402cc620 {
extern "C" const void* const DAT_142c6c2b8[];
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;

void FUN_141b0f450(uint64_t* manager, int* state);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);
void FUN_1404be970(void* object);

struct AutoWeaponSoundArray_1402cc620 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct AutoWeaponSoundDef_1402cc620 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AutoWeaponSoundArray_1402cc620 array;
};

AutoWeaponSoundDef_1402cc620* FUN_1402cc620(AutoWeaponSoundDef_1402cc620* object, uint32_t flags)
{
    object->vtable = DAT_142c6c2b8;
    object->array.Destroy();
    FUN_1404be970(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1402cc620

// @f4 0x1402cc6c0
namespace f4m_1402cc6c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404be970(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402cc6c0(void* object, uint32_t flags)
{
    FUN_1404be970(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cc6c0

// @f4 0x1402cc720
namespace f4m_1402cc720 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6c228;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402cc720(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6c228;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402cc720

// @f4 0x1402cc770
namespace f4m_1402cc770 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b10fc0(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void FUN_141b11be0() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.FUN_141b11be0();
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

struct TableEntry
{
    uint64_t payload[6];
    EntryValues values;

    TableEntry* FUN_1402cc770(uint32_t flags);
};

TableEntry* TableEntry::FUN_1402cc770(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402cc770

// @f4 0x1402cc800
namespace f4m_1402cc800 {
// BGSAutoWeaponSoundDef::RateOfFireData
struct BGSAutoWeaponSoundDef_RateOfFireData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSAutoWeaponSoundDef_RateOfFireData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::Add(const BGSAutoWeaponSoundDef_RateOfFireData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSAutoWeaponSoundDef_RateOfFireData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSAutoWeaponSoundDef_RateOfFireData*>(data)[index]) BGSAutoWeaponSoundDef_RateOfFireData(item);
    }
    return index;
}
}   // namespace f4m_1402cc800

// @f4 0x1402cc880
namespace f4m_1402cc880 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAutoWeaponSoundDef_RateOfFireDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSAutoWeaponSoundDef::RateOfFireData) */);
}
}   // namespace f4m_1402cc880

// @f4 0x1402cc8e0
namespace f4m_1402cc8e0 {
struct BGSAutoWeaponSoundDef_RateOfFireData;  // BGSAutoWeaponSoundDef::RateOfFireData

// BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator>
struct BGSAutoWeaponSoundDef_RateOfFireDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSAutoWeaponSoundDef_RateOfFireDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402cc8e0

// @f4 0x1402cc910
namespace f4m_1402cc910 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;             // 0x00
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
struct StackArray_1402cc910;
void FUN_141b11be0(StackArray_1402cc910* array) throw();

// Havok-style array head: capacity with a DONT_DEALLOCATE flag, and its data pointer.
struct StackArray_1402cc910 {
    uint32_t capacityAndFlags;      // 0x00
    uint32_t pad04;
    void* data;                     // 0x08
};

struct Element_1402cc910 {
    char pad00[0x30];
    StackArray_1402cc910 array;     // 0x30
    char pad40[0x10];
    BSTArrayBase base;              // 0x50
    char pad54[4];

    void Destroy() throw()
    {
        void* block = (array.capacityAndFlags & 0x80000000) ? (void*)&array.data : array.data;
        BSTArrayBase* b = &base;
        if (block) {
            FUN_141b11be0(&array);
            b->size = 0;
        }
        FUN_141b10fc0(b);
    }
};

struct ElementArray_1402cc910 : BSScrapArrayAllocator {
    Element_1402cc910* entries;     // 0x08
    uint32_t pad10;
    uint32_t pad14;
    BSTArrayBase base;              // 0x18

    void FUN_1402cc910(bool deallocate);
};

void ElementArray_1402cc910::FUN_1402cc910(bool deallocate)
{
    Element_1402cc910* e = entries;
    if (e) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            e[i].Destroy();
        if (deallocate)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1402cc910

// @f4 0x1402cc9b0
namespace f4m_1402cc9b0 {
// FUN_1402cc9b0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1402cc9b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray_1402cc9b0 {
    void FUN_1402cc9b0(bool a_freeMemory);

    SmallArrayAllocator_1402cc9b0 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_1402cc9b0::FUN_1402cc9b0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1402cc9b0

// @f4 0x1402cc9f0
namespace f4m_1402cc9f0 {
namespace BSResource
{
    struct ID
    {
        uint32_t m_file;
        uint32_t m_ext;
        uint32_t m_dir;
    };
}

void FUN_141b10d00(BSTArrayBase* a_array);
namespace BSResource { struct ID; }
void FUN_141b6f0e0(BSResource::ID* a_id, const char* a_name);

void FUN_141b41d40(BSFixedString* a_string, const char* a_text);
extern BSFixedString DAT_1458d4170;
extern int DAT_1458d4178;
void FUN_142b57d10();
int FUN_142936bcc(void (*a_function)());

struct Resolution_1402cc9f0
{
    BSResource::ID m_id;
    uint32_t m_unk0c;
    uint32_t m_unk10;
    uint32_t m_unk14;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint32_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    BSTArrayBase m_array;

    void Init()
    {
        const char* name = EmptyName();
        FUN_141b6f0e0(&m_id, name);
        m_unk0c = 0;
        m_unk10 = 0;
        m_unk14 = 0;
        m_unk18 = 0;
        m_unk20 = 0;
        m_unk28 = 0;
        uint32_t& sentinel = m_unk30;
        sentinel = 0x80000000;
        FUN_141b10d00(&m_array);
    }

    static const char* EmptyName()
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(FUN_142b57d10);
        }
        return DAT_1458d4170.QString();
    }
};

struct ResolutionArray_1402cc9f0
{
    void* m_allocator;
    Resolution_1402cc9f0* m_data;

    void FUN_1402cc9f0(uint32_t a_start, uint32_t a_count);
};

void ResolutionArray_1402cc9f0::FUN_1402cc9f0(uint32_t a_start, uint32_t a_count)
{
    Resolution_1402cc9f0* entry = &m_data[a_start];
    for (uint32_t i = 0; i < a_count; ++i, ++entry)
    {
        if (entry != 0)
            entry->Init();
    }
}
}   // namespace f4m_1402cc9f0

// @f4 0x1402ccad0
namespace f4m_1402ccad0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray {
    Allocator storage;
    BSTArrayBase count;
public:
    BSTArray() {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
    }
};

class BGSSoundDescriptor {
    void* sound;
    unsigned flags;
public:
    BGSSoundDescriptor() : sound(0), flags(0) {}
    virtual ~BGSSoundDescriptor();
};

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
    void* descriptor;
    BSTArray<BGSSoundDescriptor*, BSTArrayHeapAllocator> sounds;
public:
    BGSAutoWeaponSoundDef() : descriptor(0) {}
    virtual ~BGSAutoWeaponSoundDef();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1402ccad0
BGSSoundDescriptor* BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSAutoWeaponSoundDef), 0, false);
    return new (storage) BGSAutoWeaponSoundDef;
}
}   // namespace f4m_1402ccad0

// @f4 0x1402ccb70
namespace f4m_1402ccb70 {
class BGSAutoWeaponSoundDef;

class BGSSoundDescriptor {
public:
    virtual ~BGSSoundDescriptor();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor> {
    virtual ~BSTDerivedCreator();
    virtual BGSAutoWeaponSoundDef* Create();
    virtual void Destroy(BGSSoundDescriptor* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSAutoWeaponSoundDef, BGSSoundDescriptor>::Destroy(BGSSoundDescriptor* object)
{
    delete object;
}
}   // namespace f4m_1402ccb70

// @f4 0x1402ccb90
namespace f4m_1402ccb90 {
void FUN_1402ccb90(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1402ccb90

// @f4 0x1402ccba0
namespace f4m_1402ccba0 {
// Does nothing (an empty override or callback).
void FUN_1402ccba0()
{
}
}   // namespace f4m_1402ccba0

// @f4 0x1402ccbb0
namespace f4m_1402ccbb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<24>*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

template<>
// src: PC_PDB_2019 0x1402ccbb0
void BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSISoundDescriptor::Resolution Resolution;
    Resolution* next = static_cast<Resolution*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Resolution();
}
}   // namespace f4m_1402ccbb0

// @f4 0x1402ccc60
namespace f4m_1402ccc60 {
// BSTScatterTableEntry<uint, IBSTCreator<BGSSoundDescriptor>*>: one slot of the hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBGSSoundDescriptorEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BGSSoundDescriptor>*: the counts of a hash table.
struct UintIBSTCreatorBGSSoundDescriptorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBGSSoundDescriptorEntry* FUN_1402ccc60(UintIBSTCreatorBGSSoundDescriptorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBGSSoundDescriptorEntry* UintIBSTCreatorBGSSoundDescriptorEntryKernel::FUN_1402ccc60(UintIBSTCreatorBGSSoundDescriptorEntry* entries)
{
    UintIBSTCreatorBGSSoundDescriptorEntry* entry = nullptr;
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
}   // namespace f4m_1402ccc60

// @f4 0x1402ccd10
namespace f4m_1402ccd10 {
// Does nothing (an empty override or callback).
void FUN_1402ccd10()
{
}
}   // namespace f4m_1402ccd10

// @f4 0x1402ccd20
namespace f4m_1402ccd20 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402ccd20 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1402ccd20(Owner_1402ccd20* p) { return p->value; }
}   // namespace f4m_1402ccd20

// @f4 0x1402ccd30
namespace f4m_1402ccd30 {
// src: PC_PDB_2019 0x1402ccd30
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BGSSoundDescriptor>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BGSSoundDescriptor;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436e06b8;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436e06b8), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e2ce0;
extern uint32_t DAT_1458e2dd8;
extern FactoryInstance DAT_1458e2cf0;
void FUN_142b62430();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e2ce0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e2ce0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e2ce0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2dd8 & 1))
    {
        DAT_1458e2dd8 |= 1;
        new (&DAT_1458e2cf0) FactoryInstance;
        atexit(FUN_142b62430);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e2ce0 = 2;
    }
    return DAT_1458e2cf0;
}
}   // namespace f4m_1402ccd30

// @f4 0x1402cce80
namespace f4m_1402cce80 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1402cce80(Arg* first, Arg* second);
};

void FUN_1402cd100(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1402cce80(Arg* first, Arg* second)
{
    FUN_1402cd100(&member, first, &second);
    return true;
}
}   // namespace f4m_1402cce80

// @f4 0x1402ccea0
namespace f4m_1402ccea0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1402ccfb0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1402ccea0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_1402ccfb0(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1402ccea0

// @f4 0x1402ccf60
namespace f4m_1402ccf60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1402ccf60(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1402ccf60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1402ccf60

// @f4 0x1402ccfb0
namespace f4m_1402ccfb0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1402ccc60(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1402ccfb0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1402ccc60(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1402ccfb0
