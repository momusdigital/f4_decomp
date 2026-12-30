// Functions of Scaleform/render/Render_RectPacker in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142451280  Scaleform/render/Render_RectPacker.cpp:31
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And4And20And28And30And38And48And50And58And60And70And78And80And88And98AndA0AndA8AndB0AndC0AndC8AndD0AndD8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0x400;
    *reinterpret_cast<uint32_t*>(fields + 4) = 0x400;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 112) = 0;
    *reinterpret_cast<uint64_t*>(fields + 120) = 0;
    *reinterpret_cast<uint64_t*>(fields + 128) = 0;
    *reinterpret_cast<uint64_t*>(fields + 136) = 0;
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
    *reinterpret_cast<uint64_t*>(fields + 160) = 0;
    *reinterpret_cast<uint64_t*>(fields + 168) = 0;
    *reinterpret_cast<uint64_t*>(fields + 176) = 0;
    *reinterpret_cast<uint64_t*>(fields + 192) = 0;
    *reinterpret_cast<uint64_t*>(fields + 200) = 0;
    *reinterpret_cast<uint64_t*>(fields + 208) = 0;
    *reinterpret_cast<uint64_t*>(fields + 216) = 0;
    return fields;
}

// @f4 0x142451310  Scaleform/kernel/sf_arraypaged.h:327
struct Scaleform_ArrayPagedBase_operator_index_NodeType_Item
{
    uint8_t data[0x1c];
};

// Reasoned: a paged array (256 items per page, page table at 0x20); item i.
struct Scaleform_ArrayPagedBase_operator_index_NodeType_Array
{
    Scaleform_ArrayPagedBase_operator_index_NodeType_Item* Scaleform_ArrayPagedBase_operator_index_NodeType(uint64_t index);

    uint8_t               unk00[0x20];
    Scaleform_ArrayPagedBase_operator_index_NodeType_Item** pages; // 0x20
};

Scaleform_ArrayPagedBase_operator_index_NodeType_Item* Scaleform_ArrayPagedBase_operator_index_NodeType_Array::Scaleform_ArrayPagedBase_operator_index_NodeType(uint64_t index)
{
    return &pages[index >> 8][index & 0xff];
}

// @f4 0x142451330  Scaleform/kernel/sf_arraypaged.h:327
struct Scaleform_ArrayPagedBase_operator_index_RectType_Struct
{
    uint8_t unk00;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_operator_index_RectType(Scaleform_ArrayPagedBase_operator_index_RectType_Struct* self, uint64_t rdx)
{
    void** r8_ptr = (void**)self->unk20;
    uint8_t dl = (uint8_t)(rdx & 0xFF);
    uint64_t r9 = rdx >> 8;
    uint64_t rcx = (uint64_t)dl + (uint64_t)dl * 2;

    void* rax = r8_ptr[r9];
    return (void*)((uint8_t*)rax + rcx * 4);
}

// @f4 0x142451350  Scaleform/kernel/sf_allocator.h:270
struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void Scaleform_ConstructorPOD_Scaleform_Render_RectPacker_NodeType_Construct(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}

// @f4 0x142451380  Scaleform/kernel/sf_allocator.h:270
void Scaleform_ConstructorPOD_Scaleform_Render_RectPacker_PackType_Construct(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}

// @f4 0x142451390  Scaleform/kernel/sf_arraypaged.h:236
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftLeftQwordAt10By6(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) << 0x6;
}

// @f4 0x1424513a0  Scaleform/kernel/sf_arraypaged.h:236
namespace ns_Scaleform_ArrayPagedBase_GetCapacity_NodeType {
class ShiftedValueOwner {
public:
    uint64_t Scaleform_ArrayPagedBase_GetCapacity_NodeType() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t value;
};

// Returns the stored value shifted up by one byte.
uint64_t ShiftedValueOwner::Scaleform_ArrayPagedBase_GetCapacity_NodeType() const
{
    return value << 8;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetCapacity_NodeType

// @f4 0x1424513b0  Scaleform/kernel/sf_arraypaged.h:236
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftLeftQwordAt10By4(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) << 0x4;
}

// @f4 0x1424513c0  Scaleform/kernel/sf_arraypaged.h:236
namespace ns_Scaleform_ArrayPagedBase_GetCapacity_RectType {
class ShiftedValueOwner {
public:
    uint64_t Scaleform_ArrayPagedBase_GetCapacity_RectType() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t value;
};

// Returns the stored value shifted up by one byte.
uint64_t ShiftedValueOwner::Scaleform_ArrayPagedBase_GetCapacity_RectType() const
{
    return value << 8;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetCapacity_RectType

// @f4 0x1424513d0  Scaleform/kernel/sf_arraypaged.h:241
struct Obj
{
    char pad00[0x10];
    uint64_t a;     // 0x10
    uint64_t b;     // 0x18
};

uint64_t Scaleform_ArrayPagedBase_GetNumBytes_uint(Obj* self)
{
    return ((self->a * 32) + self->b) * 8;
}

// @f4 0x1424513f0  Scaleform/kernel/sf_arraypaged.h:241
namespace ns_Scaleform_ArrayPagedBase_GetNumBytes_NodeType {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

unsigned __int64 Scaleform_ArrayPagedBase_GetNumBytes_NodeType(Object* apThis)
{

	return ((apThis->u10 * 0x380) + apThis->u18) << 3;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetNumBytes_NodeType

// @f4 0x142451410  Scaleform/kernel/sf_arraypaged.h:241
namespace ns_Scaleform_ArrayPagedBase_GetNumBytes_PackType {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

unsigned __int64 Scaleform_ArrayPagedBase_GetNumBytes_PackType(Object* apThis)
{

	return ((apThis->u10 << 4) + apThis->u18) << 3;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetNumBytes_PackType

// @f4 0x142451430  Scaleform/kernel/sf_arraypaged.h:241
struct Scaleform_ArrayPagedBase_GetNumBytes_RectType_Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t Scaleform_ArrayPagedBase_GetNumBytes_RectType(Scaleform_ArrayPagedBase_GetNumBytes_RectType_Context* self)
{
    uint64_t rax = self->unk10;
    uint64_t rdx = self->unk18;

    rax = (rax + rax * 2);
    rax = (rax << 7) + rdx;
    return (rax << 3);
}

// @f4 0x142451450  Scaleform/render/Render_RectPacker.cpp:35
// The object whose element counts determine the total size.  src: reasoned name
struct SizedObject {
    unsigned char pad00[0x28];  // 0x028
    uint64_t f28;               // 0x028
    uint64_t f30;               // 0x030
    unsigned char pad38[0x18];  // 0x038
    uint64_t f50;               // 0x050
    uint64_t f58;               // 0x058
    unsigned char pad60[0x18];  // 0x060
    uint64_t f78;               // 0x078
    uint64_t f80;               // 0x080
    unsigned char pad88[0x18];  // 0x088
    uint64_t fA0;               // 0x0a0
    uint64_t fA8;               // 0x0a8
    unsigned char padB0[0x18];  // 0x0b0
    uint64_t fC8;               // 0x0c8
    uint64_t fD0;               // 0x0d0
};

// Total size of the object's arrays.  src: reasoned name
uint64_t Scaleform_Render_RectPacker_GetNumBytes(SizedObject* self)
{
    return (16 * (self->f78 + 2 * (self->fC8 + 28 * self->fA0 + 12 * (self->f28 + self->f50)))
            + self->fD0 + self->fA8 + self->f80 + self->f58 + self->f30) * 8;
}

// @f4 0x1424514a0  Scaleform/kernel/sf_arraypaged.h:317
namespace ns_Scaleform_ArrayPagedBase_GetSize_NodeType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayPagedBase_GetSize_NodeType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetSize_NodeType

// @f4 0x1424514b0  Scaleform/kernel/sf_arraypaged.h:317
namespace ns_Scaleform_ArrayPagedBase_GetSize_RectType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayPagedBase_GetSize_RectType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetSize_RectType

// @f4 0x1424514c0  Scaleform/render/Render_RectPacker.cpp:45
namespace ns_Scaleform_Render_RectPacker_Pack {
namespace Scaleform { namespace Render {

extern "C" void Scaleform_ArrayPagedBase_allocatePage_NodeType(void* arr, size_t page);
template <class T, int Shift>
struct ArrayPagedLH {
    void* Reserved;
    size_t Size;
    size_t MaxPages;
    size_t PageSizeCap;
    T** Pages;
    void Clear() { Size = 0; }
    T& operator[](size_t i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }
    void PushBack(const T& v);
    void allocatePage(size_t page);
};
extern "C" void Scaleform_ArrayPagedBase_allocatePage_NodeType(void* arr, size_t page);
extern "C" void Scaleform_ArrayPagedBase_allocatePage_PackType(void* arr, size_t page);

class RectPacker {
public:
    struct RectType { unsigned w, h, id; };
    struct NodeType {
        unsigned Parent[2];
        unsigned w, h;
        int Split[2];
        int Flags;
    };
    struct PackType { unsigned Start, Count; };

    void Pack();
private:
    void packRects(unsigned, unsigned);
    void emitPacked();
public:

    unsigned Width, Height, NumPacked, MinWidth, MinHeight;
    char pad[4];
    ArrayPagedLH<RectType, 8> SrcRects;
    ArrayPagedLH<RectType, 8> PackedRects;
    ArrayPagedLH<PackType, 4> Packs;
    ArrayPagedLH<NodeType, 8> PackTree;
    char rest[224 - 184];
};

extern "C" void Scaleform_Alg_QuickSortSliced_ArrayPagedLH_POD(void* arr, size_t b, size_t e, bool (*cmp)(const RectPacker::RectType&, const RectPacker::RectType&));
extern "C" bool Scaleform_Render_RectPacker_cmpRects(const RectPacker::RectType&, const RectPacker::RectType&);

template <class T, int Shift>
void ArrayPagedLH<T, Shift>::PushBack(const T& v)
{
    size_t page = Size >> Shift;
    if (page >= MaxPages)
        allocatePage(page);
    Pages[page][Size & ((1 << Shift) - 1)] = v;
    Size++;
}

template <> inline void ArrayPagedLH<RectPacker::NodeType, 8>::allocatePage(size_t page) { Scaleform_ArrayPagedBase_allocatePage_NodeType(this, page); }
template <> inline void ArrayPagedLH<RectPacker::PackType, 4>::allocatePage(size_t page) { Scaleform_ArrayPagedBase_allocatePage_PackType(this, page); }

template <class A, class F>
__forceinline void QuickSort(A& arr, F cmp) { Scaleform_Alg_QuickSortSliced_ArrayPagedLH_POD(&arr, 0, arr.Size, cmp); }

// src: PC_PDB_2019 0x1424514c0
void RectPacker::Pack()
{
    PackedRects.Clear();
    Packs.Clear();
    PackTree.Clear();
    if (SrcRects.Size) {
        QuickSort(SrcRects, Scaleform_Render_RectPacker_cmpRects);
        MinWidth = SrcRects[SrcRects.Size - 1].w;
        MinHeight = SrcRects[SrcRects.Size - 1].h;
        NumPacked = 0;
        do {
            unsigned before = NumPacked;
            NodeType n = { { 0, 0 }, Width, Height, { -1, -1 }, -1 };
            PackTree.Clear();
            PackTree.PushBack(n);
            packRects(0, 0);
            if (NumPacked > before) {
                PackType pack;
                pack.Start = (unsigned)PackedRects.Size;
                emitPacked();
                pack.Count = (unsigned)PackedRects.Size - pack.Start;
                Packs.PushBack(pack);
            }
        } while (NumPacked < SrcRects.Size);
    }
}

}}
}   // namespace ns_Scaleform_Render_RectPacker_Pack

// @f4 0x142451650  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_NodeType {
struct NodeType {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct ChunkedList {
    uint64_t unk00;
    uint64_t count;
    uint64_t chunkCount;
    uint64_t unk18;
    NodeType** chunks;
};

void Scaleform_ArrayPagedBase_allocatePage_NodeType(ChunkedList* list, uint64_t chunk);

void Scaleform_ArrayPagedBase_PushBack_NodeType(ChunkedList* self, const NodeType* val)
{
    uint64_t chunk = self->count >> 8;
    if (chunk >= self->chunkCount)
        Scaleform_ArrayPagedBase_allocatePage_NodeType(self, chunk);
    NodeType* slot = self->chunks[chunk] + (uint8_t)self->count;
    *slot = *val;
    ++self->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_NodeType

// @f4 0x1424516d0  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_PackType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_ArrayPagedBase_PushBack_PackType(void* const& item);
};
// Make room for block `block`.
void Scaleform_ArrayPagedBase_allocatePage_PackType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_ArrayPagedBase_PushBack_PackType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_ArrayPagedBase_allocatePage_PackType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_PackType

// @f4 0x142451730  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_NodeType {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_NodeType(void* self, uint64_t index);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_acquireDataPtr_NodeType(Cls* self)
{
    uint64_t index = self->unk08 >> 8;
    if (index >= self->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_NodeType(self, index);
    }
    uint64_t stride = static_cast<uint64_t>(*(reinterpret_cast<uint8_t*>(self) + 8));
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + stride * 0x1C;
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_NodeType

// @f4 0x142451770  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_PackType {
// Scaleform_ArrayPagedBase_allocatePage_PackType grows the page table and allocates the requested page.
void Scaleform_ArrayPagedBase_allocatePage_PackType(void* obj, uint64_t index);

// A paged table: unk08 packs a page index (high bits) and a 16-byte slot (low 4 bits).
struct Scaleform_ArrayPagedBase_acquireDataPtr_PackType_PageTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t** unk20;
};

void* Scaleform_ArrayPagedBase_acquireDataPtr_PackType(Scaleform_ArrayPagedBase_acquireDataPtr_PackType_PageTable* self) {
    uint64_t page = self->unk08 >> 4;
    if (page >= self->unk10)
        Scaleform_ArrayPagedBase_allocatePage_PackType(self, page);
    uint32_t slot = (uint32_t)self->unk08 & 0xfu;
    return &self->unk20[page][slot];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_PackType

// @f4 0x1424517b0  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_NodeType {
// src: reasoned
struct AllocInfo { int flags; };
struct MemoryHeap {
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v9(); virtual void v10();
    virtual void* Realloc(void* p, size_t sz);
    virtual void Free(); virtual void v13();
    virtual void* Alloc(void* owner, size_t sz, AllocInfo* info);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct PagedArr {
    void* pad;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    void** Pages;
};
void Scaleform_ArrayPagedBase_allocatePage_NodeType(PagedArr* a, unsigned __int64 nb)
{
    AllocInfo info;
    if (nb >= a->MaxPages) {
        void* np;
        if (a->Pages) {
            np = Scaleform_Memory_pGlobalHeap->Realloc(a->Pages, a->MaxPages * 8 + 0x200);
        } else {
            info.flags = 2;
            np = Scaleform_Memory_pGlobalHeap->Alloc(a, 0x200, &info);
        }
        a->MaxPages += 0x40;
        a->Pages = (void**)np;
    }
    info.flags = 2;
    a->Pages[nb] = Scaleform_Memory_pGlobalHeap->Alloc(a, 0x1c00, &info);
    a->NumPages++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_NodeType

// @f4 0x142451850  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_PackType {
// src: reasoned names for the allocator interface and its observed operations.
struct MemoryHeap {
    virtual void Operation00() = 0;
    virtual void Operation01() = 0;
    virtual void Operation02() = 0;
    virtual void Operation03() = 0;
    virtual void Operation04() = 0;
    virtual void Operation05() = 0;
    virtual void Operation06() = 0;
    virtual void Operation07() = 0;
    virtual void Operation08() = 0;
    virtual void Operation09() = 0;
    virtual void Operation10() = 0;
    virtual void* Resize(void* memory, size_t bytes) = 0;
    virtual void Operation12() = 0;
    virtual void Operation13() = 0;
    virtual void* Allocate(void* context, size_t bytes, int* alignment) = 0;
};

// src: reasoned name for the global allocator used for blocks and their table.
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned names from the block table's count, capacity, and storage accesses.
struct BlockTable {
    void* allocationContext;
    size_t blockSize;
    size_t count;
    size_t capacity;
    void** blocks;
};

// src: reasoned name for allocating and recording a block at the requested index.
void AllocateTableBlock(BlockTable* table, size_t nb)
{
    int alignment;
    if (nb >= table->capacity) {
        void* storage;
        if (table->blocks) {
            storage = Scaleform_Memory_pGlobalHeap->Resize(table->blocks, table->capacity * 8 + 128);
        } else {
            alignment = 2;
            storage = Scaleform_Memory_pGlobalHeap->Allocate(table, 128, &alignment);
        }
        table->capacity += 16;
        table->blocks = static_cast<void**>(storage);
    }
    alignment = 2;
    table->blocks[nb] = Scaleform_Memory_pGlobalHeap->Allocate(table, 128, &alignment);
    ++table->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_PackType

// @f4 0x1424518f0  Scaleform/render/Render_RectPacker.h:109
namespace ns_Scaleform_Render_RectPacker_cmpRects {
namespace Scaleform { namespace Render {

class RectPacker
{
public:
    struct RectType
    {
        unsigned x;
        unsigned y;
        unsigned id;
    };
};

// src: reasoned name (RectPacker::Pack sorts the rectangles with it: tallest first, then widest)
bool RectGreater(const RectPacker::RectType& a, const RectPacker::RectType& b)
{
    if (b.y != a.y)
        return b.y < a.y;
    return b.x < a.x;
}

} }
}   // namespace ns_Scaleform_Render_RectPacker_cmpRects

// @f4 0x142451910  Scaleform/render/Render_RectPacker.cpp:139
namespace ns_Scaleform_Render_RectPacker_emitPacked {
namespace Scaleform {

template <class T, int Count>
struct AllocatorPagedLH_POD {};

template <class T, unsigned S, unsigned PageSize, class Allocator>
class ArrayPagedBase
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) const { return Pages[i >> S][i & ((1u << S) - 1)]; }
    void PushBack(const T& val)
    {
        size_t pageIdx = Size >> S;
        if (pageIdx >= NumPages)
            allocatePage(pageIdx);
        Pages[pageIdx][Size & ((1u << S) - 1)] = val;
        ++Size;
    }

private:
    void allocatePage(size_t pageIdx);

protected:
    size_t MaxPages;        // 0x00
    size_t Size;            // 0x08
    size_t NumPages;        // 0x10
    size_t Reserved;        // 0x18
    T** Pages;              // 0x20
};

template <class T, unsigned S, unsigned PageSize, int Alloc>
class ArrayPagedLH_POD : public ArrayPagedBase<T, S, PageSize, AllocatorPagedLH_POD<T, Alloc> >
{
};

namespace Render {

class RectPacker
{
public:
    struct RectType
    {
        unsigned int x, y, id;
    };
    struct NodeType
    {
        unsigned int x, y;
        unsigned int pad08, pad0c;
        unsigned int id;
        unsigned int pad14, pad18;
    };
    struct PackType {};

    unsigned int Width;
    unsigned int Height;
    unsigned int NumPacked;
    unsigned int MinWidth;
    unsigned int MinHeight;
    unsigned int pad14;
    ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
    ArrayPagedLH_POD<unsigned int, 6, 64, 2> Failed;

private:
    void emitPacked();
};

// src: PC_PDB_2019 0x142451910
void RectPacker::emitPacked()
{
    for (size_t i = 0; i < PackTree.GetSize(); ++i)
    {
        const NodeType& node = PackTree[i];
        if (node.id != 0xffffffff)
        {
            RectType r;
            r.x = node.x;
            r.y = node.y;
            r.id = node.id;
            PackedRects.PushBack(r);
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_RectPacker_emitPacked

// @f4 0x1424519e0  Scaleform/render/Render_RectPacker.cpp:84
namespace ns_Scaleform_Render_RectPacker_packRects {
namespace Scaleform {
template <class T, unsigned PageShift> class PagedStorage {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index)
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace Render {
class RectPacker {
private:
    struct RectType {
        unsigned w, h, id;
    };

    struct NodeType {
        unsigned x, y, w, h;
        unsigned rectIndex, left, right;
    };

    void packRects(unsigned nodeIndex, unsigned firstRect);
    void splitSpace(unsigned nodeIndex, const RectType& rect);

    enum : unsigned { PackedFlag = 0x80000000u };

    unsigned Width, Height;
    unsigned NumPacked;
    unsigned MinWidth, MinHeight;
    PagedStorage<RectType, 8> Rects;
    PagedStorage<RectType, 8> PackedRects;
    PagedStorage<uint64_t, 4> Packs;
    PagedStorage<NodeType, 8> Nodes;
};

// src: PC_PDB_2019 0x1424519e0
void RectPacker::packRects(unsigned nodeIdx, unsigned start)
{
    NodeType* node = &Nodes[nodeIdx];
    while (node->w >= MinWidth && node->h >= MinHeight) {
        size_t rectIndex = start;
        RectType* rect;
        for (;; ++rectIndex) {
            if (rectIndex >= Rects.GetSize())
                return;
            rect = &Rects[rectIndex];
            if (!(rect->id & PackedFlag) && rect->w <= node->w && rect->h <= node->h)
                break;
        }
        splitSpace(nodeIdx, *rect);
        rect->id |= PackedFlag;
        ++NumPacked;
        start = static_cast<unsigned>(rectIndex);
        packRects(node->left, start);
        nodeIdx = node->right;
        node = &Nodes[nodeIdx];
    }
}
} }
}   // namespace ns_Scaleform_Render_RectPacker_packRects

// @f4 0x142451af0  Scaleform/render/Render_RectPacker.cpp:111
namespace ns_Scaleform_Render_RectPacker_splitSpace {
// src: PC_PDB_2019 0x142451af0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, GetSize, operator[], acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

        unsigned __int64 GetSize() const { return Size; }

        T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, nested types, splitSpace)
        class RectPacker
        {
        public:
            struct RectType
            {
                unsigned int x;
                unsigned int y;
                unsigned int Id;
            };

            struct PackType
            {
                uint8_t unknown000[0x8];
            };

            struct NodeType
            {
                unsigned int x;
                unsigned int y;
                unsigned int Width;
                unsigned int Height;
                unsigned int Id;
                unsigned int Node1;
                unsigned int Node2;
            };

        private:
            void splitSpace(unsigned int nodeIdx, const RectType& rect);

            unsigned int Width;
            unsigned int Height;
            unsigned int NumPacked;
            unsigned int MinWidth;
            unsigned int MinHeight;
            ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
            ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
            ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
            ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
            ArrayPagedLH_POD<unsigned int, 6, 64, 2> Failed;
        };

        void RectPacker::splitSpace(unsigned int nodeIdx, const RectType& rect)
        {
            // the free area is cut in two along the stored rectangle: the part to its right and the part below it
            NodeType& area = PackTree[nodeIdx];
            NodeType node1 = area;
            NodeType node2 = area;

            node1.x += rect.x;
            node1.Height = rect.y;
            node1.Width -= rect.x;
            node2.y += rect.y;
            node2.Height -= rect.y;

            PackTree.PushBack(node1);
            PackTree.PushBack(node2);

            // the node now holds the stored rectangle, with the two new areas as its children
            area.Width = rect.x;
            area.Height = rect.y;
            area.Id = rect.Id;
            area.Node1 = (unsigned int)PackTree.GetSize() - 2;
            area.Node2 = (unsigned int)PackTree.GetSize() - 1;
        }
    }
}
}   // namespace ns_Scaleform_Render_RectPacker_splitSpace
