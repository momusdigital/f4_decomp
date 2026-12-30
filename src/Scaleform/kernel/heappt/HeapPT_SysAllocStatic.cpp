// Functions of Scaleform/kernel/heappt/HeapPT_SysAllocStatic in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14203aa40  Scaleform/kernel/sf_sysalloc.h:166
namespace ns_Scaleform_SysAllocPaged_ctor {
struct SysAllocPaged;

struct SysAllocPaged
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_SysAllocPaged_vftable[];

SysAllocPaged* Scaleform_SysAllocPaged_ctor(SysAllocPaged* apArg1)
{
    apArg1->m0 = Scaleform_SysAllocPaged_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_SysAllocPaged_ctor

// @f4 0x14203aa50  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:34
extern uint8_t Scaleform_SysAllocStatic_vftable[];
extern void Scaleform_SysAllocStatic_AddMemSegment(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_HeapPT_AllocLite_ctor(uint64_t, uint64_t);

uint64_t * Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic(uint64_t *self,int64_t mem1,uint64_t size1,int64_t mem2, uint64_t size2,int64_t mem3,uint64_t size3,int64_t mem4, uint64_t size4)
{
  uint64_t value1;

  self[1] = 0x1000;
  *self = reinterpret_cast<uint64_t>(Scaleform_SysAllocStatic_vftable);
  value1 = 0;
  self[2] = 0;
  self[3] = 0;
  self[0x2c] = 0;
  if (self + 4 != (uint64_t *)0x0) {
    value1 = Scaleform_HeapPT_AllocLite_ctor((uint64_t)(self + 4), (uint64_t)(0x1000));
  }
  self[3] = value1;
  if (mem1 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(self), (uint64_t)(mem1), (uint64_t)(size1));
  }
  if (mem2 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(self), (uint64_t)(mem2), (uint64_t)(size2));
  }
  if (mem3 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(self), (uint64_t)(mem3), (uint64_t)(size3));
  }
  if (mem4 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(self), (uint64_t)(mem4), (uint64_t)(size4));
  }
  return self;
}

// @f4 0x14203ab20  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:50
namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2 {
extern void* Scaleform_SysAllocStatic_vftable;

void* Scaleform_HeapPT_AllocLite_ctor(void* child);

struct SysAllocStatic {
    void* vftable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint8_t unk30[0x130];
    void* unk160;
};

SysAllocStatic* Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2(SysAllocStatic* self, void* minSize)
{
    self->unk08 = minSize;
    self->vftable = &Scaleform_SysAllocStatic_vftable;
    void* result = 0;
    uintptr_t child = (uintptr_t)self;
    child += 0x20;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk160 = 0;
    if (child)
        result = Scaleform_HeapPT_AllocLite_ctor((void*)child);
    self->unk18 = result;
    return self;
}
}   // namespace ns_Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic_2

// @f4 0x14203ab80
namespace ns_Scaleform_SysAllocPaged_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_SysAllocBase_vftable;

struct SysAllocPaged {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
SysAllocPaged *Scaleform_SysAllocPaged_scalar_deleting_dtor(SysAllocPaged *object, unsigned char flags)
{
    object->vftable = &Scaleform_SysAllocBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_SysAllocPaged_scalar_deleting_dtor

// @f4 0x14203abb0
namespace ns_Scaleform_SysAllocStatic_scalar_deleting_dtor {
struct SysAllocStatic;

struct SysAllocStatic
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_SysAllocBase_vftable[];
void operator_delete_BGSAIWorldLocation(SysAllocStatic*, unsigned char);

void* Scaleform_SysAllocStatic_scalar_deleting_dtor(SysAllocStatic* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_SysAllocStatic_scalar_deleting_dtor

// @f4 0x14203abe0  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:59
namespace ns_Scaleform_SysAllocStatic_AddMemSegment {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
};

namespace HeapPT {
    struct TreeSeg {
        unsigned __int64 dummy[4];
        void* Buffer;
        unsigned __int64 Size;
        unsigned __int64 UseCount;
        unsigned __int64 pad;
    };

    class AllocLite {
    public:
        void InitSegment(TreeSeg* seg);
    };
}

class SysAllocStatic : public SysAllocPaged {
public:
    enum { MaxSegments = 4 };

    // src: PC_PDB_2019 0x14203abe0
    void AddMemSegment(void* mem, unsigned __int64 size);

    unsigned __int64 MinSize;
    unsigned __int64 NumSegments;
    HeapPT::AllocLite* pAllocator;
    unsigned __int64 PrivateData[8];
    unsigned __int64 Segments[MaxSegments][8];
    unsigned __int64 TotalSpace;
};

void SysAllocStatic::AddMemSegment(void* mem, unsigned __int64 size)
{
    unsigned __int64 segMem = ((unsigned __int64)mem + MinSize - 1) & ~(MinSize - 1);
    unsigned __int64 segEnd = ((unsigned __int64)mem + size) & ~(MinSize - 1);
    if (NumSegments < MaxSegments)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)&Segments[NumSegments];
        seg->Buffer = (void*)segMem;
        seg->Size = segEnd - segMem;
        seg->UseCount = 0;
        TotalSpace += seg->Size;
        pAllocator->InitSegment(seg);
        NumSegments++;
    }
}

}
}   // namespace ns_Scaleform_SysAllocStatic_AddMemSegment

// @f4 0x14203ac50  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:86
namespace ns_Scaleform_SysAllocStatic_Alloc {
struct SysAllocStatic;

struct SysAllocStatic
{
    uint8_t pad0[0x18];
    void* pAllocator; // +0x18
};

void Scaleform_HeapPT_AllocLite_Alloc(void*, void*, void*, void*);

void Scaleform_SysAllocStatic_Alloc(SysAllocStatic* apArg1, void* size, void* alignment)
{
    __int64 tmp;
    Scaleform_HeapPT_AllocLite_Alloc(apArg1->pAllocator, size, alignment, &tmp);
}
}   // namespace ns_Scaleform_SysAllocStatic_Alloc

// @f4 0x14203ac70  Scaleform/kernel/sf_sysalloc.h:186
namespace ns_Scaleform_SysAllocPaged_AllocSysDirect {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_AllocSysDirect();
};

int BGSActionData::Scaleform_SysAllocPaged_AllocSysDirect() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_AllocSysDirect

// @f4 0x14203ac80  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:115
namespace ns_Scaleform_SysAllocStatic_Free {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_SysAllocStatic.cpp, SysAllocStatic::Free
// src: PC_PDB_2019 0x14203ac80

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t UByte;

namespace HeapPT {

struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    void*       Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    uint16_t    AlignShift;
    uint16_t    HeadBytes;
};

class AllocLite
{
public:
    void Free(TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);
};

} // HeapPT

class SysAllocStatic
{
public:
    virtual ~SysAllocStatic();
    virtual bool Free(void* ptr, UPInt size, UPInt alignment);

    UPInt               MinSize;
    UPInt               NumSegments;
    HeapPT::AllocLite*  pAllocator;
    UPInt               PrivateData[8];
    UPInt               Segments[4][8];
    UPInt               TotalSpace;
};

extern "C" void Scaleform_HeapPT_AllocLite_Free(HeapPT::AllocLite* allocator, HeapPT::TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);

bool SysAllocStatic::Free(void* ptr, UPInt size, UPInt alignment)
{
    UPInt i;
    for (i = 0; i < NumSegments; ++i)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)Segments[i];
        if (ptr >= seg->Buffer &&
            ptr <  seg->Buffer + seg->Size)
        {
            Scaleform_HeapPT_AllocLite_Free(pAllocator, seg, ptr, size, alignment);
            return true;
        }
    }
    return false;
}

} // Scaleform
}   // namespace ns_Scaleform_SysAllocStatic_Free

// @f4 0x14203ad00  Scaleform/kernel/sf_sysalloc.h:187
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_FreeSysDirect()
{
    return false;
}

// @f4 0x14203ad10  Scaleform/kernel/sf_sysalloc.h:189
namespace ns_Scaleform_SysAllocPaged_GetBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetBase();
};

int BGSActionData::Scaleform_SysAllocPaged_GetBase() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetBase

// @f4 0x14203ad20  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:141
struct Slot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t count;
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
    Slot slots[1];
};

uint64_t Scaleform_SysAllocStatic_GetBase(Container* container)
{
    uint64_t result = ~0ULL;
    uint64_t count = container->count;
    if (count != 0)
    {
        Slot* slot = container->slots;
        do
        {
            if (slot->unk00 < result)
                result = slot->unk00;
            slot = (Slot*)((uint8_t*)slot + 0x40);
        } while (--count);
    }
    return result;
}

// @f4 0x14203ad60  Scaleform/kernel/sf_sysalloc.h:192
namespace ns_Scaleform_SysAllocPaged_GetFootprint {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetFootprint();
};

int BGSActionData::Scaleform_SysAllocPaged_GetFootprint() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetFootprint

// @f4 0x14203ad70  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:169
namespace ns_Scaleform_SysAllocStatic_GetFootprint {
struct SysAllocStatic;

struct SysAllocStatic
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* Scaleform_SysAllocStatic_GetFootprint(SysAllocStatic* apArg1)
{
    return apArg1->m160;
}
}   // namespace ns_Scaleform_SysAllocStatic_GetFootprint

// @f4 0x14203ad80  Scaleform/kernel/heappt/HeapPT_AllocLite.h:152
namespace ns_Scaleform_HeapPT_AllocLite_GetFreeBytes {
// src: PC_PDB_2019 0x14203ad80
//
// Returns the number of free bytes in the allocator's block granule.

namespace Scaleform {
    namespace HeapPT {
        class AllocLite {
        public:
            unsigned __int64 MinShift;     // +0x00
            unsigned __int64 MinSize;      // +0x08
            unsigned __int64 MinMask;      // +0x10
            void* SizeTree;                // +0x18
            void* AddrTree;                // +0x20
            unsigned __int64 FreeBlocks;   // +0x28

            unsigned __int64 GetFreeBytes() const;
        };
    }
}

unsigned __int64 Scaleform::HeapPT::AllocLite::GetFreeBytes() const
{
    return FreeBlocks << MinShift;
}
}   // namespace ns_Scaleform_HeapPT_AllocLite_GetFreeBytes

// @f4 0x14203ad90  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:76
namespace ns_Scaleform_SysAllocStatic_GetInfo {
struct SysAllocStatic;
struct AllocLite;
struct Info;

struct SysAllocStatic
{
    uint8_t pad0[0x18];
    AllocLite* m18; // +0x18
};

struct AllocLite
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Info
{
    void* MinAlign; // +0x0
    void* MaxAlign; // +0x8
    void* Granularity; // +0x10
    uint8_t pad18[0x10];
    unsigned char HasRealloc; // +0x28
};


int Scaleform_SysAllocStatic_GetInfo(SysAllocStatic* apArg1, Info* i)
{
    void* value = apArg1->m18->m8;
    i->HasRealloc = 1;
    i->MaxAlign = 0;
    i->Granularity = 0;
    i->MinAlign = value;
    return 0;
}
}   // namespace ns_Scaleform_SysAllocStatic_GetInfo

// @f4 0x14203adb0  Scaleform/kernel/heappt/HeapPT_AllocLite.h:151
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HeapPT_AllocLite_GetMinSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HeapPT_AllocLite_GetMinSize()
{
    return form;
}

// @f4 0x14203adc0  Scaleform/kernel/sf_sysalloc.h:190
namespace ns_Scaleform_SysAllocPaged_GetSize {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetSize();
};

int BGSActionData::Scaleform_SysAllocPaged_GetSize() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetSize

// @f4 0x14203add0  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:157
namespace ns_Scaleform_SysAllocStatic_GetSize {
// src: PC_PDB_2019 0x14203add0
namespace Scaleform
{

namespace HeapPT
{
// One aligned block of system memory the static allocator hands out.
struct TreeSeg
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 Size;      // 0x28
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};
} // namespace HeapPT

class SysAllocStatic
{
public:
    virtual unsigned __int64 GetSize() const;

private:
    unsigned __int64       MinSize;          // 0x08
    unsigned __int64       NumSegments;      // 0x10
    void*                  pAllocator;       // 0x18
    unsigned __int64       PrivateData[8];   // 0x20
    HeapPT::TreeSeg        Segments[4];      // 0x60
    unsigned __int64       TotalSpace;       // 0x160
};

// Total size of the memory the active segments cover.
unsigned __int64 SysAllocStatic::GetSize() const
{
    unsigned __int64 i;
    unsigned __int64 s = 0;

    for (i = 0; i < NumSegments; ++i)
    {
        s += Segments[i].Size;
    }
    return s;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_SysAllocStatic_GetSize

// @f4 0x14203ae40  Scaleform/kernel/sf_sysalloc.h:193
namespace ns_Scaleform_SysAllocPaged_GetUsedSpace {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetUsedSpace();
};

int BGSActionData::Scaleform_SysAllocPaged_GetUsedSpace() {
    return 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_GetUsedSpace

// @f4 0x14203ae50  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:175
namespace ns_Scaleform_SysAllocStatic_GetUsedSpace {
struct AllocLite
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct SysAllocStatic
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    AllocLite* unk18;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

uint64_t Scaleform_SysAllocStatic_GetUsedSpace(SysAllocStatic* obj)
{
    AllocLite* inner = obj->unk18;
    uint64_t shift = inner->unk00;
    uint64_t amount = inner->unk28;
    return obj->unk160 - (amount << shift);
}
}   // namespace ns_Scaleform_SysAllocStatic_GetUsedSpace

// @f4 0x14203ae70  Scaleform/kernel/sf_sysalloc.h:180
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_ReallocInPlace()
{
    return false;
}

// @f4 0x14203ae80  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:95
namespace ns_Scaleform_SysAllocStatic_ReallocInPlace {
namespace Scaleform
{
namespace HeapPT
{
struct TreeSeg;

class AllocLite
{
public:
    enum ReallocResult { Realloc_Failed, Realloc_Ok, Realloc_Moved };
    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);
};
}

class SysAllocPaged
{
public:
    virtual void Slot0();
};

class SysAllocStatic : public SysAllocPaged
{
public:
    struct Segment
    {
        char TreeSegHdr[0x20];
        unsigned __int64 Start;
        unsigned __int64 Size;
        char Extra[0x10];
    };

    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);

    unsigned __int64 MinSize;           // 0x08
    unsigned __int64 NumSegments;       // 0x10
    HeapPT::AllocLite* pAllocator;      // 0x18
    unsigned __int64 PrivateData[8];    // 0x20
    Segment Segments[4];                // 0x60
    unsigned __int64 TotalSpace;        // 0x160
};

// src: PC_PDB_2019 0x14203ae80
bool SysAllocStatic::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment)
{
    for (unsigned __int64 i = 0; i < NumSegments; ++i)
    {
        Segment& seg = Segments[i];
        if ((unsigned __int64)oldPtr >= seg.Start && (unsigned __int64)oldPtr < seg.Start + seg.Size)
            return pAllocator->ReallocInPlace((HeapPT::TreeSeg*)&seg, oldPtr, oldSize, newSize, alignment) < HeapPT::AllocLite::Realloc_Moved;
    }
    return false;
}
}
}   // namespace ns_Scaleform_SysAllocStatic_ReallocInPlace

// @f4 0x14203af20  Scaleform/kernel/sf_sysalloc.h:194
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitMem() {
}

// @f4 0x14203af30  Scaleform/kernel/heappt/HeapPT_SysAllocStatic.cpp:133
namespace ns_Scaleform_SysAllocStatic_VisitMem {
struct SysAllocStatic;

struct SysAllocStatic
{
    uint8_t pad0[0x18];
    void* pAllocator; // +0x18
};

void Scaleform_HeapPT_AllocLite_VisitMem(void*, void*, int);

void Scaleform_SysAllocStatic_VisitMem(SysAllocStatic* apArg1, void* visitor)
{
    Scaleform_HeapPT_AllocLite_VisitMem(apArg1->pAllocator, visitor, 1);
}
}   // namespace ns_Scaleform_SysAllocStatic_VisitMem

// @f4 0x14203af40  Scaleform/kernel/sf_sysalloc.h:195
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitSegments() {
}
