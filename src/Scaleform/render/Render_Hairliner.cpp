// Functions of Scaleform/render/Render_Hairliner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstddef>
#include <cstdint>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14238e370  Scaleform/kernel/sf_alg.h:564
void Scaleform_Alg_LowerBoundSliced_Hairliner(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_Hairliner(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced_Hairliner(apThis, 0, apThis[1], apA, apB);
}

// @f4 0x14238e390  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_Hairliner {
// A 12-byte element.
struct FanEdgeType
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// A deque-style container: blocks of 16 elements reached through a block map.
struct Deque
{
    uint8_t             unk00[0x20];
    FanEdgeType** map; // 0x20
};

typedef bool (*Less)(const FanEdgeType* element, uint32_t key);

// lower_bound: the first position in [first, last) whose element is not less than the key.
int64_t Scaleform_Alg_LowerBoundSliced_Hairliner(Deque* arr, int64_t start, int64_t end, const uint32_t* val, Less less)
{
    int64_t count = end - start;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t middle = start + half;
        if (less(&arr->map[static_cast<uint64_t>(middle) >> 4][middle & 0xF], *val))
        {
            start = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_Hairliner

// @f4 0x14238e440  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_Hairliner {
struct Object
{
    uint8_t pad0[0x8];
    void* ptr;
};

struct ByVal
{
    ~ByVal() {}
    uint64_t val;
};

uint64_t Scaleform_Alg_QuickSortSliced_Hairliner(Object* obj, int a, void* b, void* c);

uint64_t Scaleform_Alg_QuickSort_Hairliner(Object* arr, void* less, ByVal v)
{
    return Scaleform_Alg_QuickSortSliced_Hairliner(arr, 0, arr->ptr, less);
}
}   // namespace ns_Scaleform_Alg_QuickSort_Hairliner

// @f4 0x14238fa50  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_Render_Hairliner_HorizontalEdgeType {
// A 20-byte value.
struct HorizontalEdgeType
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

// Swaps the two values.
void Scaleform_Alg_Swap_Scaleform_Render_Hairliner_HorizontalEdgeType(HorizontalEdgeType& a, HorizontalEdgeType& b)
{
    HorizontalEdgeType temp = a;
    a = b;
    b = temp;
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_Render_Hairliner_HorizontalEdgeType

// @f4 0x14238faa0  Scaleform/render/render_math2d.h:219
namespace ns_Scaleform_Render_Math2D_TurnRatio_Hairliner {
// Scaleform::Render::Math2D::TurnRatio<OutVertexType,OutVertexType,OutVertexType> // src: PDB 1.10.155
struct OutVertexType
{
    float x;
    float y;
    unsigned int alpha;
};

float Scaleform_Render_Math2D_TurnRatio_Hairliner(const OutVertexType* v1, const OutVertexType* v2, const OutVertexType* v3, float len1, float len2)
{
    float dx1 = v2->x - v1->x;
    float dy1 = v2->y - v1->y;
    float dx2 = v3->x - v2->x;
    float dy2 = v3->y - v2->y;
    float ratio = (dy2 * dy1 + dx2 * dx1) / (len1 * len2 * 2.0f);
    if (dx2 * dy1 > dy2 * dx1)
        ratio = 1.0f - ratio;
    return ratio - 0.5f;
}
}   // namespace ns_Scaleform_Render_Math2D_TurnRatio_Hairliner

// @f4 0x14238fc90  Scaleform/render/Render_Hairliner.cpp:60
namespace ns_Scaleform_Render_Hairliner_ctor {
extern const uint8_t Scaleform_Render_Hairliner_vftable[];

// A list that keeps the allocator it was created with.
struct List
{
    void* allocator;   // 0x00
    void* unk08;       // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
};

// Gives a list its allocator and empties it.
static inline void InitList(List& list, void* allocator)
{
    list.allocator = allocator;
    list.unk08 = 0;
    list.unk10 = 0;
    list.unk18 = 0;
    list.unk20 = 0;
}

// The object this function sets up: an allocator, two tuning values, fifteen lists that keep the allocator and a
// bounding range reset to empty.
struct Hairliner
{
    const void* vtable;          // 0x000
    void* allocator;             // 0x008
    uint32_t unk010;             // 0x010
    float unk014;                // 0x014
    float unk018;                // 0x018
    List unk020;       // 0x020
    List unk048;       // 0x048
    List unk070;       // 0x070
    List unk098;       // 0x098
    uint32_t unk0c0;             // 0x0c0
    List unk0c8;       // 0x0c8
    List unk0f0;       // 0x0f0
    List unk118;       // 0x118
    List unk140;       // 0x140
    List unk168;       // 0x168
    uint64_t unk190;             // 0x190
    float unk198[6];             // 0x198: a range, minimum and maximum
    List unk1b0;       // 0x1b0
    List unk1d8;       // 0x1d8
    List unk200;       // 0x200
    List unk228;       // 0x228
    List unk250;       // 0x250
    List unk278;       // 0x278
};

// Sets up the object with the given allocator.
Hairliner* Scaleform_Render_Hairliner_ctor(Hairliner* self, void* heap)
{
    self->allocator = heap;
    self->unk014 = 0.01f;
    self->unk018 = 0.5f;
    self->vtable = Scaleform_Render_Hairliner_vftable;
    self->unk010 = 0;
    InitList(self->unk020, heap);
    InitList(self->unk048, heap);
    InitList(self->unk070, heap);
    InitList(self->unk098, heap);
    self->unk0c0 = 0;
    InitList(self->unk0c8, heap);
    InitList(self->unk0f0, heap);
    InitList(self->unk118, heap);
    InitList(self->unk140, heap);
    InitList(self->unk168, heap);
    self->unk190 = 0;
    self->unk198[0] = -1.0e30f;
    self->unk198[1] = -1.0e30f;
    self->unk198[2] = 1.0e30f;
    self->unk198[3] = 1.0e30f;
    self->unk198[4] = -1.0e30f;
    self->unk198[5] = -1.0e30f;
    InitList(self->unk1b0, heap);
    InitList(self->unk1d8, heap);
    InitList(self->unk200, heap);
    InitList(self->unk228, heap);
    InitList(self->unk250, heap);
    InitList(self->unk278, heap);
    return self;
}
}   // namespace ns_Scaleform_Render_Hairliner_ctor

// @f4 0x14238fef0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x14238ff10  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner_2 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x14238ff30  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner

// @f4 0x14238ff50  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner_2 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_FanEdgeType_16_Render_Hairliner_2

// @f4 0x14238ff70  Scaleform/render/render_containers.h:230
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift2Stride14(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 2] + (index & 0x3) * 5;
}

// @f4 0x14238ff90  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_IntersectionType {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_IntersectionType(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_IntersectionType(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_IntersectionType

// @f4 0x14238ffb0  Scaleform/render/render_containers.h:230
extern "C" uint64_t Scaleform_Render_ArrayPaged_operator_index_Hairliner_MonoChainType_8_Render_Hairliner_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);

    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 5);
}

// @f4 0x14238ffd0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner

// @f4 0x14238fff0  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner_2 {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner_2(char* apThis, unsigned __int64 i)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[i >> 4][i & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_OutVertexType_16_Render_Hairliner_2

// @f4 0x142390010  Scaleform/render/render_containers.h:230
void** Scaleform_Render_ArrayPaged_operator_index_Hairliner_PathType(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}

// @f4 0x142390030  Scaleform/render/render_containers.h:230
struct Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Item
{
    uint8_t data[0x18];
};

// Reasoned: a paged array (16 items per page, page table at 0x20); item i.
struct Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Array
{
    Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Item* Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType(uint64_t index);

    uint8_t               unk00[0x20];
    Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Item** pages; // 0x20
};

Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Item* Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType_Array::Scaleform_Render_ArrayPaged_operator_index_SrcEdgeType(uint64_t index)
{
    return &pages[index >> 4][index & 0xf];
}

// @f4 0x142390050  Scaleform/render/render_containers.h:230
void** Scaleform_Render_ArrayPaged_operator_index_Hairliner_SrcVertexType_16_Render_Hairliner(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}

// @f4 0x142390070  Scaleform/render/render_containers.h:225
void** Scaleform_Render_ArrayPaged_operator_index_Hairliner_SrcVertexType_16_Render_Hairliner_2(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}

// @f4 0x142390090  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_TriangleType {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* Scaleform_Render_ArrayPaged_operator_index_Hairliner_TriangleType(char* apThis, unsigned __int64 i)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[i >> 4][i & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_Hairliner_TriangleType

// @f4 0x1423900b0  Scaleform/render/Render_Hairliner.h:167
namespace ns_Scaleform_Render_Hairliner_CmpScanbeams_operator_call {
namespace Scaleform { namespace Render {

template <class T, unsigned PageShift, unsigned PageSize>
struct ArrayPaged {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    T** pages;

    const T& operator[](size_t index) const {
        return pages[index >> PageShift][index & (PageSize - 1)];
    }
};

class Hairliner {
public:
    struct SrcVertexType {
        float x;
        float y;
    };

    struct CmpScanbeams {
        const ArrayPaged<SrcVertexType, 4, 16>& Ver;
        bool operator()(unsigned int left, unsigned int right) const;
    };
};

// src: PC_PDB_2019 0x1423900b0
bool Hairliner::CmpScanbeams::operator()(unsigned int left, unsigned int right) const
{
    return Ver[left].y < Ver[right].y;
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_CmpScanbeams_operator_call

// @f4 0x1423900f0
namespace ns_Scaleform_Render_Hairliner_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_TessBase_vftable;

struct Hairliner {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
Hairliner *Scaleform_Render_Hairliner_scalar_deleting_dtor(Hairliner *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_TessBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_Hairliner_scalar_deleting_dtor

// @f4 0x142390120  Scaleform/render/Render_Hairliner.h:251
namespace ns_Scaleform_Render_Hairliner_AddVertex {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(void* self, uint64_t count);

struct Hairliner {
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void** unk60;
};

extern "C" void Scaleform_Render_Hairliner_AddVertex(Hairliner* self, float x, float y)
{
    uint64_t rdi = self->unk50 >> 4;
    Hairliner* rbx = reinterpret_cast<Hairliner*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    float pair[2];
    pair[0] = x;
    pair[1] = y;
    if (rdi >= *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x10)) {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(rbx, rdi);
    }
    uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
    void** rcx = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    void* slot = rcx[rdi];
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(slot) + static_cast<uint64_t>(edx) * 8) = rax;
    ++*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace ns_Scaleform_Render_Hairliner_AddVertex

// @f4 0x142390220  Scaleform/render/Render_Hairliner.cpp:64
extern void Scaleform_Render_LinearHeap_ClearAndRelease(void* owner);

struct BoundsTableEntry {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void Reset()
    {
        unk18 = 0;
        unk10 = 0;
        unk08 = 0;
        unk20 = 0;
    }
};

struct BoundsTable {
    void* vtable;
    void* owner;
    char pad10[0x10];
    BoundsTableEntry entriesA[4];
    int unkC0;
    BoundsTableEntry entriesB[5];
    void* unk190;
    char pad198[0x8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    BoundsTableEntry entriesC[6];
};

// src: no supportable name found (no RTTI, strings or named callers); clears every entry and the bounds, then hands off to the owner
void Scaleform_Render_Hairliner_Clear(BoundsTable* set)
{
    for (int i = 0; i < 4; ++i) {
        set->entriesA[i].Reset();
    }
    set->unkC0 = 0;
    for (int i = 0; i < 5; ++i) {
        set->entriesB[i].Reset();
    }
    set->unk190 = 0;
    for (int i = 0; i < 6; ++i) {
        set->entriesC[i].Reset();
    }
    set->minX = 1e30f;
    set->minY = 1e30f;
    set->maxX = -1e30f;
    set->maxY = -1e30f;
    Scaleform_Render_LinearHeap_ClearAndRelease(set->owner);
}

// @f4 0x1423903f0  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x142390410  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_FanEdgeType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_FanEdgeType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_FanEdgeType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_FanEdgeType

// @f4 0x142390430  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_HorizontalEdgeType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_HorizontalEdgeType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_HorizontalEdgeType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_HorizontalEdgeType

// @f4 0x142390450  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_IntersectionType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_IntersectionType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_IntersectionType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_IntersectionType

// @f4 0x142390470  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner_2 {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner_2();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner_2()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x142390490  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_OutVertexType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_OutVertexType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_OutVertexType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_OutVertexType

// @f4 0x1423904b0  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_PathType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_PathType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_PathType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_Hairliner_PathType

// @f4 0x1423904d0  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_SrcEdgeType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_SrcEdgeType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_SrcEdgeType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_SrcEdgeType

// @f4 0x1423904f0  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_SrcVertexType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_SrcVertexType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_SrcVertexType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_SrcVertexType

// @f4 0x142390510  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_TriangleType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_TriangleType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_TriangleType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_TriangleType

// @f4 0x142390530  Scaleform/render/Render_Hairliner.cpp:209
namespace ns_Scaleform_Render_Hairliner_ClosePath {
struct RingDeque;
void Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(RingDeque* self, uint64_t block);

struct RingDeque
{
    const uint64_t& At(uint64_t index) const
    {
        return map[index >> 4][index & 0xf];
    }

    void PushBack(const uint64_t& value)
    {
        uint64_t block = size >> 4;
        if (block >= blockCount)
            Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(this, block);
        map[block][size & 0xf] = value;
        ++size;
    }

    void* pad00;
    uint64_t size;              // 0x08
    uint64_t blockCount;        // 0x10
    void* pad18;
    uint64_t** map;             // 0x20
};

struct Hairliner
{
    char pad00[0x48];
    RingDeque entries;    // 0x48
    char pad70[0xc0 - 0x70];
    uint32_t readIndex;             // 0xc0

    void Scaleform_Render_Hairliner_ClosePath();
};

void Hairliner::Scaleform_Render_Hairliner_ClosePath()
{
    entries.PushBack(entries.At(readIndex));
}
}   // namespace ns_Scaleform_Render_Hairliner_ClosePath

// @f4 0x1423905e0  Scaleform/render/Render_Hairliner.cpp:216
namespace ns_Scaleform_Render_Hairliner_FinalizePath {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423905e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };
public:
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
};
}}
namespace Scaleform { namespace Render {
void Hairliner::FinalizePath(unsigned, unsigned, bool, bool)
{
    if((unsigned)SrcVertices.GetSize() < LastVertex + 2)
    {
        SrcVertices.CutAt(LastVertex);
        return;
    }
    PathType path;
    path.start = LastVertex;
    path.end   = (unsigned)SrcVertices.GetSize() - 1;
    Paths.PushBack(path);
    LastVertex = (unsigned)SrcVertices.GetSize();
}
}}
}   // namespace ns_Scaleform_Render_Hairliner_FinalizePath

// @f4 0x142390670  Scaleform/render/Render_Hairliner.h:137
struct Scaleform_Render_Hairliner_GetLastX_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_Hairliner_GetLastX_Deque
{
    float Scaleform_Render_Hairliner_GetLastX() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    Scaleform_Render_Hairliner_GetLastX_Entry**   map;   // 0x68
};

float Scaleform_Render_Hairliner_GetLastX_Deque::Scaleform_Render_Hairliner_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x1423906a0  Scaleform/render/Render_Hairliner.h:138
struct Scaleform_Render_Hairliner_GetLastY_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_Hairliner_GetLastY_Deque
{
    float Scaleform_Render_Hairliner_GetLastY() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    Scaleform_Render_Hairliner_GetLastY_Entry**   map;   // 0x68
};

float Scaleform_Render_Hairliner_GetLastY_Deque::Scaleform_Render_Hairliner_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x1423906d0  Scaleform/render/Render_Hairliner.cpp:1202
namespace ns_Scaleform_Render_Hairliner_GetMesh {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};

void Scaleform_Render_Hairliner_GetMesh(Object* apThis, void*, Arg2* mesh)
{
	mesh->u4 = 1;
	mesh->u0 = 0;
	mesh->uc = 0;
	mesh->u14 = 0;
	unsigned int u782 = apThis->u78;
	mesh->u18 = u782;
}
}   // namespace ns_Scaleform_Render_Hairliner_GetMesh

// @f4 0x1423906f0  Scaleform/render/Render_Hairliner.h:151
namespace ns_Scaleform_Render_Hairliner_GetMeshCount {
struct Hairliner {
    char m_pad_0x0[0xa0];
    void* m_value;
};

#ifdef __clang__
// TessBase reads a full unsigned count. A bool return only defines AL.
unsigned Scaleform_Render_Hairliner_GetMeshCount(Hairliner*) __asm__("?Scaleform_Render_Hairliner_GetMeshCount@ns_Scaleform_Render_Hairliner_GetMeshCount@@YA_NPEAUHairliner@1@@Z");
unsigned Scaleform_Render_Hairliner_GetMeshCount(Hairliner* self) { return self->m_value != 0; }
#else
bool Scaleform_Render_Hairliner_GetMeshCount(Hairliner* self) { return self->m_value != 0; }
#endif
}   // namespace ns_Scaleform_Render_Hairliner_GetMeshCount

// @f4 0x142390700  Scaleform/render/Render_Hairliner.h:153
namespace ns_Scaleform_Render_Hairliner_GetMeshTriangleCount {
struct Hairliner {
    char m_pad[0xa0];
    int m_value;
};

int Scaleform_Render_Hairliner_GetMeshTriangleCount(Hairliner* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_Hairliner_GetMeshTriangleCount

// @f4 0x142390710  Scaleform/render/Render_Hairliner.h:152
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int Scaleform_Render_Hairliner_GetMeshVertexCount(const Record* record)
{
    return record->unk78;
}

// @f4 0x142390720  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x142390730  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_FanEdgeType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_FanEdgeType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_FanEdgeType

// @f4 0x142390740  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_HorizontalEdgeType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_HorizontalEdgeType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_HorizontalEdgeType

// @f4 0x142390750  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_IntersectionType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_IntersectionType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_IntersectionType

// @f4 0x142390760  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner_2 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x142390770  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_OutVertexType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_OutVertexType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_OutVertexType

// @f4 0x142390780  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_PathType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_PathType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_PathType

// @f4 0x142390790  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_SrcEdgeType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_SrcEdgeType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_SrcEdgeType

// @f4 0x1423907a0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_SrcVertexType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_SrcVertexType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_SrcVertexType

// @f4 0x1423907b0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_TriangleType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Hairliner_TriangleType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Hairliner_TriangleType

// @f4 0x1423907c0  Scaleform/render/Render_Hairliner.cpp:1233
namespace ns_Scaleform_Render_Hairliner_GetTrianglesI16 {
struct TriangleType {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t unk0a;
};

struct Hairliner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TriangleType** blocks;
};

void Scaleform_Render_Hairliner_GetTrianglesI16(Hairliner* object, void* unused, uint16_t* idx, uint32_t start, uint32_t num)
{
    uint32_t i = 0;
    if (num != 0) {
        do {
            uint32_t index = i + start;
            ++i;
            TriangleType* entry = &object->blocks[index >> 4][index & 0xf];
            *idx++ = entry->unk00;
            *idx++ = entry->unk04;
            *idx++ = entry->unk08;
        } while (i < num);
    }
}
}   // namespace ns_Scaleform_Render_Hairliner_GetTrianglesI16

// @f4 0x142390840  Scaleform/render/Render_Hairliner.h:150
namespace ns_Scaleform_Render_Hairliner_GetVertexCount {
struct Hairliner
{
    uint8_t unk00[0x78];
    uint32_t value; // 0x78
};

// Returns the 32-bit field at offset 0x78.
uint32_t Scaleform_Render_Hairliner_GetVertexCount(const Hairliner* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_Hairliner_GetVertexCount

// @f4 0x142390850  Scaleform/render/Render_Hairliner.cpp:1214
namespace ns_Scaleform_Render_Hairliner_GetVertices {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class Hairliner : public TessBase {
public:
    struct OutVertexType {
        float x;
        float y;
        uint32_t alpha;
    };

    LinearHeap* pHeap;
    float Epsilon;
    float IntersectionEpsilon;
    float Width;
    uint8_t unk20[0x50];
    ArrayPaged<OutVertexType, 4, 16> OutVertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x142390850
uint32_t Hairliner::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= OutVertices.GetSize()) {
            break;
        }
        const OutVertexType& v = OutVertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = 1;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_Hairliner_GetVertices

// @f4 0x142390ab0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8_Render_Hairliner {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x142390b10  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_FanEdgeType {
struct FanEdgeType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    FanEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_FanEdgeType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_FanEdgeType(Container* container, FanEdgeType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_FanEdgeType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    FanEdgeType* block = container->blocks[index];
    FanEdgeType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_FanEdgeType

// @f4 0x142390b80  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_HorizontalEdgeType {
struct Elem20 {
    uint32_t d[5];
};

extern "C" void Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(uint64_t* p, uint64_t blockIdx);

struct Table {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCap;
    uint64_t unk18;
    Elem20** pages;
};

void target(Table* self, const Elem20& val) {
    uint64_t block = self->count >> 2;
    if (block >= self->blockCap) {
        Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(&self->unk00, block);
    }
    self->pages[block][self->count & 3] = val;
    ++self->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_HorizontalEdgeType

// @f4 0x142390c00  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_IntersectionType {
struct IntersectionType
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    IntersectionType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType(Container* container, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_Hairliner_IntersectionType(Container* container, IntersectionType* val)
{
    uint64_t blockIndex = container->count >> 4;
    if (blockIndex >= container->capacity)
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType(container, blockIndex);
    uint32_t slot = (uint32_t)container->count & 0xf;
    IntersectionType* block = container->blocks[blockIndex];
    IntersectionType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown008 = val->unknown008;
    dest->unknown010 = val->unknown010;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_IntersectionType

// @f4 0x142390c70  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8_Render_Hairliner_2 {
// Scaleform's paged array: appends one element of the hairliner's monotone chains, allocating the page the new
// element falls into first when that page does not exist yet (pages of 16 elements).
// Names from the PDB (src: PDB 1.10.155): ArrayPaged with PushBack, allocPage (in a comment) and its members,
// Hairliner::MonoChainType and its members, SrcEdgeType, LinearHeap. Compared with the Scaleform GFx 4.4 source as a
// private reference; no text from it. The types are private stand-ins.

namespace Scaleform { namespace Render {

class LinearHeap;   // src: PDB 1.10.155

class Hairliner
{
public:
    struct SrcEdgeType;   // src: PDB 1.10.155

    // src: PDB 1.10.155 (members)
    struct MonoChainType
    {
        SrcEdgeType* edge;
        float        ySort;
        float        xb;
        float        xt;
        unsigned     flags;
        unsigned     prevVertex;
    };
};

// src: PDB 1.10.155 (class, members and functions)
template <class T, int ShiftBits, int PointerGrowth>
class ArrayPaged
{
public:
    enum
    {
        PageShiftCount  = ShiftBits,
        ElementsPerPage = 1 << ShiftBits,
        IndexInPageMask = ElementsPerPage - 1
    };

    void PushBack(const T& val);
    void allocPage(size_t pageIndex);   // allocPage (src: PDB 1.10.155)

    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

template <>
void ArrayPaged<Hairliner::MonoChainType, 4, 8>::PushBack(const Hairliner::MonoChainType& val)
{
    size_t pageIndex = Size >> PageShiftCount;
    if (pageIndex >= NumPages)
        allocPage(pageIndex);
    Pages[pageIndex][Size & IndexInPageMask] = val;
    ++Size;
}

}}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x142390cf0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_OutVertexType {
struct OutVertexType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    OutVertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_OutVertexType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_OutVertexType(Container* container, OutVertexType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_OutVertexType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    OutVertexType* block = container->blocks[index];
    OutVertexType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_OutVertexType

// @f4 0x142390d60  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_PathType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_Hairliner_PathType(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_Hairliner_PathType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_PathType

// @f4 0x142390dc0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_SrcEdgeType {
struct SrcEdgeType
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    SrcEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType(Container* container, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_SrcEdgeType(Container* container, SrcEdgeType* val)
{
    uint64_t blockIndex = container->count >> 4;
    if (blockIndex >= container->capacity)
        Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType(container, blockIndex);
    uint32_t slot = (uint32_t)container->count & 0xf;
    SrcEdgeType* block = container->blocks[blockIndex];
    SrcEdgeType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown008 = val->unknown008;
    dest->unknown010 = val->unknown010;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_SrcEdgeType

// @f4 0x142390e30  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_SrcVertexType {
// A segmented array of pointers: 16 items per block.
struct BlockList {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Scaleform_Render_ArrayPaged_PushBack_Hairliner_SrcVertexType(void* const& item);
};
// Make room for block `block`.
void Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(BlockList* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList::Scaleform_Render_ArrayPaged_PushBack_Hairliner_SrcVertexType(void* const& val)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(this, block);
    }
    blocks[block][count & 0xf] = val;
    ++count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_SrcVertexType

// @f4 0x142390e90  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_TriangleType {
struct TriangleType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    TriangleType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_Hairliner_TriangleType(Container* container, TriangleType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    TriangleType* block = container->blocks[index];
    TriangleType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Hairliner_TriangleType

// @f4 0x142390f00  Scaleform/render/Render_Hairliner.cpp:93
namespace ns_Scaleform_Render_Hairliner_SetToleranceParam {
struct ToleranceParams;
struct Hairliner;

struct ToleranceParams
{
	unsigned int Epsilon;
	char pad04[0x8];
	unsigned int IntersectionEpsilon;
};

struct Hairliner
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
    void SetToleranceParam(ToleranceParams* apArg1);
};

void Hairliner::SetToleranceParam(ToleranceParams* param)
{
	u10 = param->Epsilon;
	unsigned int v0 = param->IntersectionEpsilon;
	u14 = v0;
}
}   // namespace ns_Scaleform_Render_Hairliner_SetToleranceParam

// @f4 0x142390f10  Scaleform/render/Render_Hairliner.cpp:1167
namespace ns_Scaleform_Render_Hairliner_StretchTo {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::StretchTo
// src: PC_PDB_2019 0x142390f10

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                  M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    inline Matrix2x4(const Matrix2x4& m);

    void SetInverse(const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);

    inline Matrix2x4& SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                                    T dstX1, T dstY1, T dstX2, T dstY2)
    {
        T src[6];
        T dst[6];
        src[0] = srcX1; src[1] = srcY1;
        src[2] = srcX2; src[3] = srcY1;
        src[4] = srcX2; src[5] = srcY2;
        dst[0] = dstX1; dst[1] = dstY1;
        dst[2] = dstX2; dst[3] = dstY1;
        dst[4] = dstX2; dst[5] = dstY2;
        return SetParlToParl(src, dst);
    }
    inline Matrix2x4& Invert()
    {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

template<class T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4& m)
{
    M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
}

typedef Matrix2x4<float> Matrix2F;

class LinearHeap;

template<class T, int SHIFT, int PTRS>
class ArrayPaged
{
public:
    enum { PageSize = 1 << SHIFT, Mask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i)
    {
        return Pages[i >> SHIFT][i & Mask];
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void Dummy1() {}
    virtual void Dummy2() {}
    virtual void Dummy3() {}
    virtual void Dummy4() {}
    virtual void Dummy5() {}
    virtual void Dummy6() {}
    virtual void Dummy7() {}
    virtual void Dummy8() {}
    virtual void Dummy9() {}
    virtual void Dummy10() {}
    virtual void Dummy11() {}
    virtual void Dummy12() {}
    virtual void Dummy13() {}
    virtual void Dummy14() {}
    virtual void Dummy15() {}
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2) = 0;
};

class Hairliner : public TessBase
{
public:
    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);

    char pad0[8 + 0x70 - 8 - 8];
    ArrayPaged<OutVertexType, 4, 16> OutVertices;
    char pad1[0x1a0 - 0x70 - 40];
    CoordType MinX, MinY, MaxX, MaxY;
};

static const CoordType MinCoord = -1e30f;
static const CoordType MaxCoord =  1e30f;

Matrix2F Hairliner::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2F m;
    UPInt i;
    if (MinX >= MaxX || MinY >= MaxY)
    {
        MinX = MaxCoord;
        MinY = MaxCoord;
        MaxX = MinCoord;
        MaxY = MinCoord;
        for (i = 0; i < OutVertices.GetSize(); ++i)
        {
            OutVertexType v = OutVertices[i];
            if (v.x < MinX) MinX = v.x;
            if (v.y < MinY) MinY = v.y;
            if (v.x > MaxX) MaxX = v.x;
            if (v.y > MaxY) MaxY = v.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY)
    {
        m.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (i = 0; i < OutVertices.GetSize(); ++i)
        {
            OutVertexType& v = OutVertices[i];
            m.Transform(&v.x, &v.y);
        }
        m.Invert();
    }
    return m;
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_StretchTo

// @f4 0x1423911e0  Scaleform/render/Render_Hairliner.cpp:1103
namespace ns_Scaleform_Render_Hairliner_Tessellate {
// src: PC_PDB_2019 0x1423911e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (QuickSortSliced, with its instance's template arguments)
        template <class Container, class Order>
        void QuickSortSliced(Container& items, unsigned __int64 first, unsigned __int64 last, Order before);

        // src: PDB 1.10.155 (QuickSort)
        template <class Container, class Order>
        inline void QuickSort(Container& items, Order before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[], Clear, CutAt)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

            void Clear() { Size = 0; }

            void CutAt(unsigned __int64 newSize)
            {
                if (newSize < Size)
                {
                    Size = newSize;
                }
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, Tessellate, buildGraph, generateContourAA, generateTriangles)
        class Hairliner : public TessBase
        {
        public:
            struct TriangleType;

            // src: PDB 1.10.155 (members, Visited)
            struct FanEdgeType
            {
                enum
                {
                    Visited = 0x80000000U
                };

                unsigned int node1;
                unsigned int node2;
                float slope;
            };

            void Tessellate();

        private:
            void buildGraph();
            void generateContourAA(unsigned int startEdgeIdx);
            void generateTriangles(float width);

            // Hairliner::cmpEdges (src: PDB 1.10.155); the shared map has no name there
            static bool cmpEdges(const FanEdgeType& a, const FanEdgeType& b);

            uint8_t unknown008[0x10];
            float Width;
            uint8_t unknown01c[0x7c];
            ArrayPaged<TriangleType, 4, 16> Triangles;
            uint8_t unknown0c0[0xe0];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
            uint8_t unknown1b0[0xc8];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        // sort the fan edges, drop repeated ones, then trace and fill every contour not yet visited
        void Hairliner::Tessellate()
        {
            // an empty box: the minimum at the top of the coordinate range, the maximum at its bottom
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            Triangles.Clear();

            buildGraph();
            if (FanEdges.GetSize() < 2)
            {
                return;
            }

            Alg::QuickSort(FanEdges, cmpEdges);

            unsigned __int64 n, kept;
            for (n = 1, kept = 1; n < FanEdges.GetSize(); ++n)
            {
                const FanEdgeType& prev = FanEdges[n - 1];
                const FanEdgeType& cur = FanEdges[n];
                if (prev.node1 != cur.node1 || prev.node2 != cur.node2)
                {
                    FanEdges[kept++] = cur;
                }
            }
            FanEdges.CutAt(kept);

            for (n = 0; n < FanEdges.GetSize(); ++n)
            {
                if ((FanEdges[n].node1 & FanEdgeType::Visited) == 0)
                {
                    generateContourAA((unsigned int)n);
                    generateTriangles(-Width);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Hairliner_Tessellate

// @f4 0x1423913a0  Scaleform/render/Render_Hairliner.cpp:1147
namespace ns_Scaleform_Render_Hairliner_Transform {
// src: PC_PDB_2019 0x1423913a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (member)
        template <class Type>
        class Matrix2x4Data
        {
        public:
            Type M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class Type>
        class Matrix2x4 : public Matrix2x4Data<Type>
        {
        public:
            void Transform(Type* x, Type* y) const
            {
                Type oldX = *x;
                Type oldY = *y;
                *x = this->M[0][0] * oldX + this->M[0][1] * oldY + this->M[0][3];
                *y = this->M[1][0] * oldX + this->M[1][1] * oldY + this->M[1][3];
            }
        };

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, unsigned Shift, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            // the page is the index's upper bits, the slot its low Shift bits
            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1u << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members, OutVertexType, Transform)
        class Hairliner
        {
        public:
            struct OutVertexType
            {
                float x;
                float y;
                unsigned int alpha;
            };

            void Transform(const Matrix2x4<float>& m);

            uint8_t unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            uint8_t unknown098[0x108];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
        };

        // every output vertex through the matrix, with the bounds grown around the moved points
        void Hairliner::Transform(const Matrix2x4<float>& m)
        {
            // the bounds start inverted at plus and minus 1e30
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            for (unsigned __int64 n = 0; n < OutVertices.GetSize(); ++n)
            {
                OutVertexType& vertex = OutVertices[n];
                m.Transform(&vertex.x, &vertex.y);
                if (vertex.x < MinX) MinX = vertex.x;
                if (vertex.y < MinY) MinY = vertex.y;
                if (vertex.x > MaxX) MaxX = vertex.x;
                if (vertex.y > MaxY) MaxY = vertex.y;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Hairliner_Transform

// @f4 0x1423914d0  Scaleform/render/Render_Hairliner.cpp:480
namespace ns_Scaleform_Render_Hairliner_addEventVertex_SrcVertexType {
struct SrcVertexType { float x, y; };
union Slot { float f; int i; };
struct OutVertexType { float x, y; Slot z; };

struct PointDeque {
    char pad0[8];
    unsigned long long count;      // 0x08 within deque (0x78 in owner)
    unsigned long long mapSize;    // 0x10
    char pad1[8];
    OutVertexType** map;               // 0x20
};

struct Hairliner {
    char pad0[0x70];
    PointDeque points;
    char pad1[0x198 - 0x70 - sizeof(PointDeque)];
    float lastX;
    float lastY;
    int addEventVertex(const SrcVertexType* p);
};

extern "C" void Scaleform_Render_ArrayPaged_allocPage_OutVertexType(PointDeque* dq, unsigned long long blockIndex);

inline void PushBack(PointDeque* dq, const OutVertexType& v)
{
    unsigned long long block = dq->count >> 4;
    if (block >= dq->mapSize)
        Scaleform_Render_ArrayPaged_allocPage_OutVertexType(dq, block);
    dq->map[block][(unsigned int)dq->count & 0xf] = v;
    ++dq->count;
}

// Appends a point (with weight 1) if it differs from the last one; returns last index.
int Hairliner::addEventVertex(const SrcVertexType* v1)
{
    if (v1->y != lastY || v1->x != lastX) {
        lastX = v1->x;
        lastY = v1->y;
        OutVertexType v2;
        v2.x = v1->x;
        v2.y = v1->y;
        v2.z.i = 1;
        PushBack(&points, v2);
    }
    return (int)points.count - 1;
}
}   // namespace ns_Scaleform_Render_Hairliner_addEventVertex_SrcVertexType

// @f4 0x1423915a0  Scaleform/render/Render_Hairliner.cpp:495
namespace ns_Scaleform_Render_Hairliner_addEventVertex_MonoChainType {
// src: PC_PDB_2019 0x1423915a0
namespace Scaleform {
namespace Render {

typedef float CoordType;
typedef uint64_t UPInt;

extern "C" void* Scaleform_Render_ArrayPaged_allocPage_OutVertexType(void* hash, uint64_t index);

template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    T& operator [] (UPInt i)
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    const T& operator [] (UPInt i) const
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    UPInt GetSize() const { return Size; }
    void PushBack(const T& val) { *dataPtr() = val; ++Size; }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            ((void (*)(void*, UPInt))Scaleform_Render_ArrayPaged_allocPage_OutVertexType)(this, nb);
        return Pages[nb] + (Size & ((1u << PageSh) - 1));
    }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

class TessBase
{
    void* pad[1];
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };
    struct OutVertexType
    {
        CoordType x, y;
        unsigned alpha;
    };
public:
    struct PathType { unsigned start, end; };
    struct SrcEdgeType
    {
        unsigned lower;
        unsigned upper;
        CoordType slope;
        SrcEdgeType* next;
    };
    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType ySort;
        CoordType xb;
        CoordType xt;
        unsigned flags;
        unsigned prevVertex;
    };
    struct TriangleType { unsigned v1, v2, v3; };
    struct HorizontalEdgeType
    {
        CoordType x1, x2, y;
        unsigned lv, rv;
    };
    enum { EndChainFlag = 1, EventFlag = 2 };
    CoordType calcX(const SrcEdgeType* edge, CoordType y) const;
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforce);
private:
    unsigned addEventVertex(const SrcVertexType& v1);

    void* pHeap;                                   // 0x08
    CoordType Epsilon;                             // 0x10
    CoordType IntersectionEpsilon;                 // 0x14
    CoordType Width;                               // 0x18
    ArrayPaged<PathType, 4, 4> Paths;              // 0x20
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;  // 0x48
    ArrayPaged<OutVertexType, 4, 16> OutVertices;  // 0x70
    ArrayPaged<TriangleType, 4, 16> Triangles;     // 0x98
    unsigned LastVertex;                           // 0xc0
    uint8_t padC4[4];
    ArrayPaged<SrcEdgeType, 4, 16> SrcEdges;       // 0xc8
    ArrayPaged<MonoChainType, 4, 8> MonoChains;    // 0xf0
    ArrayPaged<MonoChainType*, 4, 8> MonoChainsSorted; // 0x118
    ArrayPaged<unsigned, 4, 16> Scanbeams;         // 0x140
    ArrayPaged<HorizontalEdgeType, 2, 4> HorizontalEdges; // 0x168
    unsigned StartHorizontals;                     // 0x190
    unsigned NumHorizontals;                       // 0x194
    CoordType LastX;                               // 0x198
    CoordType LastY;                               // 0x19c
    uint8_t tail[0x260];
};

} // namespace Render
} // namespace Scaleform

typedef Scaleform::Render::Hairliner Hairliner;
typedef Scaleform::Render::Hairliner::SrcVertexType SrcVertex;
typedef Scaleform::Render::Hairliner::SrcEdgeType SrcEdge;
typedef Scaleform::Render::Hairliner::MonoChainType MonoChain;


inline float Hairliner::calcX(const SrcEdge* edge, float y) const
{
    const SrcVertex& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

unsigned int Hairliner::addEventVertex(const MonoChain* mc, float yb, bool enforce)
{
    if (!enforce)
    {
        if ((mc->flags & EventFlag) != 0 && SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);
        else
            return ~0U;
    }
    else
    {
        if ((mc->flags & EndChainFlag) != 0 && SrcVertices[mc->edge->upper].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->upper]);

        if (SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);

        float x = calcX(mc->edge, yb);
        if (yb != LastY)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
        else if (fabsf(x - LastX) > Epsilon)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
    }
    return (unsigned int)OutVertices.GetSize() - 1;
}
}   // namespace ns_Scaleform_Render_Hairliner_addEventVertex_MonoChainType

// @f4 0x142391780  Scaleform/render/Render_Hairliner.cpp:924
namespace ns_Scaleform_Render_Hairliner_addJoin {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::addJoin (Math2D helpers from Render_Math2D.h)
// src: PC_PDB_2019 0x142391780

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

class LinearHeap;

namespace Math2D {
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabs(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}

struct OutVertexType
{
    CoordType x, y;
    unsigned  alpha;
};

struct TriangleType
{
    unsigned v1, v2, v3;
};

class ArrayPagedOut
{
public:
    void PushBack(const OutVertexType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const { return Size; }
    void Scaleform_Render_ArrayPaged_allocPage_OutVertexType(UPInt nb);
private:
    OutVertexType* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_OutVertexType(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap*     pHeap;
    UPInt           Size;
    UPInt           NumPages;
    UPInt           MaxPages;
    OutVertexType** Pages;
};

class ArrayPagedTri
{
public:
    void PushBack(const TriangleType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(UPInt nb);
private:
    TriangleType* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap*    pHeap;
    UPInt          Size;
    UPInt          NumPages;
    UPInt          MaxPages;
    TriangleType** Pages;
};

CoordType Scaleform_Render_Math2D_TurnRatio_Hairliner(const OutVertexType& v1, const OutVertexType& v2, const OutVertexType& v3,
                        CoordType len1, CoordType len2);

class Hairliner
{
public:
    unsigned addJoin(unsigned refVertex,
                     const OutVertexType& v1,
                     const OutVertexType& v2,
                     const OutVertexType& v3,
                     CoordType len1, CoordType len2,
                     CoordType width);
private:
    char            pad0[16];
    CoordType       Epsilon;
    CoordType       IntersectionEpsilon;
    char            pad1[112 - 24];
    ArrayPagedOut   OutVertices;
    ArrayPagedTri   Triangles;
};

unsigned Hairliner::addJoin(unsigned refVertex,
                            const OutVertexType& v1,
                            const OutVertexType& v2,
                            const OutVertexType& v3,
                            CoordType len1, CoordType len2,
                            CoordType width)
{
    CoordType turn = Scaleform_Render_Math2D_TurnRatio_Hairliner(v1, v2, v3, len1, len2);
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = width * (v1.y - v2.y) / len1;
    CoordType dy1 = width * (v2.x - v1.x) / len1;
    CoordType dx2 = width * (v2.y - v3.y) / len2;
    CoordType dy2 = width * (v3.x - v2.x) / len2;
    CoordType xi = v2.x;
    CoordType yi = v2.y;
    OutVertexType o1, o2;
    TriangleType tri;
    unsigned nv = 1;

    o1.alpha = o2.alpha = 0;
    if (fabs(turn) < 0.125f)
    {
        if(len1 > len2) { o1.x = v2.x + dx1; o1.y = v2.y + dy1; }
        else            { o1.x = v2.x + dx2; o1.y = v2.y + dy2; }
        OutVertices.PushBack(o1);
    }
    else
    {
        if (Math2D::Intersection(v1.x + dx1, v1.y + dy1,
                                 v2.x + dx1, v2.y + dy1,
                                 v2.x + dx2, v2.y + dy2,
                                 v3.x + dx2, v3.y + dy2,
                                 &xi, &yi, epsilon))
        {
            CoordType d1 = Math2D::Distance(v2.x, v2.y, xi, yi);
            CoordType lim;

            if(turn > 0)
            {
                lim = ((len1 < len2) ? len1 : len2) / turn;
                if(d1 > lim)
                {
                    o1.x = v2.x + dx1;
                    o1.y = v2.y + dy1;
                    o2.x = v2.x + dx2;
                    o2.y = v2.y + dy2;
                    OutVertices.PushBack(o1);
                    OutVertices.PushBack(o2);
                    nv = 2;
                }
                else
                {
                    o1.x = xi;
                    o1.y = yi;
                    OutVertices.PushBack(o1);
                }
            }
            else
            {
                lim = -width * 4;
                if(d1 <= lim)
                {
                    o1.x = xi;
                    o1.y = yi;
                    OutVertices.PushBack(o1);
                }
                else
                {
                    o1.x = v2.x + dx1 - 2*dy1;
                    o1.y = v2.y + dy1 + 2*dx1;
                    o2.x = v2.x + dx2 + 2*dy2;
                    o2.y = v2.y + dy2 - 2*dx2;
                    OutVertices.PushBack(o1);
                    OutVertices.PushBack(o2);
                    tri.v1 = refVertex;
                    tri.v2 = (unsigned)OutVertices.GetSize() - 2;
                    tri.v3 = (unsigned)OutVertices.GetSize() - 1;
                    Triangles.PushBack(tri);
                    nv = 2;
                }
            }
        }
        else
        {
            o1.x = v2.x + dx1 - dy1;
            o1.y = v2.y + dy1 + dx1;
            o2.x = v2.x + dx2 + dy2;
            o2.y = v2.y + dy2 - dx2;
            OutVertices.PushBack(o1);
            OutVertices.PushBack(o2);
            tri.v1 = refVertex;
            tri.v2 = (unsigned)OutVertices.GetSize() - 2;
            tri.v3 = (unsigned)OutVertices.GetSize() - 1;
            Triangles.PushBack(tri);
            nv = 2;
        }
    }
    return nv;
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_addJoin

// @f4 0x142391df0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 8;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x40);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x142391e90  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_FanEdgeType {
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* self, uint64_t size);
extern "C" void* memcpy_2(void* dst, const void* src, uint64_t size);

struct Cls {
    void* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void Scaleform_Render_ArrayPaged_allocPage_FanEdgeType(Cls* self, uint64_t nb)
{
    uint64_t cap = self->unk18;
    if (nb >= cap) {
        if (self->unk20 != nullptr) {
            void* old = Scaleform_Render_LinearHeap_Alloc(self->unk00, cap << 4);
            uint64_t count = self->unk10;
            void* prev = self->unk20;
            void* dst = old;
            void* rbx = old;
            memcpy_2(dst, prev, count << 3);
            uint64_t newCap = self->unk18;
            self->unk20 = rbx;
            newCap += newCap;
            self->unk18 = newCap;
        } else {
            self->unk18 = 0x10;
            void* p = Scaleform_Render_LinearHeap_Alloc(self->unk00, 0x80);
            self->unk20 = p;
        }
    }
    void* item = Scaleform_Render_LinearHeap_Alloc(self->unk00, 0xc0);
    void** arr = static_cast<void**>(self->unk20);
    arr[nb] = item;
    ++self->unk10;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_FanEdgeType

// @f4 0x142391f30  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType {
struct Allocator;

struct PointerList {
    Allocator* allocator;
    uint64_t field_8;
    uint64_t count;
    uint64_t capacity;
    void** items;
};

extern void* Scaleform_Render_LinearHeap_Alloc(Allocator* allocator, uint64_t size);

void Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(PointerList* list, uint64_t nb)
{
    if (nb >= list->capacity) {
        if (list->items) {
            void** grown = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(list->allocator, list->capacity * 16));
            memcpy(grown, list->items, list->count * 8);
            list->items = grown;
            list->capacity = list->capacity * 2;
        } else {
            list->capacity = 4;
            list->items = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(list->allocator, 0x20));
        }
    }
    list->items[nb] = Scaleform_Render_LinearHeap_Alloc(list->allocator, 0x50);
    list->count++;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType

// @f4 0x142391fd0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x180);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType

// @f4 0x142392070  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner_2 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x8;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x40);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x200);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x142392110  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_OutVertexType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0xc0);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_OutVertexType

// @f4 0x1423921b0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType

// @f4 0x142392250  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x180);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType

// @f4 0x1423922f0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType {
// Allocates size bytes from the block allocator.  src: reasoned name
void* Scaleform_Render_LinearHeap_Alloc(void* allocator, size_t size);

// Holds a null-terminated-by-count table of heap nodes addressed by index.
struct IndexedNodeTable {
    void* allocator;    // +0x00 block allocator the nodes come from
    uint64_t reserved;  // +0x08
    size_t count;       // +0x10 number of occupied slots
    size_t capacity;    // +0x18 number of slots allocated
    void** items;       // +0x20 slot table, each slot points at a node
};

// Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType: returns the node for the given index, growing the slot table and
// allocating the node when the index is past the current capacity.
void Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(IndexedNodeTable* self, size_t nb)
{
    if (nb >= self->capacity)
    {
        if (self->items != nullptr)
        {
            void** items = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(self->allocator, self->capacity * 16));
            memcpy(items, self->items, self->count * 8);
            self->items = items;
            self->capacity *= 2;
        }
        else
        {
            self->capacity = 16;
            self->items = static_cast<void**>(Scaleform_Render_LinearHeap_Alloc(self->allocator, 0x80));
        }
    }

    self->items[nb] = Scaleform_Render_LinearHeap_Alloc(self->allocator, 0x80);
    self->count++;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType

// @f4 0x142392390  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0xc0);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType

// @f4 0x142392430  Scaleform/render/Render_Hairliner.cpp:177
namespace ns_Scaleform_Render_Hairliner_buildEdgeList {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::buildEdgeList
// src: PC_PDB_2019 0x142392430

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    T& Back() { return (*this)[Size - 1]; }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Alg {
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag        = 1 << 0,
        EventFlag           = 1 << 1,
        IntersectionFlag    = 1 << 2
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };

    struct SrcEdgeType
    {
        unsigned     lower;
        unsigned     upper;
        CoordType    slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType    ySort;
        CoordType    xb;
        CoordType    xt;
        unsigned     flags;
        unsigned     prevVertex;
    };

    struct IntersectionType
    {
        MonoChainType* mc1;
        MonoChainType* mc2;
        CoordType y;
    };

    struct HorizontalEdgeType
    {
        CoordType x1;
        CoordType x2;
        CoordType y;
        unsigned  lv;
        unsigned  rv;
    };

    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;

    struct CmpScanbeams
    {
        const SrcVertexArray& Ver;
        CmpScanbeams(const SrcVertexArray& v):Ver(v){}
        bool operator() (unsigned a, unsigned b) const
        {
            return Ver[a].y < Ver[b].y;
        }
    private: void operator=(CmpScanbeams&);
    };

    static bool Scaleform_Render_Hairliner_cmpMonoChains(const MonoChainType* a, const MonoChainType* b);
    static bool Scaleform_Render_Hairliner_cmpHorizontalEdges(const HorizontalEdgeType& a, const HorizontalEdgeType& b);

    void decomposePath(const PathType& path);
    void buildEdgeList(unsigned start, unsigned numEdges, int step);
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);
    void processInterior(CoordType yb);

public:


private:
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;

    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    CoordType                               MaxY;

    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};


void Hairliner::buildEdgeList(unsigned start, unsigned numEdges, int step)
{
    SrcEdgeType e;
    unsigned i;
    unsigned startEdgeIdx = (unsigned)SrcEdges.GetSize();
    for(i = 0; i < numEdges; ++i)
    {
        e.lower = start;
        start  += step;
        e.upper = start;
        const SrcVertexType& v1 = SrcVertices[e.lower];
        const SrcVertexType& v2 = SrcVertices[e.upper];
        e.slope = (v2.x - v1.x) / (v2.y - v1.y);
        e.next  = 0;
        SrcEdges.PushBack(e);
        if(i)
        {
            SrcEdges[SrcEdges.GetSize()-2].next = &SrcEdges.Back();
        }
    }
    MonoChainType mc;
    mc.edge        = &SrcEdges[startEdgeIdx];
    mc.ySort       = SrcVertices[mc.edge->lower].y;
    mc.xb          = SrcVertices[mc.edge->lower].x;
    mc.xt          = mc.edge->slope;
    mc.flags       = 0;
    mc.prevVertex  = ~0U;
    MonoChains.PushBack(mc);
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_buildEdgeList

// @f4 0x142392660  Scaleform/render/Render_Hairliner.cpp:720
namespace ns_Scaleform_Render_Hairliner_buildGraph {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::buildGraph
// src: PC_PDB_2019 0x142392660

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb)
    {
        if(nb >= MaxPages)
        {
            if(Pages)
            {
                T** newPages = (T**)pHeap->Alloc((MaxPages * 2) * sizeof(T*));
                memcpy(newPages, Pages, NumPages * sizeof(T*));
                Pages = newPages;
                MaxPages *= 2;
            }
            else
            {
                Pages = (T**)pHeap->Alloc((MaxPages = PtrPoolInc) * sizeof(T*));
            }
        }
        Pages[nb] = (T*)pHeap->Alloc(PageSize * sizeof(T));
        NumPages++;
    }

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Alg {
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag        = 1 << 0,
        EventFlag           = 1 << 1,
        IntersectionFlag    = 1 << 2
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };

    struct SrcEdgeType
    {
        unsigned     lower;
        unsigned     upper;
        CoordType    slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType    ySort;
        CoordType    xb;
        CoordType    xt;
        unsigned     flags;
        unsigned     prevVertex;
    };

    struct IntersectionType
    {
        MonoChainType* mc1;
        MonoChainType* mc2;
        CoordType y;
    };

    struct HorizontalEdgeType
    {
        CoordType x1;
        CoordType x2;
        CoordType y;
        unsigned  lv;
        unsigned  rv;
    };

    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;

    struct CmpScanbeams
    {
        const SrcVertexArray& Ver;
        CmpScanbeams(const SrcVertexArray& v):Ver(v){}
        bool operator() (unsigned a, unsigned b) const
        {
            return Ver[a].y < Ver[b].y;
        }
    private: void operator=(CmpScanbeams&);
    };

    static bool Scaleform_Render_Hairliner_cmpMonoChains(const MonoChainType* a, const MonoChainType* b);
    static bool Scaleform_Render_Hairliner_cmpHorizontalEdges(const HorizontalEdgeType& a, const HorizontalEdgeType& b);

    void decomposePath(const PathType& path);
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);
    void processInterior(CoordType yb);

public:
    void buildGraph();

private:
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;

    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    CoordType                               MaxY;

    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

void Hairliner::buildGraph()
{
    UPInt i, j;

    if(SrcVertices.GetSize() == 0) return;

    for(i = 0; i < SrcVertices.GetSize(); ++i)
    {
        Scanbeams.PushBack((unsigned)i);
    }
    CmpScanbeams cmpScanbeams(SrcVertices);
    Alg::QuickSort(Scanbeams, cmpScanbeams);

    CoordType y1 = MinCoord;
    for(i = j = 0; i < Scanbeams.GetSize(); ++i)
    {
        SrcVertexType& v2 = SrcVertices[Scanbeams[i]];
        if(v2.y - y1 > fabsf(v2.y) * Epsilon)
        {
            Scanbeams[j++] = Scanbeams[i];
            y1 = v2.y;
        }
        else
        {
            v2.y = y1;
        }
    }
    Scanbeams.CutAt(j);

    for(i = 0; i < Paths.GetSize(); ++i)
    {
        decomposePath(Paths[i]);
    }

    for(i = 0; i < MonoChains.GetSize(); ++i)
        MonoChainsSorted.PushBack(&MonoChains[i]);

    Alg::QuickSort(HorizontalEdges, Scaleform_Render_Hairliner_cmpHorizontalEdges);
    Alg::QuickSort(MonoChainsSorted, Scaleform_Render_Hairliner_cmpMonoChains);

    unsigned sb = 0;
    unsigned mc = 0;
    unsigned he = 0;
    CoordType yb, yt;

    yb = yt = SrcVertices[Scanbeams[0]].y;

    LastX = MinCoord;
    LastY = MinCoord;

    while(sb < Scanbeams.GetSize())
    {
        if(++sb < Scanbeams.GetSize())
        {
            yt = SrcVertices[Scanbeams[sb]].y;
        }

        unsigned startMc = mc;
        while(mc < MonoChainsSorted.GetSize() &&
              MonoChainsSorted[mc]->ySort <= yb) ++mc;

        StartHorizontals = he;
        while(he < HorizontalEdges.GetSize() &&
              HorizontalEdges[he].y <= yb) ++he;

        NumHorizontals = he - StartHorizontals;

        unsigned flags = nextScanbeam(yb, yt, startMc, mc - startMc);

        if(Intersections.GetSize())
        {
            processInterior(yb);
        }
        else
        {
            sweepScanbeam(ActiveChains, yb);
        }

        if(flags & RemoveEdgesFlag)
        {
            unsigned i, pos;
            for(i = pos = 0; i < ActiveChains.GetSize(); ++i)
            {
                MonoChainType* mc = ActiveChains[i];
                if((mc->flags & EndChainFlag) == 0)
                {
                    ActiveChains[pos++] = mc;
                }
            }
            ActiveChains.CutAt(pos);
        }
        yb = yt;
    }
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_buildGraph

// @f4 0x142392bf0  Scaleform/render/Render_Hairliner.cpp:133
namespace ns_Scaleform_Render_Hairliner_cmpEdges {
struct FanEdgeType { unsigned key, unknown; float value; };

int Scaleform_Render_Hairliner_cmpEdges(const FanEdgeType* a, const FanEdgeType* b)
{
    return a->key != b->key ? a->key < b->key : a->value < b->value;
}
}   // namespace ns_Scaleform_Render_Hairliner_cmpEdges

// @f4 0x142392c10  Scaleform/render/Render_Hairliner.cpp:127
namespace ns_Scaleform_Render_Hairliner_cmpHorizontalEdges {
// Same code as 0x142377440 (matched). Original name unknown.

struct HorizontalEdgeType
{
	void* unk00;
	float m_key;

	bool Scaleform_Render_Hairliner_cmpHorizontalEdges(const HorizontalEdgeType& a_other) const;
};

bool HorizontalEdgeType::Scaleform_Render_Hairliner_cmpHorizontalEdges(const HorizontalEdgeType& b) const
{
	return b.m_key > m_key;
}
}   // namespace ns_Scaleform_Render_Hairliner_cmpHorizontalEdges

// @f4 0x142392c20  Scaleform/render/Render_Hairliner.cpp:103
namespace ns_Scaleform_Render_Hairliner_cmpMonoChains {
// Same code as 0x142377450 (matched). Original name unknown.

struct MonoChainType
{
    void* owner;
    float x;
    float y;
    float z;
};

bool Scaleform_Render_Hairliner_cmpMonoChains(const MonoChainType* a, const MonoChainType* b)
{
    if (a->x != b->x)
        return a->x < b->x;
    if (a->y != b->y)
        return a->y < b->y;
    return a->z < b->z;
}
}   // namespace ns_Scaleform_Render_Hairliner_cmpMonoChains

// @f4 0x142392c70  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner

// @f4 0x142392cb0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_FanEdgeType {
struct FanEdgeType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    FanEdgeType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_FanEdgeType(Object* object, uint64_t blockIndex);

FanEdgeType* Scaleform_Render_ArrayPaged_dataPtr_FanEdgeType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_FanEdgeType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    FanEdgeType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_FanEdgeType

// @f4 0x142392d00  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_HorizontalEdgeType {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(void* self, uint64_t index);

struct Cls {
    uint8_t unk00[8];
    uint64_t flags;
    uint64_t count;
    uint8_t unk18[8];
    void** data;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_HorizontalEdgeType(Cls* self)
{
    uint64_t idx = self->flags >> 2;
    if (idx >= self->count) {
        Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(self, idx);
    }
    uint32_t eax = static_cast<uint32_t>(self->flags) & 3;
    uint64_t rcx = static_cast<uint64_t>(eax) * 5;
    void** rdx = self->data;
    uint8_t* rax = static_cast<uint8_t*>(rdx[idx]);
    return rax + rcx * 4;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_HorizontalEdgeType

// @f4 0x142392d50  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_IntersectionType {
struct IntersectionType
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    IntersectionType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType(Object* object, uint64_t blockIndex);

IntersectionType* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_IntersectionType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_IntersectionType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    IntersectionType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_IntersectionType

// @f4 0x142392da0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner_2 {
extern "C" void Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner_2(void* self, uint64_t index);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner_2(Cls* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_MonoChainType_8_Render_Hairliner_2(self, index);
    }
    uint64_t offset = (self->unk08 & 0xF) << 5;
    return reinterpret_cast<void*>(offset + self->unk20[index]);
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_MonoChainType_8_Render_Hairliner_2

// @f4 0x142392de0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_OutVertexType {
struct OutVertexType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    OutVertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_OutVertexType(Object* object, uint64_t blockIndex);

OutVertexType* Scaleform_Render_ArrayPaged_dataPtr_OutVertexType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_OutVertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    OutVertexType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_OutVertexType

// @f4 0x142392e30  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_PathType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_PathType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_PathType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_PathType

// @f4 0x142392e70  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_SrcEdgeType {
// Scaleform_Render_ArrayPaged_dataPtr_SrcEdgeType: returns the slot for the next element of a paged array (16 entries of 24
// bytes per page), adding a page when needed.

struct SrcEdgeType
{
    unsigned char data[0x18];
};

struct PagedArray
{
    SrcEdgeType* Scaleform_Render_ArrayPaged_dataPtr_SrcEdgeType();
    void Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType(unsigned long long a_page);

    void* unk00;
    unsigned long long size;
    unsigned long long pageCount;
    void* unk18;
    SrcEdgeType** pages;
};

SrcEdgeType* PagedArray::Scaleform_Render_ArrayPaged_dataPtr_SrcEdgeType()
{
    unsigned long long page = size >> 4;
    if (page >= pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_SrcEdgeType(page);
    }
    return &pages[page][static_cast<unsigned int>(size) & 0xf];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_SrcEdgeType

// @f4 0x142392ec0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_SrcVertexType {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(PagedStorage* storage, size_t pageIndex);

uint64_t* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_SrcVertexType(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_SrcVertexType(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_SrcVertexType

// @f4 0x142392f00  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_TriangleType {
struct TriangleType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    TriangleType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(Object* object, uint64_t blockIndex);

TriangleType* Scaleform_Render_ArrayPaged_dataPtr_Hairliner_TriangleType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Hairliner_TriangleType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    TriangleType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Hairliner_TriangleType

// @f4 0x142392f50  Scaleform/render/Render_Hairliner.cpp:232
namespace ns_Scaleform_Render_Hairliner_decomposePath {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::decomposePath (forwardMax/reverseMax end tests follow the game)
// src: PC_PDB_2019 0x142392f50

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

class LinearHeap;

struct SrcVertexType { CoordType x, y; };

struct HorizontalEdgeType
{
    CoordType x1;
    CoordType x2;
    CoordType y;
    unsigned  lv;
    unsigned  rv;
};

class ArrayPagedSrc
{
public:
    const SrcVertexType& operator [] (UPInt i) const { return Pages[i >> 4][i & 15]; }
private:
    LinearHeap*    pHeap;
    UPInt          Size;
    UPInt          NumPages;
    UPInt          MaxPages;
    SrcVertexType** Pages;
};

class ArrayPagedU
{
public:
    void PushBack(const unsigned& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(UPInt nb);
private:
    unsigned* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_unsigned_int_4_16_allocPage(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    unsigned**  Pages;
};

class ArrayPagedH
{
public:
    void PushBack(const HorizontalEdgeType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(UPInt nb);
private:
    HorizontalEdgeType* dataPtr()
    {
        UPInt nb = Size >> 2;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_HorizontalEdgeType(nb);
        return Pages[nb] + (Size & 3);
    }
    LinearHeap*          pHeap;
    UPInt                Size;
    UPInt                NumPages;
    UPInt                MaxPages;
    HorizontalEdgeType** Pages;
};

struct PathType
{
    unsigned start, end;
};

class Hairliner
{
public:
    void decomposePath(const PathType& path);
    void buildEdgeList(unsigned idx, unsigned numEdges, int dir);

private:
    inline bool forwardMin(int idx, int start) const;
    inline bool reverseMin(int idx, int end) const;
    inline bool forwardMax(int idx, int end) const;
    inline bool reverseMax(int idx, int start) const;

    char           pad0[72];
    ArrayPagedSrc  SrcVertices;
    char           pad1[320 - 112];
    ArrayPagedU    Scanbeams;
    ArrayPagedH    HorizontalEdges;
};

inline bool Hairliner::forwardMin(int idx, int start) const
{
    CoordType y = SrcVertices[idx].y;
    if(idx <= start) return SrcVertices[idx+1].y > y;
    return SrcVertices[idx-1].y >= y && SrcVertices[idx+1].y > y;
}

inline bool Hairliner::reverseMin(int idx, int end) const
{
    CoordType y = SrcVertices[idx].y;
    if(idx >= end) return SrcVertices[idx-1].y > y;
    return SrcVertices[idx-1].y > y && SrcVertices[idx+1].y >= y;
}

inline bool Hairliner::forwardMax(int idx, int end) const
{
    if(idx >= end) return true;
    return SrcVertices[idx+1].y <= SrcVertices[idx].y;
}

inline bool Hairliner::reverseMax(int idx, int start) const
{
    if(idx <= start) return true;
    return SrcVertices[idx-1].y <= SrcVertices[idx].y;
}

void Hairliner::decomposePath(const PathType& path)
{
    int start = path.start;
    int end   = path.end;
    unsigned i;
    CoordType y1 = SrcVertices[start].y;
    Scanbeams.PushBack(start);
    for(i = start+1; i <= (unsigned)end; ++i)
    {
        const SrcVertexType& v1 = SrcVertices[i-1];
        const SrcVertexType& v2 = SrcVertices[i];
        if(v2.y != y1)
        {
            Scanbeams.PushBack(i);
            y1 = v2.y;
        }
        else
        if(v1.x != v2.x)
        {
            HorizontalEdgeType he;
            he.x1 = v1.x;
            he.x2 = v2.x;
            he.y  = v2.y;
            he.lv = ~0U;
            he.rv = ~0U;
            if(he.x1 > he.x2) { CoordType t = he.x1; he.x1 = he.x2; he.x2 = t; }
            HorizontalEdges.PushBack(he);
        }
    }

    int min, max;
    int numEdges;

    for(min = start; min < end; ++min)
    {
        if(forwardMin(min, start))
        {
            numEdges = 1;
            max = min + 1;
            while(!forwardMax(max, end))
            {
                ++numEdges;
                ++max;
            }
            buildEdgeList(min, numEdges, +1);
            min += numEdges - 1;
        }
    }

    for(min = end; min > start; --min)
    {
        if(reverseMin(min, end))
        {
            numEdges = 1;
            max = min - 1;
            while(!reverseMax(max, start))
            {
                ++numEdges;
                --max;
            }
            buildEdgeList(min, numEdges, -1);
            min -= numEdges - 1;
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_decomposePath

// @f4 0x142393380  Scaleform/render/Render_Hairliner.cpp:571
namespace ns_Scaleform_Render_Hairliner_emitEdge {
// src: PC_PDB_2019 0x142393380 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        typedef float CoordType;

        // src: PDB 1.10.155 (class, the linear heap the paged arrays take their pages from; not used here)
        class LinearHeap;

        namespace Math2D
        {
            // src: PDB 1.10.155 (function, the slope ratio of a segment: a value in [-0.5, 0.5) that grows with the segment's angle)
            inline CoordType SlopeRatio(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
            {
                CoordType bx = x2 - x1;
                CoordType by = y2 - y1;
                CoordType den = ((CoordType)(bx * bx + by * by) * 2);
                if (den == 0)
                {
                    return 0;
                }
                CoordType a = (bx * bx) / den;
                if (bx < 0)
                {
                    a = -a;
                }
                if (by > 0)
                {
                    a = 1 - a;
                }
                return a - 0.5f;
            }

            template <class First, class Second>
            inline CoordType SlopeRatio(const First& v1, const Second& v2)
            {
                return SlopeRatio(v1.x, v1.y, v2.x, v2.y);
            }
        }

        // src: PDB 1.10.155 (class template, an array of fixed-size pages; the page allocation stays in the library)
        template <class ElemT, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            void PushBack(const ElemT& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            ElemT& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }

        private:
            void allocPage(size_t nb);

            ElemT* dataPtr()
            {
                size_t nb = Size >> PageShift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & PageMask);
            }

            LinearHeap* pHeap;
            size_t Size;
            size_t NumPages;
            size_t MaxPages;
            ElemT** Pages;
        };

        // src: PDB 1.10.155 (class Hairliner: the output vertices at +0x70 and the fan edges at +0x278; the rest is named by offset)
        class Hairliner
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct OutVertexType
            {
                CoordType x, y;
                unsigned alpha;
            };

            // src: PDB 1.10.155 (struct)
            struct FanEdgeType
            {
                unsigned node1, node2;
                CoordType slope;
            };

        private:
            void emitEdge(unsigned v1, unsigned v2);

            unsigned char unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            unsigned char unknown098[0x278 - 0x70 - sizeof(ArrayPaged<OutVertexType, 4, 16>)];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        void Hairliner::emitEdge(unsigned v1, unsigned v2)
        {
            FanEdgeType e;
            e.node1 = v1;
            e.node2 = v2;
            e.slope = Math2D::SlopeRatio(OutVertices[v1], OutVertices[v2]);
            FanEdges.PushBack(e);

            e.node1 = v2;
            e.node2 = v1;
            e.slope -= 1;
            if (e.slope < -1.0f)
            {
                e.slope += 2.0f;
            }
            FanEdges.PushBack(e);
        }
    }
}
}   // namespace ns_Scaleform_Render_Hairliner_emitEdge

// @f4 0x142393530  Scaleform/render/Render_Hairliner.cpp:597
namespace ns_Scaleform_Render_Hairliner_emitEdge_HorizontalEdgeType {
struct HorizontalEdgeType;

struct HorizontalEdgeType
{
	char pad00[0x10];
	unsigned int u10;
};

void Scaleform_Render_Hairliner_emitEdge(unsigned __int64, unsigned int);

void Scaleform_Render_Hairliner_emitEdge_HorizontalEdgeType(unsigned __int64 auiArg0, HorizontalEdgeType* he, unsigned int vertex)
{
	unsigned int u102 = he->u10;
	if (u102 != 0xffffffff)
	{
	if (u102 != (unsigned int)vertex)
	{
	Scaleform_Render_Hairliner_emitEdge(auiArg0, u102);
	}
	}
	he->u10 = (unsigned int)vertex;
}
}   // namespace ns_Scaleform_Render_Hairliner_emitEdge_HorizontalEdgeType

// @f4 0x142393560  Scaleform/render/Render_Hairliner.cpp:587
namespace ns_Scaleform_Render_Hairliner_emitEdge_MonoChainType {
struct MonoChainType;

struct MonoChainType
{
	char pad00[0x18];
	unsigned int u18;
};

void Scaleform_Render_Hairliner_emitEdge(unsigned __int64, unsigned int);

void Scaleform_Render_Hairliner_emitEdge_MonoChainType(unsigned __int64 auiArg0, MonoChainType* mc, unsigned int vertex)
{
	unsigned int u182 = mc->u18;
	if (u182 != 0xffffffff)
	{
	if (u182 != (unsigned int)vertex)
	{
	Scaleform_Render_Hairliner_emitEdge(auiArg0, u182);
	}
	}
	mc->u18 = (unsigned int)vertex;
}
}   // namespace ns_Scaleform_Render_Hairliner_emitEdge_MonoChainType

// @f4 0x142393670  Scaleform/render/Render_Hairliner.cpp:829
namespace ns_Scaleform_Render_Hairliner_generateContourAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::generateContourAA
// src: PC_PDB_2019 0x142393670

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void Clear() { Size = 0; }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack()
    {
        if(Size) --Size;
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return (*this)[Size - 1]; }
    T& Back() { return (*this)[Size - 1]; }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

private:
    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    static inline bool cmpNode1(const FanEdgeType& a, unsigned b);

    void generateContourAA(unsigned startEdgeIdx);

    LinearHeap*                             pHeap;
    char                                    pad0[112 - 16];
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    char                                    pad1[592 - 152];
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

inline bool Hairliner::cmpNode1(const FanEdgeType& a, unsigned b)
{
    return (a.node1 & ~FanEdgeType::Visited) < b;
}

// src: PC_PDB_2019 0x142393670
void Hairliner::generateContourAA(unsigned startEdgeIdx)
{
    FanEdgeType* startEdge = &FanEdges[startEdgeIdx];
    FanEdgeType* edge = startEdge;
    CoordType prevX = MinCoord;
    CoordType prevY = MinCoord;

    ContourNodes.Clear();
    do
    {
        if(edge->node1 & FanEdgeType::Visited)
            break;

        unsigned thisNode = edge->node1 & ~FanEdgeType::Visited;

        const OutVertexType& v = OutVertices[thisNode];
        if(v.x != prevX || v.y != prevY)
        {
            ContourNodes.PushBack(thisNode);
            prevX = v.x;
            prevY = v.y;
        }
        edge->node1 |= FanEdgeType::Visited;

        UPInt startFan = Alg::LowerBound(FanEdges, edge->node2, cmpNode1);
        if(startFan >= FanEdges.GetSize()) break;

        UPInt fanSize = 0;
        while(startFan + fanSize < FanEdges.GetSize())
        {
            const FanEdgeType& e = FanEdges[startFan+fanSize];
            if((e.node1 & ~FanEdgeType::Visited) != edge->node2)
                break;
            ++fanSize;
        }

        if(fanSize == 1)
        {
            edge = &FanEdges[startFan];
        }
        else
        if(fanSize == 2)
        {
            FanEdgeType* e1 = &FanEdges[startFan];
            FanEdgeType* e2 = &FanEdges[startFan+1];
            if(e1->node2 == e2->node2)
            {
                edge = (e1->node1 & FanEdgeType::Visited) ? e2 : e1;
            }
            else
            {
                edge = (e1->node2 == thisNode) ? e2 : e1;
            }
        }
        else
        {
            unsigned i;
            for(i = 0; i < fanSize; ++i)
            {
                const FanEdgeType& e = FanEdges[startFan + i];
                if(e.node2 == thisNode)
                {
                    unsigned j;
                    for(j = 0; j < fanSize; ++j)
                    {
                        ++i;
                        if(i >= fanSize) i = 0;
                        edge = &FanEdges[startFan + i];
                        if(edge == startEdge || (edge->node1 & FanEdgeType::Visited) == 0)
                            break;
                    }
                    break;
                }
            }
        }
    }
    while(edge != startEdge);
    if(ContourNodes.GetSize())
    {
        const OutVertexType& v1 = OutVertices[ContourNodes[0]];
        const OutVertexType& v2 = OutVertices[ContourNodes.Back()];
        if(v1.x == v2.x && v1.y == v2.y)
        {
            ContourNodes.PopBack();
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_generateContourAA

// @f4 0x1423939c0  Scaleform/render/Render_Hairliner.cpp:1045
namespace ns_Scaleform_Render_Hairliner_generateTriangles {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::generateTriangles
// src: PC_PDB_2019 0x1423939c0

extern "C" float sqrtf(float);

struct HashTbl;
void* ReserveSlot(HashTbl* t, size_t nb);

namespace Scaleform {

typedef size_t UPInt;

namespace Render {

typedef float CoordType;

class LinearHeap;

namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
}

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return (*this)[Size - 1]; }
    T& Back() { return (*this)[Size - 1]; }

private:
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            ReserveSlot((HashTbl*)this, nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    unsigned addJoin(unsigned refVertex,
                     const OutVertexType& v1, const OutVertexType& v2, const OutVertexType& v3,
                     CoordType len1, CoordType len2, CoordType width);

    void generateTriangles(CoordType width);

    LinearHeap*                             pHeap;
    char                                    pad0[112 - 16];
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    char                                    pad1[592 - 192];
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
};

void Hairliner::generateTriangles(CoordType width)
{
    if(ContourNodes.GetSize() < 2) return;

    TriangleType tri;
    unsigned i;
    unsigned thisRef = ContourNodes.Back();
    const OutVertexType* v1 = &OutVertices[ContourNodes[ContourNodes.GetSize() - 2]];
    const OutVertexType* v2 = &OutVertices[thisRef];
    const OutVertexType* v3;
    CoordType len1 = Math2D::Distance(*v1, *v2);
    CoordType len2;
    unsigned  prevRef  = ~0U;
    unsigned  prevAA   = ~0U;
    unsigned  startRef = ~0U;
    unsigned  startAA  = ~0U;
    for(i = 0; i < ContourNodes.GetSize(); ++i)
    {
        v3   = &OutVertices[ContourNodes[i]];
        len2 = Math2D::Distance(*v2, *v3);
        unsigned nv = addJoin(thisRef, *v1, *v2, *v3, len1, len2, width);
        if(prevRef == ~0U)
        {
            startRef = thisRef;
            startAA  = (unsigned)OutVertices.GetSize() - nv;
        }
        else
        {
            tri.v1 = prevRef;
            tri.v2 = prevAA;
            tri.v3 = (unsigned)OutVertices.GetSize() - nv;
            Triangles.PushBack(tri);
            tri.v1 = prevRef;
            tri.v2 = (unsigned)OutVertices.GetSize() - nv;
            tri.v3 = thisRef;
            Triangles.PushBack(tri);
        }
        v1   = v2;
        v2   = v3;
        len1 = len2;
        prevRef = thisRef;
        thisRef = ContourNodes[i];
        prevAA  = (unsigned)OutVertices.GetSize() - 1;
    }
    if(prevRef != ~0U)
    {
        tri.v1 = prevRef;
        tri.v2 = prevAA;
        tri.v3 = startAA;
        Triangles.PushBack(tri);
        tri.v1 = prevRef;
        tri.v2 = startAA;
        tri.v3 = startRef;
        Triangles.PushBack(tri);
    }
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_generateTriangles

// @f4 0x142393d70  Scaleform/render/Render_Hairliner.cpp:317
namespace ns_Scaleform_Render_Hairliner_nextScanbeam {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::nextScanbeam
// src: PC_PDB_2019 0x142393d70

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void Clear() { Size = 0; }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb)
    {
        if(nb >= MaxPages)
        {
            if(Pages)
            {
                T** newPages = (T**)pHeap->Alloc((MaxPages * 2) * sizeof(T*));
                memcpy(newPages, Pages, NumPages * sizeof(T*));
                Pages = newPages;
                MaxPages *= 2;
            }
            else
            {
                Pages = (T**)pHeap->Alloc((MaxPages = PtrPoolInc) * sizeof(T*));
            }
        }
        Pages[nb] = (T*)pHeap->Alloc(PageSize * sizeof(T));
        NumPages++;
    }

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Alg {
template <typename T> inline void Swap(T &a, T &b) { T temp(a); a = b; b = temp; }
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag        = 1 << 0,
        EventFlag           = 1 << 1,
        IntersectionFlag    = 1 << 2
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };

    struct SrcEdgeType
    {
        unsigned     lower;
        unsigned     upper;
        CoordType    slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType    ySort;
        CoordType    xb;
        CoordType    xt;
        unsigned     flags;
        unsigned     prevVertex;
    };

    struct IntersectionType
    {
        MonoChainType* mc1;
        MonoChainType* mc2;
        CoordType y;
    };

    struct HorizontalEdgeType
    {
        CoordType x1;
        CoordType x2;
        CoordType y;
        unsigned  lv;
        unsigned  rv;
    };

    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;

    struct CmpScanbeams
    {
        const SrcVertexArray& Ver;
        CmpScanbeams(const SrcVertexArray& v):Ver(v){}
        bool operator() (unsigned a, unsigned b) const
        {
            return Ver[a].y < Ver[b].y;
        }
    private: void operator=(CmpScanbeams&);
    };

    static bool Scaleform_Render_Hairliner_cmpMonoChains(const MonoChainType* a, const MonoChainType* b);
    static bool Scaleform_Render_Hairliner_cmpHorizontalEdges(const HorizontalEdgeType& a, const HorizontalEdgeType& b);

    inline CoordType calcX(const SrcEdgeType* edge, CoordType y) const;
    static inline bool cmpActiveChains(const MonoChainType* a, const MonoChainType* b);

public:
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);

private:
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;

    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    CoordType                               MaxY;

    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

inline CoordType Hairliner::calcX(const SrcEdgeType* edge, CoordType y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline bool Hairliner::cmpActiveChains(const MonoChainType* a, const MonoChainType* b)
{
    if(a->xb != b->xb) return a->xb < b->xb;
    return a->xt < b->xt;
}

unsigned Hairliner::nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc)
{
    UPInt i, j;
    MonoChainType* mc;
    const SrcVertexType* lower;
    const SrcVertexType* upper;
    IntersectionType in;
    unsigned retFlags = 0;

    if(numMc) retFlags = InsertEdgesFlag;

    ValidChains.Clear();
    for(i = 0; i < ActiveChains.GetSize(); ++i)
    {
        mc = ActiveChains[i];
        mc->flags &= ~EventFlag;

        if(SrcVertices[mc->edge->upper].y == yb)
        {
            if(mc->edge->next)
            {
                mc->edge = mc->edge->next;
                lower    = &SrcVertices[mc->edge->lower];
                upper    = &SrcVertices[mc->edge->upper];
                mc->xb   = lower->x;
                mc->xt   = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
                ValidChains.PushBack((unsigned)i);
            }
            else
            {
                mc->xb     = mc->xt;
                mc->flags |= EndChainFlag;
                retFlags  |= RemoveEdgesFlag;
            }
            mc->flags |= EventFlag;
        }
        else
        {
            lower  = &SrcVertices[mc->edge->lower];
            upper  = &SrcVertices[mc->edge->upper];
            mc->xb = mc->xt;
            mc->xt = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
            ValidChains.PushBack((unsigned)i);
        }
    }

    if (numMc)
    {
        for(i = 0; i < numMc; ++i)
        {
            mc        = MonoChainsSorted[startMc+i];
            lower     = &SrcVertices[mc->edge->lower];
            upper     = &SrcVertices[mc->edge->lower];
            mc->xb    = lower->x;
            mc->flags = EventFlag;
            mc->xt    = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
            ActiveChains.PushBack(0);
        }

        i = ActiveChains.GetSize();
        j = ActiveChains.GetSize() - numMc;
        while(numMc)
        {
            if (j == 0 ||
                cmpActiveChains(ActiveChains[j-1], MonoChainsSorted[startMc+numMc-1]))
            {
                ActiveChains[--i] = MonoChainsSorted[startMc + (--numMc)];
            }
            else
            {
                ActiveChains[--i] = ActiveChains[--j];
            }
        }
    }

    Intersections.Clear();

    if(retFlags & InsertEdgesFlag)
    {
        ValidChains.Clear();
        for(i = 0; i < ActiveChains.GetSize(); ++i)
        {
            if((ActiveChains[i]->flags & EndChainFlag) == 0)
            {
                ValidChains.PushBack((unsigned)i);
            }
        }
    }

    CoordType height = yt - yb;
    for(i = 1; i < ValidChains.GetSize(); ++i)
    {
        int j;
        for(j = (int)i - 1; j >= 0; --j)
        {
            in.mc1 = ActiveChains[ValidChains[j  ]];
            in.mc2 = ActiveChains[ValidChains[j+1]];

            if(in.mc1->xt <= in.mc2->xt) break;

            if(Intersections.GetSize() == 0)
            {
                ChainsAtBottom.Clear();
                for (UPInt k = 0; k < ActiveChains.GetSize(); ++k)
                {
                    ChainsAtBottom.PushBack(ActiveChains[k]);
                }
            }

            CoordType nom = in.mc1->xb - in.mc2->xb;
            CoordType den = in.mc2->xt - in.mc2->xb - in.mc1->xt + in.mc1->xb;

            in.y    = (den == 0) ? yb : yb + height * nom / den;
            if(in.y < yb)
            {
                in.y = yb;
            }
            if(in.y > yt)
            {
                in.y = yt;
            }
            Intersections.PushBack(in);
            Alg::Swap(ActiveChains[ValidChains[j  ]],
                      ActiveChains[ValidChains[j+1]]);
        }
    }

    return retFlags;
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_nextScanbeam

// @f4 0x142394680  Scaleform/render/Render_Hairliner.cpp:609
namespace ns_Scaleform_Render_Hairliner_processHorizontalEdges {
namespace Scaleform {
namespace Render {

typedef uint64_t UPInt;

struct Hairliner
{
    struct PathType
    {
        unsigned start, end;
    };

    struct SrcVertexType
    {
        float x, y;
    };

    struct OutVertexType
    {
        float x, y;
        unsigned alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

    struct SrcEdgeType
    {
        unsigned lower, upper;
        float slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        float ySort, xb, xt;
        unsigned flags, prevVertex;
    };

    struct HorizontalEdgeType
    {
        float x1, x2, y;
        unsigned lv, rv;
    };

    template <class T, unsigned Shift>
    struct ArrayPaged
    {
        char reserved[0x20];
        T** Pages;

        T& operator[](UPInt index)
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
        const T& operator[](UPInt index) const
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
    };

    char TessBase[8];
    void* pHeap;
    float Epsilon, IntersectionEpsilon, Width;
    char pad0[4];
    ArrayPaged<PathType, 4> Paths;
    ArrayPaged<SrcVertexType, 4> SrcVertices;
    ArrayPaged<OutVertexType, 4> OutVertices;
    ArrayPaged<TriangleType, 4> Triangles;
    unsigned LastVertex;
    char pad1[4];
    ArrayPaged<SrcEdgeType, 4> SrcEdges;
    ArrayPaged<MonoChainType, 4> MonoChains;
    ArrayPaged<MonoChainType*, 4> MonoChainsSorted;
    ArrayPaged<unsigned, 4> Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2> HorizontalEdges;
    unsigned StartHorizontals;
    unsigned NumHorizontals;

    float calcX(const SrcEdgeType* edge, float y) const;
    void emitEdge(HorizontalEdgeType* he, unsigned vertex);
    unsigned processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb);
};

extern "C" unsigned Scaleform_Render_Hairliner_addEventVertex_SrcVertexType(Hairliner* self, const Hairliner::SrcVertexType& v);
extern "C" void Scaleform_Render_Hairliner_emitEdge(Hairliner* self, unsigned v1, unsigned v2);

inline float Hairliner::calcX(const SrcEdgeType* edge, float y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline void Hairliner::emitEdge(HorizontalEdgeType* he, unsigned vertex)
{
    if (he->rv != ~0U && he->rv != vertex)
        Scaleform_Render_Hairliner_emitEdge(this, he->rv, vertex);
    he->rv = vertex;
}

unsigned Hairliner::processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb) // src: PC_PDB_2019 0x142394680
{
    unsigned i;
    bool xFlag = false;
    float x = 0;
    for (i = 0; i < NumHorizontals; ++i)
    {
        HorizontalEdgeType* he = &HorizontalEdges[StartHorizontals + i];
        if (vertex != ~0U && he->rv == ~0U && he->x1 == OutVertices[vertex].x)
        {
            he->lv = vertex;
            he->rv = vertex;
        }
        else if (vertex != ~0U && he->x2 == OutVertices[vertex].x)
        {
            emitEdge(he, vertex);
            if (he->lv == ~0U) he->lv = vertex;
        }
        else
        {
            if (!xFlag)
            {
                const SrcVertexType& lower = SrcVertices[mc->edge->lower];
                const SrcVertexType& upper = SrcVertices[mc->edge->upper];
                     if (yb == lower.y) x = lower.x;
                else if (yb == upper.y) x = upper.x;
                else x = calcX(mc->edge, yb);
                xFlag = true;
            }
            if (x == he->x1)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = Scaleform_Render_Hairliner_addEventVertex_SrcVertexType(this, v);
                he->rv = vertex;
            }
            else if (x >= he->x1 && x <= he->x2)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = Scaleform_Render_Hairliner_addEventVertex_SrcVertexType(this, v);
                emitEdge(he, vertex);
                if (he->lv == ~0U) he->lv = vertex;
            }
        }
    }
    return vertex;
}

} } // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_Hairliner_processHorizontalEdges

// @f4 0x1423948c0  Scaleform/render/Render_Hairliner.cpp:703
namespace ns_Scaleform_Render_Hairliner_processInterior {
// src: PC_PDB_2019 0x1423948c0
namespace Scaleform { namespace Render {
template<class T,int Shift,int Increment> class ArrayPaged {
public:
    void* heap;
    size_t size,pageCount,capacity;
    T** pages;
    T& operator[](size_t index) const { return pages[index >> Shift][index & ((1u<<Shift)-1)]; }
};
class Hairliner {
    struct MonoChainType { void* edge; float xb,xt; unsigned flags,position,lastVertex; };
    struct IntersectionType { MonoChainType* chain1; MonoChainType* chain2; float y; };
    char sweepState[0x1d8];
    ArrayPaged<MonoChainType*,4,8> chainsAtBottom;
    ArrayPaged<unsigned,4,16> validChains;
    ArrayPaged<IntersectionType,4,4> intersections;
    void sweepScanbeam(const ArrayPaged<MonoChainType*,4,8>&,float);
    unsigned addEventVertex(const MonoChainType*,float,bool);
    void emitEdge(unsigned,unsigned);
    void Connect(MonoChainType* chain,unsigned vertex) {
        if (chain->lastVertex != ~0u && chain->lastVertex != vertex) emitEdge(chain->lastVertex,vertex);
        chain->lastVertex = vertex;
    }
public: void processInterior(float yb);
};
void Hairliner::processInterior(float yb) {
    sweepScanbeam(chainsAtBottom,yb);
    for (size_t i=0; i<intersections.size; ++i) {
        IntersectionType& hit = intersections[i];
        if (hit.y > yb) {
            unsigned first = addEventVertex(hit.chain1,hit.y,true);
            Connect(hit.chain1,first);
            unsigned second = addEventVertex(hit.chain2,hit.y,true);
            Connect(hit.chain2,second);
        }
    }
}
}}
}   // namespace ns_Scaleform_Render_Hairliner_processInterior

// @f4 0x142394ab0  Scaleform/render/Render_Hairliner.cpp:659
namespace ns_Scaleform_Render_Hairliner_sweepScanbeam {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::sweepScanbeam
// src: PC_PDB_2019 0x142394ab0

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void Clear() { Size = 0; }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void Scaleform_Render_ArrayPaged_allocPage_OutVertexType(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            Scaleform_Render_ArrayPaged_allocPage_OutVertexType(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag        = 1 << 0,
        EventFlag           = 1 << 1,
        IntersectionFlag    = 1 << 2
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };

    struct SrcEdgeType
    {
        unsigned     lower;
        unsigned     upper;
        CoordType    slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType    ySort;
        CoordType    xb;
        CoordType    xt;
        unsigned     flags;
        unsigned     prevVertex;
    };

    struct IntersectionType
    {
        MonoChainType* mc1;
        MonoChainType* mc2;
        CoordType y;
    };

    struct HorizontalEdgeType
    {
        CoordType x1;
        CoordType x2;
        CoordType y;
        unsigned  lv;
        unsigned  rv;
    };

    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;

    struct CmpScanbeams
    {
        const SrcVertexArray& Ver;
        CmpScanbeams(const SrcVertexArray& v):Ver(v){}
        bool operator() (unsigned a, unsigned b) const
        {
            return Ver[a].y < Ver[b].y;
        }
    private: void operator=(CmpScanbeams&);
    };

    unsigned Scaleform_Render_Hairliner_addEventVertex_MonoChainType(const MonoChainType* mc, CoordType yb, bool enforce);
    unsigned Scaleform_Render_Hairliner_processHorizontalEdges(MonoChainType* mc, unsigned vertex, CoordType yb);
    void Scaleform_Render_Hairliner_emitEdge(unsigned v1, unsigned v2);

    unsigned addEventVertex(const SrcVertexType& v1)
    {
        if(v1.y != LastY || v1.x != LastX)
        {
            LastX = v1.x;
            LastY = v1.y;
            OutVertexType v2 = { v1.x, v1.y, 1 };
            OutVertices.PushBack(v2);
        }
        return (unsigned)OutVertices.GetSize() - 1;
    }
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforce)
    {
        return Scaleform_Render_Hairliner_addEventVertex_MonoChainType(mc, yb, enforce);
    }
    unsigned processHorizontalEdges(MonoChainType* mc, unsigned vertex, CoordType yb)
    {
        return Scaleform_Render_Hairliner_processHorizontalEdges(mc, vertex, yb);
    }
    void emitEdge(unsigned v1, unsigned v2) { Scaleform_Render_Hairliner_emitEdge(v1, v2); }
    void emitEdge(MonoChainType* mc, unsigned vertex)
    {
        if(mc->prevVertex != ~0U && mc->prevVertex != vertex)
        {
            emitEdge(mc->prevVertex, vertex);
        }
        mc->prevVertex = vertex;
    }

public:
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);

private:
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;

    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    CoordType                               MaxY;

    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

void Hairliner::sweepScanbeam(const ChainPtrArray& aet, CoordType yb)
{
    UPInt i;
    for(i = 0; i < aet.GetSize(); ++i)
    {
        MonoChainType* mc = aet[i];
        unsigned thisVertex = addEventVertex(mc, yb, (mc->flags & EndChainFlag) != 0);
        if(NumHorizontals)
        {
            thisVertex = processHorizontalEdges(mc, thisVertex, yb);
        }
        if(thisVertex != ~0U) emitEdge(mc, thisVertex);
    }
    for(i = 0; i < NumHorizontals; ++i)
    {
        HorizontalEdgeType* he = &HorizontalEdges[StartHorizontals + i];
        if(he->lv != ~0U)
        {
            const OutVertexType& v = OutVertices[he->lv];
            if(v.x != he->x1)
            {
                SrcVertexType v = { he->x1, yb };
                emitEdge(he->lv, addEventVertex(v));
            }
        }
        if(he->rv != ~0U)
        {
            const OutVertexType& v = OutVertices[he->rv];
            if(v.x != he->x2)
            {
                SrcVertexType v = { he->x2, yb };
                emitEdge(he->rv, addEventVertex(v));
            }
        }
        if(he->lv == ~0U && he->rv == ~0U)
        {
            SrcVertexType v1 = { he->x1, yb };
            SrcVertexType v2 = { he->x2, yb };
            emitEdge(addEventVertex(v1), addEventVertex(v2));
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_Hairliner_sweepScanbeam
