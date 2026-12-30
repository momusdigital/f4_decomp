// Functions of Scaleform/gfx/GFx_TextFieldDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/ArrData.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/MemoryHeap.h"

// @f4 0x1422f7150  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_uint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_uint(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_uint((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x1422f7170  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_int(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_int(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_int((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x1422f7190  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_Array_TextKeyMap_KeyMapEntry_uint {
// src: PC_PDB_2019 0x1422f7190

struct KeyMapEntry
{
    unsigned char pad[16];
};

struct ArgArray
{
    KeyMapEntry* data;
};

typedef int (__cdecl *LessFn)(KeyMapEntry const&, unsigned int);

unsigned __int64 Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_uint(
    ArgArray const& arr,
    unsigned __int64 start,
    unsigned __int64 end,
    unsigned int const& val,
    LessFn less)
{
    __int64 count = (__int64)(end - start);
    while (count > 0)
    {
        __int64 half = count >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr.data[mid], val))
        {
            start = mid + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_Array_TextKeyMap_KeyMapEntry_uint

// @f4 0x1422f7230  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry {
struct TextKeyMapKeyMapEntry {
    uint32_t Action;
    uint32_t KeyCode;
    uint32_t SpecKeysPressed;
    uint32_t mState;
};

struct TextKeyMapKeyMapEntryArray {
    TextKeyMapKeyMapEntry* Data;
};

// src: PC_PDB_2019 0x1422f7230
uint64_t Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry_2_ArrayDefaultPolicy_int(const TextKeyMapKeyMapEntryArray& arr, uint64_t start, uint64_t end,
                       const TextKeyMapKeyMapEntry& val,
                       int (*less)(const TextKeyMapKeyMapEntry&, const TextKeyMapKeyMapEntry&))
{
    int64_t count = (int64_t)(end - start);
    if (count > 0) {
        while (count > 0) {
            int64_t half = count >> 1;
            uint64_t mid = (uint64_t)half + start;
            if (less(arr.Data[mid], val)) {
                start = mid + 1;
                count -= half + 1;
            } else {
                count = half;
            }
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_Array_GFx_TextKeyMap_KeyMapEntry

// @f4 0x1422f7370  Scaleform/gfx/GFx_TextFieldDef.cpp:334
namespace ns_Scaleform_GFx_Clipboard_ctor {
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_Clipboard_vftable[];

struct RefCountImplCore
{
    void* volatile vftable;
    uint32_t volatile RefCount;
};

struct State : RefCountImplCore
{
    uint32_t volatile StateType;
};

struct WStringBuffer
{
    uint64_t volatile Data;
    uint64_t volatile Length;
    uint64_t volatile Capacity;
    uint64_t volatile Extra;
};

struct Clipboard : State
{
    WStringBuffer PlainText;
    void* volatile pStyledText;

    Clipboard* Scaleform_GFx_Clipboard_ctor();
};

Clipboard* Clipboard::Scaleform_GFx_Clipboard_ctor()
{
    StateType = 0x19;
    vftable = Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    vftable = Scaleform_GFx_Clipboard_vftable;
    PlainText.Data = 0;
    PlainText.Length = 0;
    PlainText.Capacity = 0;
    PlainText.Extra = 0;
    pStyledText = 0;
    return this;
}
}   // namespace ns_Scaleform_GFx_Clipboard_ctor

// @f4 0x1422f73b0  Scaleform/gfx/GFx_Loader.h:1067
namespace ns_Scaleform_GFx_TextKeyMap_KeyMapEntry_ctor_KeyAction {
// src: PC_PDB_2019 0x1422f73b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace GFx { namespace TextKeyMap { enum KeyAction : int; } } }
namespace Scaleform { namespace GFx { namespace TextKeyMap { enum KeyState : int; } } }

struct Scaleform_GFx_TextKeyMap_KeyAction
{
    Scaleform_GFx_TextKeyMap_KeyAction(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
};

struct Scaleform_GFx_TextKeyMap_KeyState
{
    Scaleform_GFx_TextKeyMap_KeyState(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
};

namespace Scaleform {
namespace GFx {
namespace TextKeyMap {
class KeyMapEntry
{
public:
    KeyMapEntry(Scaleform::GFx::TextKeyMap::KeyAction, unsigned int, unsigned char, Scaleform::GFx::TextKeyMap::KeyState);

    Scaleform_GFx_TextKeyMap_KeyAction Action;   // 00 Scaleform::GFx::TextKeyMap::KeyAction
    unsigned int KeyCode;   // 04
    unsigned int SpecKeysPressed;   // 08
    Scaleform_GFx_TextKeyMap_KeyState mState;   // 0C Scaleform::GFx::TextKeyMap::KeyState
};
}
}
}


Scaleform::GFx::TextKeyMap::KeyMapEntry::KeyMapEntry(Scaleform::GFx::TextKeyMap::KeyAction ka, unsigned int kc, unsigned char specKeys, Scaleform::GFx::TextKeyMap::KeyState ks)
    : Action((uint32_t)ka), KeyCode((unsigned int)kc), SpecKeysPressed((unsigned int)specKeys), mState((uint32_t)ks)
{
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_KeyMapEntry_ctor_KeyAction

// @f4 0x1422f73d0  Scaleform/gfx/GFx_Loader.h:1065
namespace ns_Scaleform_GFx_TextKeyMap_KeyMapEntry_ctor_GFx_TextFieldDef {
struct KeyMapEntry;

struct KeyMapEntry
{
    uint8_t pad0[0x4];
    unsigned int m4; // +0x4
};


KeyMapEntry* Scaleform_GFx_TextKeyMap_KeyMapEntry_ctor(KeyMapEntry* apArg1)
{
    apArg1->m4 = 0xffffffff;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_KeyMapEntry_ctor_GFx_TextFieldDef

// @f4 0x1422f73e0  Scaleform/gfx/GFx_TextFieldDef.cpp:45
namespace ns_Scaleform_GFx_TextFieldDef_ctor {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::TextFieldDef vftable
extern const void* const Scaleform_GFx_TextFieldDef_vftable[];

namespace Scaleform
{
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T left, T top, const Size<T>& sz) : x1(left), y1(top), x2(left + sz.Width), y2(top + sz.Height) {}
            void SetRect(T left, T top, const Size<T>& sz)
            {
                x2 = left + sz.Width;
                y2 = top + sz.Height;
                x1 = left;
                y1 = top;
            }

            T x1, y1, x2, y2;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class FontResource;

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId() : Id(InvalidId) {}
            ResourceId(unsigned id) : Id(id) {}

            unsigned Id;
        };

        template <class T>
        class ResourcePtr
        {
        public:
            enum HandleType
            {
                RP_Ptr,
                RP_Index
            };

            ResourcePtr() : HType(RP_Ptr), pResource(0) {}
            ResourcePtr(T* p) : HType(RP_Ptr), pResource(p) {}

            HandleType HType;
            T* pResource;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() {}

            ResourceId Id;
        };

        struct TextFieldDef : public CharacterDef
        {
            enum alignment
            {
                ALIGN_LEFT
            };

            TextFieldDef();

            ResourcePtr<FontResource> pFont;
            ResourceId FontId;
            StringLH FontClass;
            Render::Rect<float> TextRect;
            float TextHeight;
            Render::Color ColorV;
            int MaxLength;
            float LeftMargin;
            float RightMargin;
            float Indent;
            float Leading;
            StringLH DefaultText;
            StringLH VariableName;
            unsigned short Flags;
            alignment Alignment;
        };

        // src: PC_PDB_2019 0x1422f73e0
        TextFieldDef::TextFieldDef()
            : pFont((vfptr = Scaleform_GFx_TextFieldDef_vftable, (FontResource*)0)), FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0), Flags(0), Alignment(ALIGN_LEFT)
        {
            ColorV.SetRGBA(0, 0, 0, 255);
            TextRect.SetRect(0, 0, Render::Size<float>(0, 0));
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_ctor

// @f4 0x1422f74a0  Scaleform/gfx/GFx_TextFieldDef.cpp:181
namespace ns_Scaleform_GFx_TextKeyMap_ctor {
struct State
{
    void* volatile vftable;
    uint32_t volatile RefCount;
    uint32_t Reserved;
    uint32_t volatile StateType;
};

struct KeyMapArray
{
    void* volatile Data;
    uint64_t volatile Size;
    uint64_t volatile Capacity;
};

struct TextKeyMap : State
{
    KeyMapArray Map;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_TextKeyMap_vftable[];

TextKeyMap* Scaleform_GFx_TextKeyMap_ctor(TextKeyMap* thisPtr)
{
    thisPtr->StateType = 0x1au;
    thisPtr->vftable = Scaleform_RefCountImplCore_vftable;
    thisPtr->RefCount = 1u;
    thisPtr->vftable = Scaleform_GFx_TextKeyMap_vftable;
    thisPtr->Map.Data = 0;
    thisPtr->Map.Size = 0;
    thisPtr->Map.Capacity = 0;
    return thisPtr;
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_ctor

// @f4 0x1422f74e0
namespace ns_Scaleform_Array_dtor_TextKeyMap {

// Pointer to the heap the engine allocates arrays through.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Array of key-map entries.
class ArrayBase
{
public:
    ~ArrayBase();

    void* m_data;   // 0x00
};

// src: PC_PDB_2019 0x1422f74e0
ArrayBase::~ArrayBase()
{
    if (m_data)
        Scaleform_Memory_pGlobalHeap->Free(m_data);
}
}   // namespace ns_Scaleform_Array_dtor_TextKeyMap

// @f4 0x1422f7500
namespace ns_Scaleform_ArrayBase_dtor_TextKeyMap {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

namespace GFx {

class TextKeyMap {
public:
    struct KeyMapEntry;
};

} // namespace GFx

template <class T, class Alloc, class Policy>
struct ArrayData {
    T* pData;                    // +0x00
    unsigned __int64 m_size;     // +0x08
    unsigned __int64 m_capacity; // +0x10
};

// The heap interface; the deallocation entry is the thirteenth virtual function.
class MemoryHeap {
public:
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class Data>
class ArrayBase {
public:
    ~ArrayBase();

    Data Data;   // +0x00
};

template <class Data>
ArrayBase<Data>::~ArrayBase()
{
    if (Data.pData)
        Scaleform_Memory_pGlobalHeap->Free(Data.pData);
}

} // namespace Scaleform

// src: PC_PDB_2019 0x1422f7500
template class Scaleform::ArrayBase<
    Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry,
                         Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>,
                         Scaleform::ArrayDefaultPolicy>>;
}   // namespace ns_Scaleform_ArrayBase_dtor_TextKeyMap

// @f4 0x1422f7520
namespace ns_Scaleform_ArrayData_dtor_TextKeyMap {
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* pMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class ArrayDataBase
{
public:
    void* pData;  // 0x00
};

void Scaleform_ArrayData_dtor_TextKeyMap(ArrayDataBase* pThis)
{
    if (pThis->pData)
        Scaleform_Memory_pGlobalHeap->Free(pThis->pData);
}
}   // namespace ns_Scaleform_ArrayData_dtor_TextKeyMap

// @f4 0x1422f7540  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_TextKeyMap {

// Pointer to the heap the engine allocates arrays through.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Data block of the key-map array.
class ArrayDataBase
{
public:
    ~ArrayDataBase();

    void* m_data;   // 0x00
};

// src: PC_PDB_2019 0x1422f7540
ArrayDataBase::~ArrayDataBase()
{
    if (m_data)
        Scaleform_Memory_pGlobalHeap->Free(m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_TextKeyMap

// @f4 0x1422f7560
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_dtor {
struct Object {
    int unk00;
    void* unk08;
};

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_dtor(Object* object)
{
    if (object->unk00 != 0)
        return;
    void* target = object->unk08;
    if (target != 0)
        Scaleform_GFx_Resource_Release(target);
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_dtor

// @f4 0x1422f7580  Scaleform/gfx/GFx_TextFieldDef.cpp:338
namespace ns_Scaleform_GFx_Clipboard_dtor {
struct Object;

extern void* Scaleform_GFx_Clipboard_vftable;
extern void* Scaleform_GFx_State_vftable;

void Scaleform_RefCountNTSImpl_Release(void* ptr);
void Scaleform_WStringBuffer_dtor(Object*);
void Scaleform_RefCountImplCore_dtor(void* ptr);

struct Clipboard {
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void Scaleform_GFx_Clipboard_dtor(Clipboard* object)
{
    object->vftable = &Scaleform_GFx_Clipboard_vftable;

    if (object->unk38 != 0) {
        Scaleform_RefCountNTSImpl_Release(object->unk38);
        object->unk38 = 0;
    }

    Scaleform_WStringBuffer_dtor(reinterpret_cast<Object*>(&object->unk18));

    object->vftable = &Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_Clipboard_dtor

// @f4 0x1422f75d0  Scaleform/gfx/GFx_TextFieldDef.cpp:50
namespace ns_Scaleform_GFx_TextFieldDef_dtor {
// Scaleform::GFx::TextFieldDef::~TextFieldDef
// src: PC_PDB_2019 0x1422f75d0

namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The virtual tables of Scaleform::GFx::Resource and Scaleform::GFx::TextFieldDef (no names in the shared map).
extern const void* const Scaleform_GFx_Resource_vftable[];
extern const void* const Scaleform_GFx_TextFieldDef_vftable[];

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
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

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile unsigned long RefCount;   // 0x08

        // Drops one reference; true when it was the last one.
        bool Release()
        {
            return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return (DataDesc*)(HeapTypeBits & ~(size_t)3);
    }

    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~String() throw()
    {
        DataDesc* pdesc = GetData();
        if (pdesc->Release())
            Scaleform_Memory_pGlobalHeap->Free(pdesc);
    }

    size_t HeapTypeBits;   // 0x00
};

// A string that uses the local heap (Scaleform::StringLH).
class StringLH : public String
{
};

namespace Render {

template<class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

struct Color
{
    unsigned int Raw;
};

}  // namespace Render

namespace GFx {

struct ResourceLibBase;

class Resource
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Resource's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Resource() { *(void**)this = (void*)Scaleform_GFx_Resource_vftable; }

    // Out of line in the game's unit (GFx_Resource.cpp).
    void Release();

    long RefCount;          // 0x08
    ResourceLibBase* pLib;  // 0x10
};

struct ResourceId
{
    unsigned int Id;
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer,
        RH_Index,
        RH_Binding
    };

    HandleType HType;   // 0x00
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };                  // 0x08
};

class FontResource;

template<class T>
class ResourcePtr : public ResourceHandle
{
public:
    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~ResourcePtr() throw()
    {
        if (HType == RH_Pointer)
        {
            Resource* p = pResource;
            if (p)
                p->Release();
        }
    }
};

class CharacterDef : public Resource
{
public:
    ResourceId Id;   // 0x18
};

class __declspec(novtable) TextFieldDef : public CharacterDef
{
public:
    enum alignment
    {
        ALIGN_Left,
        ALIGN_Center,
        ALIGN_Right
    };

    virtual ~TextFieldDef();

    ResourcePtr<FontResource> pFont;  // 0x20
    ResourceId FontId;                // 0x30
    StringLH FontClass;               // 0x38
    Render::Rect<float> TextRect;     // 0x40
    float TextHeight;                 // 0x50
    Render::Color ColorV;             // 0x54
    int MaxLength;                    // 0x58
    float LeftMargin;                 // 0x5c
    float RightMargin;                // 0x60
    float Indent;                     // 0x64
    float Leading;                    // 0x68
    StringLH DefaultText;             // 0x70
    StringLH VariableName;            // 0x78
    unsigned short Flags;             // 0x80
    alignment Alignment;              // 0x84
};

// Releases VariableName, DefaultText, FontClass and pFont, in that order, then runs CharacterDef's destructor.
TextFieldDef::~TextFieldDef()
{
    // Q14: the SDK's destructor is empty and the compiler stores TextFieldDef's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    *(void**)this = (void*)Scaleform_GFx_TextFieldDef_vftable;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextFieldDef_dtor

// @f4 0x1422f7670
namespace ns_Scaleform_GFx_TextKeyMap_dtor {
struct TextKeyMap;
struct MemoryHeap;

struct TextKeyMap
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(TextKeyMap*);

void Scaleform_GFx_TextKeyMap_dtor(TextKeyMap* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_dtor

// @f4 0x1422f76c0
namespace ns_Scaleform_GFx_Clipboard_scalar_deleting_dtor {
struct Clipboard;
struct MemoryHeap;

struct Clipboard
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x1f];
    void* pStyledText; // +0x38
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_GFx_Clipboard_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);
void Scaleform_WStringBuffer_dtor(void*);

void* Scaleform_GFx_Clipboard_scalar_deleting_dtor(Clipboard* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_Clipboard_vftable;
    if (apArg1->pStyledText != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pStyledText, apArg2);
        apArg1->pStyledText = 0;
    }
    Scaleform_WStringBuffer_dtor(&apArg1->m18);
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Clipboard_scalar_deleting_dtor

// @f4 0x1422f7730
namespace ns_Scaleform_GFx_TextFieldDef_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_TextFieldDef_dtor(void*, int);

void* Scaleform_GFx_TextFieldDef_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_TextFieldDef_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_scalar_deleting_dtor

// @f4 0x1422f7770
namespace ns_Scaleform_GFx_TextKeyMap_scalar_deleting_dtor {
struct TextKeyMap;
struct MemoryHeap;

struct TextKeyMap
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(TextKeyMap*);

TextKeyMap* Scaleform_GFx_TextKeyMap_scalar_deleting_dtor(TextKeyMap* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_scalar_deleting_dtor

// @f4 0x1422f77d0  Scaleform/gfx/GFx_TextFieldDef.cpp:213
namespace ns_Scaleform_GFx_TextKeyMap_AddKeyEntry {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;
    T* Data;
    size_t Size;
    size_t Policy;
};

template <class ArrayDataType>
class ArrayBase : public ArrayDataType {
public:
    typedef typename ArrayDataType::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);

    template <class Key, class Less>
    size_t LowerBound(const Key& key, Less less) const {
        int64_t first = 0;
        int64_t count = static_cast<int64_t>(this->Size);
        while (count > 0) {
            int64_t step = count >> 1;
            int64_t mid = first + step;
            if (less(this->Data[mid], key)) {
                first = mid + 1;
                count -= step + 1;
            } else {
                count = step;
            }
        }
        return static_cast<size_t>(first);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
};

namespace GFx {

class State {
public:
    virtual ~State();
    uint8_t pad08[16];
};

class TextKeyMap : public State {
public:
    enum KeyAction {};
    enum KeyState {};

    struct KeyMapEntry {
        KeyAction Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        KeyState mState;
    };

    void AddKeyEntry(const KeyMapEntry& keyMapEntry);

    Array<KeyMapEntry, 2, ArrayDefaultPolicy> Map;
};

struct KeyMapEntryLess {
    bool operator()(const TextKeyMap::KeyMapEntry& a, const TextKeyMap::KeyMapEntry& b) const {
        return static_cast<int32_t>(a.KeyCode - b.KeyCode) < 0;
    }
};

// src: PC_PDB_2019 0x1422f77d0
void TextKeyMap::AddKeyEntry(const KeyMapEntry& keyMapEntry) {
    size_t idx = Map.LowerBound(keyMapEntry, KeyMapEntryLess());
    Map.InsertAt(idx, keyMapEntry);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_TextKeyMap_AddKeyEntry

// @f4 0x1422f7850  Scaleform/gfx/GFx_Loader.h:1014
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Clipboard_Clear() {
}

// @f4 0x1422f7860  Scaleform/gfx/GFx_Loader.h:1015
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Clipboard_ClearData() {
}

// @f4 0x1422f7870  Scaleform/gfx/GFx_TextFieldDef.cpp:202
namespace ns_Scaleform_GFx_KeyCodeComparator_Compare {
// Scaleform::GFx::TextKeyMap::KeyMapEntry layout (from the 2019-10-20 PC symbols).
struct KeyMapEntry
{
    int Action;                 // 0
    unsigned int KeyCode;       // 4
    unsigned int SpecKeysPressed; // 8
    int mState;                 // 12
};

// Returns the signed difference between the entry's key code and the requested one.
int Scaleform_GFx_KeyCodeComparator_Compare(KeyMapEntry const& p1, unsigned int keyCode)
{
    return p1.KeyCode - keyCode;
}
}   // namespace ns_Scaleform_GFx_KeyCodeComparator_Compare

// @f4 0x1422f7880  Scaleform/gfx/GFx_TextFieldDef.cpp:190
namespace ns_Scaleform_GFx_KeyMapEntryComparator_Compare {
// src: PC_PDB_2019 0x1422f7880
//
// KeyMapEntryComparator::Compare: the key map's entries are ordered by key code,
// so the comparator subtracts one key code from the other.

namespace Scaleform
{
namespace GFx
{
// One entry of the text key map.
class TextKeyMap
{
public:
	enum KeyAction
	{
		kKeyAction_None = 0
	};

	enum KeyState
	{
		kKeyState_None = 0
	};

	struct KeyMapEntry
	{
		KeyAction Action;                // +0
		unsigned int KeyCode;            // +4
		unsigned int SpecKeysPressed;    // +8
		KeyState mState;                 // +0xc
	};
};

namespace
{
struct KeyMapEntryComparator
{
	static int Compare(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2);
};
}

int KeyMapEntryComparator::Compare(const TextKeyMap::KeyMapEntry& p1, const TextKeyMap::KeyMapEntry& p2)
{
	return p1.KeyCode - p2.KeyCode;
}
}
}
}   // namespace ns_Scaleform_GFx_KeyMapEntryComparator_Compare

// @f4 0x1422f7890  Scaleform/kernel/sf_allocator.h:321
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_TextKeyMap_KeyMapEntry_Construct_GFx_TextFieldDef {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
};

void Scaleform_ConstructorMov_Scaleform_GFx_TextKeyMap_KeyMapEntry_Construct_GFx_TextFieldDef(Object* p)
{
    if (p != 0)
        p->unk04 = 0xffffffff;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_TextKeyMap_KeyMapEntry_Construct_GFx_TextFieldDef

// @f4 0x1422f78a0  Scaleform/kernel/sf_allocator.h:326
void Scaleform_ConstructorMov_Scaleform_GFx_TextKeyMap_KeyMapEntry_Construct_GFx_TextFieldDef_2(uint32_t *p,uint32_t *source)
{
  if (p != (uint32_t *)0x0) {
    *p = *source;
    p[1] = source[1];
    p[2] = source[2];
    p[3] = source[3];
  }
  return;
}

// @f4 0x1422f78c0  Scaleform/kernel/sf_allocator.h:338
void Scaleform_ConstructorMov_ConstructArray_TextKeyMap(int64_t p,int64_t count)
{
  for (; count != 0; count = count + -1) {
    if (p != 0) {
      *(uint32_t *)(p + 4) = 0xffffffff;
    }
    p = p + 0x10;
  }
  return;
}

// @f4 0x1422f78e0  Scaleform/gfx/GFx_Loader.h:1008
namespace ns_Scaleform_GFx_Clipboard_ContainsRichText {
struct Clipboard;

struct Clipboard
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


bool Scaleform_GFx_Clipboard_ContainsRichText(Clipboard* apArg1)
{
    return (apArg1->m38 != 0);
}
}   // namespace ns_Scaleform_GFx_Clipboard_ContainsRichText

// @f4 0x1422f78f0  Scaleform/kernel/sf_allocator.h:377
void memmove_2(void* dest, const void* src, size_t count);

void Scaleform_ConstructorMov_CopyArrayBackward_GFx(void* dest, const void* src, size_t count)
{
    memmove_2(dest, src, count << 4);
}

// @f4 0x1422f7900  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_GFx_TextKeyMap_KeyMapEntry_Destruct() {
}

// @f4 0x1422f7910  Scaleform/kernel/sf_allocator.h:365
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_DestructArray_TextKeyMap() {
}

// @f4 0x1422f7920  Scaleform/gfx/GFx_TextFieldDef.cpp:237
namespace ns_Scaleform_GFx_TextKeyMap_Find {
namespace Scaleform {
class KeyModifiers { public: uint8_t States; };
namespace GFx {
class TextKeyMap {
public:
    enum KeyState { State_Down, State_Up };
    struct KeyMapEntry {
        unsigned Action;            // 00
        unsigned KeyCode;           // 04
        unsigned SpecKeysPressed;   // 08
        KeyState State;             // 0c
    };
    const KeyMapEntry* FindFirstEntry(unsigned keyCode) const;
    const KeyMapEntry* Find(unsigned keyCode, const KeyModifiers& specKeysState, KeyState state) const;
    uint64_t unk00, unk08, unk10;
    KeyMapEntry* MapData;   // 18
    size_t MapSize;         // 20
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422f7920
const TextKeyMap::KeyMapEntry* TextKeyMap::Find(unsigned keyCode, const KeyModifiers& specKeys, KeyState state) const {
    const KeyMapEntry* pentry = FindFirstEntry(keyCode);
    while (pentry) {
        if (pentry->State == state && (specKeys.States & pentry->SpecKeysPressed) == pentry->SpecKeysPressed)
            return pentry;
        size_t index = pentry - MapData;
        if (index + 1 < MapSize && MapData[index + 1].KeyCode == pentry->KeyCode)
            pentry = &MapData[index + 1];
        else
            break;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_TextKeyMap_Find

// @f4 0x1422f79a0  Scaleform/gfx/GFx_TextFieldDef.cpp:219
namespace ns_Scaleform_GFx_TextKeyMap_FindFirstEntry {
namespace Scaleform { namespace GFx {

namespace Alg {
template <class Array, class Value, class Less>
int64_t LowerBoundSliced(const Array& arr, int64_t start, int64_t end, const Value& val, Less less)
{
    int64_t first = start;
    int64_t len = end - start;
    int64_t half;
    int64_t middle;
    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return first;
}

template <class Array, class Value, class Less>
int64_t LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

class TextKeyMap {
public:
    struct KeyMapEntry {
        int Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        int mState;
    };

    uint8_t unknown00[0x18];

    struct EntryArray {
        KeyMapEntry* Data;
        int64_t Size;
        uint64_t Capacity;
        int64_t GetSize() const { return Size; }
        const KeyMapEntry& operator[](int64_t index) const { return Data[index]; }
    };
    EntryArray Map;

    static bool LessByKeyCode(const KeyMapEntry& entry, unsigned int keyCode) { return (int)(entry.KeyCode - keyCode) < 0; }

    const KeyMapEntry* FindFirstEntry(unsigned int keyCode) const;
};

// src: PC_PDB_2019 0x1422f79a0
const TextKeyMap::KeyMapEntry* TextKeyMap::FindFirstEntry(unsigned int keyCode) const
{
    int64_t index = Alg::LowerBound(Map, keyCode, LessByKeyCode);
    if ((uint64_t)index < (uint64_t)Map.GetSize() && Map[index].KeyCode == keyCode)
        return &Map[index];
    return 0;
}

} }
}   // namespace ns_Scaleform_GFx_TextKeyMap_FindFirstEntry

// @f4 0x1422f7de0  Scaleform/gfx/GFx_Loader.h:984
namespace ns_Scaleform_GFx_Clipboard_GetAvailableFormats {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Clipboard_GetAvailableFormats();
};

int BGSActionData::Scaleform_GFx_Clipboard_GetAvailableFormats() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_Clipboard_GetAvailableFormats

// @f4 0x1422f7df0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_TextKeyMap(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422f7e00  Scaleform/gfx/GFx_TextFieldDef.h:147
// src: PC_PDB_2019 0x1422f7e00
unsigned int Scaleform_GFx_TextFieldDef_GetResourceTypeCode()
{
    return 0x8300u;
}

// @f4 0x1422f7e10  Scaleform/kernel/sf_array.h:451
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_TextKeyMap();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_TextKeyMap()
{
    return form;
}

// @f4 0x1422f7e20  Scaleform/gfx/GFx_TextFieldDef.cpp:395
namespace ns_Scaleform_GFx_Clipboard_GetStyledText {
struct Clipboard
{
    char pad[56];
    __int64 PlainText_pText;
};

__int64 Scaleform_GFx_Clipboard_GetStyledText(Clipboard* p)
{
    return p->PlainText_pText;
}
}   // namespace ns_Scaleform_GFx_Clipboard_GetStyledText

// @f4 0x1422f7e30  Scaleform/gfx/GFx_Loader.h:983
namespace ns_Scaleform_GFx_Clipboard_GetSupportedFormats {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Clipboard_GetSupportedFormats();
};

int BGSActionData::Scaleform_GFx_Clipboard_GetSupportedFormats() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_Clipboard_GetSupportedFormats

// @f4 0x1422f7e40  Scaleform/gfx/GFx_TextFieldDef.cpp:373
namespace ns_Scaleform_GFx_Clipboard_GetText {
struct Clipboard
{
    char pad[24];
    char f;
    void* Scaleform_GFx_Clipboard_GetText();
};

void* Clipboard::Scaleform_GFx_Clipboard_GetText()
{
    return &f;
}
}   // namespace ns_Scaleform_GFx_Clipboard_GetText

// @f4 0x1422f7e50  Scaleform/gfx/GFx_TextFieldDef.h:85
// Fixed result: always reports four.
int Scaleform_GFx_TextFieldDef_GetType()
{
    return 4;
}

// @f4 0x1422f7e60  Scaleform/gfx/GFx_Loader.h:985
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_Clipboard_HasFormat()
{
    return false;
}

// @f4 0x1422f7e70  Scaleform/gfx/GFx_TextFieldDef.cpp:148
namespace ns_Scaleform_GFx_TextFieldDef_InitEmptyTextDef {
struct Color
{
    uint8_t unk00;
    uint8_t Channels_Green;
    uint8_t Channels_Red;
    uint8_t Channels_Alpha;
};

struct TextFieldDef
{
    uint8_t unk00[0x50];
    float TextHeight;
    Color ColorV;
    uint8_t unk58[0x28];
    uint16_t Flags;
    void InitEmptyTextDef();
};

void TextFieldDef::InitEmptyTextDef()
{
    uint16_t flag = 0x800;
    Color value;
    value.Channels_Green = 0;
    value.Channels_Red = 0;
    value.unk00 = 0;
    Flags |= flag;
    value.Channels_Alpha = 0xff;
    (&ColorV)[0] = value;
    TextHeight = 240.0f;
    Flags |= 0x528;
}
}   // namespace ns_Scaleform_GFx_TextFieldDef_InitEmptyTextDef

// @f4 0x1422f7eb0  Scaleform/gfx/GFx_TextFieldDef.cpp:281
void Scaleform_GFx_TextKeyMap_InitWindowsKeyMap();

void Scaleform_GFx_TextKeyMap_InitMacKeyMap(void)
{
    Scaleform_GFx_TextKeyMap_InitWindowsKeyMap();
    return;
}

// @f4 0x1422f8e10  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_TextKeyMap {
namespace Scaleform {
namespace GFx {
namespace TextKeyMap {
struct KeyMapEntry {
    unsigned int Action;
    unsigned int KeyCode;
    unsigned int SpecKeysPressed;
    unsigned int mState;
};
}
}
template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy {};

template<class T, class A, class P>
struct ArrayData {
    T* Data;
    unsigned __int64 Size;
    void Resize(unsigned __int64);
};

template<class T>
struct ArrayBase {
    T Data;
    void InsertAt(unsigned __int64 index, Scaleform::GFx::TextKeyMap::KeyMapEntry const& val);
};
}

void __cdecl memmove_2(void* dst, const void* src, unsigned __int64 n);

// src: PC_PDB_2019 0x1422f8e10
void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TextKeyMap::KeyMapEntry, Scaleform::AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, Scaleform::ArrayDefaultPolicy> >::InsertAt(unsigned __int64 index, Scaleform::GFx::TextKeyMap::KeyMapEntry const& val)
{
    Data.Resize(Data.Size + 1);
    unsigned __int64 size = Data.Size;
    if (index < size - 1) {
        memmove_2(Data.Data + index + 1, Data.Data + index, (size - index - 1) * sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry));
    }
    Scaleform::GFx::TextKeyMap::KeyMapEntry* dest = Data.Data + index;
    if (dest) *dest = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_TextKeyMap

// @f4 0x1422f8ec0  Scaleform/gfx/GFx_Loader.h:1013
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Clipboard_OnTextStore() {
}

// @f4 0x1422f9640  Scaleform/gfx/GFx_Stream.h:321
namespace ns_Scaleform_GFx_Stream_ReadS16 {
// src: PC_PDB_2019 0x1422f9640

namespace Scaleform {
    namespace GFx {
        class Stream {
        public:
            short ReadS16();

        private:
            bool PopulateBuffer(int size);

        public:
            char m_pad[0x29];
            unsigned char UnusedBits;
            char m_gap[0x22];
            unsigned int Pos;
            unsigned int DataSize;
            char m_gap2[0x0c];
            unsigned char* pBuffer;
            char m_tail[0x208];
        };
    }
}

short Scaleform::GFx::Stream::ReadS16() {
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 2)
        PopulateBuffer(2);
    short value = static_cast<short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
    Pos += 2;
    return value;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadS16

// @f4 0x1422f9690  Scaleform/gfx/GFx_TextFieldDef.cpp:343
namespace ns_Scaleform_GFx_Clipboard_ReleaseStyledText {
struct Clipboard;

struct Clipboard
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    void ReleaseStyledText();
};

void Scaleform_RefCountNTSImpl_Release(void*);

void Clipboard::ReleaseStyledText()
{
    if (m38 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(m38);
        m38 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_Clipboard_ReleaseStyledText

// @f4 0x1422f96c0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextKeyMap {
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
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class TextKeyMap
{
public:
    enum KeyAction : int;

    enum KeyState : int;

    struct KeyMapEntry
    {
        Scaleform::GFx::TextKeyMap::KeyAction Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        Scaleform::GFx::TextKeyMap::KeyState mState;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422f96c0
template <>
void ArrayDataBase<Scaleform::GFx::TextKeyMap::KeyMapEntry, AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2> Allocator;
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
            Data = (Scaleform::GFx::TextKeyMap::KeyMapEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TextKeyMap::KeyMapEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TextKeyMap::KeyMapEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextKeyMap

// @f4 0x1422f9760  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TextKeyMap {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, int Stat> struct AllocatorGH {};

namespace GFx { namespace TextKeyMap {
struct KeyMapEntry
{
    KeyMapEntry() : Code(-1) {}
    uint32_t Mods;
    int Code;               // 0x04
    uint64_t Data;
};
}}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};

typedef ArrayData<GFx::TextKeyMap::KeyMapEntry, AllocatorGH<GFx::TextKeyMap::KeyMapEntry, 2>, ArrayDefaultPolicy> KeyMapArrayData;

// src: PC_PDB_2019 0x1422f9760
template <>
void KeyMapArrayData::Resize(UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(this, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    if (newSize > oldSize)
    {
        GFx::TextKeyMap::KeyMapEntry* p = Data + oldSize;
        for (UPInt n = newSize - oldSize; n > 0; --n, ++p)
            ::new (p) GFx::TextKeyMap::KeyMapEntry;
    }
}

}
}   // namespace ns_Scaleform_ArrayData_Resize_TextKeyMap

// @f4 0x1422f97f0  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_TextKeyMap(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TextKeyMap(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_TextKeyMap(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1422f98e0  Scaleform/gfx/GFx_ResourceHandle.h:177
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_SetFromHandle {
// src: PC_PDB_2019 0x1422f98e0

namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    void AddRef();
    void Release();
};

class FontResource : public Resource
{
};

class ResourceHandle
{
public:
    enum HandleType
    {
        HT_None = 0
    };

    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

template <typename T>
class ResourcePtr : public ResourceHandle
{
public:
    void SetFromHandle(const ResourceHandle& src);
};

template <typename T>
void ResourcePtr<T>::SetFromHandle(const ResourceHandle& src)
{
    if (src.HType == HT_None)
    {
        if (src.pResource)
            src.pResource->AddRef();
    }
    if (HType == HT_None)
    {
        if (pResource)
            pResource->Release();
    }
    HType = src.HType;
    pResource = src.pResource;
}

template class ResourcePtr<FontResource>;
}
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_SetFromHandle

// @f4 0x1422f99b0  Scaleform/gfx/GFx_TextFieldDef.cpp:352
namespace ns_Scaleform_GFx_Clipboard_SetPlainText {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t str_empty_69[];
extern void Scaleform_WStringBuffer_SetString_wchar_t(uint64_t);

void Scaleform_GFx_Clipboard_SetPlainText(int64_t *self)
{
  uint8_t *value1;

  Scaleform_WStringBuffer_SetString_wchar_t((uint64_t)(self + 3));
  value1 = str_empty_69;
  if ((uint8_t *)self[3] != (uint8_t *)0x0) {
    value1 = (uint8_t *)self[3];
  }
                     ((Callback3V)(*(uint64_t *)(*self + 0x38)))((uint64_t)(self), (uint64_t)(value1), (uint64_t)(self[4]));
  return;
}
}   // namespace ns_Scaleform_GFx_Clipboard_SetPlainText

// @f4 0x1422f9b30  Scaleform/gfx/GFx_TextFieldDef.cpp:358
namespace ns_Scaleform_GFx_Clipboard_SetText_String {
struct Clipboard;
struct Arg;

extern const char str_empty_69[];

void Scaleform_RefCountNTSImpl_Release(void* ptr);
uint64_t Scaleform_String_GetLength(Arg* arg);
bool Scaleform_WStringBuffer_Resize(void*,uint64_t);
void Scaleform_UTF8Util_DecodeString(void* dest, void* src, uint64_t count);

struct Clipboard {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(const char* str, uint64_t length);
    uint64_t field08;
    uint64_t field10;
    void* buffer;
    uint64_t length;
    uint64_t field28;
    uint64_t field30;
    void* ptr38;
    void SetText(Arg* arg);
};

void Clipboard::SetText(Arg* arg)
{
    if (ptr38)
    {
        Scaleform_RefCountNTSImpl_Release(ptr38);
        ptr38 = 0;
    }

    uint64_t count = Scaleform_String_GetLength(arg) + 1;
    Scaleform_WStringBuffer_Resize((void*)&buffer, count);

    void* src = (void*)(*(uint64_t*)arg & 0xfffffffffffffffc);
    uint64_t len = *(uint64_t*)src & 0x7fffffffffffffff;
    Scaleform_UTF8Util_DecodeString(buffer, (char*)src + 0xc, len);

    const char* str = buffer ? (const char*)buffer : str_empty_69;
    unk38(str, length);
}
}   // namespace ns_Scaleform_GFx_Clipboard_SetText_String

// @f4 0x1422f9bd0  Scaleform/gfx/GFx_TextFieldDef.cpp:367
namespace ns_Scaleform_GFx_Clipboard_SetText_wchar_t {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const;
    unsigned __int64 RefCount;
};

class WStringBuffer
{
public:
    void SetString(const wchar_t* pstr, unsigned __int64 length);
    const wchar_t* ToWStr() const { return pText ? pText : L""; }
    wchar_t* pText;             // 0x00
    unsigned __int64 Length;    // 0x08
    unsigned __int64 Size;      // 0x10
    unsigned __int64 Reserved;  // 0x18
};

namespace Render { namespace Text {
class StyledText : public RefCountNTSImpl {};
}}

namespace GFx {

class State
{
public:
    virtual void vf0();
    char pad08[0x10];
};

class Clipboard : public State
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void OnTextStore(const wchar_t* ptext, unsigned __int64 len);

    void SetText(const wchar_t* ptext, unsigned __int64 len);

    WStringBuffer PlainText;                        // 0x18
    Render::Text::StyledText* pStyledText;          // 0x38
};

// src: PC_PDB_2019 0x1422f9bd0
void Clipboard::SetText(const wchar_t* ptext, unsigned __int64 len)
{
    if (pStyledText)
    {
        pStyledText->Release();
        pStyledText = 0;
    }
    PlainText.SetString(ptext, len);
    OnTextStore(PlainText.ToWStr(), PlainText.Length);
}

}}
}   // namespace ns_Scaleform_GFx_Clipboard_SetText_wchar_t

// @f4 0x1422f9c50  Scaleform/gfx/GFx_TextFieldDef.cpp:389
void Scaleform_GFx_Clipboard_SetStyledText(void*, void*, void*, void*);
void Scaleform_GFx_Clipboard_SetText_wchar_t(void*, void*, void*);

void Scaleform_GFx_Clipboard_SetTextAndStyledText(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_Clipboard_SetStyledText(apArg1, apArg4, apArg3, apArg4);
    Scaleform_GFx_Clipboard_SetText_wchar_t(apArg1, apArg2, apArg3);
}

// @f4 0x142b24460  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_TextFieldDef()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
