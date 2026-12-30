// Functions of game/savegame/BGSSaveLoadHistory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include <stdint.h>
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveLoadFile.h"
#include "enums/BSContainer.h"

// @f4 0x140ce9b70  game/savegame/BGSSaveLoadHistory.cpp:20
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(char*);
void BSTArrayBase_SetAllocSize(char*, void*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t bUseSaveGameHistory_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadHistory_ctor(char* self)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    BSTArrayHeapAllocator_ctor();
    BSTArrayBase_ctor((self + 0x10));
    uint8_t value3 = bUseSaveGameHistory_uValue_str;
    if (value3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((self + 0x8));
        out1.f0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        out1.f8 = self;
        BSTArrayBase_SetAllocSize((self + 0x10), &out1, value4, 0x40, 0x8);
    }
    return self;
}

// @f4 0x140ce9be0  game/savegame/BGSSaveLoadHistory.cpp:26
namespace ns_BGSSaveLoadHistory_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An array whose elements need their own teardown.
struct BGSSaveLoadHistory : BSTArrayHeapAllocator, BSTArrayBase {
    void ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool freeMemory);
    void BGSSaveLoadHistory_dtor();
};

// Destroys every element, frees the block and tears down both array bases.
void BGSSaveLoadHistory::BGSSaveLoadHistory_dtor()
{
    ClearArrayOfArrays_char_BSTArrayHeapAllocator(true);
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BGSSaveLoadHistory_dtor

// @f4 0x140ce9c30  game/savegame/BGSSaveLoadHistory.cpp:31
void ClearArrayOfArrays_char_BSTArrayHeapAllocator();

void BGSSaveLoadHistory_Clear(void)
{
    ClearArrayOfArrays_char_BSTArrayHeapAllocator();
    return;
}

// @f4 0x140ce9c40  game/savegame/BGSSaveLoadHistory.cpp:38
void BGSSaveLoadHistory_AddNoteVarArgs(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BGSSaveLoadHistory_AddNoteVarArgs: it packs its arguments into a va_list and forwards them).
void BGSSaveLoadHistory_AddNote(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BGSSaveLoadHistory_AddNoteVarArgs(target, format, args);
    va_end(args);
}

// @f4 0x140ce9c70  game/savegame/BGSSaveLoadHistory.cpp:49
namespace ns_BGSSaveLoadHistory_AddNoteVarArgs {
// Formats a note and appends a heap copy of it to the save/load history.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Whether notes are recorded.
extern bool bUseSaveGameHistory_uValue_str;

// src: PC_PDB_2019 (class name)
class BGSSaveLoadHistory {
public:
    void AddNoteVarArgs(const char* format, char* args);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase notes;
};

// src: PC_PDB_2019 0x140ce9c70
void BGSSaveLoadHistory::AddNoteVarArgs(const char* apNote, char* aVarList)
{
    if (!bUseSaveGameHistory_uValue_str) {
        return;
    }
    char ptempString[1024];
    int length = vsprintf(ptempString, apNote, aVarList);
    if (length > 0) {
        char* note = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(note, length + 1, ptempString);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = notes.AddUninitialized(functor, allocator.capacity, sizeof(char*));
        if (index != 0xFFFFFFFF) {
            new (static_cast<char**>(allocator.data) + index) char*(note);
        }
    }
}
}   // namespace ns_BGSSaveLoadHistory_AddNoteVarArgs

// @f4 0x140ce9e10  game/savegame/BGSSaveLoadHistory.cpp:86
namespace ns_BGSSaveLoadHistory_Load {
class BGSSaveLoadHistory;
class BGSSaveLoadHistory {
public:
    void Load(BGSSaveLoadFile * apFile);
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
uint8_t BGSLoadGameBuffer_ctor(uint8_t *);
void BGSLoadGameBuffer_dtor(uint8_t *);

uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x140ce9e10
void BGSSaveLoadHistory::Load(BGSSaveLoadFile * apFile)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apFile;
    uint64_t *v1;
    uint32_t addUninitialized;
    char *v3;
    uint32_t v4;
    uint32_t icount;
    struct { uint8_t **f0; uint8_t *f1; } m_s58;
    uint8_t loadBuffer[48];

    BGSLoadGameBuffer_ctor(loadBuffer);
    ((BGSLoadGameBuffer *)(loadBuffer))->Load((BGSSaveLoadFile *)(a1));
    icount = 0;
    ((BGSLoadGameBuffer *)(loadBuffer))->LoadDataEndian((void *)((uint8_t *)(&icount)), 4, 4);
    if (*(int *)(self + 0x10) + icount > *(uint32_t *)(self + 8)) {
        m_s58.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s58.f1 = self;
        BSTArrayBase_SetAllocSize((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0,*(uint32_t *)(self + 8), *(int *)(self + 0x10) + icount,8);
    }
    for (v4 = 0; v4 < icount; v4 = v4 + 1) {
        v3 = ((BGSLoadGameBuffer *)(loadBuffer))->LoadStringA((char *)0x0);
        m_s58.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s58.f1 = self;
        addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0, acc_8_1((uint8_t *)(self)),8);
        m_s58.f0 = (uint8_t **)(&BSTArrayBase_IAllocatorFunctor_vftable);
        if ((addUninitialized != 0xffffffff) && (v1 = (uint64_t *)(*(int64_t *)self + (uint64_t)addUninitialized * 8), v1 != (uint64_t *)0x0)) {
            *v1 = (uint64_t)(v3);
        }
    }
    BGSLoadGameBuffer_dtor(loadBuffer);
    return;
}
}   // namespace ns_BGSSaveLoadHistory_Load

// @f4 0x140ce9f50  game/savegame/BGSSaveLoadHistory.cpp:107
namespace ns_BGSSaveLoadHistory_Rewind {
// src: PC_PDB_2019 0x140ce9f50 (BGSSaveLoadHistory::Rewind, Game/SaveGame/BGSSaveLoadHistory.cpp)
// Frees the notes from index aiCount on and drops them from the array.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

// src: PC_PDB_2019 (BGSSaveLoadHistory)
class BGSSaveLoadHistory
{
public:
    void Rewind(unsigned int aiCount);

    BSTArray<char*> Notes;   // 00
};

void BGSSaveLoadHistory::Rewind(unsigned int aiCount)
{
    if (aiCount < Notes.size) {
        uint32_t uiSize = Notes.size;
        for (uint32_t i = aiCount; i < uiSize; ++i) {
            char* pNote = Notes[i];
            MemoryManager::GetSingleton().Deallocate(pNote, false);
        }
        Notes.RemoveFast(aiCount, uiSize - aiCount);
    }
}
}   // namespace ns_BGSSaveLoadHistory_Rewind

// @f4 0x140cea030  game/savegame/BGSSaveLoadHistory.cpp:122
void BGSSaveLoadHistory_AddNote(uint64_t, uint64_t);

void BGSSaveLoadHistory_AddHistory(uint64_t self,int64_t *apHistory)

{

  int64_t index;

  uint64_t value2;

  if (*(uint32_t *)(apHistory + 2) != 0) {

    value2 = (uint64_t)*(uint32_t *)(apHistory + 2);

    index = 0;

    do {

      BGSSaveLoadHistory_AddNote((uint64_t)(self),(uint64_t)(*(uint64_t *)(*apHistory + index)));

      index = index + 8;

      value2 = value2 - 1;

    } while (value2 != 0);

  }

  return;

}

// @f4 0x140cea0a0  game/savegame/BGSSaveLoadHistory.cpp:133
// The note array: a heap-allocated block plus its element count.
struct NoteArray {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Swap the backing store of two note arrays.  // src: PDB 1.10.155
void BGSSaveLoadHistory_Swap(NoteArray* self, NoteArray* arRhs)
{
    std::swap(arRhs->iSize, self->iSize);
    std::swap(arRhs->allocator.capacity, self->allocator.capacity);
    std::swap(arRhs->allocator.data, self->allocator.data);
}

// @f4 0x140cea0d0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_char_BSTArrayHeapAllocator {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_char_BSTArrayHeapAllocator(PointerArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_char_BSTArrayHeapAllocator

// @f4 0x140cea110  bscore/bstarrayalg.h:148
namespace ns_ClearArrayOfArrays_char_BSTArrayHeapAllocator {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct OwnedBuffer;

struct BufferArray
{
    OwnedBuffer** buffers;
    size_t storageCapacity;
    uint32_t count;

    OwnedBuffer** Begin() const
    {
        return count == 0 ? 0 : buffers;
    }

    OwnedBuffer** End() const
    {
        return count == 0 ? 0 : buffers + count;
    }

    void ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool releaseArray);
};

void BSTArrayHeapAllocator_Deallocate(BufferArray* array);

void BufferArray::ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool abFreeMemory)
{
    OwnedBuffer** cursor = Begin();
    OwnedBuffer** end = End();
    for (; cursor != end; ++cursor)
        ReleaseStorage(*cursor);

    if (buffers)
    {
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_ClearArrayOfArrays_char_BSTArrayHeapAllocator

// @f4 0x140cea200  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_char {
// BSTArray_ForEach_char: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    uint32_t BSTArray_ForEach_char();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::BSTArray_ForEach_char()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_char

// @f4 0x140cea290  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory

// @f4 0x140cea2d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory

// @f4 0x140cea360  bscore/bstarrayalg.h:125
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayDeleteArrayElements_char_operator_call(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    return 1;
}

// @f4 0x140cea3b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_BGSSaveLoadHistory {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_char_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_BGSSaveLoadHistory

// @f4 0x140cea410  bscore/BSTArray.inl:731
namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_BGSSaveLoadHistory {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_BGSSaveLoadHistory

// @f4 0x140cea450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_BGSSaveLoadHistory {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CharPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_BGSSaveLoadHistory

// @f4 0x140cea4c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_char_BSTArrayHeapAllocator_MoveItems_BGSSaveLoadHistory {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CharPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_MoveItems_BGSSaveLoadHistory

// @f4 0x140cea500  bscore/BSTArray.inl:1146
void BSTArray_char_BSTArrayHeapAllocator_RemoveFast_BGSSaveLoadHistory(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140cea560  bscore/BSTArray.inl:451
namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BGSSaveLoadHistory {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BGSSaveLoadHistory(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BGSSaveLoadHistory(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BGSSaveLoadHistory
