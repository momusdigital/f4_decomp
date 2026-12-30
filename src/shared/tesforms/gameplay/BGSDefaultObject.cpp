// Functions of shared/tesforms/gameplay/BGSDefaultObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "types/BGSDefaultObject.h"

// @f4 0x1402d1fa0  shared/tesforms/gameplay/BGSDefaultObject.cpp:117
namespace ns_BGSDefaultObject_InitItemImpl {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
    uint8_t unk1b[5];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

class BGSDefaultObject : public TESForm {
public:
    void BGSDefaultObject_InitItemImpl();

    union {
        TESForm* target;
        uint32_t targetID;
    };
    uint8_t targetType;
};

// Resolves the loaded target ID to a form of the expected type.
void BGSDefaultObject::BGSDefaultObject_InitItemImpl() {
    if (!target) {
        return;
    }
    if (IsInitialized()) {
        return;
    }
    uint32_t uitempint = targetID;
    if (uitempint) {
        AddCompileIndex(uitempint, GetFile(-1));
        target = TESForm_GetFormByNumericID(uitempint);
        if (!target) {
            target = 0;
            return;
        }
    }
    if (!target || target->formType != targetType) {
        target = 0;
    }
}
}   // namespace ns_BGSDefaultObject_InitItemImpl

// @f4 0x1402d2020  shared/tesforms/gameplay/BGSDefaultObject.cpp:132

void BGSDefaultObject_ClearDataComponent(BGSDefaultObject* self) { self->pForm = 0; }

// @f4 0x1402d2030  bscore/BSTArray.inl:1352
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_BGSDefaultObject(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}

// @f4 0x1402d2060  bscore/bstarrayalg.h:197
namespace ns_Find_BGSDefaultObject {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSDefaultObject*, BGSDefaultObject*>: tells whether two items are the same.
struct BGSDefaultObjectEqualFunctor {
    bool operator()(const BGSDefaultObject* a, const BGSDefaultObject* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSDefaultObject(BGSDefaultObjectPtrArray& arArray, BGSDefaultObject*& arValue, uint32_t aiStartIndex, BGSDefaultObjectEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BGSDefaultObject**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSDefaultObject

// @f4 0x1402d20b0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSDefaultObject {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSDefaultObject(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSDefaultObject

// @f4 0x1402d2150  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSDefaultObject_BSTArrayHeapAllocator_BGSDefaultObject {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSDefaultObject_BSTArrayHeapAllocator_BGSDefaultObject(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSDefaultObject_BSTArrayHeapAllocator_BGSDefaultObject

// @f4 0x1402d21f0  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x1402d2210  shared/tesforms/gameplay/BGSDefaultObject.cpp:31
namespace ns_DefaultObjectFormFactory_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DefaultObjectFormFactory_vftable[];

uint64_t DefaultObjectFormFactory_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(DefaultObjectFormFactory_vftable);
    IFormFactory_RegisterFormFactory(0x6f, self);
    return self;
}
}   // namespace ns_DefaultObjectFormFactory_ctor

// @f4 0x1402d2240  shared/tesforms/gameplay/BGSDefaultObject.cpp:32
namespace ns_DefaultObjectFormFactory_dtor {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DefaultObjectFormFactory_vftable[];

uint64_t DefaultObjectFormFactory_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(DefaultObjectFormFactory_vftable);
    IFormFactory_UnregisterFormFactory(0x6f);
    return IFormFactory_dtor(self);
}
}   // namespace ns_DefaultObjectFormFactory_dtor

// @f4 0x1402d2290
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSDefaultObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDefaultObject_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSDefaultObject_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402d22f0
namespace ns_DefaultObjectFormFactory_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DefaultObjectFormFactory_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI DefaultObjectFormFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteDefaultObjectFormFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DefaultObjectFormFactory_vftable;
    IFormFactory_UnregisterFormFactory(111);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_DefaultObjectFormFactory_scalar_deleting_dtor

// @f4 0x1402d2360  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Add {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Add(BGSDefaultObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSDefaultObjectPtrArray::BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Add(BGSDefaultObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSDefaultObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSDefaultObject**>(data)[index]) BGSDefaultObject*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Add

// @f4 0x1402d23c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_AddUninitialized {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDefaultObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDefaultObject*));
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402d2400  shared/tesforms/gameplay/BGSDefaultObject.cpp:34
namespace ns_DefaultObjectFormFactory_Create {
extern const char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSDefaultObject_ctor(void*, const char*, int, const char*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void DefaultObjectFormFactory_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 56, 0, 0);
    if (result != 0) {
        BGSDefaultObject_ctor(result, str_empty, 0, str_empty);
    }
}
}   // namespace ns_DefaultObjectFormFactory_Create

// @f4 0x1402d2460  shared/tesforms/gameplay/BGSDefaultObject.h:84
namespace ns_BGSDefaultObject_GetFormEditorID {
struct BGSDefaultObject;

struct BGSDefaultObject
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* BSFixedString_QString(void*);

void BGSDefaultObject_GetFormEditorID(BGSDefaultObject* apArg1)
{
    BSFixedString_QString(&apArg1->m30);
}
}   // namespace ns_BGSDefaultObject_GetFormEditorID

// @f4 0x1402d2470  shared/tesforms/gameplay/BGSDefaultObject.cpp:36
namespace ns_DefaultObjectFormFactory_GetFormID {
enum class ENUM_FORM_ID : int32_t { kDFOB = 0x6F };
namespace {
class DefaultObjectFormFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const DefaultObjectFormFactory*)
{
    return ENUM_FORM_ID::kDFOB;
}
}   // namespace ns_DefaultObjectFormFactory_GetFormID

// @f4 0x1402d2480  shared/tesforms/gameplay/BGSDefaultObject.cpp:35
namespace ns_DefaultObjectFormFactory_GetFormName {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 2 and the returned literal.
const char* GetDefaultObjectFactoryFormName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace ns_DefaultObjectFormFactory_GetFormName

// @f4 0x1402d2490  shared/tesforms/gameplay/BGSDefaultObject.cpp:40
// Returns the constant 4.
int DefaultObjectFormFactory_GetObjectCategory()
{
    return 4;
}

// @f4 0x1402d24a0  shared/tesforms/gameplay/BGSDefaultObject.cpp:38
namespace ns_DefaultObjectFormFactory_GetObjectName {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 4 and the returned literal.
const char* GetDefaultObjectFactoryObjectName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace ns_DefaultObjectFormFactory_GetObjectName

// @f4 0x1402d24b0  shared/tesforms/gameplay/BGSDefaultObject.cpp:39
// Returns the fixed state value 107.
int DefaultObjectFormFactory_GetObjectType()
{
    return 107;
}

// @f4 0x1402d24c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_MoveItems {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDefaultObjectPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSDefaultObject*));
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1402d24f0  bscore/BSTArray.inl:1040
void BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1402d2550  shared/tesforms/gameplay/BGSDefaultObject.h:81
extern "C" void* BSFixedString_ctor_char(void* string, const char* str);
extern "C" void  BSFixedString_operator_assign_2(void* a, void* b);
extern "C" void  BSFixedString_dtor(void* string);
bool BGSDefaultObject_SetFormEditorID(void* self, const char* str)
{
    uint8_t buffer[8];
    void* temp = BSFixedString_ctor_char(buffer, str);
    BSFixedString_operator_assign_2((char*)self + 0x30, temp);
    BSFixedString_dtor(buffer);
    return true;
}

// @f4 0x1429c0c80  shared/tesforms/gameplay/BGSDefaultObject.cpp:42
namespace ns_init_DOFactory {
extern unsigned char DOFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_DOFactory();

void init_DOFactory()
{
    IFormFactory_RegisterFormFactory(0x6f, DOFactory);
    atexit_atonexit(atexit_DOFactory);
}
}   // namespace ns_init_DOFactory

// @f4 0x142b62580
namespace ns_atexit_DOFactory {
extern unsigned char DefaultObjectFormFactory_vftable[];
extern void* DOFactory;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void atexit_DOFactory()
{
    DOFactory = DefaultObjectFormFactory_vftable;
    IFormFactory_UnregisterFormFactory(0x6f);
    IFormFactory_dtor(&DOFactory);
}
}   // namespace ns_atexit_DOFactory
