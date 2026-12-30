// Functions of Scaleform/render/text/Text_HTMLParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <math.h>
#include <new>
#include "shared/RefCounted.h"

// @f4 0x1423e0d00  Scaleform/kernel/SF_RefCount.h:438

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Text_ImageDesc_operator_assign_HTMLImageTagDesc(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}

// @f4 0x1423e0d40  Scaleform/render/text/Text_HTMLParser.cpp:103
namespace ns_Scaleform_Render_Text_SGMLElementDesc_FindElem_wchar_t {
struct SGMLElementDesc {
    void* ElemName;
    void* value;
};

int Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(void* context, void* entryKey, void* key);

SGMLElementDesc* Scaleform_Render_Text_SGMLElementDesc_FindElem_wchar_t(void* lookForElemName, void* nameSize, SGMLElementDesc* ptable, int64_t tableSize)
{
    int64_t low = 0;
    int64_t remaining = tableSize;
    while (remaining > 0) {
        int64_t half = remaining >> 1;
        int64_t mid = low + half;
        if (-Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(lookForElemName, ptable[mid].ElemName, nameSize) < 0) {
            low = mid + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }
    if ((uint64_t)low < (uint64_t)tableSize) {
        if (-Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(lookForElemName, ptable[low].ElemName, nameSize) == 0)
            return &ptable[low];
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_SGMLElementDesc_FindElem_wchar_t

// @f4 0x1423e0e10  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_SGMLElementDesc {
struct Cls {
    void* data;
};

extern "C" void* Scaleform_Alg_LowerBoundSliced_SGMLElementDesc(Cls* arr, void* start, void* end, void* val, void* less)
{
    typedef int (*CmpFn)(void*, void*);
    CmpFn compare = reinterpret_cast<CmpFn>(less);
    intptr_t count = reinterpret_cast<intptr_t>(end) - reinterpret_cast<intptr_t>(start);
    void* result = start;
    if (count > 0) {
        do {
            intptr_t half = count >> 1;
            void* mid = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(start) + half);
            void* elem = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(arr->data) + (reinterpret_cast<intptr_t>(mid) << 4));
            if (compare(elem, val) != 0) {
                start = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(mid) + 1);
                count = count + (-1 - half);
            } else {
                count = half;
            }
        } while (count > 0);
        result = start;
    }
    return result;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_SGMLElementDesc

// @f4 0x1423e2e80
namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser {
extern "C" void Scaleform_Render_Text_TextFormat_ctor_Allocator_Text_Core(void* self, void* src, uint32_t zero);
extern "C" void Scaleform_Render_Text_ParagraphFormat_CopyTabStops(void* self, void* src);

struct Cls {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x18];
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

struct Src {
    uint8_t unk00[0x80];
    void* unk80;
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

extern "C" Cls* Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser(Cls* self, Src* src)
{
    *reinterpret_cast<uint64_t*>(self->unk00) = *reinterpret_cast<uint64_t*>(src->unk00);
    *reinterpret_cast<uint64_t*>(self->unk00 + 8) = *reinterpret_cast<uint64_t*>(src->unk00 + 8);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x10) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x10);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x18) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x18);
    Scaleform_Render_Text_TextFormat_ctor_Allocator_Text_Core(self->unk20, src->unk00 + 0x20, 0);
    uint8_t* p = self->unk70;
    *reinterpret_cast<uint32_t*>(p + 8) = 1;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x18) = src->unk88;
    *reinterpret_cast<uint16_t*>(p + 0x1a) = src->unk8a;
    *reinterpret_cast<uint16_t*>(p + 0x1c) = src->unk8c;
    *reinterpret_cast<uint16_t*>(p + 0x1e) = src->unk8e;
    *reinterpret_cast<uint16_t*>(p + 0x20) = src->unk90;
    *reinterpret_cast<uint16_t*>(p + 0x22) = src->unk92;
    Scaleform_Render_Text_ParagraphFormat_CopyTabStops(self->unk70, src->unk80);
    return self;
}
}   // namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser

// @f4 0x1423e2f30  Scaleform/render/text/Text_HTMLParser.cpp:131
namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_MemoryHeap {
struct Object;

struct Member20_Object
{
	char data[0x50];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u70;
	unsigned int u78;
	char pad7c[0x4];
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
};

void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(void*);

Object* Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_MemoryHeap(Object* apThis, void*, unsigned __int64 pname, unsigned __int64 sz, unsigned __int64 pelemDesc, unsigned __int64 startPos)
{
	apThis->u0 = pname;
	apThis->u10 = pelemDesc;
	apThis->u8 = sz;
	apThis->u18 = startPos;
	Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(&apThis->k20);
	apThis->u78 = 1;
	apThis->u70 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_MemoryHeap

// @f4 0x1423e2f90  Scaleform/render/text/Text_HTMLParser.cpp:127
namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser_2 {
struct MemoryHeap
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* FUN_slot15(void* arg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct TextFormat
{
    void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(void* value);
};

struct Obj
{
    void* f00;
    void* f08;
    void* f10;
    uint64_t pad18;
    TextFormat inner;
    char pad21[0x70 - 0x21];
    void* f70;
    uint32_t f78;
    uint32_t pad7c;
    void* f80;
    void* f88;
    uint32_t f90;
};

Obj* Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser_2(Obj* self)
{
    self->f00 = 0;
    self->f08 = 0;
    self->f10 = 0;
    self->inner.Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(Scaleform_Memory_pGlobalHeap->FUN_slot15(self));
    self->f70 = 0;
    self->f78 = 1;
    self->f80 = 0;
    self->f88 = 0;
    self->f90 = 0;
    return self;
}
}   // namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser_2

// @f4 0x1423e3000  Scaleform/render/text/Text_Core.h:150
namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_ctor {
// permuter: matched under flags: /O2 /GS /MD /GR
// src: PDB 1.10.155
extern void* Scaleform_Render_Text_HTMLImageTagDesc_vftable;

namespace Scaleform
{
struct StringLH
{
    void* handle;
    StringLH();
};
}

struct HTMLImageTagDesc;

struct CountField
{
    int value;
    CountField(HTMLImageTagDesc* owner, void* vtable);
};

struct ZeroBlock
{
    void* data0;
    void* data2;
    void* data1;
    ZeroBlock();
};

struct HTMLImageTagDesc
{
    void* vtable;
    int tagType;
    ZeroBlock zeros;
    void* unused28;
    float rectX;
    float rectY;
    void* data38;
    int count40;
    float rect2X;
    float rect2Y;
    CountField count4c;
    Scaleform::StringLH name;
    Scaleform::StringLH className;
    void* data60;
    int index;
    bool enabled;

    HTMLImageTagDesc();
};

CountField::CountField(HTMLImageTagDesc* owner, void* vtable)
    : value(0)
{
    (&owner->vtable)[0] = vtable;
}

ZeroBlock::ZeroBlock() : data0(0), data1(0), data2(0) {}

// Change vs base: count4c listed first in the mem-initializer list.
HTMLImageTagDesc::HTMLImageTagDesc()
    : count4c(this, &Scaleform_Render_Text_HTMLImageTagDesc_vftable),
      tagType(1),
      zeros(),
      rectX(1.0f),
      rectY(0.0f),
      data38(0),
      count40(0),
      rect2X(1.0f),
      rect2Y(0.0f)
{
    data60 = 0;
    index = -1;
    enabled = false;
}
}   // namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_ctor

// @f4 0x1423e3080
namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor_Text_HTMLParser {
// An object counted without locking.
class RefCounted {
public:
    virtual ~RefCounted();

    void AddRef() { ++refCount; }

    int32_t refCount;
};

// A counted pointer.
template <class T>
struct Ptr {
    Ptr(const Ptr& other)
    {
        if (other.object) {
            other.object->AddRef();
        }
        object = other.object;
    }

    T* object;
};

// A list of elements; Scaleform_StringDH_CopyConstructHelper builds it from a number of another list's elements.
struct ElementList {
    ElementList(const ElementList& other) { Scaleform_StringDH_CopyConstructHelper(other, other.size); }

    void Scaleform_StringDH_CopyConstructHelper(const ElementList& source, size_t count);

    void* data;
    size_t size;
};

// A shared object with two lists, five numbers and a flag.
struct ListsAndNumbers {
    ListsAndNumbers(const ListsAndNumbers& other);

    Ptr<RefCounted> shared;
    ElementList first;
    ElementList second;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    bool unk3C;
};

// Copies every member: a reference on the shared object, the two lists, the numbers and the flag.
ListsAndNumbers::ListsAndNumbers(const ListsAndNumbers& other)
    : shared(other.shared),
      first(other.first),
      second(other.second),
      unk28(other.unk28),
      unk2C(other.unk2C),
      unk30(other.unk30),
      unk34(other.unk34),
      unk38(other.unk38),
      unk3C(other.unk3C)
{
}
}   // namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor_Text_HTMLParser

// @f4 0x1423e3100  Scaleform/render/text/Text_StyledText.h:391
namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor_MemoryHeap {
// src: PC_PDB_2019 0x1423e3100

struct MemoryHeap;

void Scaleform_StringDH_ctor_MemoryHeap_SF_String(void* self, MemoryHeap* pheap);

namespace Scaleform {
namespace Render {
namespace Text {
namespace StyledText {

struct HTMLImageTagInfo {
    void* pTextImageDesc;
    unsigned char Url[16];
    unsigned char Id[16];
    unsigned int Width;
    unsigned int Height;
    int VSpace;
    int HSpace;
    unsigned int ParaId;
    unsigned char Alignment;

    HTMLImageTagInfo(MemoryHeap* pheap);
};

HTMLImageTagInfo::HTMLImageTagInfo(MemoryHeap* pheap)
{
    pTextImageDesc = 0;
    Scaleform_StringDH_ctor_MemoryHeap_SF_String(Url, pheap);
    Scaleform_StringDH_ctor_MemoryHeap_SF_String(Id, pheap);
    Width = 0;
    Height = 0;
    VSpace = 0;
    HSpace = 0;
    ParaId = 0xffffffff;
    Alignment = 0;
}

} // namespace StyledText
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor_MemoryHeap

// @f4 0x1423e3180  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_SGMLStackElemDesc {
struct TextFormat
{
    uint8_t unk00[0x50];
};

struct ParagraphFormat
{
    uint8_t unk00[0x28];
};

struct StackElemDesc
{
    uint8_t unk00[0x20];
    TextFormat textFormat;
    ParagraphFormat paragraphFormat;
};

struct Object
{
    StackElemDesc* data;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(StackElemDesc* data);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_dtor(ParagraphFormat* paragraph);
void Scaleform_Render_Text_TextFormat_dtor(TextFormat* text);

void Scaleform_ArrayDataBase_dtor_SGMLStackElemDesc(Object* array)
{
    uint64_t count = array->count;
    StackElemDesc* element = (&array->data)[0] + count - 1;

    if (count != 0)
    {
        do
        {
            Scaleform_Render_Text_ParagraphFormat_dtor(&element->paragraphFormat);
            Scaleform_Render_Text_TextFormat_dtor(&element->textFormat);
            --element;
            --count;
        } while (count != 0);
    }

    Scaleform_Memory_pGlobalHeap->unk60(array->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_SGMLStackElemDesc

// @f4 0x1423e3220
namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_dtor {
// src: reasoned name
struct TextFormat {
    char unknown000[1];
};

struct ParagraphFormat {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    TextFormat first;
    char unknown021[0x4f];
    ParagraphFormat second;

    void Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_dtor();
};

void Scaleform_Render_Text_ParagraphFormat_dtor(ParagraphFormat* second);
void Scaleform_Render_Text_TextFormat_dtor(TextFormat* first);

// Tears the members down, last first.
void Owner::Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_dtor()
{
    Scaleform_Render_Text_ParagraphFormat_dtor(&second);
    Scaleform_Render_Text_TextFormat_dtor(&first);
}
}   // namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_dtor

// @f4 0x1423e3240
namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_dtor {
// Scaleform string data: refcount at +8 (the holder's pointer carries 2 flag bits).
struct StringData {
    char pad00[8];
    int32_t refCount;  // 08
};

// The allocator; slot 12 frees a block.
struct MemoryHeap {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

inline void ReleaseString(uintptr_t tagged)
{
    StringData* data = reinterpret_cast<StringData*>(tagged & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(reinterpret_cast<long*>(&data->refCount)) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
}

struct RefCountVImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct HTMLImageTagDesc {
    char pad00[0x10];
    RefCountVImpl* object;  // 10
    char pad18[0x38];
    uintptr_t name;               // 50
    uintptr_t path;               // 58

    void Scaleform_Render_Text_HTMLImageTagDesc_dtor();
};
// Base class destructor.
void Scaleform_RefCountNTSImplCore_dtor(HTMLImageTagDesc* object);

// Destructor: release both strings and the held object, then destroy the base.
void HTMLImageTagDesc::Scaleform_Render_Text_HTMLImageTagDesc_dtor()
{
    ReleaseString(path);
    ReleaseString(name);
    if (object != NULL)
    {
        object->Release();
    }
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_dtor

// @f4 0x1423e32d0  Scaleform/render/text/text_sgmlparser.h:69
namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_operator_inc {
extern "C" void Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar(void* self);

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" void Scaleform_Render_Text_SGMLCharIter_wchar_t_operator_inc(Cls* self)
{
    uint8_t* rdx = self->unk08;
    self->unk00 = rdx;
    if (self->unk1c != 0) {
        if (*reinterpret_cast<uint16_t*>(rdx) == 0x26) {
            Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar(self);
            return;
        }
    }
    if (rdx < self->unk10) {
        self->unk18 = *reinterpret_cast<uint16_t*>(rdx);
        self->unk08 = rdx + 2;
    }
}
}   // namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_operator_inc

// @f4 0x1423e3300  Scaleform/kernel/sf_array.h:668
// A counted handle: the count drops while it is positive.
struct Counter
{
    Counter* Scaleform_ArrayBase_Iterator_operator_dec();

    void*   owner; // 0x00
    int64_t count; // 0x08
};

// Decrements the count when the counter has an owner and the count is not negative.
Counter* Counter::Scaleform_ArrayBase_Iterator_operator_dec()
{
    if (owner && count >= 0)
    {
        --count;
    }
    return this;
}

// @f4 0x1423e3320
namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_scalar_deleting_dtor {
extern "C" void Scaleform_Render_Text_ParagraphFormat_dtor(void* self);
extern "C" void Scaleform_Render_Text_TextFormat_dtor(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x8];
};

extern "C" Cls* Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    Scaleform_Render_Text_ParagraphFormat_dtor(reinterpret_cast<uint8_t*>(self) + 0x70);
    Scaleform_Render_Text_TextFormat_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_scalar_deleting_dtor

// @f4 0x1423e3360
namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_scalar_deleting_dtor {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        virtual void AddRef();
        virtual void Release();
    };

    template <class C>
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

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace Render
    {
        class Image : public RefCountVImpl
        {
        };

        namespace Text
        {
            class ImageDesc : public RefCountNTSImpl
            {
            public:
                Ptr<Image> pImage;  // 10
                char unk18[0x38];   // 18: the rest of the base's fields, not needed here
            };

            struct HTMLImageTagDesc : public ImageDesc
            {
                StringLH Url;             // 50
                StringLH Id;              // 58
                int VSpace;               // 60
                int HSpace;               // 64
                unsigned int ParaId;      // 68
                unsigned char Alignment;  // 6C

                void operator delete(void* p) { Memory::Free(p); }
                void* Scaleform_Render_Text_HTMLImageTagDesc_scalar_deleting_dtor(unsigned int flags);
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x1423e3360
            void* HTMLImageTagDesc::Scaleform_Render_Text_HTMLImageTagDesc_scalar_deleting_dtor(unsigned int flags)
            {
                Id.~StringLH();
                Url.~StringLH();
                pImage.~Ptr<Image>();
                this->RefCountNTSImplCore::~RefCountNTSImplCore();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_scalar_deleting_dtor

// @f4 0x1423e33f0  Scaleform/render/text/text_sgmlparser.h:406
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_AppendCharToBuf {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void* unknown050(uint64_t size, uint32_t flags);
    virtual void* unknown058(void* oldPointer, uint64_t size);
};

struct Buffer
{
    MemoryHeap* heap;
    uint8_t unknown008[0x28];
    uint16_t* data;
    uint64_t capacity;
    uint64_t count;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_SGMLParser_wchar_t_AppendCharToBuf(Buffer* buffer, uint32_t uniChar)
{
    uint64_t capacity = buffer->capacity;
    if (buffer->count + 6 > capacity)
    {
        uint16_t* data = buffer->data;
        uint64_t newCapacity = capacity + 6;
        buffer->capacity = newCapacity;
        if (!data)
            buffer->data = static_cast<uint16_t*>(buffer->heap->unknown050(newCapacity * 2, 0));
        else
            buffer->data = static_cast<uint16_t*>(Scaleform_Memory_pGlobalHeap->unknown058(data, newCapacity * 2));
    }
    buffer->data[buffer->count] = uniChar;
    buffer->count++;
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_AppendCharToBuf

// @f4 0x1423e3470  Scaleform/render/text/Text_StyledText.h:512
void Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void Scaleform_Render_Text_StyledText_AppendString_char_TextFormat(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat(auiArg0, auiArg1, auiArg2, 1, auiArg3, auiArg4);
}

// @f4 0x1423e34a0  Scaleform/render/text/Text_StyledText.h:522
void Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void Scaleform_Render_Text_StyledText_AppendString_wchar_t_TextFormat(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy(auiArg0, auiArg1, auiArg2, 1, auiArg3, auiArg4);
}

// @f4 0x1423e34d0  Scaleform/render/text/text_sgmlparser.h:391
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_AppendToBuf {
// src: PC_PDB_2019 0x1423e34d0
// Scaleform::Render::Text::SGMLParser<wchar_t>::AppendToBuf

namespace Scaleform { namespace Render { namespace Text {

class MemoryHeap
{
public:
    virtual void* Slot00();
    virtual void* Slot08();
    virtual void* Slot10();
    virtual void* Slot18();
    virtual void* Slot20();
    virtual void* Slot28();
    virtual void* Slot30();
    virtual void* Slot38();
    virtual void* Slot40();
    virtual void* Slot48();
    virtual void* Alloc(size_t size, size_t align);
    virtual void* Realloc(void* ptr, size_t size);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class CharType>
class SGMLParser;

template <>
class SGMLParser<wchar_t>
{
public:
    void AppendToBuf(const wchar_t* pstr, uint64_t sz);

private:
    MemoryHeap* pHeap;      // 0x00
    uint64_t    field08;    // 0x08
    uint64_t    field10;    // 0x10
    uint64_t    field18;    // 0x18
    uint64_t    field20;    // 0x20
    uint64_t    field28;    // 0x28
    wchar_t*    pBuf;       // 0x30
    uint64_t    bufSize;    // 0x38
    uint64_t    bufLen;     // 0x40
};

void SGMLParser<wchar_t>::AppendToBuf(const wchar_t* pstr, uint64_t sz)
{
    if (bufLen + sz > bufSize)
    {
        bufSize += sz;
        if (!pBuf)
            pBuf = static_cast<wchar_t*>(pHeap->Alloc(bufSize * sizeof(wchar_t), 0));
        else
            pBuf = static_cast<wchar_t*>(Scaleform_Memory_pGlobalHeap->Realloc(pBuf, bufSize * sizeof(wchar_t)));
    }
    memcpy(pBuf + bufLen, pstr, sz * sizeof(wchar_t));
    bufLen += sz;
}

}}}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_AppendToBuf

// @f4 0x1423e3560  Scaleform/render/text/Text_HTMLParser.cpp:92
namespace ns_Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Compare {
// Compares a counted wide string against a narrow string and returns the comparison the other way
// round: the wide string is the one that carries the length, and the narrow string is read as plain
// bytes, so only the wide string bounds the comparison.

// A run of 16-bit characters with its length kept next to it.
struct WideText
{
    uint16_t* text;                   // 0x00  the characters
    uint64_t length;                  // 0x08  how many characters to compare
};

// A run of 8-bit characters.  Only its first field is read here.
struct SGMLElementDesc
{
    char* text;                       // 0x00  the characters
};

// Compares `length` characters of `wide` against the bytes of `narrow`, and answers how `wide`
// stands relative to `narrow`.
int Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(const uint16_t* wide, const char* narrow, uint64_t length);

int Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Compare(const SGMLElementDesc* p1, const WideText* p2)
{
    return -Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(p2->text, p1->text, p2->length);
}
}   // namespace ns_Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Compare

// @f4 0x1423e3650  Scaleform/render/text/text_sgmlparser.h:121
namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_SGMLParser.h, SGMLCharIter<Char>::DecodeEscapedChar / StrCompare
// src: PC_PDB_2019 0x1423e3650
extern "C" int isdigit(int c);
extern "C" int isxdigit(int c);

namespace Scaleform {

typedef uint32_t UInt32;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

int SFtowlower(wchar_t c);

namespace Render { namespace Text {

typedef wchar_t Char;
class SGMLCharIter
{
public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32      CurChar;
    bool        DoContentParsing;

    UInt32 Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar();

    static bool IsDigit(UInt32 c) { return (isdigit((int)c) != 0); }
    static bool IsXDigit(UInt32 c) { return (isxdigit((int)c) != 0); }
    static UInt32 ToLower(UInt32 c) { return SFtowlower((wchar_t)c); }
    static int StrCompare(const Char* wstr, const char* str, UPInt len)
    {
        if (len)
        {
            int f, l;
            SPInt slen = (SPInt)len;
            const char* s = str;
            do {
                f = (int)ToLower((UInt32)(*(wstr++)));
                l = (int)ToLower((UInt32)(*(str++)));
            } while (--len && f && (f == l) && *str != 0);

            if (f == l && (len != 0 || *str != 0))
            {
                f = (int)slen;
                l = (int)strlen(s);
                return f - l;
            }
            return f - l;
        }
        else
            return 0;
    }
};

UInt32 SGMLCharIter::Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar()
{
    if (pCurChar < pEnd)
    {
        pNextChar = pCurChar;
        if (*pNextChar == '&')
        {
            CurChar = *pNextChar;
            ++pNextChar;
            do
            {
                if (pNextChar + 5 <= pEnd)
                {
                    if (StrCompare(pNextChar, "quot;", 5) == 0)
                    {
                        CurChar = '\"';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "apos;", 5) == 0)
                    {
                        CurChar = '\'';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "nbsp;", 5) == 0)
                    {
                        CurChar = 160;
                        pNextChar += 5;
                        break;
                    }
                }
                if (pNextChar + 4 <= pEnd)
                {
                    if (StrCompare(pNextChar, "amp;", 4) == 0)
                    {
                        CurChar = '&';
                        pNextChar += 4;
                        break;
                    }
                }
                if (pNextChar + 3 <= pEnd)
                {
                    if (StrCompare(pNextChar, "lt;", 3) == 0)
                    {
                        CurChar = '<';
                        pNextChar += 3;
                        break;
                    }
                    if (StrCompare(pNextChar, "gt;", 3) == 0)
                    {
                        CurChar = '>';
                        pNextChar += 3;
                        break;
                    }
                }
                if (pNextChar + 2 <= pEnd)
                {
                    if (*pNextChar == '#')
                    {
                        const Char* psavedNext = pNextChar;
                        ++pNextChar;
                        UInt32 code = 0;
                        if (ToLower(*pNextChar == 'x'))
                        {
                            ++pNextChar;
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsXDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code <<= 4;
                                Char c = (Char)ToLower(*pNextChar);
                                if (c >= '0' && c <= '9')
                                    code |= ((c - '0') & 0xF);
                                else if (c >= 'a' && c <= 'f')
                                    code |= (((c - 'a') & 0xF) + 10);
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else if (IsDigit(*pNextChar))
                        {
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code *= 10;
                                code += (*pNextChar - '0');
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else
                        {
                            code = ~0u;
                        }
                        if (code != ~0u)
                            CurChar = code;
                        else
                            pNextChar = psavedNext;
                    }
                    break;
                }
            } while (0);
        }
        return CurChar;
    }
    return 0;
}


}}}
}   // namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar

// @f4 0x1423e3a80  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_SGMLStackElemDesc {
// src: reasoned name
struct TextFormat {
    char unknown000[1];
};

struct ParagraphFormat {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    TextFormat first;
    char unknown021[0x4f];
    ParagraphFormat second;

    void Scaleform_ConstructorMov_Destruct_SGMLStackElemDesc();
};

void Scaleform_Render_Text_ParagraphFormat_dtor(ParagraphFormat* second);
void Scaleform_Render_Text_TextFormat_dtor(TextFormat* first);

// Tears the members down, last first.
void Owner::Scaleform_ConstructorMov_Destruct_SGMLStackElemDesc()
{
    Scaleform_Render_Text_ParagraphFormat_dtor(&second);
    Scaleform_Render_Text_TextFormat_dtor(&first);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_SGMLStackElemDesc

// @f4 0x1423e3b00  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_SGMLStackElemDesc {
void Scaleform_Render_Text_ParagraphFormat_dtor(void* member);
void Scaleform_Render_Text_TextFormat_dtor(void* member);

struct PairedEntry {
    char header[0x20];
    char first[0x50];
    char second[0x28];
    ~PairedEntry()
    {
        Scaleform_Render_Text_ParagraphFormat_dtor(second);
        Scaleform_Render_Text_TextFormat_dtor(first);
    }
};

// src: reasoned name (destroys an array of entries from the last to the first)
void DestroyPairedEntries(PairedEntry* p, size_t count)
{
    for (size_t i = count; i > 0; --i)
        p[i - 1].~PairedEntry();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_SGMLStackElemDesc

// @f4 0x1423e3bb0  Scaleform/render/text/text_sgmlparser.h:420
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNext {
// Advancing the SGML parser to its next item: what is left of the current item (element name, attributes, content,
// end tag) is skipped, then the next '<' tag, end tag, empty-element end or text run is classified.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_NONE,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_CONTENT,
        SGMLPS_END_ELEMENT,
        SGMLPS_EMPTY_ELEMENT,
        SGMLPS_EMPTY_ELEMENT_FINISHED,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = Scaleform_Memory_pGlobalHeap->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    int GetNext();

protected:
    void SkipComment();
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
int SGMLParser<Char>::GetNext()
{
    if (State == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    if (!(State & SGMLPS_FINISHED))
    {
        switch (State)
        {
        case SGMLPS_START_ELEMENT:
            SkipName();
        case SGMLPS_ATTRIBUTE:
        case SGMLPS_VALUE:
            while (State == SGMLPS_ATTRIBUTE || State == SGMLPS_VALUE)
                SkipAttribute();
        case SGMLPS_END_OF_ELEMENT:
            if (SGMLStrIter.GetChar() == '>')
            {
                ++SGMLStrIter;
                State = (ParserState)(SGMLPS_START_ELEMENT | SGMLPS_FINISHED);
            }
            break;
        case SGMLPS_CONTENT:
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != '<')
                ++SGMLStrIter;
            State = (ParserState)(SGMLPS_CONTENT | SGMLPS_FINISHED);
            break;
        case SGMLPS_END_ELEMENT:
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != '>')
                ++SGMLStrIter;
            if (SGMLStrIter.GetChar() == '>')
            {
                ++SGMLStrIter;
                State = (ParserState)(SGMLPS_END_ELEMENT | SGMLPS_FINISHED);
            }
            else
                State = SGMLPS_ERROR;
            break;
        default:
            break;
        }
    }
    if (State == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    int newState = SGMLPS_NONE;
    while (!SGMLStrIter.IsFinished())
    {
        if (newState != SGMLPS_NONE)
            break;
        switch (SGMLStrIter.GetChar())
        {
        case 0:
            newState = SGMLPS_ERROR;
            break;
        case '<':
            ++SGMLStrIter;
            if (SGMLStrIter.GetChar() == '!')
                SkipComment();
            else if (SGMLStrIter.GetChar() == '/')
            {
                ++SGMLStrIter;
                newState = SGMLPS_END_ELEMENT;
            }
            else
                newState = SGMLPS_START_ELEMENT;
            break;
        case '/':
            if (State == SGMLPS_END_OF_ELEMENT || State == SGMLPS_EMPTY_ELEMENT_FINISHED)
            {
                ++SGMLStrIter;
                if (SGMLStrIter.GetChar() == '>')
                {
                    ++SGMLStrIter;
                    newState = SGMLPS_EMPTY_ELEMENT | SGMLPS_FINISHED;
                }
                else
                    newState = SGMLPS_ERROR;
            }
            else
                newState = SGMLPS_CONTENT;
            break;
        default:
            newState = SGMLPS_CONTENT;
            break;
        }
    }
    if (newState == SGMLPS_NONE)
        State = SGMLPS_FINISHED;
    else
        State = (ParserState)newState;
    return State;
}

// src: PC_PDB_2019 0x1423e3bb0
template int SGMLParser<wchar_t>::GetNext();

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNext

// @f4 0x1423e3eb0  Scaleform/render/text/text_sgmlparser.h:536
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNextAttribute {
// Moving to the next attribute of an element: an unread value is skipped, then names are read until one is
// followed by '=' (its value comes next); running off the end is an error.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_EMPTY_ELEMENT_FINISHED = 6,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = Scaleform_Memory_pGlobalHeap->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool GetNextAttribute(const Char** name, UPInt* nameSz);
    bool ParseStartElement(const Char** name, UPInt* nameSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
void SGMLParser<Char>::SkipSpaces()
{
    while (!SGMLStrIter.IsFinished() && SFiswspace((wchar_t)SGMLStrIter.GetChar()))
        ++SGMLStrIter;
}

template <class Char>
bool SGMLParser<Char>::GetNextAttribute(const Char** ppattrName, UPInt* pattrNameSz)
{
    if (State == SGMLPS_ERROR)
        return false;
    if (State == SGMLPS_VALUE)
        SkipAttribute();
    bool rv = false;
    while (State == SGMLPS_ATTRIBUTE && !SGMLStrIter.IsFinished())
    {
        ParseName(ppattrName, pattrNameSz);
        SkipSpaces();
        if (!SGMLStrIter.IsFinished())
        {
            if (SGMLStrIter.GetChar() == '=')
            {
                ++SGMLStrIter;
                SkipSpaces();
                State = SGMLPS_VALUE;
                rv = true;
            }
            else
                SkipAttribute();
        }
    }
    if (SGMLStrIter.IsFinished())
        State = SGMLPS_ERROR;
    return rv;
}

// src: PC_PDB_2019 0x1423e3eb0
template bool SGMLParser<wchar_t>::GetNextAttribute(const wchar_t** name, UPInt* nameSz);

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNextAttribute

// @f4 0x1423e4050  Scaleform/render/text/text_sgmlparser.h:575
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNextAttributeValue {
// Reading the current attribute's quoted value in place; escaped characters make it go through the parser's
// buffer. The state then moves to the next attribute or the end of the element.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    void SetHandleEscapes(bool handle)
    {
        bool prev = HandleEscapes;
        HandleEscapes = handle;
        if (handle && !prev && *pCurChar == '&')
            DecodeEscapedChar();
    }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)Scaleform_Memory_pGlobalHeap->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool GetNextAttributeValue(const Char** value, UPInt* valueSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
bool SGMLParser<Char>::GetNextAttributeValue(const Char** ppattrValue, UPInt* pattrValueSz)
{
    bool rv = false;
    if (State == SGMLPS_VALUE)
    {
        UInt32 quote = SGMLStrIter.GetChar();
        if (quote != '"' && quote != '\'')
            State = SGMLPS_ERROR;
        else
        {
            ++SGMLStrIter;
            *ppattrValue = SGMLStrIter.GetCurCharPtr();
            *pattrValueSz = 0;
            bool bufferUsed = false;
            SGMLStrIter.SetHandleEscapes(true);
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != quote)
            {
                if (SGMLStrIter.IsEscapedChar())
                {
                    if (!bufferUsed)
                    {
                        BufPos = 0;
                        AppendToBuf(*ppattrValue, *pattrValueSz);
                        bufferUsed = true;
                    }
                    AppendCharToBuf((Char)SGMLStrIter.GetChar());
                }
                else if (bufferUsed)
                    AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
                else
                    *pattrValueSz += SGMLStrIter.GetCurCharLen();
                ++SGMLStrIter;
            }
            SGMLStrIter.SetHandleEscapes(false);
            if (bufferUsed)
            {
                *ppattrValue = pBuffer;
                *pattrValueSz = BufPos;
            }
            if (SGMLStrIter.IsFinished())
                State = SGMLPS_ERROR;
            else
            {
                rv = true;
                ++SGMLStrIter;
                SkipSpaces();
                if (SGMLStrIter.GetChar() == '>' || SGMLStrIter.GetChar() == '/')
                    State = SGMLPS_END_OF_ELEMENT;
                else
                    State = SGMLPS_ATTRIBUTE;
            }
        }
    }
    if (SGMLStrIter.IsFinished())
        State = SGMLPS_ERROR;
    return rv;
}

// src: PC_PDB_2019 0x1423e4050
template bool SGMLParser<wchar_t>::GetNextAttributeValue(const wchar_t** value, UPInt* valueSz);

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_GetNextAttributeValue

// @f4 0x1423e4360  Scaleform/render/text/text_sgmlparser.h:104
// The C runtime's isdigit, called through its import thunk.
extern "C" int __cdecl isdigit(int character);

// True when the character is a decimal digit.
bool Scaleform_Render_Text_SGMLCharIter_wchar_t_IsDigit(int character)
{
    return isdigit(character) != 0;
}

// @f4 0x1423e43d0  Scaleform/render/text/text_sgmlparser.h:92
namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_IsSpace {
extern "C" const unsigned short Scaleform_UnicodeSpaceBits[];

namespace Scaleform {
static int IsSpaceCharacter(wchar_t character)
{
    const unsigned page = Scaleform_UnicodeSpaceBits[character >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    const unsigned bits = Scaleform_UnicodeSpaceBits[page + ((character >> 4) & 15)];
    return (bits & (1u << (character & 15))) != 0;
}

namespace Render { namespace Text {
template<class Char> class SGMLCharIter {
public:
    static bool IsSpace(unsigned long code);
};

// src: PC_PDB_2019 0x1423e43d0
template<> bool SGMLCharIter<wchar_t>::IsSpace(unsigned long c)
{
    return IsSpaceCharacter(static_cast<wchar_t>(c)) != 0;
}
}}}
}   // namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_IsSpace

// @f4 0x1423e4430  Scaleform/render/text/text_sgmlparser.h:108
extern "C" int isxdigit(int);
bool Scaleform_Render_Text_SGMLCharIter_wchar_t_IsXDigit(int ch)
{
    return isxdigit(ch) != 0;
}

// @f4 0x1423e4450  Scaleform/render/text/Text_HTMLParser.cpp:96
namespace ns_Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less {
int32_t Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(void* a, void* b, void* c);

struct Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less_Key
{
    void* name;  // 0x00
    void* extra; // 0x08
};

// Reasoned: ordering predicate on keys.
struct SGMLElementDesc
{
    int32_t Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less(const Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less_Key* key) const;
    void* name; // 0x00
};

int32_t SGMLElementDesc::Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less(const Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less_Key* p2) const
{
    return -Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare(p2->name, name, p2->extra) < 0;
}
}   // namespace ns_Scaleform_Render_Text_SGMLElementDesc_Comparator_wchar_t_Less

// @f4 0x1423e44a0  Scaleform/render/text/text_sgmlparser.h:740
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseContent {
// Reading element content up to the next tag in place; escapes, and runs of white space when white space is
// condensed, make it go through the parser's buffer.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    void SetHandleEscapes(bool handle)
    {
        bool prev = HandleEscapes;
        HandleEscapes = handle;
        if (handle && !prev && *pCurChar == '&')
            DecodeEscapedChar();
    }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_NONE,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_CONTENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)Scaleform_Memory_pGlobalHeap->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool ParseContent(const Char** content, UPInt* contentSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
    bool CondenseWhite;
};

template <class Char>
bool SGMLParser<Char>::ParseContent(const Char** ppContent, UPInt* pcontentSize)
{
    if (State == SGMLPS_CONTENT)
    {
        *ppContent = SGMLStrIter.GetCurCharPtr();
        *pcontentSize = 0;
        bool bufferUsed = false;
        SGMLStrIter.SetHandleEscapes(true);
        while (!SGMLStrIter.IsFinished() && (SGMLStrIter.GetChar() != '<' || SGMLStrIter.IsEscapedChar()))
        {
            if (SFiswspace((wchar_t)SGMLStrIter.GetChar()) && CondenseWhite)
            {
                if (!bufferUsed)
                {
                    BufPos = 0;
                    AppendToBuf(*ppContent, *pcontentSize);
                    bufferUsed = true;
                }
                AppendCharToBuf(' ');
                SkipSpaces();
            }
            else
            {
                if (SGMLStrIter.IsEscapedChar())
                {
                    if (!bufferUsed)
                    {
                        BufPos = 0;
                        AppendToBuf(*ppContent, *pcontentSize);
                        bufferUsed = true;
                    }
                    AppendCharToBuf((Char)SGMLStrIter.GetChar());
                }
                else if (bufferUsed)
                    AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
                else
                    *pcontentSize += SGMLStrIter.GetCurCharLen();
                ++SGMLStrIter;
            }
        }
        if (bufferUsed)
        {
            *ppContent = pBuffer;
            *pcontentSize = BufPos;
        }
        if (SGMLStrIter.IsFinished() || (SGMLStrIter.GetChar() == '<' && !SGMLStrIter.IsEscapedChar()))
            State = (ParserState)(State | SGMLPS_FINISHED);
        else
            State = SGMLPS_ERROR;
        SGMLStrIter.SetHandleEscapes(false);
    }
    return State != SGMLPS_ERROR;
}

// src: PC_PDB_2019 0x1423e44a0
template bool SGMLParser<wchar_t>::ParseContent(const wchar_t** content, UPInt* contentSz);

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseContent

// @f4 0x1423e4770  Scaleform/render/text/text_sgmlparser.h:717
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement {
struct Cursor_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement {
    uint8_t* start;
    uint16_t* pos;
    uint16_t* end;
    uint32_t value;
    uint8_t escapes;
};

void Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar(Cursor_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement* c);

struct Reader_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement;
void Scaleform_Render_Text_SGMLParser_wchar_t_ParseName(Reader_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement* r);

struct Reader_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement {
    void* unk00;
    uint32_t state;
    uint32_t unk0c;
    Cursor_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement cursor;

    bool Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement();
};

bool Reader_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement::Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement()
{
    if (state == 4) {
        Scaleform_Render_Text_SGMLParser_wchar_t_ParseName(this);
        if (cursor.value == 0x3e) {
            Cursor_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement* c = &cursor;
            state = 0x8004;
            bool esc = c->escapes != 0;
            c->start = (uint8_t*)c->pos;
            if (esc && *c->pos == 0x26) {
                Scaleform_Render_Text_SGMLCharIter_wchar_t_DecodeEscapedChar(c);
                return true;
            }
            if (c->pos < c->end) {
                c->value = *c->pos;
                c->pos = c->pos + 1;
            }
            return true;
        }
        state = 1;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseEndElement

// @f4 0x1423e4950  Scaleform/render/text/text_sgmlparser.h:934
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseHexInt {
// src: PC_PDB_2019 0x1423e4950

extern "C" int __cdecl isxdigit(int c);

namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			// The SGML parser reads HTML/XML attribute values.
			template<class CharType>
			class SGMLParser
			{
			public:
				static bool ParseHexInt(unsigned long* pdestVal, const CharType* pstr, unsigned __int64 len);
			};

			template<>
			bool SGMLParser<wchar_t>::ParseHexInt(unsigned long* pdestVal, const wchar_t* pstr, unsigned __int64 len)
			{
				if (!len)
					return false;

				unsigned long val = 0;
				for (unsigned __int64 i = 0; i < len; ++i, ++pstr)
				{
					if (!isxdigit(*pstr))
						return false;

					val <<= 4;
					wchar_t lc = (wchar_t)SFtowlower(*pstr);
					if (lc >= L'0' && lc <= L'9')
						val |= lc & 0xF;
					else if (lc >= L'a' && lc <= L'f')
						val |= ((lc - 1) & 0xF) + 10;
				}

				*pdestVal = val;
				return true;
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseHexInt

// @f4 0x1423e4a10  Scaleform/render/text/Text_HTMLParser.cpp:1031
namespace ns_Scaleform_Render_Text_StyledText_ParseHtml_char {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Size, class Policy> class ArrayDH { public: char data[0x20]; };

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Alloc(size_t size, const void* pinfo);
    virtual void vb();
    virtual void Free(void* ptr);
};

namespace UTF8Util
{
    size_t DecodeString(wchar_t* pbuff, const char* putf8str, long long bytesLen);
}

namespace Render { namespace Text {

class StyleManagerBase { public: virtual void v0(); };
class TextFormat { public: char pad[0x50]; };
class ParagraphFormat { public: char pad[0x28]; };

class StyledText
{
public:
    struct HTMLImageTagInfo { char pad[8]; };
    typedef ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy> ImgArray;

protected:
    bool ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                   const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
private:
    template <class T>
    bool ParseHtmlImpl(const T* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                       const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
};

} } }

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1423e4a10
bool Scaleform::Render::Text::StyledText::ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                                                    const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt)
{
    wchar_t* buf = (wchar_t*)Scaleform_Memory_pGlobalHeap->Alloc((htmlSize + 1) * sizeof(wchar_t), 0);
    size_t len = Scaleform::UTF8Util::DecodeString(buf, phtml, (long long)htmlSize);
    bool result = ParseHtmlImpl<wchar_t>(buf, len, pimgInfoArr, multiline, condenseWhite, pstyleMgr, txtFmt, paraFmt);
    Scaleform_Memory_pGlobalHeap->Free(buf);
    return result;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParseHtml_char

// @f4 0x1423e4af0  Scaleform/render/text/Text_HTMLParser.cpp:1045
void Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t(void* a, void* b, void* c, void* d, bool e, bool f);

// Reasoned: forwards to Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t.
void Scaleform_Render_Text_StyledText_ParseHtml_wchar_t(void* a, void* b, void* c, void* d, bool e, bool f)
{
    Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t(a, b, c, d, e, f);
}

// @f4 0x1423e4b10  Scaleform/render/text/text_sgmlparser.h:907
extern "C" int isdigit(int c);

// Parses an optionally signed decimal number from a wide string of the given length.
bool Scaleform_Render_Text_SGMLParser_wchar_t_ParseInt(int32_t* out, const wchar_t* text, size_t length)
{
    if (!length) {
        return false;
    }
    int32_t value = 0;
    int32_t sign = 1;
    if (*text == L'-') {
        sign = -1;
        text++;
        length--;
    } else if (*text == L'+') {
        text++;
        length--;
    }
    size_t i = 0;
    if (length) {
        do {
            if (!isdigit(*text)) {
                return false;
            }
            value = value * 10 + (*text - L'0');
            i++;
            text++;
        } while (i < length);
    }
    *out = sign * value;
    return true;
}

// @f4 0x1423e4bc0  Scaleform/render/text/text_sgmlparser.h:647
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseName {
// Reading an element or attribute name in place; once an escaped character turns up, the name is copied into
// the parser's buffer with the escapes decoded.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)Scaleform_Memory_pGlobalHeap->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
void SGMLParser<Char>::ParseName(const Char** ppname, UPInt* plen)
{
    *ppname = SGMLStrIter.GetCurCharPtr();
    *plen = 0;
    bool bufferUsed = false;
    while (!SGMLStrIter.IsFinished())
    {
        UInt32 ch = SGMLStrIter.GetChar();
        if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || SFiswspace((wchar_t)ch))
            break;
        if (SGMLStrIter.IsEscapedChar())
        {
            if (!bufferUsed)
            {
                BufPos = 0;
                AppendToBuf(*ppname, *plen);
                bufferUsed = true;
            }
            AppendCharToBuf((Char)SGMLStrIter.GetChar());
        }
        else if (bufferUsed)
            AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
        else
            *plen += SGMLStrIter.GetCurCharLen();
        ++SGMLStrIter;
    }
    if (bufferUsed)
    {
        *ppname = pBuffer;
        *plen = BufPos;
    }
}

// src: PC_PDB_2019 0x1423e4bc0
template void SGMLParser<wchar_t>::ParseName(const wchar_t** name, UPInt* nameSz);

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseName

// @f4 0x1423e4d90  Scaleform/render/text/text_sgmlparser.h:686
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseStartElement {
namespace Scaleform {
namespace Render {
namespace Text {

template <class Char>
class SGMLCharIter {
public:
    const Char* pCur; // +0x00
    const Char* pNext; // +0x08
    const Char* pEnd; // +0x10
    unsigned int CurChar; // +0x18
    bool DoDecode; // +0x1C

private:
    unsigned long DecodeEscapedChar();

public:
    void NextChar() {
        pCur = pNext;
        if (DoDecode && *pCur == '&') {
            DecodeEscapedChar();
        } else if (pCur < pEnd) {
            CurChar = *pCur;
            pNext = pCur + 1;
        }
    }
};

template <class Char>
class SGMLParser {
public:
    char pad00[8];
    int State; // +0x08
    int pad0C;
    SGMLCharIter<Char> Iter; // +0x10

protected:
    void ParseName(const Char** ppname, unsigned __int64* plen);
    void SkipSpaces();

public:
    bool ParseStartTag(const Char** ppname, unsigned __int64* plen);
};

template <>
bool SGMLParser<wchar_t>::ParseStartTag(const wchar_t** ppelemName, unsigned __int64* pelemLen) {
    if (State == 2) {
        ParseName(ppelemName, pelemLen);
        if (Iter.CurChar == '>') {
            State = 0x8002;
            Iter.NextChar();
        } else if (Iter.CurChar == '/') {
            State = 6;
        } else {
            State = 7;
            SkipSpaces();
            return true;
        }
        return true;
    }
    return false;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_ParseStartElement

// @f4 0x1423e4e30  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_Text {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(void* self, void* a, uint64_t b);
extern "C" void Scaleform_ConstructorMov_ConstructArray_Text(void* self, uint64_t count);

struct Cls {
    uint8_t* data;
    uint64_t size;
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void Scaleform_ArrayBase_PopBack_Text(Cls* self, uint64_t index)
{
    uint64_t oldSize = self->size;
    uint64_t diff = oldSize - index;
    Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(self, self->unk18, diff);
    if (diff > oldSize) {
        uint64_t count = diff - oldSize;
        uint8_t* p = self->data + oldSize * 0x98;
        Scaleform_ConstructorMov_ConstructArray_Text(p, count);
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_Text

// @f4 0x1423e4e90  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_SGMLStackElemDesc {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(void* self, void* a, uint64_t b);
extern "C" void Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser(void* self, void* a);

struct Cls {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayBase_PushBack_SGMLStackElemDesc(Cls* self, void* val)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser(p, val);
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_SGMLStackElemDesc

// @f4 0x1423e4ee0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_HTMLImageTagInfo {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_HTMLImageTagInfo(void* self, uint64_t param, uint64_t count);
extern "C" void Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor(void* self, void* param);

struct Scaleform_ArrayBase_PushBack_HTMLImageTagInfo_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayBase_PushBack_HTMLImageTagInfo(Scaleform_ArrayBase_PushBack_HTMLImageTagInfo_Struct* self, void* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_HTMLImageTagInfo(self, self->unk18, self->unk08 + 1);
    uint64_t count = self->unk08;
    uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00) - 0x40 + (count << 6);
    if (ptr != nullptr) {
        Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor(ptr, val);
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_HTMLImageTagInfo

// @f4 0x1423e4f30  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_SGMLStackElemDesc {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(void* self, void* a, uint64_t b);
extern "C" void Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser(void* self, void* a);

struct Cls {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayDataDH_PushBack_SGMLStackElemDesc(Cls* self, void* val)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        Scaleform_Render_Text_SGMLStackElemDesc_wchar_t_ctor_Text_HTMLParser(p, val);
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_SGMLStackElemDesc

// @f4 0x1423e4f80  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_StyledText {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_HTMLImageTagInfo(void* self, uint64_t param, uint64_t count);
extern "C" void Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor(void* self, void* param);

struct Scaleform_ArrayBase_PushBack_HTMLImageTagInfo_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayDataDH_PushBack_StyledText(Scaleform_ArrayBase_PushBack_HTMLImageTagInfo_Struct* self, void* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_HTMLImageTagInfo(self, self->unk18, self->unk08 + 1);
    uint64_t count = self->unk08;
    uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00) - 0x40 + (count << 6);
    if (ptr != nullptr) {
        Scaleform_Render_Text_StyledText_HTMLImageTagInfo_ctor(ptr, val);
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_StyledText

// @f4 0x1423e4fd0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc {
// Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc: 166 bytes.
// Real name (PC_PDB_2019): Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve
// Declaration: void Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve(void const* pheapAddr, unsigned __int64 newCapacity)
// Decorated: ?Reserve@?$ArrayDataBase@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@U?$AllocatorDH@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@$01@4@UArrayDefaultPolicy@4@@Scaleform@@QEAAXPEBX_K@Z
// Original source file: Scaleform/Render/Text/Text_HTMLParser.cpp
// Tag it: // src: PC_PDB_2019 0x1423e4fd0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1423e4fd0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1423e4fd0
// Scaleform::ArrayDataBase<SGMLStackElemDesc<wchar_t>, AllocatorDH<..., 2>, ArrayDefaultPolicy>::Reserve
// (Scaleform/Render/Text/Text_HTMLParser.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    namespace Render
    {
        namespace Text
        {
            // src: Scaleform SDK (SGMLStackElemDesc; only its size matters here)
            template <class Char>
            struct SGMLStackElemDesc
            {
                char Desc[0x98];
            };
        }
    }

    // src: Scaleform SDK (AllocatorDH: allocations from the heap passed in)
    template <class T, int SID>
    struct AllocatorDH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            AllocInfo info(SID);
            return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetMinCapacity() const { return 0; }
        UPInt GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
                else
                    Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Policy.SetCapacity(newCapacity);
            }
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<Render::Text::SGMLStackElemDesc<wchar_t>,
        AllocatorDH<Render::Text::SGMLStackElemDesc<wchar_t>, 2>, ArrayDefaultPolicy>::Reserve(const void*, UPInt);
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc

// @f4 0x1423e5080  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_HTMLImageTagInfo {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { namespace Text { namespace StyledText { struct HTMLImageTagInfo { char data[64]; }; } } }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423e5080
	template <>
	void ArrayDataBase<Render::Text::StyledText::HTMLImageTagInfo, AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::Text::StyledText::HTMLImageTagInfo*)AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Realloc(Data, sizeof(Render::Text::StyledText::HTMLImageTagInfo) * capacity);
			else
				Data = (Render::Text::StyledText::HTMLImageTagInfo*)AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Alloc(pheapAddr, sizeof(Render::Text::StyledText::HTMLImageTagInfo) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_HTMLImageTagInfo

// @f4 0x1423e5130  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_Text {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(void* self, void* a, void* b);
extern "C" void Scaleform_ConstructorMov_ConstructArray_Text(void* self, uint64_t count);

struct Cls {
    void* data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void Scaleform_ArrayDataDH_Resize_Text(Cls* self, uint64_t newSize)
{
    uint64_t oldCount = self->count;
    void* p = self->unk18;
    Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(self, p, reinterpret_cast<void*>(newSize));
    if (newSize > oldCount) {
        uint64_t diff = newSize - oldCount;
        uint8_t* base = static_cast<uint8_t*>(self->data) + oldCount * 0x98;
        Scaleform_ConstructorMov_ConstructArray_Text(base, diff);
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_Text

// @f4 0x1423e5190  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc {
// Element layout.  src: PDB 1.10.155
struct ParagraphFormat
{
    unsigned char pad[0x28];
};

struct TextFormat
{
    unsigned char pad[0x50];
};

struct SGMLStackElemDesc
{
    const wchar_t* pElemName;
    unsigned __int64 ElemNameSize;
    const void* pElemDesc;
    unsigned __int64 StartPos;
    TextFormat TextFmt;
    ParagraphFormat ParaFmt;
};

struct ScaleformArrayDataBase
{
    SGMLStackElemDesc* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

void Scaleform_Render_Text_ParagraphFormat_dtor(ParagraphFormat* paragraphFormat);
void Scaleform_Render_Text_TextFormat_dtor(TextFormat* textFormat);
void Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize);

// src: PDB 1.10.155
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,
//   Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,
//   Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct
void Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 size = array->Size;
    unsigned __int64 oldSize = newSize;
    ScaleformArrayDataBase* self = array;
    if (newSize < size)
    {
        unsigned __int64 remaining = size - oldSize;
        SGMLStackElemDesc* data = array->Data;
        SGMLStackElemDesc* p = &data[oldSize + remaining - 1];
        if (remaining != 0)
        {
            do
            {
                Scaleform_Render_Text_ParagraphFormat_dtor(&p->ParaFmt);
                Scaleform_Render_Text_TextFormat_dtor(&p->TextFmt);
                --p;
            } while (--remaining);
        }
        if (oldSize < (self->Capacity >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc(array, pheapAddr, oldSize);
            self->Size = oldSize;
            return;
        }
        self->Size = oldSize;
        return;
    }
    if (oldSize > array->Capacity)
    {
        newSize += newSize >> 2;
        Scaleform_ArrayDataBase_Reserve_SGMLStackElemDesc(array, pheapAddr, newSize);
        self->Size = oldSize;
        return;
    }
    array->Size = oldSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SGMLStackElemDesc

// @f4 0x1423e5260  Scaleform/kernel/sf_array.h:176
uint64_t Scaleform_ArrayDataBase_Reserve_StyledText(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(uint64_t, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_HTMLImageTagInfo(uint64_t self, uint64_t pheapAddr, uint64_t newSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(newSize >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult1 = Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(((newSize << 6) + value2), (value1 - newSize));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(newSize >= (value4 >> 1))) {
            Scaleform_ArrayDataBase_Reserve_StyledText(self, pheapAddr, newSize);
            *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(newSize <= value2)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_StyledText(self, pheapAddr, ((newSize >> 2) + newSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
    return;
}

// @f4 0x1423e5300  Scaleform/kernel/SF_Std.h:397
// Character class table: one entry per high byte (0 = none, 1 = all, else index of 16 bitmap rows).
extern const uint16_t Scaleform_UnicodeAlnumBits[];

// True when the UTF-16 character is in the class.
int Scaleform_SFiswalnum(wchar_t ch)
{
    unsigned page = Scaleform_UnicodeAlnumBits[ch >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return page;
    return (Scaleform_UnicodeAlnumBits[page + ((ch >> 4) & 0xf)] & (1 << (ch & 0xf))) != 0;
}

// @f4 0x1423e5350  Scaleform/render/text/text_sgmlparser.h:373
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void Scaleform_Render_Text_SGMLParser_wchar_t_SetCondenseWhite(UnkObject* self) {
    self->unk48 = 1;
}

// @f4 0x1423e5360  Scaleform/render/text/text_sgmlparser.h:827
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipAttribute {
// Skipping one attribute of an SGML element: the name (alphanumerics up to '='), the '=', and the quoted value;
// the parser state becomes "next attribute", "end of element" or "error".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipAttribute()
{
    if (State == SGMLPS_ATTRIBUTE)
    {
        SkipSpaces();
        while (!SGMLStrIter.IsFinished() && SFiswalnum((wchar_t)SGMLStrIter.GetChar()) && SGMLStrIter.GetChar() != '=')
            ++SGMLStrIter;
        if (SGMLStrIter.IsFinished())
        {
            State = SGMLPS_ERROR;
            return;
        }
        if (SGMLStrIter.GetChar() == '=')
        {
            ++SGMLStrIter;
            SkipSpaces();
            State = SGMLPS_VALUE;
        }
        else if (SGMLStrIter.GetChar() == '/' || SGMLStrIter.GetChar() == '>')
            State = SGMLPS_END_OF_ELEMENT;
        else
            State = SGMLPS_ERROR;
    }
    if (State == SGMLPS_VALUE)
    {
        UInt32 quote = SGMLStrIter.GetChar();
        if (quote != '\"' && quote != '\'')
        {
            State = SGMLPS_ERROR;
            return;
        }
        do
        {
            ++SGMLStrIter;
        } while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != quote);
        if (SGMLStrIter.IsFinished())
        {
            State = SGMLPS_ERROR;
            return;
        }
        ++SGMLStrIter;
        SkipSpaces();
        if (SGMLStrIter.GetChar() == '>' || SGMLStrIter.GetChar() == '/')
            State = SGMLPS_END_OF_ELEMENT;
        else
            State = SGMLPS_ATTRIBUTE;
    }
}

// src: PC_PDB_2019 0x1423e5360
template void SGMLParser<wchar_t>::SkipAttribute();

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipAttribute

// @f4 0x1423e55b0  Scaleform/render/text/text_sgmlparser.h:883
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipComment {
namespace Scaleform {
namespace Render {
namespace Text {

// src: PC_PDB_2019 0x1423e55b0
template <class C>
class SGMLCharIter
{
public:
    const C* pCur;          // 0x00
    const C* pNext;         // 0x08
    const C* pEnd;          // 0x10
    uint32_t CurChar;       // 0x18
    bool Decode;            // 0x1c

private:
    unsigned long DecodeEscapedChar();
public:
    bool IsFinished() const { return pCur >= pEnd; }
    void GetNext()
    {
        pCur = pNext;
        if (Decode && *pCur == '&')
            DecodeEscapedChar();
        else if (pCur < pEnd)
        {
            CurChar = *pCur;
            pNext = pCur + 1;
        }
    }
};

template <class C>
class SGMLParser
{
public:
    void* pHeap;            // 0x00
    int CurState;           // 0x08
    SGMLCharIter<C> Iter;   // 0x10

    void SkipComment();
};

template <>
void SGMLParser<wchar_t>::SkipComment()
{
    int state = 0;
    while (!Iter.IsFinished() && Iter.CurChar != 0 && state != 3)
    {
        Iter.GetNext();
        if (Iter.CurChar == '-')
        {
            if (state < 2)
                state++;
        }
        else if (Iter.CurChar == '>')
        {
            if (state == 2)
                state = 3;
        }
        else
            state = 0;
    }
    if (!Iter.IsFinished() && state == 3)
        Iter.GetNext();
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipComment

// @f4 0x1423e56a0  Scaleform/render/text/text_sgmlparser.h:804
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipName {
// Skipping an element name: everything up to '<', '=', '>', '/' or white space.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipName()
{
    if (State == SGMLPS_START_ELEMENT)
    {
        while (!SGMLStrIter.IsFinished())
        {
            UInt32 ch = SGMLStrIter.GetChar();
            if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || SFiswspace((wchar_t)ch))
                break;
            ++SGMLStrIter;
        }
    }
}

// src: PC_PDB_2019 0x1423e56a0
template void SGMLParser<wchar_t>::SkipName();

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipName

// @f4 0x1423e5780  Scaleform/render/text/text_sgmlparser.h:818
namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipSpaces {
// Skipping white space in the SGML text.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 Scaleform_UnicodeAlnumBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeAlnumBits, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipSpaces()
{
    while (!SGMLStrIter.IsFinished() && SFiswspace((wchar_t)SGMLStrIter.GetChar()))
        ++SGMLStrIter;
}

// src: PC_PDB_2019 0x1423e5780
template void SGMLParser<wchar_t>::SkipSpaces();

}}
}
}   // namespace ns_Scaleform_Render_Text_SGMLParser_wchar_t_SkipSpaces

// @f4 0x1423e5860  Scaleform/render/text/text_sgmlparser.h:244
namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare_char {
// src: PC_PDB_2019 0x1423e5860 (function name, class names, parameter names)
// src: PDB 1.10.155 (members, layouts, methods of the stand-in types)
namespace Scaleform
{
    // src: PC_PDB_2019 0x14210fe70
    int SFtowlower(wchar_t charCode);

    namespace Render
    {
        namespace Text
        {
            template <class T>
            class SGMLCharIter;

            // src: PDB 1.10.155 (class, members, ToLower, both StrCompare overloads)
            template <>
            class SGMLCharIter<wchar_t>
            {
            public:
                static unsigned long ToLower(unsigned long c) { return SFtowlower(static_cast<wchar_t>(c)); }
                static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src, unsigned __int64 srclen);
                static int StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len);

                const wchar_t* pCurChar;
                const wchar_t* pNextChar;
                const wchar_t* pEnd;
                unsigned long CurChar;
                bool DoContentParsing;
            };

            int SGMLCharIter<wchar_t>::StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len)
            {
                if (len)
                {
                    int f;
                    int l;
                    __int64 slen = static_cast<__int64>(len);
                    const char* start = str;
                    do
                    {
                        f = static_cast<int>(ToLower(static_cast<unsigned long>(*(wstr++))));
                        l = static_cast<int>(ToLower(static_cast<unsigned long>(*(str++))));
                    } while (--len && f && f == l && *str != 0);

                    if (f == l && (len != 0 || *str != 0))
                    {
                        f = static_cast<int>(slen);
                        l = static_cast<int>(strlen(start));
                        return f - l;
                    }
                    return f - l;
                }
                return 0 - static_cast<int>(strlen(str));
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare_char

// @f4 0x1423e5920  Scaleform/render/text/text_sgmlparser.h:270
namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare_Text_HTMLParser {
namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			template <class CharT>
			class SGMLCharIter
			{
			public:
				static int StrCompare(const wchar_t* dst, uint64_t dstlen, const wchar_t* src, uint64_t srclen);
			};
		}
	}
}

// Case-insensitive compare of two character ranges given with their lengths.
// A negative result means dst sorts before src, (dstlen - srclen) means the
// compared characters were equal and only the lengths decided.
// src: PC_PDB_2019 0x1423e5920
int Scaleform::Render::Text::SGMLCharIter<wchar_t>::StrCompare(const wchar_t* dst, uint64_t dstlen, const wchar_t* src, uint64_t srclen)
{
	if (dstlen != 0)
	{
		uint64_t dstLen0 = dstlen;
		uint64_t srcLen0 = srclen;
		ptrdiff_t diff = (const char*)dst - (const char*)src;
		int c1;
		int c2;

		do {
			c1 = Scaleform::SFtowlower(*(const wchar_t*)((const char*)src + diff));
			c2 = Scaleform::SFtowlower(*src);
			++src;
			if (--dstlen == 0 || c1 == 0)
				break;
			if (c1 != c2)
				return c1 - c2;
			--srclen;
		} while (srclen != 0);

		if (c1 != c2 || (dstlen == 0 && srclen == 0))
			return c1 - c2;
		return (int)(dstLen0 - srcLen0);
	}
	return -(int)srclen;
}
}   // namespace ns_Scaleform_Render_Text_SGMLCharIter_wchar_t_StrCompare_Text_HTMLParser
