// Functions of shared/formcomponents/TESFileContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140150960  shared/formcomponents/TESFileContainer.cpp:94
namespace ns_TESFileArray_GetFileArrayByIndex {
extern uint32_t ArrayA_iSize;
extern uint64_t ArrayA;

uint64_t TESFileArray_GetFileArrayByIndex(uint64_t aucIndex)
{
    const uint32_t value1 = ArrayA_iSize;
    if (!(static_cast<uint32_t>(static_cast<uint8_t>(aucIndex)) >= value1)) {
        const uint64_t value2 = ArrayA;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(aucIndex))) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_TESFileArray_GetFileArrayByIndex

// @f4 0x140150990  shared/formcomponents/TESFileContainer.cpp:102
extern uint32_t ArrayA_iSize;
extern void** ArrayA;

uint32_t TESFileArray_GetIndexOf(void* object)
{
    uint32_t count = ArrayA_iSize;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        void** entries = ArrayA;
        do
        {
            if (found != -1)
                break;
            if (*entries == object)
                found = (int)index;
            ++index;
            ++entries;
        } while (index < count);
    }
    return found == -1 ? 0xffu : (uint32_t)found;
}

// @f4 0x1401509d0  shared/formcomponents/TESFileContainer.cpp:50
namespace ns_TESFileArray_Add {
class TESFile;
class MemoryManager;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
struct FilePool : BSTArrayHeapAllocator, BSTArrayBase {};
extern FilePool ArrayA;

template <class T> class BSStaticArray {
public:
  T *data;
  unsigned size;
};

class TESFileArray : public BSStaticArray<TESFile *> {
  TESFileArray(const BSStaticArray<TESFile *> &arArray, TESFile *apFile) throw();

public:
  static void *operator new(size_t aSize) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
  static void operator delete(void *) throw();

protected:
  const TESFileArray *Add(TESFile *apFile) const;
};

// src: PC_PDB_2019 0x1401509d0
const TESFileArray *TESFileArray::Add(TESFile *apFile) const {
  unsigned count = size;
  unsigned pos = 0;
  while (pos < count && data[pos] != apFile)
    ++pos;
  if (pos != count)
    return this;
  TESFileArray *found = 0;
  TESFileArray **entries = static_cast<TESFileArray **>(ArrayA.data);
  for (unsigned i = 0; !found && i < ArrayA.size; ++i) {
    TESFileArray *item = entries[i];
    bool same = item->size - 1 == count;
    unsigned j = 0;
    for (; same && j < count; ++j)
      same = item->data[j] == data[j];
    if (same)
      same = item->data[j] == apFile;
    if (same)
      found = item;
  }
  if (!found) {
    found = new TESFileArray(*this, apFile);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&ArrayA);
    unsigned index = ArrayA.AddUninitialized(allocator, ArrayA.capacity, sizeof(found));
    if (index != -1)
      new (static_cast<TESFileArray **>(ArrayA.data) + index) TESFileArray *(found);
  }
  return found;
}
}   // namespace ns_TESFileArray_Add

// @f4 0x140150de0  shared/formcomponents/TESFileContainer.cpp:211
// Elements of the source array are game objects carrying a flag at +0x334,
// tested by TESFile_GetMaster.
struct SourceObject;

// Layout of the input container: pointer array at +0, element count at +8.
struct SourceArray {
    SourceObject** objects;
    uint32_t count;
};

// A temporary array built on the stack while the filtered elements are gathered.
struct TempArray {
    void** data;
    void** cur;
    uint32_t capacity;
};

extern "C" {
bool TESFile_GetMaster(SourceObject* obj);
void* TESFileArray_GetOrCreate(void** items, uint32_t count);
void MemoryManager_AutoScrapBuffer_ctor_uint64(void*** out, uint64_t byteCount, uint32_t itemSize);
void MemoryManager_AutoScrapBuffer_dtor(void*** holder);
}

// TESFileArray_RemoveNonMasters: collects the flagged objects of the input array and returns the
// interned array object for the collected set (or null when nothing qualified).
void* TESFileArray_RemoveNonMasters(SourceArray* self)
{
    uint32_t n = self->count;
    if (n != 0) {
        TempArray temp;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&temp.data, (uint64_t)n * 8u, 8u);
        temp.cur = temp.data;
        temp.capacity = n;

        void* result = nullptr;
        uint32_t kept = 0;
        for (uint32_t i = 0; i < self->count; ++i) {
            SourceObject* obj = self->objects[i];
            if (obj != nullptr && TESFile_GetMaster(obj))
                temp.cur[kept++] = obj;
        }

        if (kept != 0)
            result = TESFileArray_GetOrCreate(temp.cur, kept);
        MemoryManager_AutoScrapBuffer_dtor(&temp.data);
        return result;
    }
    return self;
}

// @f4 0x140150ec0  shared/formcomponents/TESFileContainer.cpp:83
namespace ns_TESFileArray_AddNew {
class TESFile;
void TESFileArray_GetOrCreate(void* const* item, uint32_t count);

void TESFileArray_AddNew(void* apFile)
{
    TESFileArray_GetOrCreate(&apFile, 1);
}
}   // namespace ns_TESFileArray_AddNew

// @f4 0x140150ef0  shared/formcomponents/TESFileContainer.cpp:252
// Reasoned: BSTArray-style find: the index of the pointer, or the count when absent.
struct TESFileArray_IndexInArray_Array
{
    uint32_t TESFileArray_IndexInArray(void* value) const;

    void**   data;  // 0x00
    uint32_t count; // 0x08
};

uint32_t TESFileArray_IndexInArray_Array::TESFileArray_IndexInArray(void* value) const
{
    uint32_t i = 0;
    for (; i < count; ++i)
    {
        if (data[i] == value)
            break;
    }
    return i;
}

// @f4 0x140150f20  shared/formcomponents/TESFileContainer.cpp:187
namespace ns_TESFileArray_ctor_BSStaticArray {
// TESFileArray constructor: copy a file array and optionally append one file.

class TESFile;

template <class T>
class BSStaticArray {
public:
    void SetSize(uint32_t newSize);
    T* data;
    uint32_t size;
};

class TESFileArray : public BSStaticArray<TESFile*> {
};

TESFileArray* TESFileArray_ctor_BSStaticArray(TESFileArray* self, BSStaticArray<TESFile*>* arArray, TESFile* apEnd)
{
    self->data = 0;
    self->size = 0;
    uint32_t newSize = arArray->size + (apEnd ? 1 : -1);
    self->SetSize(newSize);
    uint32_t i = 0;
    for (; i < arArray->size; ++i) {
        if (i >= newSize)
            break;
        self->data[i] = arArray->data[i];
    }
    if (apEnd)
        self->data[i] = apEnd;
    return self;
}
}   // namespace ns_TESFileArray_ctor_BSStaticArray

// @f4 0x140150fc0  shared/formcomponents/TESFileContainer.cpp:172
namespace ns_TESFileArray_ctor_uint {
extern "C" void BSStaticArray_TESFile_AllocateElements(void* self);

struct TESFileArray {
    void* pElements;
    uint32_t uiNumElements;
};

extern "C" TESFileArray* TESFileArray_ctor_uint(TESFileArray* self, uint64_t* appFileA, uint32_t auiSize)
{
    self->pElements = nullptr;
    self->uiNumElements = auiSize;
    BSStaticArray_TESFile_AllocateElements(self);
    if (self->uiNumElements > 0) {
        uint32_t i = 0;
        do {
            uint64_t* dst = static_cast<uint64_t*>(self->pElements);
            dst[i] = appFileA[i];
            ++i;
        } while (i < self->uiNumElements);
    }
    return self;
}
}   // namespace ns_TESFileArray_ctor_uint

// @f4 0x1401510c0  shared/formcomponents/TESFileContainer.cpp:297
namespace ns_TESFileArray_WouldEqual {
struct TESFile;

struct TESFileArray {
    TESFile** data;
    uint32_t size;

    bool WouldEqual(const TESFileArray& arArray, TESFile* apLast) const;
};

// src: PC_PDB_2019 0x1401510c0
bool TESFileArray::WouldEqual(const TESFileArray& arArray, TESFile* apLast) const
{
    uint32_t otherSize = arArray.size;
    bool equal = (size - 1 == otherSize);
    uint32_t index = 0;
    if (equal) {
        while (equal && index < otherSize) {
            equal = (data[index] == arArray.data[index]);
            ++index;
        }
        if (equal) {
            equal = (data[index] == apLast);
        }
    }
    return equal;
}
}   // namespace ns_TESFileArray_WouldEqual

// @f4 0x140151330  shared/formcomponents/TESFileContainer.cpp:369
namespace ns_TESFileContainer_KillAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct OwnedBuffer {
    void* data;
};

struct BufferArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BufferArray ArrayA;

// Frees every buffer in the global list and empties it.
void TESFileContainer_KillAll() {
    for (uint32_t i = 0; i < ArrayA.base.size; ++i) {
        OwnedBuffer* buffer = static_cast<OwnedBuffer**>(ArrayA.allocator.data)[i];
        if (buffer) {
            void* data = buffer->data;
            if (data) {
                GetMemoryManager().Deallocate(data, false);
                buffer->data = 0;
            }
            GetMemoryManager().Deallocate(buffer, false);
        }
    }
    if (ArrayA.allocator.data) {
        ArrayA.allocator.Deallocate();
        ArrayA.base.size = 0;
    }
}
}   // namespace ns_TESFileContainer_KillAll

// @f4 0x140151420  shared/formcomponents/TESFileContainer.cpp:384
namespace ns_TESFileContainer_GetMaster {
struct ArrayOwner;

struct TESFileArray {
    void** pElements;
    uint32_t uiNumElements;
};

struct TESFileContainer {
    TESFileArray* pArray;
    void* GetMaster(bool requireMatch);
};

bool TESFile_GetMaster(void* item);

void* TESFileContainer::GetMaster(bool abFirst)
{
    void* found = 0;
    if (pArray != 0) {
        uint32_t index = 0;
        while (index < pArray->uiNumElements) {
            void* item = pArray->pElements[index];
            if (item != 0 && TESFile_GetMaster(item)) {
                found = item;
                if (abFirst)
                    break;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace ns_TESFileContainer_GetMaster

// @f4 0x1401514f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESFileArray {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFileArray*, TESFileArray*>: tells whether two items are the same.
struct TESFileArrayEqualFunctor {
    bool operator()(const TESFileArray* a, const TESFileArray* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFileArray(TESFileArrayPtrArray& arArray, TESFileArray*& arValue, uint32_t aiStartIndex, TESFileArrayEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESFileArray**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFileArray

// @f4 0x140151540  bscore/bstarrayalg.h:220
namespace ns_Find_TESFileArray_BSTArrayHeapAllocator_TESFileArray {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESFileArray_BSTArrayHeapAllocator_TESFileArray(TESFileArrayPtrArray& arArray, TESFileArray*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESFileArray**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFileArray_BSTArrayHeapAllocator_TESFileArray

// @f4 0x140151590  bscore/bsstaticarray.h:129
extern "C" {
    void BSStaticArray_TESFile_AllocateElements(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* BSStaticArray_TESFile_ctor(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    BSStaticArray_TESFile_AllocateElements(self, unk_arg1);
    return self;
}

// @f4 0x1401515d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESFileArray_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_ctor

// @f4 0x1401515f0  shared/formcomponents/TESFileContainer.cpp:35
namespace ns_TESFileTempArray_ctor {
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(void* self, uint64_t size, uint32_t align);

struct TESFileTempArray {
    void* Buffer;
    void* ppFileA;
    uint32_t uiSize;
    uint32_t unk14;
};

extern "C" TESFileTempArray* TESFileTempArray_ctor(TESFileTempArray* self, uint32_t auiSize)
{
    MemoryManager_AutoScrapBuffer_ctor_uint64(self, static_cast<uint64_t>(auiSize) << 3, 8);
    void* data = self->Buffer;
    self->uiSize = auiSize;
    self->ppFileA = data;
    return self;
}
}   // namespace ns_TESFileTempArray_ctor

// @f4 0x140151630  bscore/bsstaticarray.h:136
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_TESFile_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}

// @f4 0x140151690  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_dtor {
struct TESFileArray;  // TESFileArray
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESFileArray_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFileArrayPtrArray::BSTArray_TESFileArray_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_dtor

// @f4 0x1401516d0
namespace ns_TESFileArray_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESFileArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_TESFileArray_dtor

// @f4 0x140151790
namespace ns_TESFileArray_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct TESFileArray {
    void* pElements;
};

extern "C" TESFileArray* TESFileArray_scalar_deleting_dtor(TESFileArray* self, uint32_t flags)
{
    void* node = self->pElements;
    if (node != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        self->pElements = nullptr;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESFileArray_scalar_deleting_dtor

// @f4 0x140151830  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_Add {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_TESFileArray_BSTArrayHeapAllocator_Add(TESFileArray* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFileArrayPtrArray::BSTArray_TESFileArray_BSTArrayHeapAllocator_Add(TESFileArray* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESFileArray*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFileArray**>(data)[index]) TESFileArray*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_Add

// @f4 0x140151890  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_AddUninitialized {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFileArrayPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFileArray*));
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401518d0  bscore/bsstaticarray.h:78
namespace ns_BSStaticArray_TESFile_AllocateElements {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSStaticArray_TESFile_AllocateElements_Struct
{
    void* data;
    uint32_t count;
};

extern "C" void BSStaticArray_TESFile_AllocateElements(BSStaticArray_TESFile_AllocateElements_Struct* self)
{
    uint32_t count = self->count;
    if (count != 0) {
        uint64_t size = static_cast<uint64_t>(count) << 3;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        self->data = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    } else {
        self->data = nullptr;
    }
}
}   // namespace ns_BSStaticArray_TESFile_AllocateElements

// @f4 0x140151940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_Clear {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFileArrayPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_Clear

// @f4 0x140151980  bscore/bsstaticarray.h:95
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_TESFile_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}

// @f4 0x1401519f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESFileArray_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESFileArray_BSTArrayHeapAllocator_DestructItems

// @f4 0x140151a00  bscore/bsstaticarray.h:41
// Returns the pointer stored at the start of the object.
void* BSStaticArray_TESFile_QBase(void** object)
{
    return *object;
}

// @f4 0x140151a10  bscore/bsstaticarray.h:142
namespace ns_BSStaticArray_TESFile_SetSize {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Buffer
{
    void* data;     // 0x00
    int size;       // 0x08

    void BSStaticArray_TESFile_AllocateElements();
    void BSStaticArray_TESFile_SetSize(int newSize);
};

void Buffer::BSStaticArray_TESFile_SetSize(int aiNumElements)
{
    if (aiNumElements != size)
    {
        void* old = data;
        if (old)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            data = 0;
        }
        size = aiNumElements;
        BSStaticArray_TESFile_AllocateElements();
    }
}
}   // namespace ns_BSStaticArray_TESFile_SetSize

// @f4 0x1429abdd0  shared/formcomponents/TESFileContainer.cpp:27
namespace ns_init_ArrayA {
extern unsigned char ArrayA[];
extern unsigned char ArrayA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ArrayA();

void init_ArrayA()
{
    BSTArrayHeapAllocator_ctor(ArrayA);
    BSTArrayBase_ctor(ArrayA_iSize);
    atexit_atonexit(atexit_ArrayA);
}
}   // namespace ns_init_ArrayA

// @f4 0x142b57bb0
namespace ns_atexit_ArrayA {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray ArrayA;
void BSTArray_TESFileArray_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d36a0 at exit: its elements, its block, then the base and the allocator.
void atexit_ArrayA()
{
    if (ArrayA.allocator.data) {
        BSTArray_TESFileArray_BSTArrayHeapAllocator_DestructItems(&ArrayA.allocator, 0, ArrayA.base.size);
        ArrayA.allocator.Deallocate();
        ArrayA.base.size = 0;
    }
    BSTArrayBase_dtor(&ArrayA.base);
    BSTArrayHeapAllocator_dtor(&ArrayA.allocator);
}
}   // namespace ns_atexit_ArrayA
