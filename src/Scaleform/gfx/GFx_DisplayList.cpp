// Functions of Scaleform/gfx/GFx_DisplayList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include "shared/ArrData.h"
#include "shared/MemoryHeap.h"

// @f4 0x142204cc0  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_DepthToIndexContainer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_DepthToIndexContainer(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_DepthToIndexContainer((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x142204ce0  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_DisplayEntry(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_DisplayEntry(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_DisplayEntry((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x142204d00  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_DepthToIndexContainer {
struct DepthToIndexContainer
{
    void** data;
};

typedef int (*Predicate)(void* element, uint32_t key);

int64_t Scaleform_Alg_LowerBoundSliced_DepthToIndexContainer(DepthToIndexContainer* arr, int64_t start, int64_t end, uint32_t* val, Predicate less)
{
    int64_t count = end - start;
    if (count > 0)
    {
        do
        {
            void** data = arr->data;
            uint32_t k = *val;
            int64_t half = count >> 1;
            int64_t mid = half + start;
            if (less(&data[mid], k))
            {
                start = mid + 1;
                count = count - half - 1;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_DepthToIndexContainer

// @f4 0x142204da0  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_DisplayEntry {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    const T& operator[](UPInt index) const { return this->Data[index]; }
};

namespace GFx {
class DisplayList { public: class DisplayEntry { public: char pad[16]; }; };
}

namespace Alg {

// src: PC_PDB_2019 0x142204da0
template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt len = end - start;
    SPInt half;
    SPInt middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = start + half;
        if (less(arr[middle], val))
        {
            start = middle + 1;
            len = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return start;
}

template UPInt LowerBoundSliced<ArrayLH<GFx::DisplayList::DisplayEntry, 2, ArrayDefaultPolicy>, int, int (*)(const GFx::DisplayList::DisplayEntry&, int)>(const ArrayLH<GFx::DisplayList::DisplayEntry, 2, ArrayDefaultPolicy>&, UPInt, UPInt, const int&, int (*)(const GFx::DisplayList::DisplayEntry&, int));

} }
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_DisplayEntry

// @f4 0x142204e50  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_DisplayList_DisplayEntry {
struct Object;
struct Object2;
struct DisplayEntry;
struct DisplayObjectBase;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct DisplayEntry
{
    DisplayObjectBase* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct DisplayObjectBase
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void* Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_Alg_Swap_Scaleform_GFx_DisplayList_DisplayEntry(Object* a, DisplayEntry* b)
{
    Object2* value2 = a->m0;
    if (a->m0 != 0)
    {
        void* value = a->m0;
        ++a->m0->m8;
        value2 = (Object2*)value;
    }
    int value7 = a->m8;
    int value8 = a->mc;
    DisplayObjectBase* value9 = b->m0;
    if (a->m0 != 0)
    {
        int value3 = a->m8;
        int value4 = a->mc;
        void* value5 = b->m0;
        Scaleform_RefCountNTSImpl_Release(a->m0);
        value7 = value3;
        value8 = value4;
        value9 = (DisplayObjectBase*)value5;
    }
    a->m0 = (Object2*)value9;
    if (value9 != 0)
    {
        ++value9->m8;
    }
    a->m8 = b->m8;
    a->mc = b->mc;
    if (b->m0 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(b->m0);
    }
    b->m0 = (DisplayObjectBase*)value2;
    if (value2 != 0)
    {
        ++value2->m8;
    }
    b->m8 = value7;
    b->mc = value8;
    if (value2 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(value2);
    }
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_DisplayList_DisplayEntry

// @f4 0x142205070  Scaleform/gfx/GFx_DisplayList.cpp:29
namespace ns_Scaleform_GFx_DisplayList_ctor {
struct DisplayList;

struct DisplayList
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    unsigned char m2a; // +0x2a
};


DisplayList* Scaleform_GFx_DisplayList_ctor(DisplayList* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m2a = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayList_ctor

// @f4 0x142205090
namespace ns_Scaleform_ArrayBase_dtor_DepthToIndexMapElem {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_DepthToIndexMapElem(Object* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_DepthToIndexMapElem

// @f4 0x1422050b0
void Scaleform_ArrayDataBase_dtor_DisplayEntry();

void Scaleform_ArrayBase_dtor_DisplayEntry(void)
{
    Scaleform_ArrayDataBase_dtor_DisplayEntry();
    return;
}

// @f4 0x1422050c0
namespace ns_Scaleform_ArrayData_dtor_DepthToIndexMapElem {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_DepthToIndexMapElem(Object* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayData_dtor_DepthToIndexMapElem

// @f4 0x1422050e0
void Scaleform_ArrayDataBase_dtor_DisplayEntry();

void Scaleform_ArrayData_dtor_DisplayEntry(void)
{
    Scaleform_ArrayDataBase_dtor_DisplayEntry();
    return;
}

// @f4 0x1422050f0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_DepthToIndexMapElem {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_DepthToIndexMapElem(Object* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_DepthToIndexMapElem

// @f4 0x142205110  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_DisplayEntry {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform { struct RefCountNTSImpl { void Release() const; }; }
using Scaleform::RefCountNTSImpl;
struct DisplayEntry { RefCountNTSImpl* ptr; void* b; };
struct ArrayBase { DisplayEntry* Data; unsigned __int64 Size; };
void Scaleform_ArrayDataBase_dtor_DisplayEntry(ArrayBase* self)
{
  unsigned __int64 n = self->Size;
  DisplayEntry* e = self->Data + (n - 1);
  while (n != 0) {
    RefCountNTSImpl* p = e->ptr;
    if (p) p->Release();
    e--;
    n--;
  }
  Scaleform_Memory_pGlobalHeap->Free(self->Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_DisplayEntry

// @f4 0x1422051c0  Scaleform/gfx/GFx_DisplayList.h:116
namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_operator_assign {
struct CountedPtr;
void Scaleform_RefCountNTSImpl_Release(CountedPtr*);

struct Counted
{
    uint64_t unk00;
    int refCount;
};

struct Holder
{
    Counted* ptr;
    uint32_t unk08;
    uint32_t unk0c;
};

void Scaleform_GFx_DisplayList_DisplayEntry_operator_assign(Holder* self, const Holder* di)
{
    Counted* incoming = di->ptr;
    Counted* previous = self->ptr;

    if (previous != nullptr)
        Scaleform_RefCountNTSImpl_Release((CountedPtr*)previous);

    self->ptr = incoming;
    if (incoming != nullptr)
        ++incoming->refCount;

    self->unk08 = di->unk08;
    self->unk0c = di->unk0c;
}
}   // namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_operator_assign

// @f4 0x142205260
namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_scalar_deleting_dtor {
struct DisplayEntry;

struct DisplayEntry
{
    void* m0; // +0x0
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_DisplayList_DisplayEntry_scalar_deleting_dtor(DisplayEntry* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_scalar_deleting_dtor

// @f4 0x1422052a0  Scaleform/gfx/GFx_DisplayList.cpp:264
namespace ns_Scaleform_GFx_DisplayList_AddDisplayObject_CharPosInfo {
// Adding a display object at a depth: whatever already sits at that depth is unloaded when asked, the object
// takes its position, colour transform, matrix, ratio, clip depth, blend mode, filters and visibility from the
// placement info, and is inserted into the list.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned int UInt32;

namespace Render {

class Cxform
{
public:
    float M[2][4];
};

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};

class FilterSet;

}

namespace GFx {

class CharPosInfo
{
public:
    bool HasVisibility() const { return HasVisibilityFlag; }

    Render::Cxform ColorTransform;
    Render::Matrix2x4<float> Matrix_1;
    Render::FilterSet* pFilters;
    float Ratio;
    int Depth;
    void* unk50;
    void* unk58;
    UInt16 ClipDepth;
    UInt16 unk62Bits : 9;
    UInt16 HasVisibilityFlag : 1;
    UInt16 unk62Rest : 6;
    UInt8 BlendMode;
    UInt8 Visible;
};

class DisplayObjectBase
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void SetMatrix(const Render::Matrix2x4<float>& m);
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void SetBlendMode(UInt8 mode);
    virtual void vf11();
    virtual void SetRatio(float ratio);
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void SetFilters(Render::FilterSet* filters);
    virtual void vf39();
    virtual void SetVisibleFlag(bool visible);
    virtual void vf3B();
    virtual void vf3C();
    virtual void vf3D();
    virtual void vf3E();
    virtual void vf3F();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void OnEventLoad();

    void SetCxform(const Render::Cxform& cx);
    int GetDepth() const { return Depth; }
    void SetDepth(int depth) { Depth = depth; }
    void SetClipDepth(UInt16 depth) { ClipDepth = depth; }

    enum
    {
        Flag_A = 0x0010,
        Flag_B = 0x1000
    };

    unsigned char unk008[0x24];
    int Depth;
    unsigned char unk030[0x38];
    UInt16 ClipDepth;
    UInt16 Flags;
};

class DisplayList
{
public:
    enum
    {
        Flags_ReplaceIfDepthIsOccupied = 1
    };

    struct DisplayEntry
    {
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

        DisplayObjectBase* pCharacter;
        void* unk08;
    };

    UPInt FindDisplayIndex(int depth) const;
    bool UnloadDisplayObjectAtIndex(DisplayObjectBase* powner, UPInt index);
    void AddEntryAtIndex(DisplayObjectBase* powner, UPInt index, DisplayObjectBase* ch);
    void AddDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch, unsigned long addFlags);

    DisplayEntry* Data;
    UPInt Size;
    UPInt Capacity;
    void* pDepthToIndexMap;
    UPInt CachedIndex;
    UInt16 ModId;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x1422052a0
void DisplayList::AddDisplayObject(DisplayObjectBase* owner, const CharPosInfo& pos, DisplayObjectBase* ch, unsigned long addFlags)
{
    int depth = pos.Depth;
    UPInt size = Size;
    UPInt index = FindDisplayIndex(depth);
    CachedIndex = 0;
    if ((addFlags & Flags_ReplaceIfDepthIsOccupied) && index < size && Data[index].GetDisplayObject()->GetDepth() == depth)
    {
        UnloadDisplayObjectAtIndex(owner, index);
        index = FindDisplayIndex(depth);
    }

    ch->SetDepth(depth);
    ch->SetCxform(pos.ColorTransform);
    ch->SetMatrix(pos.Matrix_1);
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    ch->SetBlendMode(pos.BlendMode);
    ch->SetFilters(pos.pFilters);
    if (pos.HasVisibility())
        ch->SetVisibleFlag(pos.Visible != 0);

    ModId++;
    AddEntryAtIndex(owner, index, ch);
    ch->Flags &= ~(DisplayObjectBase::Flag_A | DisplayObjectBase::Flag_B);
    ch->OnEventLoad();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayList_AddDisplayObject_CharPosInfo

// @f4 0x1422053e0  Scaleform/gfx/GFx_DisplayList.cpp:339
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_DisplayList_AddEntryAtIndex(void);

void Scaleform_GFx_DisplayList_AddDisplayObject(int64_t self,uint64_t owner,uint64_t index,int64_t *ch)
{
  *(short *)(self + 0x28) = *(short *)(self + 0x28) + 1;
  Scaleform_GFx_DisplayList_AddEntryAtIndex();
  *(uint16_t *)((int64_t)ch + 0x6a) = *(uint16_t *)((int64_t)ch + 0x6a) & 0xefef;
                     ((Callback1V)(*(uint64_t *)(*ch + 0x248)))((uint64_t)(ch));
  return;
}

// @f4 0x142205410  Scaleform/gfx/GFx_DisplayList.cpp:352
namespace ns_Scaleform_GFx_DisplayList_AddEntryAtIndex {
struct StackObj20
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

struct DisplayObjectBase;
struct DisplayList;

struct DisplayObjectBase
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct DisplayList
{
    uint8_t pad0[0x28];
    unsigned short m28; // +0x28
    unsigned char m2a; // +0x2a
    void AddEntryAtIndex(void* apArg2, void* apArg3, DisplayObjectBase* apArg4);
};

void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_ArrayBase_InsertAt_DisplayList(DisplayList*, void*, void*, DisplayObjectBase*);
void Scaleform_GFx_DisplayList_InsertIntoRenderTree(void*, void*, void*);

void DisplayList::AddEntryAtIndex(void* owner, void* index, DisplayObjectBase* ch)
{
    StackObj20 di;
    di.m8 = -1;
    di.m0 = ch;
    if (ch != 0)
    {
        ++ch->m8;
    }
    ++m28;
    Scaleform_ArrayBase_InsertAt_DisplayList(this, index, &di, ch);
    Scaleform_GFx_DisplayList_InsertIntoRenderTree(this, owner, index);
    if ((m2a & 2) != 0)
    {
        m2a = m2a | 1;
    }
    if (ch != 0)
    {
        Scaleform_RefCountNTSImpl_Release(ch);
    }
}
}   // namespace ns_Scaleform_GFx_DisplayList_AddEntryAtIndex

// @f4 0x1422054c0  Scaleform/gfx/GFx_DisplayList.cpp:670
namespace ns_Scaleform_GFx_DisplayList_Clear {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace GFx
{

struct Object;
struct Object2;
struct DisplayList;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void* vf66(Object*);
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct DisplayList
{
    void Clear(Object* owner);
    Object4* m0; // +0x0
    unsigned __int64 m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
    unsigned short m28; // +0x28
};

struct Object4
{
    Object5* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void* vf75();
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

void* Scaleform_GFx_MovieImpl_AddMovieDefToKillList(void*, void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_GFx_DisplayList_RemoveFromRenderTree(void*, Object*, int);
void* Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(void*, void*, int);
void* memmove_2(void*, void*, unsigned __int64);

// src: PC_PDB_2019 0x1422054c0
void DisplayList::Clear(Object* owner)
{
    void* value = owner->m20->m10;
    void* result = owner->vf66(owner);
    Scaleform_GFx_MovieImpl_AddMovieDefToKillList(value, result);
    void* value12 = value;
    if (this->m8 != 0)
    {
        Object4* value4;
        do
        {
            ++this->m28;
            value4 = this->m0;
            this->m20 = 0;
            value4->m0->vf75();
            Scaleform_GFx_DisplayList_RemoveFromRenderTree(this, owner, 0);
            value4->m0->m38 = 0;
            if ((unsigned __int64)this->m8 == 1)
            {
                Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(this, this, 0);
            }
            else
            {
                if (this->m0->m0 != 0)
                {
                    Scaleform_RefCountNTSImpl_Release(this->m0->m0);
                }
                memmove_2(this->m0, &this->m0->m10, (this->m8 - 1) << 4);
                --(*(__int64*)&this->m8);
            }
        } while ((*(void**)&this->m8) != 0);
        value12 = value4;
    }
    this->m20 = 0;
    Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(this, this, 0);
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayList_Clear

// @f4 0x1422055b0  Scaleform/gfx/GFx_ASString.h:338
namespace ns_Scaleform_GFx_ASConstString_Compare_CaseInsensitive_Resolved {
struct ASConstString;
struct ASStringNode;
struct Object3;
struct Object4;

struct ASConstString
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    Object4* __restrict m0; // +0x0
    bool Scaleform_GFx_ASConstString_Compare_CaseInsensitive_Resolved(ASConstString* apArg2);
};

struct Object4
{
    bool pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_ASStringNode_ResolveLowercase_Impl(void*, ASConstString*);

bool Object3::Scaleform_GFx_ASConstString_Compare_CaseInsensitive_Resolved(ASConstString* str)
{
    if (str->m0->m10 == 0)
    {
        Scaleform_GFx_ASStringNode_ResolveLowercase_Impl((str->m0), str);
    }
    return (this->m0->m10 == str->m0->m10);
}
}   // namespace ns_Scaleform_GFx_ASConstString_Compare_CaseInsensitive_Resolved

// @f4 0x1422055f0  Scaleform/gfx/GFx_ASString.h:564
namespace ns_Scaleform_GFx_ASString_Compare_CaseInsensitive_Resolved {
struct ASString;
struct ASStringNode;
struct Object3;
struct Object4;

struct ASString
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    Object4* __restrict m0; // +0x0
    bool Scaleform_GFx_ASString_Compare_CaseInsensitive_Resolved(ASString* apArg2);
};

struct Object4
{
    bool pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_ASStringNode_ResolveLowercase_Impl(void*, ASString*);

bool Object3::Scaleform_GFx_ASString_Compare_CaseInsensitive_Resolved(ASString* str)
{
    if (str->m0->m10 == 0)
    {
        Scaleform_GFx_ASStringNode_ResolveLowercase_Impl((str->m0), str);
    }
    return (this->m0->m10 == str->m0->m10);
}
}   // namespace ns_Scaleform_GFx_ASString_Compare_CaseInsensitive_Resolved

// @f4 0x142205760  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayList {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x142205760
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };


    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        namespace DisplayList
        {
            class DisplayEntry
            {
            public:
                ~DisplayEntry()
                {
                    if (pCharacter)
                        pCharacter->Release();
                }

                DisplayObjectBase* pCharacter;
                unsigned           TreeIndex;
                unsigned           MaskTreeIndex;
            };
        }
    }

    template void ConstructorMov<GFx::DisplayList::DisplayEntry >::DestructArray(GFx::DisplayList::DisplayEntry* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayList

// @f4 0x1422057b0  Scaleform/gfx/GFx_DisplayList.cpp:34
uint64_t Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(uint64_t *self,int64_t ch)
{
  uint64_t index;
  int64_t *value2;

  index = 0;
  if (self[1] != 0) {
    value2 = (int64_t *)*self;
    do {
      if (*value2 == ch) {
        return index;
      }
      index = index + 1;
      value2 = value2 + 2;
    } while (index < (uint64_t)self[1]);
  }
  return 0xffffffffffffffff;
}

// @f4 0x1422057e0  Scaleform/gfx/GFx_DisplayList.cpp:1372
namespace ns_Scaleform_GFx_DisplayList_FindDisplayIndex_int {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}

    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ArrayData() : Data(0), Size(0) { Policy.Capacity = 0; }

    void Resize(UPInt newSize);
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Alg {

template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle;
            first++;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return (UPInt)first;
}

template <class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

} // namespace Alg

namespace GFx {

class DisplayObjectBase
{
public:
    int GetDepth() const { return Depth; }

    unsigned char unk00[0x2C];
    int Depth;
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        static int DepthLess(const DisplayEntry& e, int depth) { return e.GetCharacter()->GetDepth() < depth; }

        DisplayObjectBase* GetCharacter() const { return pCharacter; }
        int GetDepth() const { return GetCharacter()->GetDepth(); }

        DisplayObjectBase* pCharacter;
        void* unk08;
    };

    struct DepthToIndexMapElem
    {
        static int Less(const DepthToIndexMapElem& e, int depth) { return e.Depth < depth; }

        int Depth;
        unsigned Index;
    };

    struct DepthToIndexContainer
    {
        struct ArrayHolder
        {
            ArrayData<DepthToIndexMapElem, AllocatorLH<DepthToIndexMapElem, 2>, ArrayDefaultPolicy> Data;
        } Array;

        void SetElement(UPInt index, int depth, unsigned arrayIndex);
    };

    ArrayData<DisplayEntry, AllocatorLH<DisplayEntry, 2>, ArrayDefaultPolicy> DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    void* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

} // namespace GFx
} // namespace Scaleform

extern "C" unsigned __int64 Scaleform_GFx_DisplayList_FindDisplayIndex_int(Scaleform::GFx::DisplayList* self, int depth)
{
    using namespace Scaleform;
    using namespace Scaleform::GFx;
    typedef Scaleform::GFx::DisplayList::DisplayEntry DisplayEntry;
    typedef Scaleform::GFx::DisplayList::DepthToIndexMapElem DepthToIndexMapElem;
    typedef Scaleform::GFx::DisplayList::DepthToIndexContainer DepthToIndexContainer;

    if ((self->Flags & 1) != 0)
    {
        SPInt rv = -1;
        if (self->DisplayObjectArray.GetSize() > 10)
        {
            UPInt reqdCapacity = 0;
            if (!self->DepthToIndexMap)
            {
                AllocInfo allocInfo(322);
                DepthToIndexContainer* map = (DepthToIndexContainer*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(
                    self, sizeof(DepthToIndexContainer), &allocInfo);
                if (map)
                {
                    map->Array.Data.Data = 0;
                    map->Array.Data.Size = 0;
                    map->Array.Data.Policy.Capacity = 0;
                }
                else
                    map = 0;
                self->DepthToIndexMap = map;
            }
            for (UPInt i = 0, n = self->DisplayObjectArray.GetSize(); i < n; ++i)
            {
                const DisplayEntry& de = self->DisplayObjectArray[i];
                if (rv == -1 && de.GetDepth() >= depth)
                    rv = (SPInt)i;
                if (de.GetDepth() != -1)
                {
                    self->DepthToIndexMap->SetElement(reqdCapacity, de.GetDepth(), unsigned(i));
                    ++reqdCapacity;
                }
            }
            self->DepthToIndexMap->Array.Data.Resize(reqdCapacity);
        }
        else
        {
            if (self->DepthToIndexMap)
                self->DepthToIndexMap->Array.Data.Resize(0);
        }
        self->Flags &= ~1;
        if (rv != -1)
            return (UPInt)rv;
    }

    UPInt rv;
    if (!(self->Flags & 2))
    {
        rv = Alg::LowerBound(self->DisplayObjectArray, depth, &DisplayEntry::DepthLess);
    }
    else
    {
        if (self->DepthToIndexMap && self->DisplayObjectArray.GetSize() > 10)
        {
            UPInt i = Alg::LowerBound(self->DepthToIndexMap->Array.Data, depth, &DepthToIndexMapElem::Less);
            if (i == self->DepthToIndexMap->Array.Data.Size)
                return self->DisplayObjectArray.GetSize();
            rv = self->DepthToIndexMap->Array.Data[i].Index;
        }
        else
        {
            UPInt n;
            n = rv = self->DisplayObjectArray.GetSize();
            for (UPInt i = 0; i < n; ++i)
            {
                const DisplayEntry& de = self->DisplayObjectArray[i];
                if (de.GetDepth() >= depth)
                {
                    rv = i;
                    break;
                }
            }
        }
    }
    return rv;
}
}   // namespace ns_Scaleform_GFx_DisplayList_FindDisplayIndex_int

// @f4 0x142205ce0  Scaleform/gfx/GFx_DisplayList.cpp:77
namespace ns_Scaleform_GFx_DisplayList_GetCharacterAtDepth {
namespace Scaleform {

struct RefCountNTSImpl
{
    virtual ~RefCountNTSImpl();
    void Release() const throw();
    int RefCount;                       // 0x08
    void AddRef() { ++RefCount; }
};

namespace GFx {

class ResourceId
{
public:
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    bool operator==(const ResourceId& other) const { return Id == other.Id; }
    unsigned long Id;
};

class DisplayObjectBase : public RefCountNTSImpl
{
public:
    char pad10[0x28 - 0x10];
    ResourceId Id;                      // 0x28
    int Depth;                          // 0x2c
};

struct DisplayEntry
{
    DisplayObjectBase* pCharacter;
    void* pOther;
};

class DisplayList
{
public:
    DisplayObjectBase* GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* pindex) const;
    unsigned __int64 FindDisplayIndex(int depth) const;

    DisplayEntry* Data;                 // 0x00
    unsigned __int64 Size;              // 0x08
    unsigned __int64 Policy;
};

// src: PC_PDB_2019 0x142205ce0
DisplayObjectBase* DisplayList::GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* pindex) const
{
    unsigned __int64 i = FindDisplayIndex(depth);
    unsigned __int64 n = Size;
    if (i < n && Data[i].pCharacter->Depth == depth && i != (unsigned __int64)-1)
    {
        for (; i < n; i++)
        {
            DisplayObjectBase* ch = Data[i].pCharacter;
            if (ch)
                ch->AddRef();
            if (ch->Depth == depth && ch->Id == id)
            {
                if (pindex)
                    *pindex = i;
                ch->Release();
                return ch;
            }
            ch->Release();
        }
    }
    return 0;
}

}}
}   // namespace ns_Scaleform_GFx_DisplayList_GetCharacterAtDepth

// @f4 0x142205de0  Scaleform/gfx/GFx_DisplayList.cpp:45
namespace ns_Scaleform_GFx_DisplayList_GetDisplayIndex {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t key;
};

struct DisplayList
{
    Object** entries;
    uint64_t count;
    uint64_t GetDisplayIndex(int key);
};

uint64_t Scaleform_GFx_DisplayList_FindDisplayIndex_int(DisplayList* table);

uint64_t DisplayList::GetDisplayIndex(int depth)
{
    uint64_t index = Scaleform_GFx_DisplayList_FindDisplayIndex_int(this);
    if (index < count)
    {
        Object* entry = entries[index * 2];
        if (entry->key == depth)
            return index;
    }
    return (uint64_t)-1;
}
}   // namespace ns_Scaleform_GFx_DisplayList_GetDisplayIndex

// @f4 0x142205e20  Scaleform/gfx/GFx_DisplayList.cpp:58
namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectAtDepth {
namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int Depth;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint16_t ClipDepth;
    uint16_t Flags;

    int GetDepth() const { return Depth; }
    bool IsMarkedForRemove() const { return (Flags & 0x40) != 0; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pObject;
        uint64_t unk08;
    };

    struct DisplayEntryArray
    {
        DisplayEntry* Data;
        size_t Size;
        size_t Capacity;
    };

    size_t FindDisplayIndex(int depth) const;

    size_t GetDisplayIndex(int depth) const
    {
        size_t index = FindDisplayIndex(depth);
        if (index >= DisplayObjectArray.Size || DisplayObjectArray.Data[index].pObject->GetDepth() != depth)
            return (size_t)-1;
        return index;
    }

    DisplayObjectBase* GetDisplayObjectAtDepth(int depth, bool* pisMarkedForRemove) const;

    DisplayEntryArray DisplayObjectArray;
};

// src: PC_PDB_2019 0x142205e20
DisplayObjectBase* DisplayList::GetDisplayObjectAtDepth(int depth, bool* pisMarkedForRemove) const
{
    size_t index = GetDisplayIndex(depth);
    if (index != (size_t)-1)
    {
        DisplayObjectBase* ch = DisplayObjectArray.Data[index].pObject;
        if (ch->GetDepth() == depth)
        {
            if (pisMarkedForRemove)
                *pisMarkedForRemove = ch->IsMarkedForRemove();
            return ch;
        }
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectAtDepth

// @f4 0x142205ea0  Scaleform/gfx/GFx_DisplayList.cpp:98
namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectAtDepthAndUnmark {
// src: PC_PDB_2019 0x142205ea0
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    char pad[0x2c];
    int Depth;               // +0x2c
    char pad30[0x3a];
    union
    {
        unsigned short Flags;            // +0x6a
        volatile unsigned char FlagsLo;
    };
    int GetDepth() const { return Depth; }
    bool IsMarkedForRemove() const { unsigned char f = FlagsLo >> 6; return f & 1; }
    void ClearMarkForRemove() { Flags &= ~0x40; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        void* pData;
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };
    DisplayEntry* pEntries;
    unsigned __int64 EntryCount;

    unsigned __int64 FindDisplayIndex(int depth) const;
    unsigned __int64 GetDisplayIndex(int depth) const
    {
        unsigned __int64 index = FindDisplayIndex(depth);
        if (index < EntryCount && pEntries[index].GetDisplayObject()->GetDepth() == depth)
            return index;
        return ~0ull;
    }
    DisplayObjectBase* GetDisplayObjectAtDepthAndUnmark(DisplayObjectBase* owner, int depth);
private:
    void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);
};

DisplayObjectBase* DisplayList::GetDisplayObjectAtDepthAndUnmark(DisplayObjectBase* owner, int depth)
{
    unsigned __int64 index = GetDisplayIndex(depth);
    if (index != ~0ull)
    {
        DisplayObjectBase* ch = pEntries[index].GetDisplayObject();
        if (ch->GetDepth() == depth)
        {
            if (ch->IsMarkedForRemove())
            {
                InsertIntoRenderTree(owner, index);
                pEntries[index].GetDisplayObject()->ClearMarkForRemove();
            }
            return ch;
        }
    }
    return 0;
}

} }
}   // namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectAtDepthAndUnmark

// @f4 0x1422064c0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_DisplayList {
extern "C" void* memmove_2(void* dst, const void* src, size_t count);

namespace Scaleform {
namespace GFx {
namespace DisplayList {

class DisplayObjectBase {
    uintptr_t _pad0;
public:
    uint32_t refCount;
};

class DisplayEntry {
public:
    DisplayObjectBase* pCharacter;
    uint32_t TreeIndex;
    uint32_t MaskTreeIndex;

    DisplayEntry& operator=(const DisplayEntry& other)
    {
        pCharacter = 0;
        pCharacter = other.pCharacter;
        if (pCharacter)
            ++pCharacter->refCount;
        TreeIndex = other.TreeIndex;
        MaskTreeIndex = other.MaskTreeIndex;
        return *this;
    }
};

}
}

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorLH {};

template <class T, class A, class P>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* oldData, size_t newCount);

    T* elems;
    size_t count;
    size_t capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P> {
    typedef T ValueType;
};

template <class D>
struct ArrayBase {
    D Data;

    void InsertAt(size_t index, const typename D::ValueType& val);
};

}

typedef Scaleform::ArrayData<
    Scaleform::GFx::DisplayList::DisplayEntry,
    Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>,
    Scaleform::ArrayDefaultPolicy> DisplayEntryArrayData;

void Scaleform::ArrayBase<DisplayEntryArrayData>::InsertAt(
    size_t index, const Scaleform::GFx::DisplayList::DisplayEntry& val)
{
    // src: PC_PDB_2019 0x1422064c0
    typedef Scaleform::GFx::DisplayList::DisplayEntry Entry;

    size_t oldCount = Data.count;
    size_t newCount = oldCount + 1;
    Data.ResizeNoConstruct(this, newCount);

    if (newCount > oldCount) {
        Entry* slot = Data.elems + oldCount;
        size_t remaining = newCount - oldCount;
        if (remaining == 0)
            goto afterInit;
        do {
            if (slot) {
                slot->pCharacter = 0;
                slot->TreeIndex = 0xFFFFFFFFu;
                slot->MaskTreeIndex = 0xFFFFFFFFu;
            }
            ++slot;
        } while (--remaining);
    afterInit: ;
    }

    size_t count = Data.count;
    if (index < count - 1)
        memmove_2(Data.elems + index + 1, Data.elems + index,
                      (count - index - 1) * sizeof(Entry));

    Entry* dest = &Data.elems[index];
    if (dest)
        *dest = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_DisplayList

// @f4 0x142206b80  Scaleform/gfx/GFx_DisplayList.cpp:368
namespace ns_Scaleform_GFx_DisplayList_MoveDisplayObject {
// src: PC_PDB_2019 0x142206b80 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace Render
    {
        class FilterSet;

        // src: PDB 1.10.155 (enum)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (size)
        class Cxform
        {
        public:
            uint8_t unknown000[0x20];
        };

        // src: PDB 1.10.155 (size)
        template <class T>
        class Matrix2x4
        {
        public:
            T unknown000[0x8];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, HasMatrix, HasCxform, HasBlendMode, HasVisibility)
        struct CharPosInfoFlags
        {
            bool HasMatrix() const { return (Flags & 0x4) != 0; }
            bool HasCxform() const { return (Flags & 0x8) != 0; }
            bool HasBlendMode() const { return (Flags & 0x80) != 0; }
            bool HasVisibility() const { return (Flags & 0x200) != 0; }

            unsigned short Flags;
        };

        // src: PDB 1.10.155 (members, HasMatrix, HasCxform, HasBlendMode, HasVisibility)
        class CharPosInfo
        {
        public:
            bool HasMatrix() const { return Flags.HasMatrix(); }
            bool HasCxform() const { return Flags.HasCxform(); }
            bool HasBlendMode() const { return Flags.HasBlendMode(); }
            bool HasVisibility() const { return Flags.HasVisibility(); }

            Render::Cxform ColorTransform;
            Render::Matrix2x4<float> Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            uint8_t unknown050[0x12];
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;
            uint8_t unknown066[0xa];
        };

        // src: PDB 1.10.155 (base, members, Mask_MarkedForRemove, MarkForRemove, ClearMarkForRemove, GetDepth, SetCxform, virtual slots)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            enum FlagMasks
            {
                Mask_MarkedForRemove = 0x40
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void SetMatrix(const Render::Matrix2x4<float>& m);
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void SetBlendMode(Render::BlendMode blend);
            virtual void unknownVirtual088();
            virtual void SetRatio(float ratio);
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual bool GetAcceptAnimMoves() const;
            virtual bool GetContinueAnimationFlag() const;
            virtual void SetAcceptAnimMoves(bool accept);
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void SetFilters(const Render::FilterSet* filters);
            virtual void unknownVirtual1c8();
            virtual void SetVisible(bool visible);

            int GetDepth() const { return Depth; }
            void SetCxform(const Render::Cxform& cx);
            void MarkForRemove(bool remove)
            {
                if (remove)
                {
                    Flags |= Mask_MarkedForRemove;
                }
                else
                {
                    Flags &= ~Mask_MarkedForRemove;
                }
            }
            void ClearMarkForRemove() { MarkForRemove(false); }

            uint8_t unknown018[0x14];
            int Depth;
            uint8_t unknown030[0x3a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (DisplayEntry and its members and helpers, members, FindDisplayIndex, InsertIntoRenderTree)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
                void ClearMarkForRemove() { GetDisplayObject()->ClearMarkForRemove(); }
                bool IsInRenderTree() const { return TreeIndex != ~0u; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 FindDisplayIndex(int depth) const;
            void MoveDisplayObject(DisplayObjectBase* owner, const CharPosInfo& pos);

        private:
            void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);

        public:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            void* DepthToIndexMap;
            void* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        void DisplayList::MoveDisplayObject(DisplayObjectBase* owner, const CharPosInfo& pos)
        {
            const int wantedDepth = pos.Depth;
            const unsigned __int64 count = DisplayObjectArray.GetSize();
            const unsigned __int64 slot = FindDisplayIndex(wantedDepth);
            if (slot >= count)
            {
                return;
            }

            DisplayEntry& entry = DisplayObjectArray[slot];
            DisplayObjectBase* object = entry.GetDisplayObject();
            if (object->GetDepth() != wantedDepth)
            {
                return;
            }

            ++ModId;
            // the object stays: it is no longer to be removed
            entry.ClearMarkForRemove();
            if (!entry.IsInRenderTree())
            {
                InsertIntoRenderTree(owner, slot);
            }

            // an object that scripts have taken over ignores the timeline unless it asks to continue
            if (!object->GetAcceptAnimMoves())
            {
                if (!object->GetContinueAnimationFlag())
                {
                    return;
                }
                object->SetAcceptAnimMoves(true);
            }

            if (pos.HasCxform())
            {
                object->SetCxform(pos.ColorTransform);
            }
            if (pos.HasMatrix())
            {
                object->SetMatrix(pos.Matrix_1);
            }
            if (pos.HasBlendMode())
            {
                object->SetBlendMode(static_cast<Render::BlendMode>(pos.BlendMode));
            }
            if (pos.HasVisibility())
            {
                object->SetVisible(pos.Visible != 0);
            }
            object->SetFilters(pos.pFilters.GetPtr());
            object->SetRatio(pos.Ratio);
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayList_MoveDisplayObject

// @f4 0x142206ce0  Scaleform/gfx/GFx_DisplayList.cpp:1256
namespace ns_Scaleform_GFx_DisplayList_PropagateKeyEvent {
namespace Scaleform {

struct RefCountNTSImpl
{
    virtual ~RefCountNTSImpl();
    void Release() const throw();
    int RefCount;                       // 0x08
    void AddRef() { ++RefCount; }
};

namespace GFx {

class EventId;

class DisplayObject : public RefCountNTSImpl
{
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual bool CanPropagateKey();     // 0x1d8
    virtual void w60();
    virtual void w61();
    virtual void w62();
    virtual void w63();
    virtual void w64();
    virtual void w65();
    virtual void w66();
    virtual void w67();
    virtual void w68();
    virtual void w69();
    virtual void w70();
    virtual void w71();
    virtual void w72();
    virtual void w73();
    virtual void w74();
    virtual void w75();
    virtual void w76();
    virtual void w77();
    virtual void w78();
    virtual void w79();
    virtual void w80();
    virtual void w81();
    virtual void w82();
    virtual void w83();
    virtual void w84();
    virtual void w85();
    virtual void w86();
    virtual void w87();
    virtual void w88();
    virtual void w89();
    virtual void w90();
    virtual void w91();
    virtual void w92();
    virtual void w93();
    virtual void w94();
    virtual void w95();
    virtual void w96();
    virtual void w97();
    virtual void w98();
    virtual void w99();
    virtual void w100();
    virtual void PropagateKeyEvent(const EventId& id, int* pkeyMask);   // 0x328

    char pad10[0x6a - 0x10];
    uint16_t Flags6a;                   // 0x6a
    bool F() const { return ((Flags6a >> 7) & 1) == 1; }
};

struct DisplayEntry
{
    DisplayObject* pCharacter;
    void* pOther;
};

class DisplayList
{
public:
    void PropagateKeyEvent(const EventId& id, int* pkeyMask);

    DisplayEntry* Data;                 // 0x00
    uint64_t Size;                      // 0x08
    uint64_t Policy;
};

// src: PC_PDB_2019 0x142206ce0
void DisplayList::PropagateKeyEvent(const EventId& id, int* pkeyMask)
{
    for (uint64_t i = 0; i < Size; i++)
    {
        DisplayObject* ch = Data[i].pCharacter;
        if (ch)
            ch->AddRef();
        if (ch->CanPropagateKey() && ch->F())
            ch->PropagateKeyEvent(id, pkeyMask);
        ch->Release();
    }
}

}}
}   // namespace ns_Scaleform_GFx_DisplayList_PropagateKeyEvent

// @f4 0x142206d80  Scaleform/gfx/GFx_DisplayList.cpp:1230
namespace ns_Scaleform_GFx_DisplayList_PropagateMouseEvent {
// src: PC_PDB_2019 0x142206d80 (Scaleform::GFx::DisplayList::PropagateMouseEvent, GFx/GFx_DisplayList.cpp): walks the
// display list back to front and passes the mouse event to each visible interactive object.

namespace Scaleform
{
	typedef __int64 SPInt;
	typedef unsigned __int64 UPInt;

	namespace GFx
	{
		// src: PC_PDB_2019 (EventId, reduced)
		class EventId;

		// src: Scaleform (GFx/GFx_DisplayObject.h, reduced to the virtual slots used here)
		class DisplayObjectBase
		{
		public:
			virtual void VirtualSlot00();
			virtual void VirtualSlot01();
			virtual void VirtualSlot02();
			virtual void VirtualSlot03();
			virtual void VirtualSlot04();
			virtual void VirtualSlot05();
			virtual void VirtualSlot06();
			virtual void VirtualSlot07();
			virtual void VirtualSlot08();
			virtual void VirtualSlot09();
			virtual void VirtualSlot10();
			virtual void VirtualSlot11();
			virtual void VirtualSlot12();
			virtual void VirtualSlot13();
			virtual void VirtualSlot14();
			virtual void VirtualSlot15();
			virtual void VirtualSlot16();
			virtual void VirtualSlot17();
			virtual void VirtualSlot18();
			virtual void VirtualSlot19();
			virtual void VirtualSlot20();
			virtual void VirtualSlot21();
			virtual void VirtualSlot22();
			virtual void VirtualSlot23();
			virtual void VirtualSlot24();
			virtual void VirtualSlot25();
			virtual void VirtualSlot26();
			virtual void VirtualSlot27();
			virtual void VirtualSlot28();
			virtual void VirtualSlot29();
			virtual void VirtualSlot30();
			virtual void VirtualSlot31();
			virtual void VirtualSlot32();
			virtual void VirtualSlot33();
			virtual void VirtualSlot34();
			virtual void VirtualSlot35();
			virtual void VirtualSlot36();
			virtual void VirtualSlot37();
			virtual void VirtualSlot38();
			virtual void VirtualSlot39();
			virtual void VirtualSlot40();
			virtual void VirtualSlot41();
			virtual void VirtualSlot42();
			virtual void VirtualSlot43();
			virtual void VirtualSlot44();
			virtual void VirtualSlot45();
			virtual void VirtualSlot46();
			virtual void VirtualSlot47();
			virtual void VirtualSlot48();
			virtual void VirtualSlot49();
			virtual void VirtualSlot50();
			virtual void VirtualSlot51();
			virtual void VirtualSlot52();
			virtual void VirtualSlot53();
			virtual void VirtualSlot54();
			virtual void VirtualSlot55();
			virtual void VirtualSlot56();
			virtual void VirtualSlot57();
			virtual void VirtualSlot58();
			virtual bool IsInteractiveObject() const;   // slot 59
		};

		// src: Scaleform (GFx/GFx_InteractiveObject.h, reduced)
		class InteractiveObject : public DisplayObjectBase
		{
		public:
			virtual void VirtualSlot60();
			virtual void VirtualSlot61();
			virtual void VirtualSlot62();
			virtual void VirtualSlot63();
			virtual void VirtualSlot64();
			virtual void VirtualSlot65();
			virtual void VirtualSlot66();
			virtual void VirtualSlot67();
			virtual void VirtualSlot68();
			virtual void VirtualSlot69();
			virtual void VirtualSlot70();
			virtual void VirtualSlot71();
			virtual void VirtualSlot72();
			virtual void VirtualSlot73();
			virtual void VirtualSlot74();
			virtual void VirtualSlot75();
			virtual void VirtualSlot76();
			virtual void VirtualSlot77();
			virtual void VirtualSlot78();
			virtual void VirtualSlot79();
			virtual void VirtualSlot80();
			virtual void VirtualSlot81();
			virtual void VirtualSlot82();
			virtual void VirtualSlot83();
			virtual void VirtualSlot84();
			virtual void VirtualSlot85();
			virtual void VirtualSlot86();
			virtual void VirtualSlot87();
			virtual void VirtualSlot88();
			virtual void VirtualSlot89();
			virtual void VirtualSlot90();
			virtual void VirtualSlot91();
			virtual void VirtualSlot92();
			virtual void VirtualSlot93();
			virtual void VirtualSlot94();
			virtual void VirtualSlot95();
			virtual void VirtualSlot96();
			virtual void VirtualSlot97();
			virtual void VirtualSlot98();
			virtual void PropagateMouseEvent(const EventId& id);   // slot 99

			enum { Mask_Visible = 0x80 };

			bool GetVisible() const { return (Flags & Mask_Visible) != 0; }

			char Unk08[0x62];
			unsigned short Flags;         // 6a
		};

		// src: PC_PDB_2019 (DisplayList)
		class DisplayList
		{
		public:
			struct DisplayEntry
			{
				DisplayObjectBase* pCharacter;   // 00 Ptr<DisplayObjectBase>
				UPInt Depth;                     // 08
			};

			UPInt GetCount() const { return DisplayObjectArray.Size; }
			DisplayObjectBase* GetDisplayObject(UPInt index) const { return DisplayObjectArray.Data[index].pCharacter; }

			void PropagateMouseEvent(const EventId& id);

			struct
			{
				DisplayEntry* Data;   // 00
				UPInt Size;           // 08
				UPInt Policy;         // 10
			} DisplayObjectArray;
		};

		void DisplayList::PropagateMouseEvent(const EventId& id)
		{
			for (SPInt i = (SPInt)GetCount() - 1; i >= 0; i--)
			{
				DisplayObjectBase* ch = GetDisplayObject(i);
				if (ch->IsInteractiveObject())
				{
					InteractiveObject* pch = static_cast<InteractiveObject*>(ch);
					if (pch->GetVisible())
						pch->PropagateMouseEvent(id);
					if (i >= (SPInt)GetCount())
						i = GetCount();
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_DisplayList_PropagateMouseEvent

// @f4 0x142206e20  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_DisplayList {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class DisplayList
{
public:
    struct DepthToIndexMapElem
    {
        int Depth;
        unsigned int Index;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142206e20
template <>
void ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::DisplayList::DepthToIndexMapElem const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_DisplayList

// @f4 0x142206ea0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_DisplayList {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const throw();
};

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorLH {};

namespace GFx { namespace DisplayList {
    class DisplayEntry {
    public:
        ~DisplayEntry() throw() { if (pCharacter) pCharacter->Release(); }
        RefCountNTSImpl* pCharacter;
        void* pOther;
    };
} }

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
    void ResizeNoConstruct(const void* pheapAddr, unsigned long long newSize) throw();
};

template <class T, class Allocator, class Policy>
struct ArrayData : public ArrayDataBase<T, Allocator, Policy> {};

template <class Data>
class ArrayBase {
public:
    Data data;
    void RemoveAt(unsigned long long index);
};

typedef ArrayData<GFx::DisplayList::DisplayEntry, AllocatorLH<GFx::DisplayList::DisplayEntry, 2>, ArrayDefaultPolicy> DisplayEntryArrayData;

// src: PC_PDB_2019 0x142206ea0
template <class Data>
void ArrayBase<Data>::RemoveAt(unsigned long long index)
{
    if (data.Size == 1)
    {
        data.ResizeNoConstruct(this, 0);
    }
    else
    {
        data.Data[index].~DisplayEntry();
        memmove_2(data.Data + index, data.Data + index + 1, (data.Size - index - 1) * sizeof(GFx::DisplayList::DisplayEntry));
        --data.Size;
    }
}

template class ArrayBase<DisplayEntryArrayData>;

}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_DisplayList

// @f4 0x142206f20  Scaleform/gfx/GFx_DisplayList.cpp:523
namespace ns_Scaleform_GFx_DisplayList_RemoveDisplayObject_int {
namespace Scaleform
{
// src: PC_PDB_2019 0x14210ecb0
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

private:
    mutable int RefCount;
};

// src: PC_PDB_2019 0x142206f20
class WeakPtrProxy;
template <class T, int Stat>
class RefCountBaseWeakSupport : public RefCountNTSImpl
{
    WeakPtrProxy* pWeakProxy;
};

namespace GFx
{
// src: PC_PDB_2019 0x142206f20
class ResourceId
{
public:
    enum { InvalidId = 0x40000 };

    ResourceId(const ResourceId& other) : Id(other.Id) {}
    unsigned long GetId() const { return Id; }

private:
    unsigned long Id;
};

class ASMovieRootBase;
class DisplayObject;

// src: PC_PDB_2019 0x142206f20
template <class T>
class LogBase
{
protected:
    virtual ~LogBase();
};

// src: PC_PDB_2019 0x142206f20
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase>
{
public:
    ResourceId GetId() const { return Id; }
    int GetDepth() const { return Depth; }

private:
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
};

// src: PC_PDB_2019 0x142206f20
class DisplayList
{
public:
    void RemoveDisplayObject(DisplayObjectBase* owner, int depth, ResourceId id);
    size_t FindDisplayIndex(int depth) const;
    bool UnloadDisplayObjectAtIndex(DisplayObjectBase* owner, size_t index);

private:
    // src: reasoned from the display entry's object pointer and render tree indices
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    // src: reasoned from the display array's data, size, and capacity
    struct DisplayArray
    {
        DisplayEntry* Data;
        size_t Size;
        size_t Capacity;

        const DisplayEntry& operator[](size_t index) const { return Data[index]; }
    };

    struct DepthToIndexContainer;

    DisplayArray DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x142206f20
void DisplayList::RemoveDisplayObject(DisplayObjectBase* owner, int depth, ResourceId id)
{
    const size_t size = DisplayObjectArray.Size;
    size_t index = FindDisplayIndex(depth);
    if (index < size)
    {
        DisplayObjectBase* character = DisplayObjectArray[index].pCharacter;
        if (character)
            character->AddRef();

        if (character->GetDepth() == depth)
        {
            ++ModId;
            pCachedChar = nullptr;
            if (id.GetId() != ResourceId::InvalidId)
            {
                const DisplayEntry* entry = &DisplayObjectArray[index];
                while (entry->pCharacter->GetId().GetId() != id.GetId())
                {
                    const size_t nextIndex = index + 1;
                    if (nextIndex >= size || entry[1].pCharacter->GetDepth() != depth)
                        goto releaseCharacter;
                    index = nextIndex;
                    entry = &DisplayObjectArray[index];
                }
            }
            UnloadDisplayObjectAtIndex(owner, index);
        }

    releaseCharacter:
        character->Release();
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_RemoveDisplayObject_int

// @f4 0x142207000  Scaleform/gfx/GFx_DisplayList.cpp:605
namespace ns_Scaleform_GFx_DisplayList_RemoveDisplayObject {
struct DisplayList;
struct Object2;

struct DisplayList
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
    unsigned short m28;
    bool RemoveDisplayObject(void* apArg2, void* apArg3);
};

struct Object2
{
    void* m0;
};

void* Scaleform_GFx_DisplayList_UnloadDisplayObjectAtIndex(DisplayList*, void*, __int64, void*);

bool DisplayList::RemoveDisplayObject(void* owner, void* ch)
{
    void* value;
    void* value2;
    __int64 cur = 0;
    Object2* cur2;
    void* result;
    if (m8 != 0)
    {
        value = m8;
        value2 = m0;
        cur2 = (Object2*)value2;
        do
        {
            if (cur2->m0 == ch)
            {
                goto L_39;
            }
            cur = cur + 1;
            cur2 = (Object2*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value);
        return false;
        L_39: ;
        if (cur >= 0)
        {
            ++m28;
            result = Scaleform_GFx_DisplayList_UnloadDisplayObjectAtIndex(this, owner, cur, value);
            m20 = 0;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayList_RemoveDisplayObject

// @f4 0x142207060  Scaleform/gfx/GFx_DisplayList.cpp:617
extern void Scaleform_ArrayBase_RemoveAt_DisplayList(uint64_t, uint64_t);
extern void Scaleform_GFx_DisplayList_RemoveFromRenderTree(void);

void Scaleform_GFx_DisplayList_RemoveEntryAtIndex(int64_t self,uint64_t owner,uint64_t index)
{
  Scaleform_GFx_DisplayList_RemoveFromRenderTree();
  Scaleform_ArrayBase_RemoveAt_DisplayList((uint64_t)(self), (uint64_t)(index));
  *(short *)(self + 0x28) = *(short *)(self + 0x28) + 1;
  *(uint64_t *)(self + 0x20) = 0;
  if ((*(uint8_t *)(self + 0x2a) & 2) != 0) {
    *(uint8_t *)(self + 0x2a) = *(uint8_t *)(self + 0x2a) | 1;
  }
  return;
}

// @f4 0x1422070b0  Scaleform/gfx/GFx_DisplayList.cpp:826
namespace ns_Scaleform_GFx_DisplayList_RemoveFromRenderTree {
extern void Scaleform_GFx_MovieImpl_AddMovieDefToKillList(void *self, void *md);
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(void *self);
extern void Scaleform_GFx_MovieImpl_UpdateTransformParent(void *, void *, void *);
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  void *PNode[2];
  EntryData *data() const {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    const EntryPage *page =
        reinterpret_cast<const EntryPage *>(size_t(this) & ~size_t(4095));
    return page->pSnapshot->data[unsigned(this - page->Entries)];
  }
};
} // namespace ContextImpl
class TreeNode : public ContextImpl::Entry {
public:
  bool IsMask() const { return (data()->Flags >> 4) & 1; }
};
class TreeContainer : public TreeNode {
public:
  TreeNode *GetAt(size_t) const;
  void Remove(size_t, size_t);
  bool Insert(size_t, TreeNode *);
};
} // namespace Render
namespace GFx {
struct ASMovieRoot {
  void *state[2];
  void *movie;
};
class DisplayObjectBase {
public:
  struct Methods {
    void *prefix[66];
    void *(*movieDef)(DisplayObjectBase *);
    void *transform[2];
    Render::TreeContainer *(*container)(DisplayObjectBase *);
  };
  Methods *methods;
  char objectData[24];
  ASMovieRoot *root;
  char renderData[66];
  unsigned short flags;
  bool IsIndirect() const {
    return static_cast<unsigned char>(flags >> 15) & 1;
  }
  void *GetMovieDef() { return methods->movieDef(this); }
  void *Movie() { return root->movie; }
};
struct DisplayEntry {
  DisplayObjectBase *pCharacter;
  unsigned TreeIndex, MaskTreeIndex;
};
class DisplayList {
  DisplayEntry *entries;
  size_t size;
  void RemoveFromRenderTree(DisplayObjectBase *, size_t);
};
// src: PC_PDB_2019 0x1422070b0
void DisplayList::RemoveFromRenderTree(DisplayObjectBase *owner, size_t index) {
  using namespace Render;
  DisplayEntry &entry = entries[index];
  const unsigned invalid = ~0u;

  if (entry.TreeIndex == invalid) {
    if (entry.pCharacter->IsIndirect())
      Scaleform_GFx_MovieImpl_UpdateTransformParent(owner->Movie(), entry.pCharacter, 0);
    return;
  }
  DisplayObjectBase *child = entry.pCharacter;
  void *parentDef = owner->GetMovieDef();
  if (child->GetMovieDef() != parentDef) {
    void *movie = entry.pCharacter->Movie();
    Scaleform_GFx_MovieImpl_AddMovieDefToKillList(movie, entry.pCharacter->GetMovieDef());
  }
  TreeContainer *container = owner->methods->container(owner);

  if (entry.MaskTreeIndex == invalid) {

    TreeContainer *mask =
        static_cast<TreeContainer *>(container->GetAt(entry.TreeIndex));
    int delta = -1;
    if (mask->IsMask()) {
      for (size_t i = index + 1; i < size; ++i) {
        DisplayEntry &next = entries[i];
        if ((next.TreeIndex != entry.TreeIndex ||
             next.MaskTreeIndex == invalid) &&
            next.TreeIndex != invalid)
          break;
        ++index;
        if (next.TreeIndex == invalid)
          continue;
        TreeNode *node = mask->GetAt(0);
        if (node)
          ++node->RefCount;
        mask->Remove(0, 1);
        unsigned dest = next.TreeIndex = entry.TreeIndex + next.MaskTreeIndex;
        next.MaskTreeIndex = invalid;
        container->Insert(dest, node);
        ++delta;
        if (node && !--node->RefCount)
          Scaleform_Render_ContextImpl_Entry_destroyHelper(node);
      }
    }
    container->Remove(entry.TreeIndex + delta + 1, 1);
    for (size_t i = index + 1; i < size; ++i)
      if (entries[i].TreeIndex != invalid)
        entries[i].TreeIndex += delta;
  } else {
    static_cast<TreeContainer *>(container->GetAt(entry.TreeIndex))
        ->Remove(entry.MaskTreeIndex, 1);
    for (size_t i = index + 1; i < size; ++i) {
      if (entries[i].TreeIndex == invalid)
        continue;
      if (entries[i].TreeIndex != entry.TreeIndex)
        break;
      --entries[i].MaskTreeIndex;
    }
  }
  entry.TreeIndex = entry.MaskTreeIndex = invalid;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_RemoveFromRenderTree

// @f4 0x142207570  Scaleform/gfx/GFx_DisplayList.cpp:499
namespace ns_Scaleform_GFx_DisplayList_ReplaceDisplayObjectAtIndex {
struct CountedPtr;

struct DisplayEntry {
    void* object;
    int32_t unk08;
};

struct DisplayList {
    DisplayEntry* slots;
    uint64_t capacity;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2a;
    void ReplaceDisplayObjectAtIndex(void* arg, uint64_t index, void* object);
};
void Scaleform_RefCountNTSImpl_Release(CountedPtr*);
void Scaleform_GFx_DisplayList_ReplaceRenderTreeNode(DisplayList* self, void* a, uint64_t index);
void Scaleform_GFx_DisplayList_InsertIntoRenderTree(DisplayList* self, void* a, uint64_t index);

void DisplayList::ReplaceDisplayObjectAtIndex(void* owner, uint64_t index, void* ch)
{
    if (index >= capacity)
        return;

    ++unk28;
    DisplayEntry* slot = &slots[index];
    unk20 = 0;

    if (slot->object)
        Scaleform_RefCountNTSImpl_Release((CountedPtr*)slot->object);

    slot->object = ch;
    if (ch)
        ++*(int32_t*)((uint8_t*)ch + 8);

    if (slot->unk08 != -1)
        Scaleform_GFx_DisplayList_ReplaceRenderTreeNode(this, owner, index);
    else
        Scaleform_GFx_DisplayList_InsertIntoRenderTree(this, owner, index);

    if (unk2a & 2)
        unk2a |= 1;
}
}   // namespace ns_Scaleform_GFx_DisplayList_ReplaceDisplayObjectAtIndex

// @f4 0x142207610  Scaleform/gfx/GFx_DisplayList.cpp:777
namespace ns_Scaleform_GFx_DisplayList_ReplaceRenderTreeNode {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142207610
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
        bool  HasMask() const       { return (Flags & NF_HasMask) != 0; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        SetMaskNode(TreeNode* node);
    bool        HasMask() const     { return GetReadOnlyData()->HasMask(); }
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
        TreeNode*       pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    bool        Insert(UPInt index, TreeNode* pnode);
    void        Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
        return GetReadOnlyData()->Children.GetAt(index);
    }
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    Render::TreeNode*       GetRenderNode() const;
    virtual Render::TreeContainer* GetRenderContainer() ;
public:
    bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
        unsigned                    MaskTreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
private:
    void ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index);
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                AddMovieDefToKillList(MovieDefImpl*);
public:
    void                UpdateTransformParent(DisplayObjectBase* obj, DisplayObjectBase* transfParent);
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index)
{
    DisplayEntry& dobj = DisplayObjectArray[index];
    if (dobj.GetDisplayObject()->HasIndirectTransform())
    {
        owner->GetMovieImpl()->UpdateTransformParent(dobj.GetDisplayObject(), owner);
        return;
    }
    Render::TreeContainer* pcontainerNode = owner->GetRenderContainer();
    if (dobj.GetDisplayObject()->GetResourceMovieDef() != owner->GetResourceMovieDef())
        dobj.GetDisplayObject()->GetMovieImpl()->AddMovieDefToKillList(dobj.GetDisplayObject()->GetResourceMovieDef());
    Render::TreeNode* node = pcontainerNode->GetAt(dobj.TreeIndex);
    if (dobj.MaskTreeIndex == ~0u)
    {
        if (node->HasMask())
        {
            node->SetMaskNode(dobj.GetDisplayObject()->GetRenderNode());
        }
        else
        {
            pcontainerNode->Remove(dobj.TreeIndex, 1);
            pcontainerNode->Insert(dobj.TreeIndex, dobj.GetDisplayObject()->GetRenderNode());
        }
    }
    else
    {
        Render::TreeContainer* maskNode = static_cast<Render::TreeContainer*>(node);
        maskNode->Remove(dobj.MaskTreeIndex, 1);
        maskNode->Insert(dobj.MaskTreeIndex, dobj.GetDisplayObject()->GetRenderNode());
    }
}
}}
}   // namespace ns_Scaleform_GFx_DisplayList_ReplaceRenderTreeNode

// @f4 0x1422077d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_DepthToIndexMapElem {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class DisplayList
{
public:
    struct DepthToIndexMapElem
    {
        int Depth;
        unsigned int Index;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422077d0
template <>
void ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayList::DepthToIndexMapElem*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayList::DepthToIndexMapElem) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayList::DepthToIndexMapElem*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayList::DepthToIndexMapElem) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_DepthToIndexMapElem

// @f4 0x142207870  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayEntry {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;

class DisplayList
{
public:
    class DisplayEntry
    {
    public:
        Scaleform::GFx::DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142207870
template <>
void ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayList::DisplayEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayList::DisplayEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayList::DisplayEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayList::DisplayEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayEntry

// @f4 0x142207920  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_DepthToIndexMapElem {
struct Object {
    uint64_t* data;
    uint64_t count;
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_Reserve_DisplayList(Object* array, Object* owner, uint64_t capacity);

void Scaleform_ArrayData_Resize_DepthToIndexMapElem(Object* array, uint64_t newSize)
{
    uint64_t oldCount = array->count;

    if (newSize < oldCount) {
        if (newSize < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_DisplayList(array, array, newSize);
    } else {
        if (newSize > array->capacity)
            Scaleform_ArrayDataBase_Reserve_DisplayList(array, array, newSize + newSize / 4);
    }

    array->count = newSize;

    if (newSize > oldCount) {
        uint64_t* slot = array->data + oldCount;
        uint64_t remaining = newSize - oldCount;
        while (remaining != 0) {
            if (slot)
                *slot = (uint64_t)-1;
            slot++;
            remaining--;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_DepthToIndexMapElem

// @f4 0x1422079b0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_DisplayEntry {
void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(void* array, void* self, uint64_t count);

struct DisplayEntry {
    void* unk00;
    uint64_t unk08;
};

struct ArrayOwner {
    DisplayEntry* data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize_DisplayEntry(ArrayOwner* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(array, array, newSize);

    if (newSize > oldSize) {
        DisplayEntry* entry = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0) {
            if (entry != 0) {
                entry->unk00 = 0;
                entry->unk08 = 0xffffffffffffffff;
            }
            ++entry;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_DisplayEntry

// @f4 0x142207a20  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_DisplayList(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_DisplayList(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_DisplayList(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x142207a80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayEntry {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (RefCountNTSImpl)
class RefCountNTSImpl
{
public:
    void Release() const;

    void* vtable;              // 00
    mutable int RefCount;      // 08
};

// src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;   // 00
};

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;   // 00
};

// src: Scaleform SDK (AllocatorBaseLH / ConstructorMov)
template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl
{
};

// src: Scaleform SDK (DisplayList)
class DisplayList
{
public:
    // src: Scaleform SDK (DisplayList::DisplayEntry, 16 bytes)
    class DisplayEntry
    {
    public:
        Ptr<DisplayObjectBase> pCharacter;   // 00
        unsigned int Flags;                  // 08
    };
};

}   // namespace GFx

// src: Scaleform SDK (ArrayDataBase<T, Allocator, SizePolicy>)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

// src: PC_PDB_2019 0x142207a80
// Destroys the entries past the new size and shrinks the storage when less than half is used, or grows it by a
// quarter when the new size does not fit.
template <>
void ArrayDataBase<GFx::DisplayList::DisplayEntry, AllocatorLH<GFx::DisplayList::DisplayEntry, 2>,
                   ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::DisplayList::DisplayEntry, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}   // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayEntry

// @f4 0x142207b40  Scaleform/gfx/GFx_DisplayList.h:123
namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_SetDisplayObject {
struct DisplayObjectBase
{
    uint64_t unk00;
    long refCount;
};

struct DisplayEntry
{
    DisplayObjectBase* ptr;
    void SetDisplayObject(DisplayObjectBase* value);
};

void Scaleform_RefCountNTSImpl_Release(DisplayObjectBase* ptr);

void DisplayEntry::SetDisplayObject(DisplayObjectBase* pch)
{
    DisplayObjectBase* previous = ptr;
    if (previous != 0)
        Scaleform_RefCountNTSImpl_Release(previous);

    ptr = pch;
    if (pch != 0)
        ++pch->refCount;
}
}   // namespace ns_Scaleform_GFx_DisplayList_DisplayEntry_SetDisplayObject

// @f4 0x142207b80  Scaleform/gfx/GFx_DisplayList.h:186
namespace ns_Scaleform_GFx_DisplayList_DepthToIndexContainer_SetElement {
// src: PC_PDB_2019 0x142207b80
// Scaleform::GFx::DisplayList::DepthToIndexContainer::SetElement: writes one
// depth-to-index entry, growing the array by one element when the index is new.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace GFx
{
namespace DisplayList
{

struct DepthToIndexMapElem
{
    int          Depth;         // 0x0
    unsigned int MappedIndex;   // 0x4
};

void Scaleform_ArrayDataBase_Reserve_DisplayList(void* pArray, const void* pmem, UPInt newSize);

class DepthToIndexContainer
{
public:
    void SetElement(UPInt index, int depth, unsigned int mappedIndex);

private:
    void Reserve(const void* pmem, UPInt newSize);

    DepthToIndexMapElem* mData;     // 0x00
    UPInt                mSize;     // 0x08
    UPInt                mCapacity; // 0x10
};

void DepthToIndexContainer::SetElement(UPInt index, int depth, unsigned int mappedIndex)
{
    DepthToIndexMapElem elem;
    elem.Depth = depth;
    elem.MappedIndex = mappedIndex;

    if (index < mSize)
    {
        mData[index] = elem;
        return;
    }

    UPInt newSize = mSize + 1;
    if (newSize < mSize)
    {
        if (newSize < (mCapacity >> 1))
            Scaleform_ArrayDataBase_Reserve_DisplayList(this, this, newSize);
    }
    else
    {
        if (newSize > mCapacity)
            Scaleform_ArrayDataBase_Reserve_DisplayList(this, this, newSize + (newSize >> 2));
    }

    mSize = newSize;
    index = newSize - 1;

    DepthToIndexMapElem* pElem = &mData[index];
    if (pElem)
        *pElem = elem;
}

}
}
}
}   // namespace ns_Scaleform_GFx_DisplayList_DepthToIndexContainer_SetElement

// @f4 0x142208020  Scaleform/gfx/GFx_DisplayList.cpp:1091
namespace ns_Scaleform_GFx_DisplayList_SwapRenderTreeNodes {
namespace Scaleform {
    namespace Alg {
        template <typename T>
        inline void Swap(T& a, T& b) {
            T t = a;
            a = b;
            b = t;
        }
    }

    namespace Render {
        class TreeContainer;

        class TreeNode {
        public:
            char pad_00[0x20];
            TreeContainer* pParent;

            TreeContainer* GetParent() const { return pParent; }
        };

        class TreeContainer : public TreeNode {
        public:
            void Remove(unsigned __int64 index, unsigned __int64 count);
            bool Insert(unsigned __int64 index, TreeNode* node);
        };
    }

    namespace GFx {
        class DisplayObjectBase {
        public:
            char pad_00[104];
            unsigned short ClipDepth;
            unsigned short Flags;

            bool HasIndirectTransform() const {
                return (Flags & 0x8000) != 0;
            }

            Render::TreeNode* GetRenderNode() const;
        };

        class DisplayList {
        public:
            struct DisplayEntry {
                DisplayObjectBase* pCharacter;
                unsigned int Depth;
                unsigned int ClipDepth;
            };

            struct DisplayObjectArrayType {
                DisplayEntry* Data;
                unsigned __int64 Size;
                unsigned __int64 Policy;

                DisplayEntry& operator[](unsigned __int64 idx) {
                    return Data[idx];
                }
            };

            DisplayObjectArrayType DisplayObjectArray;

        private:
            void RemoveFromRenderTree(DisplayObjectBase* owner, unsigned __int64 index);
            void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);

            // src: PC_PDB_2019 0x142208020
            bool SwapRenderTreeNodes(DisplayObjectBase* owner, unsigned __int64 index1, unsigned __int64 index2);
        };
    }
}

bool Scaleform::GFx::DisplayList::SwapRenderTreeNodes(
    DisplayObjectBase* owner,
    unsigned __int64 index1,
    unsigned __int64 index2)
{
    DisplayEntry& entry1 = DisplayObjectArray[index1];
    DisplayEntry& entry2 = DisplayObjectArray[index2];

    if (entry1.pCharacter->HasIndirectTransform() || entry2.pCharacter->HasIndirectTransform())
        return false;

    Render::TreeNode* node1 = entry1.pCharacter->GetRenderNode();
    unsigned __int64 idx1 = (entry1.ClipDepth != (unsigned int)-1) ? entry1.ClipDepth : entry1.Depth;
    Render::TreeContainer* parent1 = node1->GetParent();

    Render::TreeNode* node2 = entry2.pCharacter->GetRenderNode();
    unsigned __int64 idx2 = (entry2.ClipDepth != (unsigned int)-1) ? entry2.ClipDepth : entry2.Depth;
    Render::TreeContainer* parent2 = node2->GetParent();

    if (entry1.pCharacter->ClipDepth != 0 || entry2.pCharacter->ClipDepth != 0)
    {
        Alg::Swap(entry1.Depth, entry2.Depth);
        Alg::Swap(entry1.ClipDepth, entry2.ClipDepth);
        RemoveFromRenderTree(owner, index1);
        RemoveFromRenderTree(owner, index2);
        InsertIntoRenderTree(owner, index1);
        InsertIntoRenderTree(owner, index2);
    }
    else
    {
        if (parent1 == parent2)
        {
            if (idx1 < idx2)
            {
                parent1->Remove(idx1, 1);
                parent2->Remove(idx2 - 1, 1);
                parent1->Insert(idx1, node2);
                parent2->Insert(idx2, node1);
            }
            else
            {
                parent2->Remove(idx2, 1);
                parent1->Remove(idx1 - 1, 1);
                parent2->Insert(idx2, node1);
                parent1->Insert(idx1, node2);
            }
        }
        else
        {
            parent1->Remove(idx1, 1);
            parent2->Remove(idx2, 1);
            parent1->Insert(idx1, node2);
            parent2->Insert(idx2, node1);
        }

        Alg::Swap(entry1.Depth, entry2.Depth);
        Alg::Swap(entry1.ClipDepth, entry2.ClipDepth);
    }

    return true;
}
}   // namespace ns_Scaleform_GFx_DisplayList_SwapRenderTreeNodes

// @f4 0x1422085c0  Scaleform/gfx/GFx_DisplayList.cpp:749
namespace ns_Scaleform_GFx_DisplayList_UnloadMarkedObjects {
// src: PC_PDB_2019 0x1422085c0
// Scaleform::GFx::DisplayList::UnloadMarkedObjects

namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    unsigned char pad_00[0x6A];   // +0x00
    unsigned short Flags;         // +0x6A
};

struct DisplayEntry
{
    void* pObject;                // +0x00
    unsigned __int64 uiUnused;    // +0x08
};

class DisplayList
{
public:
    DisplayEntry* pData;             // +0x00
    unsigned __int64 uiSize;         // +0x08
    unsigned char pad_10[0x08];      // +0x10
    void* pDepthToIndexMap;          // +0x18
    DisplayObjectBase* pCachedChar;  // +0x20
    unsigned short ModId;            // +0x28
    unsigned char Flags;             // +0x2A

    bool UnloadDisplayObjectAtIndex(DisplayObjectBase* pOwner, unsigned __int64 auiIndex);
    void UnloadMarkedObjects(DisplayObjectBase* owner);
};

void DisplayList::UnloadMarkedObjects(DisplayObjectBase* owner)
{
    pCachedChar = 0;

    for (unsigned __int64 i = 0; i < uiSize; ++i)
    {
        DisplayObjectBase* pchar = (DisplayObjectBase*)pData[i].pObject;
        bool bMarked = (pchar->Flags >> 6) & 1;
        if (bMarked)
        {
            unsigned short* pFlags = &pchar->Flags;
            *pFlags &= 0xFFBF;
            if (UnloadDisplayObjectAtIndex(owner, i))
                --i;
        }
    }

    ++ModId;
    pCachedChar = 0;
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayList_UnloadMarkedObjects

// @f4 0x142b1b080  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayList()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
