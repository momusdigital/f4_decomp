// src/f4staging/f4blk_140b30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140b3b020
namespace f4m_140b3b020 {
class BGSPerk;
typedef const BGSPerk* PerkPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_140b3b880(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b3b020
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_140b3b880(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<PerkPointer, BSTArrayHeapAllocator>&, const PerkPointer&);
}   // namespace f4m_140b3b020

// @f4 0x140b3b0c0
namespace f4m_140b3b0c0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b3b0c0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140b3b0c0

// @f4 0x140b3b180
namespace f4m_140b3b180 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b3b180(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140b3b180

// @f4 0x140b3b240
namespace f4m_140b3b240 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b3b240(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140b3b240

// @f4 0x140b3b300
namespace f4m_140b3b300 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b3b300(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_140b3b300

// @f4 0x140b3b3c0
namespace f4m_140b3b3c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b3b3c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b3b3c0

// @f4 0x140b3b3f0
namespace f4m_140b3b3f0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b3b7e0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LevelUpMenu creator with the UI, creating the UI on first use.  src: STRING "LevelUpMenu"
Registration* FUN_140b3b3f0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "LevelUpMenu", FUN_140b3b7e0, argument);
    return registration;
}
}   // namespace f4m_140b3b3f0

// @f4 0x140b3b450
namespace f4m_140b3b450 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

struct FUN_140b3b450_Layer {
    uint32_t id;
};

struct FUN_140b3b450_Object {
    void** vtable;
    uint8_t base[8];
    BSFixedString menuName;
    uint8_t value[12];
    uint8_t flag;
    uint8_t pad[3];
    FUN_140b3b450_Layer* layer;
};

void FUN_140ba8aa0(FUN_140b3b450_Object* object);
void FUN_141b41ed0(BSFixedString* destination, BSFixedString* source);
void FUN_141b427f0(void* destination, void* source);
void FUN_141b20a70(void* manager, FUN_140b3b450_Layer** layer, const char* name);
void FUN_141b21fc0(void* manager, uint32_t layer, int first, int second, int third);
int FUN_142936bcc(void (*handler)()) throw();
void FUN_142bcc7e0();

extern void* DAT_142d1dcd0[];
extern BSFixedString DAT_145a67390;
extern uint32_t DAT_145a67398;
extern void* DAT_143731360;
extern void* DAT_1458d0780;

// Constructor of the level-up prompt request: sets the menu name and input layer used while the prompt is shown.
FUN_140b3b450_Object* FUN_140b3b450(FUN_140b3b450_Object* object)
{
    FUN_140ba8aa0(object);
    object->vtable = DAT_142d1dcd0;
    object->layer = 0;
    if (!(DAT_145a67398 & 1)) {
        DAT_145a67398 |= 1;
        new (&DAT_145a67390) BSFixedString("Pipboy");
        FUN_142936bcc(FUN_142bcc7e0);
    }
    FUN_141b41ed0(&object->menuName, &DAT_145a67390);
    FUN_141b427f0(object->value, DAT_143731360);
    object->flag = 1;
    FUN_141b20a70(DAT_1458d0780, &object->layer, "LevelUp Prompt Input Layer");
    FUN_141b21fc0(DAT_1458d0780, object->layer->id, 0x40, 0, 2);
    return object;
}
}   // namespace f4m_140b3b450

// @f4 0x140b3b510
namespace f4m_140b3b510 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140b3b510(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140b3b510

// @f4 0x140b3b560
namespace f4m_140b3b560 {
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSInputEnableLayer;

// BSInputEnableLayer::DecRef  // src: PDB 1.10.155
extern int FUN_141b22460(BSInputEnableLayer* layer);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(unsigned char* buffer, void* block, bool release);
// IPromptMenuRequest::~IPromptMenuRequest  // src: PDB 1.10.155
extern void FUN_140ba8af0(void* self);

// Smart pointer member layout used by LevelUpPromptRequest::spInputLayer.  // src: PDB 1.10.155
struct InputLayerRef {
    BSInputEnableLayer* pPtr;
};

// nsLevelUpMenu::LevelUpPromptRequest  // src: PDB 1.10.155
struct LevelUpPromptRequest {
    char pad0[0x28];
    InputLayerRef spInputLayer;
};

// nsLevelUpMenu::LevelUpPromptRequest::~LevelUpPromptRequest  // src: PDB 1.10.155
void FUN_140b3b560(LevelUpPromptRequest* self)
{
    BSInputEnableLayer* layer = self->spInputLayer.pPtr;
    if (layer != nullptr && FUN_141b22460(layer) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, layer, false);
    }
    FUN_140ba8af0(self);
}
}   // namespace f4m_140b3b560

// @f4 0x140b3b5d0
namespace f4m_140b3b5d0 {
// The heap allocator and the element count are grouped in one subobject; the
// enclosing object carries an unrelated pointer ahead of them.
struct ArrayState {
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

struct ArrayOwner {
    void* ownerData;
    ArrayState state;
};

extern "C" void FUN_141b10fc0(void* obj);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: reasoned name; releases the allocator's buffer and resets the count.
void releaseArrayBuffer(ArrayOwner* self)
{
    ArrayState* state = &self->state;
    if (state->allocator.data != nullptr) {
        state->allocator.Deallocate();
        state->count = 0;
    }
    FUN_141b10fc0(&state->count);
    FUN_141b11250(&state->allocator);
}
}   // namespace f4m_140b3b5d0

// @f4 0x140b3b660
namespace f4m_140b3b660 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PerkAdded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PerkAdded@@@@)
template <>
class BSTEventSink<PerkAdded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PerkAdded::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PerkAdded::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PerkAdded::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b3b660

// @f4 0x140b3b6b0
namespace f4m_140b3b6b0 {
extern "C" void FUN_140b38350(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b3b6b0(unsigned int flag);
};

void *ObjectStub::FUN_140b3b6b0(unsigned int flag)
{
    FUN_140b38350(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b3b6b0

// @f4 0x140b3b6f0
namespace f4m_140b3b6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140ba8af0(Object*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
int FUN_141b22460(void*, int);

Object* FUN_140b3b6f0(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m28;
    if (apArg1->m28 != 0)
    {
        void* value = apArg1->m28;
        int result = FUN_141b22460(apArg1->m28, apArg2);
        if (result == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    FUN_140ba8af0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b3b6f0

// @f4 0x140b3b7b0
namespace f4m_140b3b7b0 {
struct BGSPerk;

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array (its items need no destructor); frees the block too when
// freeMemory is set.
void FUN_140b3b7b0(BGSPerkPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140b3b7b0

// @f4 0x140b3b880
namespace f4m_140b3b880 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140b3b880(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140b3b880

// @f4 0x140b3b8f0
namespace f4m_140b3b8f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140b3b8f0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140b3b8f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140b3b8f0

// @f4 0x140b3b970
namespace f4m_140b3b970 {
extern int DAT_145a67398;
extern unsigned char DAT_145a67390[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcc7e0();

void* FUN_140b3b970()
{
    if ((DAT_145a67398 & 1) == 0)
    {
        DAT_145a67398 = DAT_145a67398 | 1;
        FUN_141b41d40(DAT_145a67390, "Pipboy");
        FUN_142936bcc(FUN_142bcc7e0);
    }
    return DAT_145a67390;
}
}   // namespace f4m_140b3b970

// @f4 0x140b3b9e0
namespace f4m_140b3b9e0 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int FUN_142936bcc(void (*handler)()) throw();
void FUN_142bcc7f0();

extern BSFixedString DAT_145a673a0;
extern uint32_t DAT_145a673a8;

// Returns the shared "ZoomIn" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* FUN_140b3b9e0()
{
    if (!(DAT_145a673a8 & 1)) {
        DAT_145a673a8 |= 1;
        new (&DAT_145a673a0) BSFixedString("ZoomIn");
        FUN_142936bcc(FUN_142bcc7f0);
    }
    return &DAT_145a673a0;
}
}   // namespace f4m_140b3b9e0

// @f4 0x140b3ba40
namespace f4m_140b3ba40 {
extern int DAT_145a673b8;
extern unsigned char DAT_145a673b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcc800();

void* FUN_140b3ba40()
{
    if ((DAT_145a673b8 & 1) == 0)
    {
        DAT_145a673b8 = DAT_145a673b8 | 1;
        FUN_141b41d40(DAT_145a673b0, "ZoomOut");
        FUN_142936bcc(FUN_142bcc800);
    }
    return DAT_145a673b0;
}
}   // namespace f4m_140b3ba40

// @f4 0x140b3baa0
namespace f4m_140b3baa0 {
extern void FUN_140b3a610(unsigned int value);
void FUN_140b3baa0()
{
    FUN_140b3a610(0);
}
}   // namespace f4m_140b3baa0

// @f4 0x140b3bab0
namespace f4m_140b3bab0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140b3bab0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b3bab0

// @f4 0x140b3bad0
namespace f4m_140b3bad0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140b3bad0(void **item);
};

bool HolderStub::FUN_140b3bad0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b3bad0

// @f4 0x140b3bb10
namespace f4m_140b3bb10 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* FUN_140b3bb10(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140b3bb10

// @f4 0x140b3bb20
namespace f4m_140b3bb20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b3bb20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3bb20

// @f4 0x140b3bb90
namespace f4m_140b3bb90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b3bb90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b3bb90

// @f4 0x140b3bc00
namespace f4m_140b3bc00 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140b3bc00(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140b3bc00

// @f4 0x140b3bc60
namespace f4m_140b3bc60 {
// FUN_140b3bc60: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140b3bc60;

class Checker_140b3bc60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140b3bc60* a_item);  // 20
};

struct Callback_140b3bc60 {
    bool*              result;   // 00
    Checker_140b3bc60* checker;  // 08

    uint32_t FUN_140b3bc60(void* a_key, Item_140b3bc60* a_item);
};

uint32_t Callback_140b3bc60::FUN_140b3bc60(void* a_key, Item_140b3bc60* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140b3bc60

// @f4 0x140b3bca0
namespace f4m_140b3bca0 {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset // src: PDB 1.10.155
// Unloads both cached chargen preset-texture sets, drops the face-gen mesh
// cache and releases the two BGSChargenUtils singletons.

extern void *DAT_145a67420[2];          // LooksMenuUtils::pChargenUtils[2]
extern void *DAT_1458d0880;             // BSFaceGenManager pinstanceS
extern unsigned char DAT_1438cc980[];   // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;      // MemoryManager uiinitFence

void FUN_140cac850(void *);                       // BGSChargenUtils::UnloadAllPresetTextures
void FUN_140678af0(void *);                       // BSFaceGenManager::UnloadAllCachedModelMeshData
void FUN_140cab290(void *);                       // BGSChargenUtils::~BGSChargenUtils
void FUN_141b0f450(void *, void *);               // MemoryManager::UpdateInitState
void FUN_141b0f2e0(void *, void *, bool);         // MemoryManager::Deallocate

void FUN_140b3bca0()
{
    if (DAT_145a67420[0])
        FUN_140cac850(DAT_145a67420[0]);
    if (DAT_145a67420[1])
        FUN_140cac850(DAT_145a67420[1]);

    FUN_140678af0(DAT_1458d0880);

    void *pChargen0 = DAT_145a67420[0];
    if (pChargen0)
    {
        FUN_140cab290(pChargen0);
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pChargen0, false);
    }

    void *pChargen1 = DAT_145a67420[1];
    if (pChargen1)
    {
        FUN_140cab290(pChargen1);
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pChargen1, false);
    }

    DAT_145a67420[1] = DAT_145a67420[0] = nullptr;
}
}   // namespace f4m_140b3bca0

// @f4 0x140b3bd80
namespace f4m_140b3bd80 {
struct Object_140b3bd80 {
    void* data;                       
};

struct Handler_140b3bd80 {
    const void* dispatch;             
    bool enabled;                     
    uint32_t unk0c;                   
    uint32_t counts[3];               
    float slowThreshold;              
    float fastThreshold;              
    Object_140b3bd80* names[3];  
    bool active[3];                   
    bool unk43;                       
    bool unk44;                       
    bool finalFlag;                   
};

extern const void* const DAT_142d1e288[];
extern float DAT_14377e200;
extern float DAT_14377e1e8;
extern Object_140b3bd80 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;

void FUN_141b41d40(Object_140b3bd80* string, const char* text);
void FUN_142936bcc(void* target);

Handler_140b3bd80* FUN_140b3bd80(Handler_140b3bd80* handler)
{
    handler->enabled = true;
    handler->dispatch = DAT_142d1e288;
    handler->slowThreshold = DAT_14377e200;
    handler->fastThreshold = DAT_14377e1e8;
    handler->unk43 = false;
    handler->unk44 = false;
    handler->finalFlag = true;

    for (uint32_t i = 0; i < 3; ++i) {
        handler->counts[i] = 0;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        handler->names[i] = &DAT_1458d4170;
        handler->active[i] = false;
    }

    return handler;
}
}   // namespace f4m_140b3bd80

// @f4 0x140b3be60
namespace f4m_140b3be60 {
// src: PDB 1.10.155
enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_MOUSE_MOVE = 1,
    IET_CURSOR_MOVE = 2,
    IET_CHAR = 3,
    IET_THUMBSTICK = 4,
    IET_DEVICE_CONNECT = 5,
    IET_KINECT = 6,
    IET_NONE = 7
};

// src: PDB 1.10.155
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString *QUserEvent() const;

    int eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent *pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

// src: PDB 1.10.155
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);

    bool InputEventHandlingEnabled;
};

// src: PC_PDB_2019 0x140b3be60
class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString *pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;

    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
};

// src: PC_PDB_2019
namespace UserEvents
{
    const BSFixedString &QLShoulder();  // 0x1409f5ba0
    const BSFixedString &QRShoulder();  // 0x140b03f50
    const BSFixedString &QLTrigger();   // 0x1409f5c00
    const BSFixedString &QRTrigger();   // 0x1409f5c70
    const BSFixedString &QLeft();       // 0x140b454d0
    const BSFixedString &QRight();      // 0x140b45540
    const BSFixedString &QUp();         // 0x140b455d0
    const BSFixedString &QDown();       // 0x140b45210
    const BSFixedString &QKeyUp();      // 0x140b45450
    const BSFixedString &QKeyDown();    // 0x140b45330
    const BSFixedString &QKeyLeft();    // 0x140b45390
    const BSFixedString &QKeyRight();   // 0x140b453f0
}

// src: PC_PDB_2019 0x140b3be60
bool LooksInputRepeatHandler::ShouldHandleEvent(const InputEvent *apEvent)
{
    if (apEvent->eHandled == InputEvent::HR_HANDLED_STOP || apEvent->eEventType != IET_BUTTON)
        return false;

    const BSFixedString *pEvent = apEvent->QUserEvent();

    if (BumpersRepeat
        && (pEvent->pData == UserEvents::QLShoulder().pData
            || pEvent->pData == UserEvents::QRShoulder().pData))
    {
        return true;
    }

    if (SculptMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData
            || pEvent->pData == UserEvents::QRTrigger().pData)
        {
            return true;
        }

        bool bLeftRightFree = false;
        if (pEvent->pData == UserEvents::QLeft().pData
            || pEvent->pData == UserEvents::QRight().pData
            || pEvent->pData == UserEvents::QKeyLeft().pData
            || pEvent->pData == UserEvents::QKeyRight().pData)
        {
            bLeftRightFree = pLastEventA[2]->QLength() == 0;
        }

        if (pEvent->pData == UserEvents::QUp().pData
            || pEvent->pData == UserEvents::QDown().pData
            || pEvent->pData == UserEvents::QKeyUp().pData
            || pEvent->pData == UserEvents::QKeyDown().pData)
        {
            return pLastEventA[1]->QLength() == 0;
        }

        return bLeftRightFree;
    }

    if (FeatureMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QRTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyLeft().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyRight().pData)
            return true;
    }

    return false;
}
}   // namespace f4m_140b3be60
