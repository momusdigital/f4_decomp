// Functions of Scaleform/kernel/heappt/HeapPT_PageTable in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f1400  Scaleform/kernel/heappt/HeapPT_PageTable.h:74
namespace ns_Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_AddRef {
struct BufferHolder
{
    uint8_t* buffer;
    uint64_t count;
};

void* Scaleform_HeapPT_Starter_Alloc(void* allocator, uint32_t size, uint32_t count);

bool Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_AddRef(BufferHolder* holder, void* starter)
{
    if (holder->buffer == 0)
    {
        uint8_t* buffer = (uint8_t*)Scaleform_HeapPT_Starter_Alloc(starter, 0x800, 0x800);
        holder->buffer = buffer;
        if (buffer == 0)
            return false;
        memset(buffer, 0, 0x800);
    }
    ++holder->count;
    return true;
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_AddRef

// @f4 0x1422f1450  Scaleform/kernel/heappt/HeapPT_PageTable.h:74
namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_HeapPT_PageTable {
struct ArrayState
{
    void* buffer;
    uint64_t count;
};

void* Scaleform_HeapPT_Starter_Alloc(void* allocator, uint32_t count, uint32_t itemSize);

bool Scaleform_HeapPT_HeapHeader_AddRef_HeapPT_PageTable(ArrayState* state, void* starter)
{
    if (state->buffer == 0) {
        state->buffer = Scaleform_HeapPT_Starter_Alloc(starter, 0x1000, 0x800);
        if (state->buffer == 0)
            return false;
        memset(state->buffer, 0, 0x1000);
    }
    ++state->count;
    return true;
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_HeapPT_PageTable

// @f4 0x1422f14a0  Scaleform/kernel/heappt/HeapPT_PageTable.h:74
namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable {
struct BufferHolder {
    uint8_t* buffer;
    uint64_t count;
};

void* Scaleform_HeapPT_Starter_Alloc(void* allocator, uint32_t count, uint32_t size);

bool Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable(BufferHolder* holder, void* starter)
{
    if (holder->buffer == 0) {
        uint8_t* buffer = (uint8_t*)Scaleform_HeapPT_Starter_Alloc(starter, 0x10000, 0x8000);
        holder->buffer = buffer;
        if (buffer == 0) {
            return false;
        }
        memset(buffer, 0, 0x10000);
    }
    ++holder->count;
    return true;
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable

// @f4 0x1422f14f0  Scaleform/kernel/heappt/HeapPT_PageTable.h:74
namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable_2 {
struct BufferHolder {
    uint8_t* buffer;
    uint64_t count;
};

void* Scaleform_HeapPT_Starter_Alloc(void* allocator, uint32_t count, uint32_t size);

bool Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable_2(BufferHolder* holder, void* starter)
{
    if (holder->buffer == 0) {
        uint8_t* buffer = (uint8_t*)Scaleform_HeapPT_Starter_Alloc(starter, 0x10000, 0x8000);
        holder->buffer = buffer;
        if (buffer == 0) {
            return false;
        }
        memset(buffer, 0, 0x10000);
    }
    ++holder->count;
    return true;
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_AddRef_4096_HeapPT_PageTable_2

// @f4 0x1422f1540  Scaleform/kernel/heappt/HeapPT_PageTable.cpp:32
extern uint64_t Scaleform_HeapPT_PageTableMem;
extern uint64_t Scaleform_HeapPT_PageTableMem_1[];
extern void* Scaleform_HeapPT_GlobalPageTable;

void* Scaleform_HeapPT_PageTable_Init()
{
    Scaleform_HeapPT_PageTableMem = 0;

    uint64_t* p = Scaleform_HeapPT_PageTableMem_1;
    int count = 0xfff;
    do {
        p[0] = 0;
        p[1] = 0;
        p += 2;
        --count;
    } while (count >= 0);

    Scaleform_HeapPT_GlobalPageTable = &Scaleform_HeapPT_PageTableMem;
    return &Scaleform_HeapPT_PageTableMem;
}

// @f4 0x1422f1580  Scaleform/kernel/heappt/HeapPT_PageTable.cpp:45
#pragma push_macro("Heap_Lv3_PageMask")
#pragma push_macro("Heap_Lv4_PageMask")
#pragma push_macro("Heap_Lv5_PageMask")
namespace ns_Scaleform_HeapPT_PageTable_MapRange {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_PageTable.cpp, PageTable::MapRange (64-bit branch)
// src: PC_PDB_2019 0x1422f1580

namespace Scaleform { namespace HeapPT {

typedef size_t UPInt;

struct Starter {
    void* Scaleform_HeapPT_Starter_Alloc(UPInt size, UPInt align);
};

struct HeapSegment;
struct HeapHeader1 { HeapSegment* pSegment; };

template<class T, UPInt N> class HeapHeader
{
    T*    pTable;
    UPInt RefCount;
public:
    T* GetTable(UPInt i) const { return &pTable[i]; }
    bool AddRef(Starter* starter)
    {
        if (!pTable)
        {
            pTable = (T*)starter->Scaleform_HeapPT_Starter_Alloc(sizeof(T) * N, sizeof(void*) * N);
            if (!pTable)
                return false;
            memset(pTable, 0, sizeof(T) * N);
        }
        RefCount++;
        return true;
    }
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;

enum {
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv2_TableSize = 256,
    Heap_Lv3_TableSize = 4096,
    Heap_Lv4_TableSize = 4096
};
#define Heap_Lv3_PageMask ((UPInt(1) << Heap_Lv3_PageShift) - 1)
#define Heap_Lv4_PageMask ((UPInt(1) << Heap_Lv4_PageShift) - 1)
#define Heap_Lv5_PageMask ((UPInt(1) << Heap_Lv5_PageShift) - 1)

class PageTable
{
public:
    bool MapRange(void* mem, UPInt size);
    void UnmapRange(void* mem, UPInt size);
private:
    Starter*     pStarter;
    HeapHeader5  RootTable[4096];
};

bool PageTable::MapRange(void* mem, UPInt size)
{
    UPInt address = (UPInt)mem;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = (address + size - 1) >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        HeapHeader5* table5 = RootTable + i5;

        if (!table5->AddRef(pStarter))
        {
            UPInt badSize = (i5 - startIndex5) << Heap_Lv5_PageShift;
            UnmapRange(mem, badSize);
            return false;
        }

        UPInt i4 = 0;
        UPInt endIndex4 = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            i4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;
        if (i5 == endIndex5)
            endIndex4 = ((address + size - 1) & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        UPInt startIndex4 = i4;

        for (; i4 <= endIndex4; ++i4)
        {
            HeapHeader4* table4 = table5->GetTable(i4);

            if (!table4->AddRef(pStarter))
            {
                UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                ((i4 - startIndex4) << Heap_Lv4_PageShift);
                UnmapRange(mem, badSize);
                return false;
            }

            UPInt i3 = 0;
            UPInt endIndex3 = Heap_Lv3_TableSize - 1;

            if (i4 == startIndex4)
                i3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;
            if (i4 == endIndex4)
                endIndex3 = ((address + size - 1) & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            UPInt startIndex3 = i3;

            for (; i3 <= endIndex3; ++i3)
            {
                HeapHeader3* table3 = table4->GetTable(i3);

                if (!table3->AddRef(pStarter))
                {
                    UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                    ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                    ((i3 - startIndex3) << Heap_Lv3_PageShift);
                    UnmapRange(mem, badSize);
                    return false;
                }

                UPInt i2 = 0;
                UPInt endIndex2 = Heap_Lv2_TableSize - 1;

                if (i3 == startIndex3)
                    i2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;
                if (i3 == endIndex3)
                    endIndex2 = ((address + size - 1) & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                UPInt startIndex2 = i2;

                for (; i2 <= endIndex2; ++i2)
                {
                    HeapHeader2* table2 = table3->GetTable(i2);

                    if (!table2->AddRef(pStarter))
                    {
                        UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                        ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                        ((i3 - startIndex3) << Heap_Lv3_PageShift) +
                                        ((i2 - startIndex2) << Heap_Lv2_PageShift);
                        UnmapRange(mem, badSize);
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

}}
}   // namespace ns_Scaleform_HeapPT_PageTable_MapRange
#pragma pop_macro("Heap_Lv3_PageMask")
#pragma pop_macro("Heap_Lv4_PageMask")
#pragma pop_macro("Heap_Lv5_PageMask")

// @f4 0x1422f1990  Scaleform/kernel/heappt/HeapPT_PageTable.h:93
namespace ns_Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_Release {
struct RefHolder
{
    void* object;
    uint64_t refCount;
};

void Scaleform_HeapPT_Starter_Free(void* destination, void* source, uint32_t flags, uint32_t size);

void Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_Release(RefHolder* holder, void* starter)
{
    if (--holder->refCount == 0)
    {
        Scaleform_HeapPT_Starter_Free(starter, holder->object, 0x800, 0x800);
        holder->object = 0;
    }
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_Scaleform_HeapPT_HeapHeader1_256_Release

// @f4 0x1422f19d0  Scaleform/kernel/heappt/HeapPT_PageTable.h:93
extern void Scaleform_HeapPT_Starter_Free(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HeapPT_HeapHeader_Release_HeapPT_PageTable(uint64_t *self,uint64_t starter)
{
  int64_t *value1;

  value1 = (int64_t *)(self + 1);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    Scaleform_HeapPT_Starter_Free((uint64_t)(starter), (uint64_t)(*self), (uint64_t)(0x1000), (uint64_t)(0x800));
    *self = 0;
  }
  return;
}

// @f4 0x1422f1a10  Scaleform/kernel/heappt/HeapPT_PageTable.h:93
namespace ns_Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable {
struct RefCounted {
    void* data;
    int64_t refCount;
};

void Scaleform_HeapPT_Starter_Free(void* target, void* data, uint32_t size, uint32_t flags);

void Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable(RefCounted* self, void* starter)
{
    if (--self->refCount == 0) {
        Scaleform_HeapPT_Starter_Free(starter, self->data, 0x10000, 0x8000);
        self->data = 0;
    }
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable

// @f4 0x1422f1a50  Scaleform/kernel/heappt/HeapPT_PageTable.h:93
namespace ns_Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable_2 {
struct RefCounted {
    void* data;
    int64_t refCount;
};

void Scaleform_HeapPT_Starter_Free(void* target, void* data, uint32_t size, uint32_t flags);

void Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable_2(RefCounted* self, void* starter)
{
    if (--self->refCount == 0) {
        Scaleform_HeapPT_Starter_Free(starter, self->data, 0x10000, 0x8000);
        self->data = 0;
    }
}
}   // namespace ns_Scaleform_HeapPT_HeapHeader_Release_4096_HeapPT_PageTable_2

// @f4 0x1422f1a90  Scaleform/kernel/heappt/HeapPT_PageTable.cpp:255
namespace ns_Scaleform_HeapPT_PageTable_RemapRange {
namespace Scaleform
{
	namespace Heap { struct HeapSegment; }

	namespace HeapPT
	{
		struct Level3 { Heap::HeapSegment** pTable; size_t Count; };
		struct Level2 { Level3* pTable; size_t Count; };
		struct Level1 { Level2* pTable; size_t Count; };
		struct Level0 { size_t Count; Level1* pTable; };

		class PageTable
		{
		public:
			bool RemapRange(void* mem, size_t newSize, size_t oldSize);
			void UnmapRange(void* mem, size_t size);
			bool MapRange(void* mem, size_t size);
			void SetSegmentInRange(size_t addr, size_t size, Heap::HeapSegment* seg);

			Heap::HeapSegment* GetSegmentFast(size_t addr) const
			{
				return RootTable[addr >> 52]
					.pTable[(addr >> 40) & 0xFFF]
					.pTable[(addr >> 28) & 0xFFF]
					.pTable[(unsigned char)(addr >> 20)]
					.pTable[(unsigned char)(addr >> 12)];
			}

			Level0 RootTable[1];
		};

		// src: PC_PDB_2019 0x1422f1a90
		bool PageTable::RemapRange(void* mem, size_t newSize, size_t oldSize)
		{
			if (newSize == oldSize)
				return true;
			Heap::HeapSegment* seg = GetSegmentFast((size_t)mem);
			bool ok = false;
			UnmapRange(mem, oldSize);
			if (MapRange(mem, newSize)) {
				oldSize = newSize;
				ok = true;
			} else {
				MapRange(mem, oldSize);
			}
			SetSegmentInRange((size_t)mem, oldSize, seg);
			return ok;
		}
	}
}
}   // namespace ns_Scaleform_HeapPT_PageTable_RemapRange

// @f4 0x1422f1b80  Scaleform/kernel/heappt/HeapPT_PageTable.cpp:321
namespace ns_Scaleform_HeapPT_PageTable_SetSegmentInRange {
namespace Scaleform {
namespace Heap {

struct HeapSegment;

}  // namespace Heap
}  // namespace Scaleform

namespace Scaleform {
namespace HeapPT {

typedef unsigned __int64 UPInt;

// One level-1 header points at the heap segment that owns its 4 KB page.
struct HeapHeader1
{
    Scaleform::Heap::HeapSegment* pSegment;
};

// Header of a page-table level: a pointer to the next table plus a reference
// count used while mapping and unmapping address ranges.
template<class T, UPInt N>
class HeapHeader
{
public:
    T* GetTable() const { return pTable; }
    T* GetTable(UPInt i) const { return &pTable[i]; }

private:
    T*    pTable;
    UPInt RefCount;
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;

enum
{
    Heap_Lv1_PageShift = 12,
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv6_PageShift = 64,

    Heap_Lv1_TableSize = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),

    Heap_Root_TableSize = Heap_Lv5_TableSize
};

static const UPInt Heap_Lv1_PageMask = (UPInt(1) << Heap_Lv1_PageShift) - 1;
static const UPInt Heap_Lv2_PageMask = (UPInt(1) << Heap_Lv2_PageShift) - 1;
static const UPInt Heap_Lv3_PageMask = (UPInt(1) << Heap_Lv3_PageShift) - 1;
static const UPInt Heap_Lv4_PageMask = (UPInt(1) << Heap_Lv4_PageShift) - 1;
static const UPInt Heap_Lv5_PageMask = (UPInt(1) << Heap_Lv5_PageShift) - 1;

class Starter;

class PageTable
{
public:
    void SetSegmentInRange(UPInt address, UPInt size,
                           Scaleform::Heap::HeapSegment* seg);

private:
    Starter*        pStarter;
    HeapHeader5     RootTable[Heap_Root_TableSize];
};

// src: PC_PDB_2019 0x1422f1b80
void PageTable::SetSegmentInRange(UPInt address, UPInt size,
                                  Scaleform::Heap::HeapSegment* seg)
{
    UPInt lastAddr = address + size - 1;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = lastAddr >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        const HeapHeader5* table5 = RootTable + i5;

        UPInt startIndex4 = 0;
        UPInt endIndex4   = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            startIndex4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        if (i5 == endIndex5)
            endIndex4 = (lastAddr & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        for (UPInt i4 = startIndex4; i4 <= endIndex4; ++i4)
        {
            const HeapHeader4* table4 = table5->GetTable(i4);

            UPInt startIndex3 = 0;
            UPInt endIndex3   = Heap_Lv3_TableSize - 1;

            if ((i4 == startIndex4) && (i5 == startIndex5))
                startIndex3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            if ((i4 == endIndex4) && (i5 == endIndex5))
                endIndex3 = (lastAddr & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            for (UPInt i3 = startIndex3; i3 <= endIndex3; ++i3)
            {
                const HeapHeader3* table3 = table4->GetTable(i3);

                UPInt startIndex2 = 0;
                UPInt endIndex2   = Heap_Lv2_TableSize - 1;

                if ((i3 == startIndex3) && (i4 == startIndex4) && (i5 == startIndex5))
                    startIndex2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                if ((i3 == endIndex3) && (i4 == endIndex4) && (i5 == endIndex5))
                    endIndex2 = (lastAddr & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                for (UPInt i2 = startIndex2; i2 <= endIndex2; ++i2)
                {
                    const HeapHeader2* table2 = table3->GetTable(i2);

                    UPInt startIndex1 = 0;
                    UPInt endIndex1   = Heap_Lv1_TableSize - 1;

                    if ((i2 == startIndex2) && (i3 == startIndex3) &&
                        (i4 == startIndex4) && (i5 == startIndex5))
                        startIndex1 = (address & Heap_Lv2_PageMask) >> Heap_Lv1_PageShift;

                    if ((i2 == endIndex2) && (i3 == endIndex3) &&
                        (i4 == endIndex4) && (i5 == endIndex5))
                        endIndex1 = (lastAddr & Heap_Lv2_PageMask) >> Heap_Lv1_PageShift;

                    for (UPInt i1 = startIndex1; i1 <= endIndex1; ++i1)
                    {
                        HeapHeader1* table1 = table2->GetTable(i1);
                        table1->pSegment = seg;
                    }
                }
            }
        }
    }
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_PageTable_SetSegmentInRange

// @f4 0x1422f1e30  Scaleform/kernel/heappt/HeapPT_PageTable.cpp:173
namespace ns_Scaleform_HeapPT_PageTable_UnmapRange {
namespace Scaleform {
namespace Heap {

struct HeapSegment;

}  // namespace Heap
}  // namespace Scaleform

namespace Scaleform {
namespace HeapPT {

typedef unsigned __int64 UPInt;

class Starter;

// Frees a page-table block through the bootstrapping starter allocator.
extern "C" void Scaleform_HeapPT_Starter_Free(void* starter, void* block, UPInt size, UPInt align);

// One level-1 header points at the heap segment that owns its 4 KB page.
struct HeapHeader1
{
    Scaleform::Heap::HeapSegment* pSegment;
};

// Header of a page-table level: a pointer to the next table plus a reference
// count used while mapping and unmapping address ranges.
template<class T, UPInt N>
class HeapHeader
{
public:
    T* GetTable() const { return pTable; }
    T* GetTable(UPInt i) const { return &pTable[i]; }

    void Release(Starter* starter)
    {
        if (--RefCount == 0)
        {
            Scaleform_HeapPT_Starter_Free(starter, pTable, sizeof(T) * N, sizeof(void*) * N);
            pTable = 0;
        }
    }

private:
    T*    pTable;
    UPInt RefCount;
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;
typedef HeapHeader5                    HeapHeaderRoot;

enum
{
    Heap_Lv1_PageShift = 12,
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv6_PageShift = 64,

    Heap_Lv1_TableSize = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),

    Heap_Root_TableSize = Heap_Lv5_TableSize
};

static const UPInt Heap_Lv1_PageMask = (UPInt(1) << Heap_Lv1_PageShift) - 1;
static const UPInt Heap_Lv2_PageMask = (UPInt(1) << Heap_Lv2_PageShift) - 1;
static const UPInt Heap_Lv3_PageMask = (UPInt(1) << Heap_Lv3_PageShift) - 1;
static const UPInt Heap_Lv4_PageMask = (UPInt(1) << Heap_Lv4_PageShift) - 1;
static const UPInt Heap_Lv5_PageMask = (UPInt(1) << Heap_Lv5_PageShift) - 1;

class PageTable
{
public:
    void UnmapRange(void* mem, UPInt size);

private:
    Starter*        pStarter;
    HeapHeaderRoot  RootTable[Heap_Root_TableSize];
};

// src: PC_PDB_2019 0x1422f1e30
void PageTable::UnmapRange(void* mem, UPInt size)
{
    UPInt address = (UPInt)mem;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = (address + size - 1) >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        HeapHeaderRoot* table5 = RootTable + i5;

        UPInt i4 = 0;
        UPInt endIndex4 = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            i4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;
        if (i5 == endIndex5)
            endIndex4 = ((address + size - 1) & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        UPInt startIndex4 = i4;

        for (; i4 <= endIndex4; ++i4)
        {
            HeapHeader4* table4 = table5->GetTable(i4);

            UPInt i3 = 0;
            UPInt endIndex3 = Heap_Lv3_TableSize - 1;

            if (i4 == startIndex4)
                i3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;
            if (i4 == endIndex4)
                endIndex3 = ((address + size - 1) & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            UPInt startIndex3 = i3;

            for (; i3 <= endIndex3; ++i3)
            {
                HeapHeader3* table3 = table4->GetTable(i3);

                UPInt i2 = 0;
                UPInt endIndex2 = Heap_Lv2_TableSize - 1;

                if (i3 == startIndex3)
                    i2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;
                if (i3 == endIndex3)
                    endIndex2 = ((address + size - 1) & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                for (; i2 <= endIndex2; ++i2)
                {
                    HeapHeader2* table2 = table3->GetTable(i2);

                    table2->Release(pStarter);
                }
                table3->Release(pStarter);
            }
            table4->Release(pStarter);
        }
        table5->Release(pStarter);
    }
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_PageTable_UnmapRange
