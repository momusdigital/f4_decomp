// Functions of Scaleform/render/text/Text_StyledText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "shared/RefCounted.h"
#include "MemoryManager.h"
#include "shared/RefCountedBlock.h"

// @f4 0x142275860  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_String {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;
class String;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const String& v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const String& v);
};

void MsgFormat::FormatD1(const String& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_String

// @f4 0x142275950  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_StringLH {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;
class String;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const String& v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const String& v);
};

void MsgFormat::FormatD1(const String& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_StringLH

// @f4 0x142275a40  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_bool {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x30];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class BoolFormatter : public Formatter {
public:
    BoolFormatter(MsgFormat& f, bool v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const bool& v);
};

void MsgFormat::FormatD1(const bool& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) BoolFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_bool

// @f4 0x142275b30  Scaleform/kernel/sf_alg.h:564
extern void Scaleform_Alg_LowerBoundSliced_StyledText(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound_StyledText(int64_t arr,uint64_t val,uint64_t less)
{
  Scaleform_Alg_LowerBoundSliced_StyledText((uint64_t)(arr), (uint64_t)(0), (uint64_t)(*(uint64_t *)(arr + 8)), (uint64_t)(val), (uint64_t)(less));
  return;
}

// @f4 0x142275b50  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_StyledText {
namespace Scaleform { namespace Render { namespace Text { struct Paragraph; } } }

struct ParagraphPtrWrapper {
    Scaleform::Render::Text::Paragraph* ptr;
};

struct ArrayData {
    ParagraphPtrWrapper* data;
    uint8_t pad08[0x10];
};

struct ArrayLH {
    ArrayData data;
};

namespace Scaleform { namespace Alg {

// src: PC_PDB_2019 0x142275b50
uint64_t LowerBoundSliced(const ArrayLH& arr, uint64_t start, uint64_t end, const uint64_t& val,
                          int (*less)(const Scaleform::Render::Text::Paragraph*, uint64_t))
{
    int64_t count = static_cast<int64_t>(end - start);
    uint64_t result = start;
    if (count > 0) {
        do {
            int64_t half = count >> 1;
            uint64_t middle = static_cast<uint64_t>(half) + result;
            Scaleform::Render::Text::Paragraph* item = arr.data.data[middle].ptr;
            if (less(item, val)) {
                result = middle + 1;
                count -= half + 1;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return result;
}

} }
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_StyledText

// @f4 0x142275bf0  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_RangeData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_RangeData(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor_RangeData(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_RangeData(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_RangeData

// @f4 0x142275c60  Scaleform/kernel/sf_array.h:225
namespace ns_Scaleform_ArrayData_ctor_RangeData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_RangeData(Object*, void*, void*);

void* Scaleform_ArrayData_ctor_RangeData(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_RangeData(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_RangeData

// @f4 0x142275d30  Scaleform/kernel/sf_array.h:876
namespace ns_Scaleform_ArrayLH_ctor_RangeData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_RangeData(Object*, void*, void*);

void* Scaleform_ArrayLH_ctor_RangeData(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_RangeData(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_RangeData

// @f4 0x142275ea0
namespace ns_Scaleform_RangeDataArray_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_RangeData(Object*, void*, void*);

void* Scaleform_RangeDataArray_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_RangeData(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_RangeDataArray_ctor

// @f4 0x142275f80  Scaleform/render/text/Text_StyledText.cpp:791
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_ctor {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142275f80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
};
}
namespace Scaleform {
struct AllocInfo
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
template<int Stat>
class NewOverrideBase
{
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
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    SPInt LastIndex() const { return Index + Length - 1; }
    bool    Contains(SPInt index) const         { return (index >= Index && index <= LastIndex()); }
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
    UPInt FindNearestRangeIndex(SPInt index) const;
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        friend class RangeDataArray<T, Array>;
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
        explicit ConstIterator(const RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
    public:
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};
template <class T, class Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + FindNearestRangeIndex(index);
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    void AddRef() const  ;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
        CharacterInfo() : pFormat(0), Index(0), Character(0) {}
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        CharactersIterator(const Paragraph* pparagraph, UPInt index);
    };
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
Paragraph::CharactersIterator::CharactersIterator(const Paragraph* pparagraph, UPInt index) :
pFormatInfo(&pparagraph->FormatInfo), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(index)),
pText(&pparagraph->Text), CurTextIndex(index)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains(index) && (int)index > FormatIterator->Index)
        {
            ++FormatIterator;
        }
    }
}
}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_ctor

// @f4 0x142276090  Scaleform/render/text/Text_StyledText.cpp:2315
namespace ns_Scaleform_Render_Text_StyledText_CharactersIterator_ctor {
// src: PC_PDB_2019 0x142276090
// Scaleform::Render::Text::StyledText::CharactersIterator::CharactersIterator(StyledText* ptext)

namespace Scaleform {

struct ScaleformAllocator { void** vtbl; };
typedef void (*AllocatorFreeFn)(ScaleformAllocator*, void*) throw();
extern "C" ScaleformAllocator* Scaleform_Memory_pGlobalHeap;

template <class T> class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* q) throw() { if (q) ++q->RefCount; pObject = q; }
    Ptr& operator=(T* q) throw() { if (q) ++q->RefCount; pObject = q; return *this; }
    ~Ptr() throw() {}
};

namespace Render {
namespace Text {

class TextFormat {
public:
    void** vtbl;
    long RefCount;
    ~TextFormat() throw();
};

class Paragraph {
public:
    struct CharacterInfo {
        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
        CharacterInfo() throw() : Index(0), Character(0) {}
        ~CharacterInfo() throw() {
            TextFormat* q = pFormat.pObject;
            if (q && --q->RefCount == 0) {
                q->~TextFormat();
                ((AllocatorFreeFn)Scaleform_Memory_pGlobalHeap->vtbl[12])(Scaleform_Memory_pGlobalHeap, q);
            }
        }
        CharacterInfo& operator=(const CharacterInfo& o) throw();
    };

    struct ConstIt {
        const void* pArray;
        long long Index;
        ConstIt() throw() : pArray(0), Index(-1) {}
        ConstIt(const void* a, long long i) throw() : pArray(a), Index(i) {}
        ConstIt& operator=(const ConstIt& o) throw() { pArray = o.pArray; Index = o.Index; return *this; }
    };
    struct TextBuffer { wchar_t* Data; unsigned __int64 Size; };

    class CharactersIterator {
    public:
        CharacterInfo PlaceHolder;
        const void* pFormatInfo;
        ConstIt FormatIterator;
        const TextBuffer* pText;
        unsigned __int64 CurTextIndex;

        CharactersIterator() throw() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
        CharactersIterator(const Paragraph* p) throw()
            : PlaceHolder(), pFormatInfo(&p->FormatInfo),
              FormatIterator(&p->FormatInfo, 0), pText((const TextBuffer*)p)
        {
            CurTextIndex = 0;
        }
        ~CharactersIterator() throw() {}
    };

    char pad0[0x20];
    void* FormatInfo;
    char pad28[0x10];
    unsigned __int64 StartIndex;

    unsigned __int64 GetStartIndex() const throw() { return StartIndex; }
    CharactersIterator GetCharactersIterator() const throw() { return CharactersIterator(this); }
};

struct ParaArray {
    void* Data;
    int Size;
    char pad[0x10];
};

struct ParaIt {
    ParaArray* pArray;
    long long Index;
    bool IsFinished() const throw() {
        return !pArray || Index < 0 || Index >= (long long)pArray->Size;
    }
    Paragraph* operator*() const throw() {
        return ((Paragraph**)pArray->Data)[Index];
    }
};

class StyledText {
public:
    void* vt;
    long RefCount;
    int padC;
    char pad10[8];
    ParaArray Paragraphs;

    ParaIt GetParagraphIterator() throw() { ParaIt r = { &Paragraphs, 0 }; return r; }

    struct CharInfo {
        Ptr<TextFormat> pOriginalFormat;
        Paragraph* pParagraph;
        unsigned __int64 Index;
        wchar_t Character;
        CharInfo() throw() : Index(0), Character(0) {}
    };

    class CharactersIterator {
        ParaIt Paragraphs;
        Paragraph::CharactersIterator Characters;
        Ptr<StyledText> pText;
        unsigned __int64 FirstCharInParagraphIndex;
        CharInfo CharInfoPlaceHolder;
    public:
        CharactersIterator(StyledText* ptext) throw();
    };
};

StyledText::CharactersIterator::CharactersIterator(StyledText* ptext) throw()
    : Paragraphs(ptext->GetParagraphIterator()), pText(ptext), FirstCharInParagraphIndex(0)
{
    if (!Paragraphs.IsFinished()) {
        Paragraph* ppara = *Paragraphs;
        FirstCharInParagraphIndex = ppara->GetStartIndex();
        Characters = Paragraph::CharactersIterator(ppara);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_StyledText_CharactersIterator_ctor

// @f4 0x1422764a0  Scaleform/render/text/Text_StyledText.cpp:687
namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_ctor {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct SfPtr
{
    void* p;
    SfPtr() : p(0) {}
};

struct SfArrayLH
{
    struct SfRangeData* Data;
    UPInt Size;
    UPInt Allocated;
};

struct SfRangeData
{
    SPInt Index;
    UPInt Length;
    SfPtr Data;

    bool Contains(SPInt pos) const { return pos >= Index && pos <= Index + (SPInt)Length - 1; }
};

struct SfRangeDataArray
{
    SfArrayLH Ranges;

    UPInt Count() const { return Ranges.Size; }

    class ConstIterator
    {
        friend struct SfRangeDataArray;
        const SfRangeDataArray* pArray;
        SPInt Index;

        explicit ConstIterator(const SfRangeDataArray& arr) : pArray(&arr), Index(0) {}

    public:
        ConstIterator() : pArray(0), Index(-1) {}
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}

        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = (SPInt)pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }

        const SfRangeData& operator*() const { return (*pArray)[Index]; }
        const SfRangeData* operator->() const { return &(*pArray)[Index]; }

        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
    };

    const SfRangeData& operator[](UPInt position) const { return Ranges.Data[position]; }
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};

struct SfTextBuffer
{
    const wchar_t* pText;
    UPInt Size;
    UPInt Allocated;
};

struct SfStyledTextRun
{
    const wchar_t* pText;
    SPInt Index;
    UPInt Length;
    SfPtr pFormat;

    SfStyledTextRun() : pText(0), Index(0), Length(0) {}
};

class SfFormatRunIterator
{
    SfStyledTextRun PlaceHolder;
    const SfRangeDataArray* pFormatInfo;
    SfRangeDataArray::ConstIterator FormatIterator;
    const SfTextBuffer* pText;

    UPInt CurTextIndex;

public:
    SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index);
};

extern "C" UPInt Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(const SfRangeDataArray* fmts, SPInt index);

SfRangeDataArray::ConstIterator SfRangeDataArray::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + (SPInt)Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(this, index);
}

// src: PC_PDB_2019 0x1422764a0
SfFormatRunIterator::SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index)
    : pFormatInfo(&fmts), FormatIterator(pFormatInfo->GetIteratorByNearestIndex((SPInt)index)),
      pText(&textHandle), CurTextIndex(0)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains((SPInt)index))
        {
            if ((SPInt)index > FormatIterator->Index)
            {
                CurTextIndex = (UPInt)FormatIterator->Index;
                CurTextIndex += FormatIterator->Length;
                ++FormatIterator;
            }
        }
        else
        {
            CurTextIndex = (UPInt)FormatIterator->Index;
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_ctor

// @f4 0x1422767d0  Scaleform/render/text/Text_StyledText.cpp:218
namespace ns_Scaleform_Render_Text_Paragraph_ctor_Text_StyledText_2 {
namespace Scaleform {
namespace Render {
namespace Text {
class ParagraphFormat;
class TextFormat;
class TextFormatSet;
class Allocator;
class ParagraphFormatSet;
}

class Text::Allocator {
public:
    unsigned long AllocateParagraphId() { return NewParagraphId++; }

private:
    void* virtualTable;
    long refCount;
    TextFormatSet* TextFormatStorage;
    ParagraphFormatSet* ParagraphFormatStorage;
    unsigned int TextFormatStorageCap;
    unsigned int ParagraphFormatStorageCap;
    unsigned long NewParagraphId;
};

namespace Text {

class Paragraph {
public:
    explicit Paragraph(Allocator* ptextAllocator);

private:
    struct TextBuffer {
        TextBuffer() : pText(0), Size(0), Allocated(0) {}

        wchar_t* pText;
        size_t Size;
        size_t Allocated;
    };

    struct FormatArray {
        FormatArray() : Data(0), Size(0), Capacity(0) {}

        struct Range;
        Range* Data;
        size_t Size;
        size_t Capacity;
    };

    TextBuffer Text;
    ParagraphFormat* pFormat;
    FormatArray FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422767d0
Paragraph::Paragraph(Allocator* ptextAllocator)
    : pFormat(0), StartIndex(0), ModCounter(0)
{
    UniqueId = ptextAllocator->AllocateParagraphId();
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_ctor_Text_StyledText_2

// @f4 0x142276810  Scaleform/render/text/Text_StyledText.h:328
namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor {
struct ParagraphPtrWrapper;
struct Object2;

struct ParagraphPtrWrapper
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};


Object2* Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor(Object2* apArg1, ParagraphPtrWrapper* ptr)
{
    apArg1->m0 = ptr->m0;
    ptr->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor

// @f4 0x142276830  Scaleform/render/text/Text_StyledText.h:325
namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor_Paragraph {
// src: PC_PDB_2019 0x142276830

namespace Scaleform
{
namespace Render
{
namespace Text
{

class Paragraph;

class StyledText
{
public:
    class ParagraphPtrWrapper
    {
    public:
        ParagraphPtrWrapper(Paragraph *ptr);

        Paragraph *pPara;   // 0x00
    };
};

StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper(Paragraph *ptr)
    : pPara(ptr)
{
}

}   // namespace Text
}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor_Paragraph

// @f4 0x142276840  Scaleform/render/text/Text_StyledText.h:324
namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor_2 {
struct ParagraphPtrWrapper;

struct ParagraphPtrWrapper
{
    void* m0; // +0x0
};


ParagraphPtrWrapper* Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor_2(ParagraphPtrWrapper* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_ctor_2

// @f4 0x142276850  Scaleform/kernel/sf_range.h:49
namespace ns_Scaleform_Range_ctor_Text_StyledText {
struct Range;
struct Object2;

struct Range
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_Range_ctor_Text_StyledText(Object2* apArg1, Range* r)
{
    void* value = r->m8;
    apArg1->m0 = r->m0;
    apArg1->m8 = value;
    return apArg1;
}
}   // namespace ns_Scaleform_Range_ctor_Text_StyledText

// @f4 0x142276870  Scaleform/kernel/sf_range.h:46
namespace ns_Scaleform_Range_ctor_Text_StyledText_2 {
struct Range;

struct Range
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Range* Scaleform_Range_ctor_Text_StyledText_2(Range* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Range_ctor_Text_StyledText_2

// @f4 0x142276880  Scaleform/kernel/sf_range.h:48
namespace ns_Scaleform_Range_ctor_int64 {
struct Range;

struct Range
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Range* Scaleform_Range_ctor_int64(Range* apArg1, void* index, void* length)
{
    apArg1->m0 = index;
    apArg1->m8 = length;
    return apArg1;
}
}   // namespace ns_Scaleform_Range_ctor_int64

// @f4 0x142276af0  Scaleform/render/text/Text_StyledText.cpp:41
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_ctor {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_Render_Text_Paragraph_TextBuffer_ctor(uint64_t *self,uint64_t *o,int64_t pallocator)
{
  uint64_t value1;
  uint64_t value2;

  value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(pallocator + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(pallocator + 0x30)), (uint64_t)(o[1] * 2), (uint64_t)(0));
  *self = value2;
  value1 = o[1];
  self[1] = value1;
  self[2] = value1;
  memcpy((void *)(value2), (const void *)(*o), (size_t)(o[1] * 2));
  return self;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_ctor

// @f4 0x142276b80
namespace ns_Scaleform_ArrayBase_dtor_ParagraphPtrWrapper {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(void*, void*);

void Scaleform_ArrayBase_dtor_ParagraphPtrWrapper(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_ParagraphPtrWrapper

// @f4 0x142276bc0
namespace ns_Scaleform_ArrayData_dtor_StyledText {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(void*, void*);

void Scaleform_ArrayData_dtor_StyledText(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayData_dtor_StyledText

// @f4 0x142276bf0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_TextFormat {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform {
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
namespace Render { namespace Text {
class TextFormat {
public:
    ~TextFormat();
    void Release() { if (--RefCount == 0) { this->~TextFormat(); Scaleform_Memory_pGlobalHeap->Free(this); } }
    uint64_t unk00;
    int RefCount;   // 08
};
}}
template <class T> struct RangeData { intptr_t Index; size_t Length; T Data; };
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef RangeData<Ptr<Render::Text::TextFormat> > TFRange;

// src: PC_PDB_2019 0x142276bf0
template <>
ArrayDataBase<TFRange, AllocatorLH<TFRange, 2>, ArrayDefaultPolicy>::~ArrayDataBase() {
    AllocatorLH<TFRange, 2>::DestructArray(Data, Size);
    AllocatorLH<TFRange, 2>::Free(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_TextFormat

// @f4 0x142276c80  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ParagraphPtrWrapper {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(void*, void*);

void Scaleform_ArrayDataBase_dtor_ParagraphPtrWrapper(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ParagraphPtrWrapper

// @f4 0x142276cc0
namespace ns_Scaleform_ArrayLH_dtor_StyledText {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
void Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(void*, void*);

void Scaleform_ArrayLH_dtor_StyledText(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_StyledText

// @f4 0x142276d00  Scaleform/kernel/SF_RefCount.h:422
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_dtor {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct ParagraphFormat
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct SharedHandle
{
    ParagraphFormat* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_dtor(ParagraphFormat* block);

void Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_dtor(SharedHandle* handle)
{
    ParagraphFormat* block = handle->block;
    if (block != 0 && --block->refCount == 0)
    {
        Scaleform_Render_Text_ParagraphFormat_dtor(block);
        MemoryManager* manager = Scaleform_Memory_pGlobalHeap;
        manager->vtbl->unk60(manager, block);
    }
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_dtor

// @f4 0x142276d50  Scaleform/kernel/SF_RefCount.h:422
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor {
// addr: 0x142276d50
// src: Fallout shared handle release

struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct TextFormat
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct SharedHandle
{
    TextFormat* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_TextFormat_dtor(TextFormat* block);

void Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor(SharedHandle* handle)
{
    TextFormat* block = handle->block;
    if (block != 0 && --block->refCount == 0)
    {
        Scaleform_Render_Text_TextFormat_dtor(block);
        MemoryManager* manager = Scaleform_Memory_pGlobalHeap;
        manager->vtbl->unk60(manager, block);
    }
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor

// @f4 0x142276d90
namespace ns_Scaleform_RangeData_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_RangeData_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor(int64_t self)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(self + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_RangeData_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_dtor

// @f4 0x142276df0
namespace ns_Scaleform_Render_Text_Paragraph_CharacterInfo_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_Paragraph_CharacterInfo_dtor(int64_t *self)
{
  int *value1;
  int64_t value2;

  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharacterInfo_dtor

// @f4 0x142276e30
namespace ns_Scaleform_Render_Text_StyledText_CharacterInfo_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_StyledText_CharacterInfo_dtor(int64_t *self)
{
  int *value1;
  int64_t value2;

  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_CharacterInfo_dtor

// @f4 0x142276e70
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_Paragraph_CharactersIterator_dtor(int64_t *self)
{
  int *value1;
  int64_t value2;

  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_dtor

// @f4 0x142276eb0
namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_Paragraph_FormatRunIterator_dtor(int64_t self)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(self + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_dtor

// @f4 0x142276ef0  Scaleform/render/text/Text_StyledText.h:245
namespace ns_Scaleform_Render_Text_Paragraph_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_TextFormat(uint64_t);

void Scaleform_Render_Text_Paragraph_dtor(int64_t self)
{
  int *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_dtor_TextFormat((uint64_t)(self + 0x20));
  value2 = *(int64_t *)(self + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_dtor

// @f4 0x142276f40  Scaleform/render/text/Text_StyledText.h:329
namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_TextFormat(uint64_t);

void Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_dtor(int64_t *self)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *self;
  if (value2 != 0) {
    Scaleform_ArrayDataBase_dtor_TextFormat((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_dtor

// @f4 0x142276fa0  Scaleform/render/text/Text_StyledText.h:444
namespace ns_Scaleform_Render_Text_StyledText_dtor {
struct StyledText;
struct TextFormat;
struct MemoryHeap;
struct ParagraphFormat;

struct StyledText
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    ParagraphFormat* m30; // +0x30
    TextFormat* m38; // +0x38
};

struct TextFormat
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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

struct ParagraphFormat
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Text_StyledText_vftable[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_Render_Text_ParagraphFormat_dtor(void*);
void Scaleform_Render_Text_TextFormat_dtor(void*);
void Scaleform_Render_Text_StyledText_Clear(StyledText*);
void Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(void*, void*);

void Scaleform_Render_Text_StyledText_dtor(StyledText* apArg1)
{
    apArg1->m0 = Scaleform_Render_Text_StyledText_vftable;
    Scaleform_Render_Text_StyledText_Clear(apArg1);
    void* value5 = apArg1->m38;
    if (apArg1->m38 != 0)
    {
        void* value2 = apArg1->m38;
        if (--apArg1->m38->m8 == 0)
        {
            Scaleform_Render_Text_TextFormat_dtor(value2);
            Scaleform_Memory_pGlobalHeap->vf12(value2);
        }
        value5 = value2;
    }
    void* value9 = apArg1->m30;
    if (apArg1->m30 != 0)
    {
        void* value6 = apArg1->m30;
        if (--apArg1->m30->m8 == 0)
        {
            Scaleform_Render_Text_ParagraphFormat_dtor(value6);
            Scaleform_Memory_pGlobalHeap->vf12(value6);
        }
        value9 = value6;
    }
    Scaleform_ConstructorMov_DestructArray_ParagraphPtrWrapper(apArg1->m18, apArg1->m20);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_Text_StyledText_dtor

// @f4 0x142277050
namespace ns_Scaleform_Render_Text_Paragraph_StyledTextRun_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_Render_Text_Paragraph_StyledTextRun_dtor(int64_t self)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(self + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_StyledTextRun_dtor

// @f4 0x142277090  Scaleform/render/text/Text_StyledText.cpp:49
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_Paragraph_TextBuffer_dtor() {
}

// @f4 0x1422770a0  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_74_operator_delete {
struct MemoryHeap;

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

void Scaleform_NewOverrideBase_74_operator_delete(void* p)
{
    Scaleform_Memory_pGlobalHeap->vf12(p);
}
}   // namespace ns_Scaleform_NewOverrideBase_74_operator_delete

// @f4 0x1422770c0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Text_StyledText {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Text_StyledText(Holder* destination, Holder* src)
{
    RefCounted* replacement = src->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Text_StyledText

// @f4 0x142277100  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_StyledText {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_StyledText(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_StyledText

// @f4 0x142277140  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText(int64_t *self,int64_t src)
{
  int *value1;
  int64_t value2;

  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *self = src;
      return self;
    }
  }
  *self = src;
  return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText

// @f4 0x1422771b0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_2 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_2(int64_t *self,int64_t *src)
{
  int *value1;
  int64_t value2;

  if (*src != 0) {
    value1 = (int *)(*src + 8);
    *value1 = *value1 + 1;
  }
  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *self = *src;
  return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_2

// @f4 0x142277210  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_3 {

struct MemoryManagerVtbl;

struct LocalMemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(LocalMemoryManager* self, void* block);
};

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Handle
{
    RefCounted* ptr;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Text_ParagraphFormat_dtor(RefCountedBlock*);

Handle* Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_3(Handle* handle, RefCounted* psrc)
{
    if (psrc != 0)
        ++psrc->refCount;

    RefCounted* previous = handle->ptr;
    if (previous != 0 && --previous->refCount == 0)
    {
        Scaleform_Render_Text_ParagraphFormat_dtor(reinterpret_cast<RefCountedBlock*>(previous));
        (*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap)), previous);
    }

    handle->ptr = psrc;
    return handle;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_ParagraphFormat_operator_assign_Text_StyledText_3

// @f4 0x142277280  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText(int64_t *self,int64_t src)
{
  int *value1;
  int64_t value2;

  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *self = src;
      return self;
    }
  }
  *self = src;
  return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText

// @f4 0x1422772f0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_2 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_2(int64_t *self,int64_t *src)
{
  int *value1;
  int64_t value2;

  if (*src != 0) {
    value1 = (int *)(*src + 8);
    *value1 = *value1 + 1;
  }
  value2 = *self;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *self = *src;
  return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_2

// @f4 0x142277350  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_3 {

struct MemoryManagerVtbl;

struct LocalMemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(LocalMemoryManager* self, void* block);
};

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Handle
{
    RefCounted* ptr;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Text_TextFormat_dtor(RefCountedBlock*);

Handle* Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_3(Handle* handle, RefCounted* psrc)
{
    if (psrc != 0)
        ++psrc->refCount;

    RefCounted* previous = handle->ptr;
    if (previous != 0 && --previous->refCount == 0)
    {
        Scaleform_Render_Text_TextFormat_dtor(reinterpret_cast<RefCountedBlock*>(previous));
        (*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap)), previous);
    }

    handle->ptr = psrc;
    return handle;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_TextFormat_operator_assign_Text_StyledText_3

// @f4 0x1422773c0
namespace ns_Scaleform_RangeData_operator_assign_Ptr {
namespace Scaleform {

typedef int64_t SPInt;
typedef uint64_t UPInt;

// The engine's global heap; Free is the thirteenth virtual function.
class MemoryHeap {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void Free(void* p) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// A non-thread-safe reference count; the last Release deletes the object.
template <class C>
class RefCountBaseNTS {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete static_cast<C*>(this); }

    void* pVtableOrPad;
    int RefCount;
};

namespace Render { namespace Text {

class TextFormat : public RefCountBaseNTS<TextFormat> {
public:
    ~TextFormat();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

} }   // namespace Render::Text

// A counted pointer: the new object gains a reference before the old one loses its own.
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

// A half-open span of positions.  src: PC_PDB_2019
class Range {
public:
    SPInt Index;
    UPInt Length;
};

// A span of positions carrying a value.  src: PC_PDB_2019
template <class T>
class RangeData : public Range {
public:
    RangeData& operator=(const RangeData& __that)
    {
        Index = __that.Index;
        Length = __that.Length;
        Data = __that.Data;
        return *this;
    }

    T Data;
};

// src: PC_PDB_2019 0x1422773c0
template RangeData<Ptr<Render::Text::TextFormat> >& RangeData<Ptr<Render::Text::TextFormat> >::operator=(const RangeData<Ptr<Render::Text::TextFormat> >&);

}   // namespace Scaleform
}   // namespace ns_Scaleform_RangeData_operator_assign_Ptr

// @f4 0x142277430
namespace ns_Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

int64_t * Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  *(short *)(argument1 + 2) = (short)argument2[2];
  return argument1;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign

// @f4 0x1422774a0
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign(void*, void*);

void* Scaleform_Render_Text_Paragraph_CharactersIterator_operator_assign(Object2* apArg1, Object* apArg2)
{
    Scaleform_Render_Text_Paragraph_CharacterInfo_operator_assign(apArg1, apArg2);
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_assign

// @f4 0x142277520
namespace ns_Scaleform_StringDH_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_StringDH_operator_assign(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_SF_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_StringDH_operator_assign

// @f4 0x142277550
namespace ns_Scaleform_Render_Text_TextFormat_operator_assign {
namespace Scaleform {

// src: Scaleform (String: one data pointer)
class String
{
public:
    void operator=(const String& src);

    void* pData;  // 00
};

// src: Scaleform (StringDH: String with its own heap)
class StringDH : public String
{
public:
    void* pHeap;  // 08
};

// src: Scaleform (RefCountNTSImpl: non-thread-safe reference count)
class RefCountNTSImpl
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;

    void* vfptr;            // 00
    mutable int RefCount;   // 08
};

// src: Scaleform (RefCountVImpl: thread-safe reference count)
class RefCountVImpl;

} // namespace Scaleform

// Scaleform::RefCountVImpl::AddRef / Release
void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* obj);
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* obj);

namespace Scaleform {

class RefCountVImpl
{
public:
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render {
namespace Text {

class Allocator;

// src: PC_PDB_2019 (HTMLImageTagDesc : RefCountNTSImpl)
class HTMLImageTagDesc : public RefCountNTSImpl
{
};

// src: PC_PDB_2019 (FontHandle : RefCountBase)
class FontHandle : public RefCountVImpl
{
};

// src: PC_PDB_2019 0x142277550 (layout from the PDB)
class TextFormat
{
public:
    TextFormat& operator=(const TextFormat& src);

    Allocator*             pAllocator;     // 00
    unsigned int           RefCount;       // 08
    StringDH               FontList;       // 10
    StringDH               Url;            // 20
    Ptr<HTMLImageTagDesc>  pImageDesc;     // 30
    Ptr<FontHandle>        pFontHandle;    // 38
    unsigned long          ColorV;         // 40
    short                  LetterSpacing;  // 44
    unsigned short         FontSize;       // 46
    unsigned char          FormatFlags;    // 48
    unsigned short         PresentMask;    // 4A
};

// src: PC_PDB_2019 0x142277550
TextFormat& TextFormat::operator=(const TextFormat& src)
{
    pAllocator = src.pAllocator;
    RefCount = src.RefCount;
    FontList = src.FontList;
    Url = src.Url;
    pImageDesc = src.pImageDesc;
    pFontHandle = src.pFontHandle;
    ColorV = src.ColorV;
    LetterSpacing = src.LetterSpacing;
    FontSize = src.FontSize;
    FormatFlags = src.FormatFlags;
    PresentMask = src.PresentMask;
    return *this;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_TextFormat_operator_assign

// @f4 0x1422777b0  Scaleform/render/text/Text_StyledText.cpp:802
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_mul {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:442).
// src: PC_PDB_2019 0x1422777b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
class ConstructorPOD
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
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    __forceinline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
public:
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        inline bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->GetSize(); }
        CharacterInfo&              operator*();
    };
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
Paragraph::CharacterInfo& Paragraph::CharactersIterator::operator*()
{
    if (!IsFinished())
    {
        PlaceHolder.Character = *(pText->ToWStr() + CurTextIndex);
        PlaceHolder.Index     = CurTextIndex;
        if (!FormatIterator.IsFinished())
        {
            const TextFormatRunType& fmtRange = *FormatIterator;
            if (CurTextIndex < (UPInt)fmtRange.Index)
            {
                PlaceHolder.pFormat = 0;
            }
            else
            {
                PlaceHolder.pFormat = fmtRange.GetData();
            }
        }
        else
            PlaceHolder.pFormat = 0;
    }
    else
    {
        PlaceHolder.Character   = 0;
        PlaceHolder.Index       = CurTextIndex;
        PlaceHolder.pFormat     = 0;
    }
    return PlaceHolder;
}
}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_mul

// @f4 0x1422778e0  Scaleform/render/text/Text_StyledText.cpp:2338
namespace ns_Scaleform_Render_Text_StyledText_CharactersIterator_operator_mul {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat
{
public:
    ~TextFormat() throw();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete this; }
    char pad00[8];
    int RefCount;       // 0x08
};

class Paragraph;

}}

template <class T>
class Ptr
{
public:
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* pObject;
};

namespace Render {
namespace Text {

class Paragraph
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pFormat;    // 0x00
        uint64_t Index;             // 0x08
        wchar_t Character;          // 0x10
    };
    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();
        char pad[0x40];
    };
};

class StyledText
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pOriginalFormat;    // 0x00
        Paragraph* pParagraph;              // 0x08
        uint64_t Index;                     // 0x10
        wchar_t Character;                  // 0x18
    };

    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };

    struct ParagraphArray
    {
        ParagraphPtrWrapper* Data;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();

        ParagraphArray* pParagraphs;                // 0x00
        uint64_t ParagraphIndex;                    // 0x08
        Paragraph::CharactersIterator Characters;   // 0x10
        void* pText;                                // 0x50
        uint64_t FirstCharInParagraphIndex;         // 0x58
        CharacterInfo CharInfoPlaceHolder;          // 0x60
    };
};

// src: PC_PDB_2019 0x1422778e0
StyledText::CharacterInfo& StyledText::CharactersIterator::operator*()
{
    Paragraph::CharacterInfo& info = *Characters;
    CharInfoPlaceHolder.Character = info.Character;
    CharInfoPlaceHolder.Index = FirstCharInParagraphIndex + info.Index;
    CharInfoPlaceHolder.pOriginalFormat = info.pFormat;
    CharInfoPlaceHolder.pParagraph = pParagraphs->Data[ParagraphIndex].pPara;
    return CharInfoPlaceHolder;
}

}}}
}   // namespace ns_Scaleform_Render_Text_StyledText_CharactersIterator_operator_mul

// @f4 0x1422779a0  Scaleform/render/text/Text_StyledText.cpp:722
namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_mul {
// src: PC_PDB_2019 0x1422779a0 (Scaleform/Render/Text/Text_StyledText.cpp); body as in the Scaleform SDK.

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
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
        virtual void Free(void* block);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    // src: Scaleform SDK (RangeData<T>)
    template <class T>
    struct RangeData
    {
        __int64 Index;     // 00
        unsigned __int64 Length;   // 08
        T Data;            // 10
    };

    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced; RefCountBaseNTS)
            class TextFormat
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        this->~TextFormat();
                        Scaleform_Memory_pGlobalHeap->Free(this);
                    }
                }

                void* pAllocator;   // 00
                int RefCount;       // 08
            };

            // src: Scaleform SDK (RangeDataArray<Ptr<TextFormat>>, reduced)
            struct TextFormatArray
            {
                typedef RangeData<Ptr<TextFormat> > RangeType;

                // src: Scaleform SDK (RangeDataArray::ConstIterator)
                struct ConstIterator
                {
                    bool IsFinished() const { return Index < 0 || (unsigned __int64)Index >= pArray->Size; }
                    const RangeType& operator*() const { return pArray->Data[Index]; }

                    const TextFormatArray* pArray;   // 00
                    __int64 Index;                   // 08
                };

                RangeType* Data;          // 00
                unsigned __int64 Size;    // 08
            };

            // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph)
            class Paragraph
            {
            public:
                // src: Scaleform SDK (Paragraph::TextBuffer, reduced)
                struct TextBuffer
                {
                    const wchar_t* ToWStr() const { return pText; }
                    unsigned __int64 GetSize() const { return Size; }

                    wchar_t* pText;           // 00
                    unsigned __int64 Size;    // 08
                };

                // src: PC_PDB_2019 (Paragraph::StyledTextRun)
                struct StyledTextRun
                {
                    StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
                    __forceinline StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len)
                    {
                        pText = ptext;
                        Index = index;
                        Length = len;
                        pFormat = 0;
                        return *this;
                    }

                    const wchar_t* pText;      // 00
                    __int64 Index;             // 08
                    unsigned __int64 Length;   // 10
                    Ptr<TextFormat> pFormat;   // 18
                };

                // src: PC_PDB_2019 (Paragraph::FormatRunIterator)
                class FormatRunIterator
                {
                public:
                    const StyledTextRun& operator*();

                    StyledTextRun PlaceHolder;                    // 00
                    const TextFormatArray* pFormatInfo;           // 20
                    TextFormatArray::ConstIterator FormatIterator;   // 28
                    const TextBuffer* pText;                      // 38
                    unsigned __int64 CurTextIndex;                // 40
                };
            };

            const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator*()
            {
                if (!FormatIterator.IsFinished())
                {
                    const TextFormatArray::RangeType& range = *FormatIterator;
                    if (CurTextIndex < (unsigned __int64)range.Index)
                    {
                        return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex,
                                               range.Index - CurTextIndex);
                    }
                    return PlaceHolder.Set(pText->ToWStr() + range.Index, range.Index, range.Length,
                                           range.Data.GetPtr());
                }
                return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_mul

// @f4 0x142277cb0  Scaleform/render/text/Text_StyledText.cpp:747
namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_inc {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142277cb0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
};
}
namespace Scaleform {
struct AllocInfo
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
template<int Stat>
class NewOverrideBase
{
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
class ConstructorPOD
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
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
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
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        UPInt GetSize() const { return Size; }
    };
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        void operator++();
    };
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}
}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_inc

// @f4 0x142277d20  Scaleform/kernel/sf_array.h:653
namespace ns_Scaleform_ArrayBase_Iterator_operator_inc {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1];
    unsigned char m1; // +0x1
};


Object* Scaleform_ArrayBase_Iterator_operator_inc(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if ((__int64)apArg1->m8 < (__int64)apArg1->m0->m8)
        {
            apArg1->m8 = (Object3*)&apArg1->m8->m1;
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_Iterator_operator_inc

// @f4 0x142277d40  Scaleform/kernel/sf_range.h:223
int64_t * Scaleform_RangeDataArray_Iterator_operator_inc_int(int64_t *self,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value1 = *self;
  value2 = self[1];
  *argument2 = value1;
  argument2[1] = value2;
  if (value2 < *(int64_t *)(value1 + 8)) {
    self[1] = value2 + 1;
  }
  return argument2;
}

// @f4 0x142277d60  Scaleform/kernel/sf_range.h:217
namespace ns_Scaleform_RangeDataArray_Iterator_operator_inc_Text_StyledText {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1];
    unsigned char m1; // +0x1
};


Object* Scaleform_RangeDataArray_Iterator_operator_inc_Text_StyledText(Object* apArg1)
{
    if ((__int64)apArg1->m8 < (__int64)apArg1->m0->m8)
    {
        apArg1->m8 = (Object3*)&apArg1->m8->m1;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_operator_inc_Text_StyledText

// @f4 0x142277d80  Scaleform/kernel/sf_range.h:230
namespace ns_Scaleform_RangeDataArray_Iterator_operator_dec {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Iterator
{
    uint64_t unknown000[1];
    int64_t unknown008;
};

Iterator& Scaleform_RangeDataArray_Iterator_operator_dec(Iterator* object)
{
    int64_t count = object->unknown008;
    if (count >= 0)
        object->unknown008 = count - 1;
    return *object;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_operator_dec

// @f4 0x142277da0  Scaleform/kernel/sf_range.h:315
namespace ns_Scaleform_RangeDataArray_ConstIterator_operator_add {
struct Cursor
{
    void* owner;
    int64_t position;
};

struct Result
{
    void* owner;
    int64_t position;
};

Result* Scaleform_RangeDataArray_ConstIterator_operator_add(Cursor* cursor, Result* result, int64_t delta)
{
    void* owner = cursor->owner;
    int64_t position = cursor->position;
    int64_t target = position + delta;

    result->owner = owner;
    result->position = position;

    if (target < 0)
    {
        result->position = 0;
        return result;
    }

    uint64_t limit = *(uint64_t*)((uint8_t*)owner + 8);
    if ((uint64_t)target >= limit)
    {
        result->position = limit - 1;
        return result;
    }

    result->position = target;
    return result;
}
}   // namespace ns_Scaleform_RangeDataArray_ConstIterator_operator_add

// @f4 0x142277de0  Scaleform/kernel/sf_array.h:683
uint64_t * Scaleform_ArrayBase_Iterator_operator_add(uint64_t *argument1,uint64_t *argument2,int argument3)
{
  *argument2 = *argument1;
  argument2[1] = (int64_t)argument3 + argument1[1];
  return argument2;
}

// @f4 0x142277e00  Scaleform/kernel/sf_range.h:250
namespace ns_Scaleform_RangeDataArray_Iterator_operator_add {
struct Cursor
{
    void* owner;
    int64_t position;
};

struct Result
{
    void* owner;
    int64_t position;
};

Result* Scaleform_RangeDataArray_Iterator_operator_add(Cursor* cursor, Result* result, int64_t delta)
{
    void* owner = cursor->owner;
    int64_t position = cursor->position;
    int64_t target = position + delta;

    result->owner = owner;
    result->position = position;

    if (target < 0)
    {
        result->position = 0;
        return result;
    }

    uint64_t limit = *(uint64_t*)((uint8_t*)owner + 8);
    if ((uint64_t)target >= limit)
    {
        result->position = limit - 1;
        return result;
    }

    result->position = target;
    return result;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_operator_add

// @f4 0x142277e40  Scaleform/render/text/Text_StyledText.cpp:855
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_add_assign {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct Object
{
    SPInt Index;
    UPInt Length;
    void* pData;

    SPInt NextIndex() const { return Index + (SPInt)Length; }
};

struct RangeArray
{
    Object* Data;
    UPInt Size;
};

struct RangeIterator
{
    const RangeArray* pArray;
    SPInt Index;

    bool IsFinished() const
    {
        return Index < 0 || (UPInt)Index >= pArray->Size;
    }
    const Object& operator*() const { return pArray->Data[Index]; }
    void operator++()
    {
        if (Index < (SPInt)pArray->Size)
            ++Index;
    }
};

struct TextBuffer
{
    wchar_t* pText;
    UPInt Size;

    UPInt GetSize() const { return Size; }
};

namespace Scaleform { namespace Render { namespace Text {

// src: PC_PDB_2019 Scaleform::Render::Text::Paragraph
class Paragraph
{
public:
    // src: PC_PDB_2019 Scaleform::Render::Text::Paragraph::CharactersIterator
    class CharactersIterator
    {
    public:
        void operator++()
        {
            if (pText && CurTextIndex < pText->GetSize())
            {
                ++CurTextIndex;
                if (!FormatIterator.IsFinished())
                {
                    const Object& range = *FormatIterator;
                    if (CurTextIndex >= (UPInt)range.NextIndex())
                        ++FormatIterator;
                }
            }
            else
            {
                CurTextIndex = pText->GetSize();
            }
        }
        void operator+=(UPInt n);

        unsigned char PlaceHolder[0x18];
        const void* pFormatInfo;
        RangeIterator FormatIterator;
        const TextBuffer* pText;
        UPInt CurTextIndex;
    };
};

// src: PC_PDB_2019 0x142277e40
void Paragraph::CharactersIterator::operator+=(UPInt n)
{
    for (UPInt i = 0; i < n; ++i)
        operator++();
}

} } }
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_operator_add_assign

// @f4 0x142277ec0
namespace ns_Scaleform_RangeData_scalar_deleting_dtor_Ptr {
struct Object;
struct TextFormat;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x10];
    TextFormat* m10; // +0x10
};

struct TextFormat
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
void operator_delete_BGSAIWorldLocation(Object*);
void Scaleform_Render_Text_TextFormat_dtor(void*, int);

Object* Scaleform_RangeData_scalar_deleting_dtor_Ptr(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        if (--apArg1->m10->m8 == 0)
        {
            Scaleform_Render_Text_TextFormat_dtor(value, apArg2);
            Scaleform_Memory_pGlobalHeap->vf12(value);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RangeData_scalar_deleting_dtor_Ptr

// @f4 0x142277f20
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_StyledText {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_StyledText(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_StyledText

// @f4 0x142277f60
namespace ns_Scaleform_Render_Text_Paragraph_scalar_deleting_dtor {
struct MemoryManager;
struct RefCountedBlock;

struct MemoryManagerVtbl;

struct LocalMemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(LocalMemoryManager* self, void* block);
};

struct ParagraphFormat
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Paragraph
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ParagraphFormat* block;
    uint64_t unk20;
    uint64_t unk28;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_TextFormat(void* sub);
void Scaleform_Render_Text_ParagraphFormat_dtor(RefCountedBlock*);

Paragraph* Scaleform_Render_Text_Paragraph_scalar_deleting_dtor(Paragraph* object, int flags)
{
    Scaleform_ArrayDataBase_dtor_TextFormat(&object->unk20);

    ParagraphFormat* block = object->block;
    if (block != 0 && --block->refCount == 0)
    {
        Scaleform_Render_Text_ParagraphFormat_dtor(reinterpret_cast<RefCountedBlock*>(block));
        (*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap)), block);
    }

    if (flags & 1)
        (*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap)), object);

    return object;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_scalar_deleting_dtor

// @f4 0x142277fd0
namespace ns_Scaleform_Render_Text_ParagraphFormat_scalar_deleting_dtor {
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
void Scaleform_Render_Text_ParagraphFormat_dtor(void*, int);

void* Scaleform_Render_Text_ParagraphFormat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_ParagraphFormat_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_scalar_deleting_dtor

// @f4 0x142278010
namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_scalar_deleting_dtor {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        ~Ptr() { T* p = pObject; if (p && --p->RefCount == 0) delete p; }
    };
    template <class T> class RangeData { public: char data[24]; };
    template <class T, int Stat> struct AllocatorLH { };
    struct ArrayDefaultPolicy { unsigned long long Capacity; };

    template <class T, class A, class P>
    class ArrayDataBase {
    public:
        T* Data;
        unsigned long long Size;
        P Policy;
        ~ArrayDataBase() throw();
    };

    namespace Render { namespace Text {
        class TextFormat { public: int RefCount; };
        class ParagraphFormat {
        public:
            char pad[8];
            int RefCount;
            ~ParagraphFormat() throw();
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class Paragraph {
        public:
            char pad[0x18];
            Ptr<ParagraphFormat> pFormat;
            ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> Formats;
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class StyledText {
        public:
            struct ParagraphPtrWrapper {
                Paragraph* pPara;
                                void* Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_scalar_deleting_dtor(unsigned int flags);
            };
        };
    }}
}

// src: PC_PDB_2019 0x142278010
void* Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_scalar_deleting_dtor(unsigned int flags)
{
    if (pPara)
        delete pPara;
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphPtrWrapper_scalar_deleting_dtor

// @f4 0x1422780a0
namespace ns_Scaleform_Render_Text_StyledText_scalar_deleting_dtor {
struct MemoryHeap;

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
void Scaleform_Render_Text_StyledText_dtor(void*, int);

void* Scaleform_Render_Text_StyledText_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_StyledText_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_scalar_deleting_dtor

// @f4 0x1422780e0
namespace ns_Scaleform_Render_Text_TextFormat_scalar_deleting_dtor {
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
void Scaleform_Render_Text_TextFormat_dtor(void*, int);

void* Scaleform_Render_Text_TextFormat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_Text_TextFormat_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_scalar_deleting_dtor

// @f4 0x1422781a0  Scaleform/render/text/Text_StyledText.cpp:28
namespace ns_Scaleform_Render_Text_Allocator_AllocateParagraph_Text_StyledText {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint32_t index;
    uint16_t unknown044;
};

class Heap
{
public:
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
    virtual Paragraph* unknown050(uint32_t size, uint32_t alignment);
};

class Allocator
{
public:
    uint8_t unknown000[0x28];
    uint32_t nextIndex;
    Heap* allocator;
};

}
}
}

using namespace Scaleform::Render::Text;

Paragraph* Scaleform_Render_Text_Allocator_AllocateParagraph_Text_StyledText(Allocator* object)
{
    Paragraph* paragraph = object->allocator->unknown050(0x48, 0);
    if (paragraph != NULL)
    {
        paragraph->unknown000 = 0;
        paragraph->unknown008 = 0;
        paragraph->unknown010 = 0;
        paragraph->unknown018 = 0;
        paragraph->unknown020 = 0;
        paragraph->unknown028 = 0;
        paragraph->unknown030 = 0;
        paragraph->unknown038 = 0;
        paragraph->unknown044 = 0;
        uint32_t index = object->nextIndex;
        object->nextIndex = index + 1;
        paragraph->index = index;
        return paragraph;
    }
    return NULL;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_AllocateParagraph_Text_StyledText

// @f4 0x142278220  Scaleform/kernel/sf_array.h:256
namespace ns_Scaleform_ArrayData_Append_RangeData {
// src: PC_PDB_2019 0x142278220
namespace Scaleform {

namespace Render { namespace Text {
class TextFormat
{
public:
    void* vtbl;
    int RefCount;
    void AddRef() { ++RefCount; }
};
} }

template <class C> class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

class Range
{
public:
    Range(__int64 index, unsigned __int64 length) : Index(index), Length(length) {}
    __int64 Index;
    unsigned __int64 Length;
};

template <class T> class RangeData : public Range
{
public:
    RangeData(const RangeData& r) : Range(r.Index, r.Length), Data(r.Data) {}
    T Data;
};

template <class T, int SID> struct AllocatorLH
{
    static void ConstructArray(void* p, unsigned __int64 count, const T* source)
    {
        T* pdata = (T*)p;
        for (unsigned __int64 i = 0; i < count; ++i, ++source, ++pdata)
            ::new (pdata) T(*source);
    }
};
struct ArrayDefaultPolicy {};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Append(const T other[], unsigned __int64 count)
    {
        if (count)
        {
            unsigned __int64 size = this->Size;
            this->ResizeNoConstruct(this, size + count);
            Allocator::ConstructArray(this->Data + size, count, other);
        }
    }
};

typedef RangeData<Ptr<Render::Text::TextFormat> > RangeT;
template void ArrayData<RangeT, AllocatorLH<RangeT, 2>, ArrayDefaultPolicy>::Append(const RangeT[], unsigned __int64);

}
}   // namespace ns_Scaleform_ArrayData_Append_RangeData

// @f4 0x142278400  Scaleform/render/text/Text_StyledText.cpp:892
namespace ns_Scaleform_Render_Text_StyledText_AppendNewParagraph {
// src: PC_PDB_2019 0x142278400
// Scaleform::Render::Text::StyledText::AppendNewParagraph(ParagraphFormat const*)

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class Paragraph;
class ParagraphFormat;
class TextFormat;
struct LocalParagraphFormat;

struct TextBuffer {
    uint16_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t GetSize() const { return Size; }
    uint16_t* GetCharPtrAt(uint64_t pos) const {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const {
        uint64_t l = Size;
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const {
        uint64_t len = Size;
        if (len > 0 && HasTermNull()) --len;
        return len;
    }
};

struct LocalParagraph {
    TextBuffer Text;
    LocalParagraphFormat* pFormat;
    void* FormatInfo[3];
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;
};

struct LocalParagraphFormat {
    void* pAllocator;
    uint32_t RefCount;
};

struct LocalAllocator {
    void* pad00[6];
    uint32_t NextId;
};

struct LocalStyledText {
    void* pad00[2];
    void* pTextAllocator;
    void* ParagraphData;
    uint64_t ParagraphCount;
    void* ParagraphCapacity;
    void* pDefaultParagraphFormat;
    void* pDefaultTextFormat;
    unsigned char RTFlags;
};

struct RecycleContext { void** vtable; };
struct RecycleVTable { void* pad00[0x60 / 8]; void (*recycle)(void*, void*); };

} } }

extern "C" {
    Scaleform::Render::Text::LocalAllocator* Scaleform_Render_Text_StyledText_GetAllocator(void* styledText);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(void* self, void* other, uint64_t newCount);
    void Scaleform_ArrayDataBase_dtor_TextFormat(void* obj);
    void Scaleform_Render_Text_ParagraphFormat_dtor(void* format);
    void Scaleform_Render_Text_Paragraph_SetFormat(void* paragraph, void* allocator, const void* format);
    extern Scaleform::Render::Text::RecycleContext* Scaleform_Memory_pGlobalHeap;
}

struct ParagraphPtrWrapper { Scaleform::Render::Text::LocalParagraph* ptr; };

// src: PC_PDB_2019 0x142278400
Scaleform::Render::Text::LocalParagraph* STyledText_AppendNewParagraph(
    Scaleform::Render::Text::LocalStyledText* self,
    const Scaleform::Render::Text::LocalParagraphFormat* pdefParaFmt)
{
    using namespace Scaleform::Render::Text;
    uint64_t sz = self->ParagraphCount;
    uint64_t nextPos = 0;
    if (sz > 0)
    {
        LocalParagraph* ppara = ((ParagraphPtrWrapper*)self->ParagraphData)[sz - 1].ptr;
        uint64_t start = ppara->StartIndex;
        uint64_t len = ppara->Text.GetLength();
        nextPos = start + len;
    }

    LocalAllocator* allocator = Scaleform_Render_Text_StyledText_GetAllocator(self);
    void* heap = *(void**)((uint8_t*)allocator + 0x30);
    void** heapVtable = *(void***)heap;
    LocalParagraph* newParagraph = (LocalParagraph*)
        ((void* (*)(void*, uint32_t, uint32_t))heapVtable[0x50 / 8])(heap, 0x48, 0);
    LocalParagraph* allocated = newParagraph;
    if (allocated)
    {
        newParagraph = allocated;
        *(uint64_t*)newParagraph = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 8) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x10) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x18) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x20) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x28) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x30) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x38) = 0;
        *(uint16_t*)((uint8_t*)newParagraph + 0x44) = 0;
        uint32_t id = *(uint32_t*)((uint8_t*)allocator + 0x28);
        *(uint32_t*)((uint8_t*)allocator + 0x28) = id + 1;
        *(uint32_t*)((uint8_t*)newParagraph + 0x40) = id;
    }
    else
    {
        newParagraph = 0;
    }

    uint64_t newCount = self->ParagraphCount + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(&self->ParagraphData, &self->ParagraphData, newCount);
    ParagraphPtrWrapper* slot = &((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1];
    if (slot)
    {
        slot->ptr = newParagraph;
    }
    else if (newParagraph)
    {
        Scaleform_ArrayDataBase_dtor_TextFormat((uint8_t*)newParagraph + 0x20);
        LocalParagraphFormat* fmt = newParagraph->pFormat;
        if (fmt)
        {
            if (--fmt->RefCount == 0)
            {
                Scaleform_Render_Text_ParagraphFormat_dtor(fmt);
                ((RecycleVTable*)Scaleform_Memory_pGlobalHeap->vtable)->recycle(Scaleform_Memory_pGlobalHeap, fmt);
            }
        }
        ((RecycleVTable*)Scaleform_Memory_pGlobalHeap->vtable)->recycle(Scaleform_Memory_pGlobalHeap, newParagraph);
    }

    LocalParagraph* result = ((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1].ptr;
    const LocalParagraphFormat* format = pdefParaFmt;
    if (!format) format = (const LocalParagraphFormat*)self->pDefaultParagraphFormat;
    Scaleform_Render_Text_Paragraph_SetFormat(result, self->pTextAllocator, format);
    result->StartIndex = nextPos;
    return result;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_AppendNewParagraph

// @f4 0x142278580  Scaleform/render/text/Text_StyledText.cpp:481
namespace ns_Scaleform_Render_Text_Paragraph_AppendPlainText_char {
// src: PC_PDB_2019 0x142278580
// Scaleform::Render::Text::Paragraph::AppendPlainText(Allocator*, char const*, UPInt)
// Recovered from upstream: Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {

template<class T> class Ptr { void* p; };
template<class T> class RangeData {};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned long long);
};

namespace UTF8Util {
    long long GetLength(char const*, long long);
    unsigned long long DecodeString(wchar_t*, char const*, long long);
}

namespace Render { namespace Text {

class Allocator;
class TextFormat;

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned long long Size;
        unsigned long long Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned long long, unsigned long long);

        unsigned long long GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(unsigned long long pos) const
        {
            if (!pText || pos >= Size) return 0;
            return &pText[pos];
        }
    };
    TextBuffer Text;
    unsigned long long pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned long long StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;

    bool HasTermNull() const
    {
        unsigned long long l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
    }
    unsigned long long GetSize() const { return Text.GetSize(); }
    unsigned long long GetLength() const
    {
        unsigned long long len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    wchar_t* CreatePosition(Allocator* pallocator, unsigned long long pos, unsigned long long length)
    {
        if (length == 0) return 0;
        wchar_t* p = Text.CreatePosition(pallocator, pos, length);
        FormatInfo.ExpandRange((long long)pos, length);
        ++ModCounter;
        return p;
    }

public:
    void AppendPlainText(Allocator*, char const*, unsigned long long);
};

void Paragraph::AppendPlainText(Allocator* pallocator, char const* putf8str, unsigned long long utf8StrSize)
{
    if (utf8StrSize > 0)
    {
        unsigned long long length;
        if (utf8StrSize == (unsigned long long)-1)
            length = (unsigned long long)UTF8Util::GetLength(putf8str, -1);
        else
            length = (unsigned long long)UTF8Util::GetLength(putf8str, (long long)utf8StrSize);

        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            UTF8Util::DecodeString(p, putf8str, (long long)utf8StrSize);
            ++ModCounter;
        }
    }
}

} } } // Render::Text::Scaleform
}   // namespace ns_Scaleform_Render_Text_Paragraph_AppendPlainText_char

// @f4 0x142278650  Scaleform/render/text/Text_StyledText.cpp:463
namespace ns_Scaleform_Render_Text_Paragraph_AppendPlainText_wchar_t {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278650
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
};
}
namespace Scaleform {
struct AllocInfo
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
template<int Stat>
class NewOverrideBase
{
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
class ConstructorPOD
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
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
        static UPInt StrLen(const wchar_t* ptext);
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
UPInt Paragraph::TextBuffer::StrLen(const wchar_t* ptext)
{
    UPInt i = 0;
    while (ptext[i] != 0)
        ++i;
    return i;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}
void Paragraph::AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length)
{
    if (length > 0)
    {
        if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
            length = TextBuffer::StrLen(pstr);
        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            memcpy(p, pstr, length * sizeof(wchar_t));
            ++ModCounter;
        }
    }
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_AppendPlainText_wchar_t

// @f4 0x142278730  Scaleform/render/text/Text_StyledText.cpp:1005
namespace ns_Scaleform_Render_Text_StyledText_AppendString_char {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    enum NewLinePolicy {
        NewLinePolicy_None
    };

    uint8_t unknown000[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;
    const TextFormat* pDefaultTextFormat;
    uint8_t unknown040[0x8];

    uint64_t AppendString(const char* putf8String, uint64_t stringSize, NewLinePolicy newLinePolicy, const TextFormat* pTextFormat, const ParagraphFormat* pParagraphFormat);
};

}
}
}

using Scaleform::Render::Text::StyledText;

uint64_t Scaleform_Render_Text_StyledText_AppendString_char(StyledText* object, const char* putf8String, uint64_t stringSize, StyledText::NewLinePolicy newLinePolicy)
{
    const Scaleform::Render::Text::ParagraphFormat* paragraphFormat = object->pDefaultParagraphFormat;
    const Scaleform::Render::Text::TextFormat* textFormat = object->pDefaultTextFormat;
    return object->AppendString(putf8String, stringSize, newLinePolicy, textFormat, paragraphFormat);
}
}   // namespace ns_Scaleform_Render_Text_StyledText_AppendString_char

// @f4 0x142278750  Scaleform/render/text/Text_StyledText.cpp:1015
namespace ns_Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278750
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" size_t strlen(const char* str);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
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
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
}
namespace Scaleform {
namespace UTF8Util {
    UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
    inline UInt32 DecodeNextChar(const char** putf8Buffer)
    {
        UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
        if (ch == 0)
            (*putf8Buffer)--;
        return ch;
    }
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        inline const wchar_t* GetCharPtrAt(UPInt pos) const { if (!pText || pos >= Size) return 0; return &pText[pos]; }
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    inline bool HasTermNull() const { UPInt l = Text.GetSize(); return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0'); }
public:
    UPInt GetStartIndex() const { return StartIndex; }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline UPInt GetLength() const { UPInt len = GetSize(); if (len > 0 && HasTermNull()) --len; return len; }
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1) { if (length == 0) return 0; wchar_t* p = Text.CreatePosition(pallocator, pos, length); FormatInfo.ExpandRange(pos, length); ++ModCounter; return p; }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const char* putf8String, UPInt stringSize,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    inline Paragraph* GetLastParagraph() { ParagraphsIterator paraIter = Paragraphs.Last(); if (!paraIter.IsFinished()) return paraIter->GetPtr(); return 0; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {

UPInt StyledText::AppendString(const char* putf8String, UPInt stringSize,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    const char* pbegin = putf8String;
    if (stringSize == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        stringSize = SFstrlen(putf8String);
    const char* pend = pbegin + stringSize;
    UInt32 uniChar = 0;
    UPInt totalAppenededLen = 0;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, stringSize, putf8String);
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
        }
        UPInt paraLength = 0;
        const char* pstr = pbegin;
        UInt32 prevUniChar = uniChar;
        for (uniChar = ~0u; pstr < pend && uniChar != 0; )
        {
            UInt32 newUniChar = UTF8Util::DecodeNextChar(&pstr);
            if (newLinePolicy == NLP_CompressCRLF && prevUniChar == '\r' && paraLength == 0)
            {
                prevUniChar = ~0u;
                if (newUniChar == '\n')
                {
                    ++pbegin;
                    continue;
                }
            }
            uniChar = newUniChar;
            if (uniChar == '\n' || uniChar == '\r')
                break;
            ++paraLength;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        if (paraLength > 0)
        {
            wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
            pstr = pbegin;
            for (uniChar = ~0u; pstr < pend && uniChar != 0; )
            {
                uniChar = UTF8Util::DecodeNextChar(&pstr);
                if (uniChar == '\r' || uniChar == '\n')
                    uniChar = NewLineChar();
                *pwstr++ = (wchar_t)uniChar;
                if (uniChar == NewLineChar())
                    break;
            }
            ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
            pbegin = pstr;
            curOffset += paraLength + posInPara;
            totalAppenededLen += paraLength;
        }
    } while(pbegin < pend && uniChar != 0);
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace ns_Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat

// @f4 0x142278a80  Scaleform/render/text/Text_StyledText.cpp:1113
namespace ns_Scaleform_Render_Text_StyledText_AppendString_wchar_t {
namespace Scaleform { namespace Render { namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NewLine_None,
        NewLine_Default
    };

    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
                                  TextFormat const* pTextFormat, ParagraphFormat const* pParagraphFormat);
    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);

    void* unk00;
    void* unk08;
    void* pTextAllocator;
    void* unk18;
    void* unk20;
    void* unk28;
    ParagraphFormat* pDefaultParagraphFormat;
    TextFormat* pDefaultTextFormat;
    unsigned char RTFlags;
};

} } }

// src: PC_PDB_2019 0x142278a80
unsigned __int64 Scaleform::Render::Text::StyledText::AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy)
{
    ParagraphFormat const* pParagraphFormat = pDefaultParagraphFormat;
    TextFormat const* pTextFormat = pDefaultTextFormat;
    return AppendString(pstr, length, newLinePolicy, pTextFormat, pParagraphFormat);
}
}   // namespace ns_Scaleform_Render_Text_StyledText_AppendString_wchar_t

// @f4 0x142278aa0  Scaleform/render/text/Text_StyledText.cpp:1122
namespace ns_Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy_TextFormat {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278aa0
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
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
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
UPInt    __cdecl SFwcslen(const wchar_t* str);
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const wchar_t* pstr, UPInt length,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph*       GetLastParagraph();
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
// @f4-second-body 0x14227a350
wchar_t* Paragraph::TextBuffer::CreatePosition
(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (Allocated < Size + length)
    {
        pText = pallocator->ReallocText(pText, Allocated, Size + length);
        Allocated = Size + length;
    }
    if (Size - pos > 0)
    {
        memmove(pText + pos + length, pText + pos, (Size - pos)*sizeof(wchar_t));
    }
    Size += length;
    return pText + pos;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}
UPInt StyledText::AppendString(const wchar_t* pstr, UPInt length,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    UInt32 uniChar = 0;
    if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        length = SFwcslen(pstr);
    const wchar_t* pend = pstr + length;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, length, pstr);
    UPInt totalAppenededLen = 0;
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
            if (posInPara == 0 && pdefParaFmt)
            {
                ppara->SetFormat(pTextAllocator, *pdefParaFmt);
            }
        }
        UPInt paraLength = 0;
        if (newLinePolicy == NLP_CompressCRLF && uniChar == '\r' && pstr[0] == '\n')
        {
            ++pstr;
            --length;
            if (length == 0)
                break;
        }
        for(; paraLength < length; ++paraLength)
        {
            uniChar = pstr[paraLength];
            if (uniChar == '\n' || uniChar == '\r' || uniChar == '\0')
                break;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
        memcpy(pwstr, pstr, paraLength * sizeof(wchar_t));
        pstr += paraLength;
        length -= paraLength;
        if ((uniChar == '\n' || uniChar == '\r') && uniChar != NewLineChar())
        {
            UPInt l = ppara->GetLength();
            if (l > 0)
            {
                wchar_t* p = ppara->GetText();
                p[l - 1] = NewLineChar();
            }
            uniChar = NewLineChar();
        }
        ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
        curOffset += paraLength + posInPara;
        totalAppenededLen += paraLength;
    } while(pstr < pend && uniChar != '\0');
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace ns_Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy_TextFormat

// @f4 0x142278e60  Scaleform/render/text/Text_StyledText.cpp:502
namespace ns_Scaleform_Render_Text_Paragraph_AppendTermNull {
// src: PC_PDB_2019 0x142278e60
// Scaleform::Render::Text::Paragraph::AppendTermNull(Allocator*, const TextFormat*)
// Recovered from upstream Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class TextFormat;

class TextFormat
{
public:
    void* unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
};

struct FormatAllocator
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
    virtual void deallocate(TextFormat* format);
};

extern FormatAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_TextFormat_dtor(TextFormat* format);

struct RangeData
{
    uint64_t start;
    uint64_t count;
    TextFormat* format;
};

struct RangeDataArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Count() const { return unk08; }
};

class Paragraph
{
    wchar_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t pFormat;
    RangeDataArray FormatInfo;
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;

    uint64_t GetSize() const { return Size; }
    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const
    {
        uint64_t l = GetSize();
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const
    {
        uint64_t len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
public:
    void AppendTermNull(Allocator* allocator, const TextFormat* format);
};

wchar_t* Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition(Paragraph* paragraph, Allocator* allocator, uint64_t position, uint64_t count);
void Scaleform_RangeDataArray_ExpandRange_Ptr(RangeDataArray* ranges, int64_t start, uint64_t count);
void Scaleform_RangeDataArray_SetRange_Text_StyledText(RangeDataArray* ranges, const RangeData* range);
TextFormat* Scaleform_Render_Text_Allocator_AllocateTextFormat(Allocator* allocator, const TextFormat* format);

void Paragraph::AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt)
{
    if (!HasTermNull())
    {
        uint64_t pos = GetLength();
        wchar_t* p = Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition(this, pallocator, pos, 1);
        Scaleform_RangeDataArray_ExpandRange_Ptr(&FormatInfo, (int64_t)pos, 1);
        ++ModCounter;
        if (p)
        {
            *p = 0;
            if (FormatInfo.Count() == 0 && pdefTextFmt)
            {
                TextFormat* newFormat = Scaleform_Render_Text_Allocator_AllocateTextFormat(pallocator, pdefTextFmt);
                RangeData range;
                range.start = pos;
                range.count = 1;
                TextFormat* kept = newFormat;
                if (kept) ++kept->refCount;
                range.format = kept;
                Scaleform_RangeDataArray_SetRange_Text_StyledText(&FormatInfo, &range);
                TextFormat* released = range.format;
                if (released)
                {
                    if (--released->refCount == 0)
                    {
                        Scaleform_Render_Text_TextFormat_dtor(released);
                        Scaleform_Memory_pGlobalHeap->deallocate(released);
                    }
                }
                if (kept)
                {
                    if (--kept->refCount == 0)
                    {
                        Scaleform_Render_Text_TextFormat_dtor(kept);
                        Scaleform_Memory_pGlobalHeap->deallocate(kept);
                    }
                }
            }
        }
    }
}

} } }
}   // namespace ns_Scaleform_Render_Text_Paragraph_AppendTermNull

// @f4 0x142278fc0  Scaleform/render/text/Text_StyledText.cpp:188
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_AppendTrailingNull {
namespace Scaleform { namespace Render { namespace Text {

class Allocator;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, unsigned __int64 pos, unsigned __int64 length);
        void AppendTrailingNull(Allocator* pallocator);

        wchar_t* pText;                 // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Allocated;     // 0x10
    };
};

// src: PC_PDB_2019 0x142278fc0
void Paragraph::TextBuffer::AppendTrailingNull(Allocator* pallocator)
{
    if (Size != 0 && Size < Allocated)
    {
        pText[Size] = 0;
        ++Size;
    }
    else
    {
        wchar_t* p = CreatePosition(pallocator, Size, 1);
        if (p)
            *p = 0;
    }
}

}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_AppendTrailingNull

// @f4 0x142279070  Scaleform/render/text/Text_StyledText.cpp:246
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Text_Paragraph_Clear(int64_t self)
{
  *(uint64_t *)(self + 8) = 0;
  Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat((uint64_t)(self + 0x20), (uint64_t)(self + 0x20), (uint64_t)(0));
  *(short *)(self + 0x44) = *(short *)(self + 0x44) + 1;
  return;
}

// @f4 0x1422790a0  Scaleform/render/text/Text_StyledText.cpp:2364
namespace ns_Scaleform_Render_Text_StyledText_Clear {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual __int64 s15(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc2 {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual __int64 alloc(int, int);
};
struct vc3 {
    volatile __int64 m0; // +0x0
    volatile int m8; // +0x8
    volatile __int64 m10; // +0x10
    volatile __int64 m18; // +0x18
};

extern unsigned char Scaleform_Render_Text_Allocator_vftable[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
void Scaleform_RefCountNTSImpl_Release(__int64);
void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(__int64, __int64);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(__int64, __int64, int);

void Scaleform_Render_Text_StyledText_Clear(__int64 self)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1039;
    __int64 v1048;
    __int64 v1064;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(self));
    v1012 = (unsigned int)((unsigned int)(v1010));
    if (v1009 != (__int64)0) {
        v1013 = (__int64)((__int64)Scaleform_Render_Text_Allocator_vftable);
        do {
            if ((__int64)*(__int64*)((char*)(v1011) + 16) == v1010) {
                v1014 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1015 = (__int64)(v1011);
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1021 = (__int64)((MemoryHeap*)(v1014))->s15((__int64)(v1015));
                v1039 = ((vc2*)v1021)->alloc(144, 0);
                v1048 = (__int64)(v1039);
                if (v1039 != (__int64)0) {
                    vc3* fmt = (vc3*)v1039;
                    fmt->m8 = 1;
                    fmt->m0 = v1013;
                    fmt->m10 = v1010;
                    (&fmt->m18)[0] = v1010;
                    *(int*)((char*)(v1039) + 32) = (int)((int)100);
                    *(int*)((char*)(v1039) + 36) = (int)((int)100);
                    *(int*)((char*)(v1039) + 40) = (int)((int)1);
                    *(__int64*)((char*)(v1039) + 48) = (__int64)(v1021);
                    Scaleform_Render_Text_TextFormat_ctor_MemoryHeap((__int64)(v1039 + (__int64)56), (__int64)(v1021));
                    *(unsigned char*)((char*)(v1048) + 136) = (unsigned char)((unsigned char)(v1010));
                } else {
                    v1048 = (__int64)(v1010);
                }
                v1064 = (__int64)(*(__int64*)((char*)(v1011) + 16));
                if (v1064 != (__int64)0) {
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1064));
                }
                *(__int64*)((char*)(v1011) + 16) = (__int64)(v1048);
            }
            v1078 = (__int64)(*(__int64*)((char*)(v1011) + 24));
            v1079 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
            v1080 = (__int64)(*(__int64*)((char*)(v1078) + (v1012)*8));
            v1081 = (__int64)(*(__int64*)((char*)(v1079)));
            v1082 = (__int64)(*(__int64*)((char*)(v1080)));
            ((vc1*)(v1079))->s12((__int64)(v1082));
            v1012 = (__int64)(v1012 + (__int64)1);
            *(__int64*)((char*)(v1080)) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 16) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 8) = (__int64)(v1010);
        } while ((unsigned __int64)(v1012) < (unsigned __int64)(v1009));
    }
    v1099 = (__int64)(v1011 + (__int64)24);
    v1100 = (unsigned int)((unsigned int)0);
    v1101 = (__int64)(v1099);
    Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper((__int64)(v1099), (__int64)(v1101), (int)((int)(v1100)));
    *(unsigned char*)((char*)(v1011) + 64) &= (unsigned char)254;
    return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_Clear

// @f4 0x142279830  Scaleform/render/text/Text_StyledText.cpp:1337
namespace ns_Scaleform_Render_Text_StyledText_ClearTextFormat {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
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
                    first = middle + 1;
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
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                void ClearTextFormat(UPInt startPos, UPInt endPos);
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return this->GetParagraphByIndex(index, pindexInParagraph);
                }

                void ClearTextFormat(UPInt startPos, UPInt endPos);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279830
            void StyledText::ClearTextFormat(UPInt startPos, UPInt endPos)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                UPInt runLen = endPos - startPos;
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    Paragraph* ppara = *paraIter;
                    UPInt paraLength = ppara->GetLength();
                    UPInt endIndexInPara = indexInPara + runLen;
                    if (endIndexInPara > paraLength)
                        endIndexInPara = paraLength;
                    if (endIndexInPara == paraLength)
                    {
                        if (ppara->HasTermNull())
                        {
                            ++endIndexInPara;
                            if (runLen != ~(UPInt)0)
                                ++runLen;
                        }
                    }
                    ppara->ClearTextFormat(indexInPara, endIndexInPara);
                    runLen -= endIndexInPara - indexInPara;
                    indexInPara = 0;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ClearTextFormat

// @f4 0x142279f20  Scaleform/render/text/Text_StyledText.cpp:1774
namespace ns_Scaleform_Render_Text_StyledText_CopyStyledText {
// Minimal stand-ins for the allocator and styled-text objects used here.
class MemoryHeap;
class StyledText;

class MemoryHeap {
public:
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    virtual void* slot6();
    virtual void* slot7();
    virtual void* slot8();
    virtual void* slot9();
    virtual void* Alloc(uint32_t size, uint32_t align);
};

class Allocator {
    char reserved[0x30];
public:
    MemoryHeap* heap;
};

class StyledText {
    char reserved[72];
public:
    StyledText* CopyStyledText(uint64_t startPos, uint64_t endPos) const;
};

extern "C" {
Allocator* Scaleform_Render_Text_StyledText_GetAllocator(const StyledText* self);
void* Scaleform_Render_Text_StyledText_ctor(void* memory, Allocator* allocator);
void Scaleform_Render_Text_StyledText_CopyStyledText_2(const StyledText* self, StyledText* copy, uint64_t startPos, uint64_t endPos);
}

StyledText*StyledText::CopyStyledText(uint64_t startPos, uint64_t endPos) const
{
    Allocator* allocator = Scaleform_Render_Text_StyledText_GetAllocator(this);
    void* memory = allocator->heap->Alloc(0x48, 0);
    StyledText* copy = memory ? static_cast<StyledText*>(Scaleform_Render_Text_StyledText_ctor(memory, allocator)) : 0;
    Scaleform_Render_Text_StyledText_CopyStyledText_2(this, copy, startPos, endPos);
    return copy;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_CopyStyledText

// @f4 0x142279fa0  Scaleform/render/text/Text_StyledText.cpp:1782
namespace ns_Scaleform_Render_Text_StyledText_CopyStyledText_2 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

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
                    first = middle + 1;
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
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }
        Iterator Last() { return Iterator(this, (SPInt)GetSize() - 1); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;

            class Paragraph
            {
            public:
                void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt len);
                ParagraphFormat* GetFormat() const { return pFormat; }
                bool HasNewLine() const
                {
                    UPInt l = Text.GetSize();
                    if (l > 0)
                    {
                        wchar_t c = *Text.GetCharPtrAt(l - 1);
                        return c == '\n' || c == '\r';
                    }
                    return false;
                }

                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                ParagraphFormat* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                enum
                {
                    RTFlags_HasUrl = 1
                };

                void Clear();
                void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

            protected:
                virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
                virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
                virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);

                Allocator* GetAllocator() const;
                Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);

            private:
                void EnsureTermNull();

            public:

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279fa0
            void StyledText::CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pdest->Clear();
                pdest->OnTextInserting(startPos, len, "");

                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                if (!paraIter.IsFinished())
                {
                    if (indexInPara != 0)
                    {
                        const Paragraph* psrcPara = *paraIter;
                        Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                        UPInt lenToCopy = Alg::Min(psrcPara->GetLength() - indexInPara, len);
                        pdestPara->Copy(pdest->GetAllocator(), *psrcPara, indexInPara, 0, lenToCopy);
                        len -= lenToCopy;
                        ++paraIter;
                    }
                    for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                    {
                        UPInt paraLen = (*paraIter)->GetLength();
                        if (paraLen > len)
                        {
                            const Paragraph* psrcPara = *paraIter;
                            Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                            pdestPara->Copy(pdest->GetAllocator(), *psrcPara, 0, 0, len);
                            break;
                        }
                        pdest->AppendCopyOfParagraph(**paraIter);
                        len -= paraLen;
                    }
                }

                ParagraphsIterator lastParaIt = pdest->Paragraphs.Last();
                if (!lastParaIt.IsFinished())
                {
                    Paragraph* plastPara = *lastParaIt;
                    if (plastPara && plastPara->HasNewLine())
                        pdest->AppendNewParagraph(plastPara->GetFormat());
                }
                pdest->EnsureTermNull();
                if (RTFlags & RTFlags_HasUrl)
                    pdest->RTFlags |= RTFlags_HasUrl;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_CopyStyledText_2

// @f4 0x14227a2d0  Scaleform/render/text/Text_StyledText.cpp:413
namespace ns_Scaleform_Render_Text_Paragraph_CreatePosition {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T> class Ptr;
template <class T> class RangeData;
template <class T, int Stat, class Policy> class ArrayLH;

template <class T, class Array>
class RangeDataArray
{
public:
    void ExpandRange(int64_t position, uint64_t length);
    char data[0x18];
};

namespace Render { namespace Text {

class Allocator;
class TextFormat;

typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > RangeDataArray_TextFormat;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);
        char data[0x18];
    };

    wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);

    TextBuffer Text;                        // 0x00
    void* pFormat;                          // 0x18
    RangeDataArray_TextFormat FormatInfo;   // 0x20
    uint64_t StartIndex;                    // 0x38
    uint32_t UniqueId;                      // 0x40
    uint16_t ModCounter;                    // 0x44
};

// src: PC_PDB_2019 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length)
{
    if (!length)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}

}}}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CreatePosition

// @f4 0x14227a350  Scaleform/render/text/Text_StyledText.cpp:111
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition {
struct MemoryHeap {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 flags) = 0;   // src: CommonLibF4
    virtual void* Realloc(void* oldData, unsigned __int64 size) = 0;          // src: CommonLibF4
};

struct Allocator {
    unsigned char reserved[0x30];
    MemoryHeap* pHeap;  // src: PDB 1.10.155
};

struct TextBuffer {
    wchar_t* pText;              // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 Allocated;  // src: PDB 1.10.155
    wchar_t* CreatePosition(Allocator* allocator, unsigned __int64 pos, unsigned __int64 length);
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;
void memmove_2(unsigned __int64, unsigned __int64, unsigned __int64);

// Scaleform::Render::Text::Paragraph::TextBuffer::CreatePosition  // src: PC_PDB_2019 0x14227a350
wchar_t*TextBuffer::CreatePosition(Allocator* pallocator, unsigned __int64 pos, unsigned __int64 length)
{
    unsigned __int64 size = Size;
    unsigned __int64 newEnd = size + length;
    if (Allocated < newEnd)
    {
        wchar_t* oldText = pText;
        void* newText;
        if (oldText == nullptr)
            newText = pallocator->pHeap->Alloc(newEnd * 2, 0);
        else
            newText = ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Realloc(oldText, newEnd * 2);
        pText = (wchar_t*)newText;
        Allocated = Size + length;
    }
    unsigned __int64 remaining = Size - pos;
    if (remaining != 0)
        memmove_2((unsigned __int64)(pText + pos + length), (unsigned __int64)(pText + pos), remaining * 2);
    wchar_t* text = pText;
    Size += length;
    return text + pos;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition

// @f4 0x14227a3f0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_RangeData {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_ConstructorMov_Destruct_RangeData(int64_t p)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(p + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_RangeData

// @f4 0x14227a430  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_ParagraphPtrWrapper {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_TextFormat(uint64_t);

void Scaleform_ConstructorMov_Destruct_ParagraphPtrWrapper(int64_t *p)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *p;
  if (value2 != 0) {
    Scaleform_ArrayDataBase_dtor_TextFormat((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
  }
  return;
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_ParagraphPtrWrapper

// @f4 0x14227a490  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_TextFormat {
// src: PC_PDB_2019 0x14227a490
// Scaleform ConstructorMov<RangeData<Ptr<Render::Text::TextFormat>>>::DestructArray: destroys count format ranges
// (dropping their text formats), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Render
{
namespace Text
{
class TextFormat
{
public:
    ~TextFormat();
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    void* pHeap;
    int RefCount;
};
}
}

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

template <class T>
class RangeData
{
public:
    __int64 Index;
    unsigned __int64 Length;
    T Data;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<RangeData<Ptr<Render::Text::TextFormat> >>::DestructArray(RangeData<Ptr<Render::Text::TextFormat> >* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~RangeData();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_TextFormat

// @f4 0x14227a590  Scaleform/render/text/Text_StyledText.cpp:1261
__int64 Scaleform_Render_Text_StyledText_AppendNewParagraph(__int64, int, __int64);
__int64 Scaleform_Render_Text_Paragraph_AppendTermNull(__int64, __int64, __int64);

__int64 Scaleform_Render_Text_StyledText_EnsureTermNull(__int64 obj)
{
    __int64 value;
    __int64 ptr;
    __int64 value2;
    __int64 result;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    unsigned short value6;
    value = *(__int64*)(obj + 0x20);
    ptr = obj + 24;
    value2 = value - 1;
    if (ptr != 0) {
        if (value2 >= 0) {
            if (value2 < *(int*)(ptr + 8)) {
                result = *(__int64*)((char*)*(__int64*)ptr + value2 * 8);
                if (result != 0) goto done;
            }
        }
    }
    result = Scaleform_Render_Text_StyledText_AppendNewParagraph(obj, 0, ptr);
    if (result == 0) goto done3;
    done:
    value3 = *(__int64*)(result + 8);
    if (value3 != 0) {
        value4 = *(__int64*)result;
        value5 = value3 + -1;
        if (value4 != 0) {
            if ((unsigned __int64)value5 < (unsigned __int64)value3) {
                ptr2 = value4 + (value5 << 1);
                goto done2;
            }
        }
        ptr2 = 0;
        done2:
        value6 = *(unsigned short*)ptr2;
        if (value6 == 10) goto done3;
        if (value6 == 13) goto done3;
    }
    return Scaleform_Render_Text_Paragraph_AppendTermNull(result, *(__int64*)(obj + 0x10), *(__int64*)(obj + 0x38));
    done3:
    return result;
}

// @f4 0x14227a620  Scaleform/kernel/sf_range.h:737
namespace ns_Scaleform_RangeDataArray_ExpandRange_Ptr {
struct SFTextFormat;
struct SFArrayDefaultPolicy {};

template <class T>
struct SFPtr
{
};

template <class T>
struct SFRangeData
{
    __int64 Index;
    unsigned __int64 Length;
    SFPtr<T> value;
};

template <class T, unsigned N, class P>
struct SFArrayLH
{
    T* Data;
    unsigned __int64 Size;
    unsigned char pad[8];
};

template <class T, class A>
struct SFRangeDataArray
{
    SFArrayLH<SFRangeData<T>, 2, A> Ranges;

    unsigned __int64 FindNearestRangeIndex(__int64 startPos) const;
    void ExpandRange(__int64 startPos, unsigned __int64 length);
};

typedef SFRangeDataArray<SFPtr<SFTextFormat>, SFArrayDefaultPolicy> TextRangeArray;

static bool IndexInRange(__int64 index, __int64 size)
{
    return index >= 0 && static_cast<unsigned __int64>(index) < static_cast<unsigned __int64>(size);
}

extern "C" unsigned __int64 Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(void* self, __int64 startPos);

// src: PC_PDB_2019 0x14227a620
void TextRangeArray::ExpandRange(__int64 startPos, unsigned __int64 length)
{
    __int64 Size = static_cast<__int64>(Ranges.Size);
    if (Size == 0)
        return;

    __int64 index = static_cast<__int64>(Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(this, startPos));
    if (index < 0)
        index = 0;
    else if (static_cast<unsigned __int64>(index) >= static_cast<unsigned __int64>(Size))
        index = Size - 1;

    if (index < Size)
    {
        SFRangeData<SFPtr<SFTextFormat> >* range = &Ranges.Data[index];
        if (range)
        {
            __int64 rangeIndex = range->Index;
            if ((startPos >= rangeIndex && startPos <= rangeIndex - 1 + static_cast<__int64>(range->Length))
                || (rangeIndex + static_cast<__int64>(range->Length) == startPos))
                range->Length = range->Length + length;
        }
    }

    __int64 size = static_cast<__int64>(Ranges.Size);
    if (index < size)
        ++index;

    while (IndexInRange(index, size))
    {
        Ranges.Data[index].Index += static_cast<__int64>(length);
        size = static_cast<__int64>(Ranges.Size);
        if (index < size)
            ++index;
    }
}
}   // namespace ns_Scaleform_RangeDataArray_ExpandRange_Ptr

// @f4 0x14227a700  Scaleform/kernel/sf_range.h:501
namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr {
// src: PC_PDB_2019 0x14227a700 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayData
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, LastIndex, Contains, CompareTo)
    struct Range
    {
        __int64 LastIndex() const { return Index + Length - 1; }
        bool Contains(__int64 index) const { return index >= Index && index <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 index) const
        {
            if (Contains(index))
                return 0;
            if (index < Index)
                return int(Index - index);
            else
                return int(LastIndex() - index);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T>
    struct RangeData : public Range
    {
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;
        }
    }

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }

    private:
        unsigned __int64 FindNearestRangeIndex(__int64 index) const;

    public:
        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> Ranges;
    };

    unsigned __int64 RangeDataArray<Ptr<Render::Text::TextFormat>,
                                    ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        FindNearestRangeIndex(__int64 index) const
    {
        // binary search for the range holding index, else the last range that starts before it
        const unsigned __int64 total = Count();
        if (total == 0)
        {
            return 0;
        }

        unsigned __int64 low = 0;
        unsigned __int64 high = total - 1;
        unsigned __int64 best = 0;

        while (low < high && high != (unsigned __int64)-1)
        {
            unsigned __int64 mid = (low + high) / 2;
            int order = Ranges[mid].CompareTo(index);
            if (order == 0)
            {
                return mid;
            }
            if (order < 0)
            {
                best = low;
                low = mid + 1;
            }
            else
                high = mid - 1;
        }

        if (low == high && Ranges[low].CompareTo(index) == 0)
            return low;
        while (best < high && Ranges[best + 1].CompareTo(index) < 0)
            ++best;
        return best;
    }
}
}   // namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr

// @f4 0x14227a850  Scaleform/render/text/Text_StyledText.cpp:55
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_Free {
struct MemoryHeap;
struct TextBuffer;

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

struct TextBuffer
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int Free();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

int TextBuffer::Free()
{
    Scaleform_Memory_pGlobalHeap->vf12(m0);
    m0 = 0;
    m10 = 0;
    m8 = 0;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_Free

// @f4 0x14227a890  Scaleform/render/text/Text_StyledText.h:272
namespace ns_Scaleform_Render_Text_Paragraph_FreeText {
struct MemoryHeap;
struct Paragraph;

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

struct Paragraph
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int FreeText();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

int Paragraph::FreeText()
{
    Scaleform_Memory_pGlobalHeap->vf12(m0);
    m0 = 0;
    m10 = 0;
    m8 = 0;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FreeText

// @f4 0x14227a9b0  Scaleform/render/text/Text_StyledText.h:237
void Scaleform_Render_Text_Paragraph_CharactersIterator_ctor(void*, void*);

void* Scaleform_Render_Text_Paragraph_GetCharactersIterator(void* apArg1, void* apArg2)
{
    Scaleform_Render_Text_Paragraph_CharactersIterator_ctor(apArg2, apArg1);
    return apArg2;
}

// @f4 0x14227aa20  Scaleform/render/text/Text_StyledText.cpp:1482
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_String_ctor_StringBuffer(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_ctor_SF_String_2(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern uint64_t Scaleform_Render_Text_StyledText_GetHtml_StringBuffer(uint64_t, uint64_t);

uint64_t Scaleform_Render_Text_StyledText_GetHtml(uint64_t argument1,uint64_t argument2)
{
  uint64_t stringBuffer;
  uint8_t buffer38 [48];

  Scaleform_StringBuffer_ctor_SF_String_2((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
  stringBuffer = Scaleform_Render_Text_StyledText_GetHtml_StringBuffer((uint64_t)(argument1), (uint64_t)(buffer38));
  Scaleform_String_ctor_StringBuffer((uint64_t)(argument2), (uint64_t)(stringBuffer));
  Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  return argument2;
}

// @f4 0x14227aa80  Scaleform/render/text/Text_StyledText.cpp:1488
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor_SF_String_2(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_String_operator_assign_StringBuffer(uint64_t, uint64_t);
extern uint64_t Scaleform_Render_Text_StyledText_GetHtml_StringBuffer(uint64_t, uint64_t);

uint64_t Scaleform_Render_Text_StyledText_GetHtml_String(uint64_t self,uint64_t retStr)
{
  uint64_t stringBuffer;
  uint8_t buffer38 [48];

  Scaleform_StringBuffer_ctor_SF_String_2((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
  stringBuffer = Scaleform_Render_Text_StyledText_GetHtml_StringBuffer((uint64_t)(self), (uint64_t)(buffer38));
  Scaleform_String_operator_assign_StringBuffer((uint64_t)(retStr), (uint64_t)(stringBuffer));
  Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  return retStr;
}

// @f4 0x14227c720  Scaleform/render/text/Text_StyledText.cpp:403
namespace ns_Scaleform_Render_Text_Paragraph_GetIterator {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Paragraph
{
public:
    class StyledTextRun
    {
    public:
        StyledTextRun() : m_a(0), m_b(0), m_c(0), m_d(0)
        {
        }

        unsigned __int64 m_a;                               // +0x00
        unsigned __int64 m_b;                               // +0x08
        unsigned __int64 m_c;                               // +0x10
        unsigned __int64 m_d;                               // +0x18
    };

    class RangeDataArrayConstIterator
    {
    public:
        explicit RangeDataArrayConstIterator(void const* pArray) : m_pArray(pArray), m_uiIndex(0)
        {
        }

        void const* m_pArray;                               // +0x00
        unsigned __int64 m_uiIndex;                         // +0x08
    };

    class FormatRunIterator
    {
    public:
        explicit FormatRunIterator(Paragraph const& rParagraph)
            : PlaceHolder()
            , pFormatInfo(rParagraph.FormatInfo)
            , FormatIterator(rParagraph.FormatInfo)
            , pText(rParagraph.m_pad_0000)
            , CurTextIndex(0)
        {
        }

        StyledTextRun PlaceHolder;                          // +0x00
        void const* pFormatInfo;                            // +0x20
        RangeDataArrayConstIterator FormatIterator;         // +0x28
        void const* pText;                                  // +0x38
        unsigned __int64 CurTextIndex;                      // +0x40
    };

    FormatRunIterator GetIterator() const;

    unsigned char m_pad_0000[0x20];                         // +0x00 Text + pFormat
    unsigned char FormatInfo[0x18];                         // +0x20
};
}
}
}

// src: PC_PDB_2019 0x14227c720
Scaleform::Render::Text::Paragraph::FormatRunIterator Scaleform::Render::Text::Paragraph::GetIterator() const
{
    return FormatRunIterator(*this);
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_GetIterator

// @f4 0x14227c750  Scaleform/render/text/Text_StyledText.cpp:408
namespace ns_Scaleform_Render_Text_Paragraph_GetIteratorAt {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Scaleform_Render_Text_Paragraph_FormatRunIterator_ctor(void*, void*, Object*, void*);

void* Scaleform_Render_Text_Paragraph_GetIteratorAt(Object* apArg1, void* apArg2, void* index)
{
    Scaleform_Render_Text_Paragraph_FormatRunIterator_ctor(apArg2, &apArg1->m20, apArg1, index);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_GetIteratorAt

// @f4 0x14227c780  Scaleform/kernel/sf_range.h:537
// src: PC_PDB_2019 0x14227c780 (declaration types; members are read and written at byte offsets)

uint64_t Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(uint8_t*, int64_t);

uint8_t* Scaleform_RangeDataArray_GetIteratorByNearestIndex_Ptr_Render_Text_Text_StyledText(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t ptr;
    ptr = Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(self, a2);
    *(uint64_t*)(a1) = (uint64_t)self;
    *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
    if (((int64_t)ptr >= (int64_t)0)) {
        if ((ptr >= *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a1 + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
            return a1;
        } else {
            *(uint64_t*)(a1 + 0x8) = ptr;
            return a1;
        }
    } else {
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        return a1;
    }
}

// @f4 0x14227c7e0  Scaleform/kernel/sf_range.h:543
// src: PC_PDB_2019 0x14227c7e0 (declaration types; members are read and written at byte offsets)

uint64_t Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(uint8_t*, int64_t);

uint8_t* Scaleform_RangeDataArray_GetIteratorByNearestIndex_Ptr_Render_Text_Text_StyledText_2(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t ptr;
    ptr = Scaleform_RangeDataArray_FindNearestRangeIndex_Ptr(self, a2);
    *(uint64_t*)(a1) = (uint64_t)self;
    *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
    if (((int64_t)ptr >= (int64_t)0)) {
        if ((ptr >= *(uint64_t*)(self + 0x8))) {
            *(uint64_t*)(a1 + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
            return a1;
        } else {
            *(uint64_t*)(a1 + 0x8) = ptr;
            return a1;
        }
    } else {
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        return a1;
    }
}

// @f4 0x14227c840  Scaleform/render/text/Text_StyledText.cpp:984
namespace ns_Scaleform_Render_Text_StyledText_GetLastParagraph {
struct ParagraphPtrWrapper
{
    uint64_t value;
};

struct Scaleform_Render_Text_StyledText_GetLastParagraph_Array
{
    ParagraphPtrWrapper* entries;
    int64_t count;
};

struct StyledText
{
    uint8_t unknown000[0x18];
    Scaleform_Render_Text_StyledText_GetLastParagraph_Array array;
    uint64_t GetLastParagraph();
};

uint64_t StyledText::GetLastParagraph()
{
    int64_t index = this->array.count - 1;
    Scaleform_Render_Text_StyledText_GetLastParagraph_Array* array = &this->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetLastParagraph

// @f4 0x14227c870  Scaleform/render/text/Text_StyledText.cpp:994
namespace ns_Scaleform_Render_Text_StyledText_GetLastParagraph_2 {
struct ParagraphPtrWrapper
{
    uint64_t value;
};

struct Scaleform_Render_Text_StyledText_GetLastParagraph_Array
{
    ParagraphPtrWrapper* entries;
    int64_t count;
};

struct StyledText
{
    uint8_t unknown000[0x18];
    Scaleform_Render_Text_StyledText_GetLastParagraph_Array array;
    uint64_t GetLastParagraph();
};

uint64_t StyledText::GetLastParagraph()
{
    int64_t index = this->array.count - 1;
    Scaleform_Render_Text_StyledText_GetLastParagraph_Array* array = &this->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetLastParagraph_2

// @f4 0x14227c8a0  Scaleform/render/text/Text_StyledText.cpp:549
namespace ns_Scaleform_Render_Text_Paragraph_GetLength {
// src: PC_PDB_2019 0x14227c8a0 Scaleform::Render::Text::Paragraph::GetLength (Text_StyledText.obj)
// Q14: hand-shaped from library claim L0724 (flipped compound return); the true arm re-reads Size,
// which gives the game's separate decrement instead of reusing len - 1.
struct Paragraph
{
    wchar_t* pText;
    uint64_t Size;

    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size)
            return 0;
        return &pText[pos];
    }
    uint64_t GetLength() const;
};

uint64_t Paragraph::GetLength() const
{
    uint64_t len = Size;
    if (len && *GetCharPtrAt(len - 1) == 0)
        return Size - 1;
    return len;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_GetLength

// @f4 0x14227c8d0  Scaleform/render/text/Text_StyledText.cpp:1687
namespace ns_Scaleform_Render_Text_StyledText_GetLength {
namespace Scaleform { namespace Render { namespace Text {
class Paragraph {
public:
    struct TextBuffer {
        const wchar_t* GetCharPtrAt(size_t pos) const { return (pText && pos < Size) ? pText + pos : 0; }
        size_t GetSize() const { return Size; }
        wchar_t* pText;   // 00
        size_t Size;      // 08
    };
    size_t GetLength() const {
        size_t len = Text.GetSize();
        if (HasTermNull())
            --len;
        return len;
    }
    bool HasTermNull() const {
        size_t sz = Text.GetSize();
        return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
    }
    TextBuffer Text;
};
template <class T>
struct ArrayLHView {
    struct ConstIterator {
        ConstIterator(const ArrayLHView* p, intptr_t i) : pArray(p), CurIndex(i) {}
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->Size; }
        void operator++() {
            if (pArray) {
                if (CurIndex < (intptr_t)pArray->Size)
                    ++CurIndex;
            }
        }
        const T& operator*() const { return pArray->Data[CurIndex]; }
        const ArrayLHView* pArray;
        intptr_t CurIndex;
    };
    ConstIterator Begin() const { return ConstIterator(this, 0); }
    T* Data;
    size_t Size;
    size_t Capacity;
};
class StyledText {
public:
    size_t GetLength() const;
    uint64_t unk00, unk08, unk10;
    ArrayLHView<Paragraph*> Paragraphs;   // 18
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14227c8d0
size_t StyledText::GetLength() const {
    size_t length = 0;
    ArrayLHView<Paragraph*>::ConstIterator it = Paragraphs.Begin();
    for (; !it.IsFinished(); ++it) {
        const Paragraph* ppara = *it;
        length += ppara->GetLength();
    }
    return length;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetLength

// @f4 0x14227c940  Scaleform/render/text/Text_StyledText.cpp:204
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_GetLength {
namespace Scaleform {
namespace Render {
namespace Text {

struct Paragraph
{
    struct TextBuffer
    {
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;

        unsigned __int64 GetLength() const;
    };
};

// src: PC_PDB_2019 0x14227c940
unsigned __int64 Paragraph::TextBuffer::GetLength() const
{
    int n = (int)Size;
    if (n > 0 && pText[n - 1] == 0)
        return Size - 1;
    return Size;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_GetLength

// @f4 0x14227c970  Scaleform/render/text/Text_StyledText.cpp:1244
namespace ns_Scaleform_Render_Text_StyledText_GetNearestParagraphByIndex {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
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
                    first = middle + 1;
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
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return this->GetParagraphByIndex(index, pindexInParagraph);
                }

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;
                ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227c970
            StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
            {
                UPInt size = Paragraphs.GetSize();
                if (size > 0)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i == size)
                        --i;
                    ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                    if (pindexInParagraph)
                        *pindexInParagraph = index - (*it)->GetStartIndex();
                    return it;
                }
                return ParagraphsIterator();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetNearestParagraphByIndex

// @f4 0x14227ca50  Scaleform/render/text/Text_StyledText.cpp:1231
namespace ns_Scaleform_Render_Text_StyledText_GetParagraphByIndex {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::GetParagraphByIndex
// src: PC_PDB_2019 0x14227ca50
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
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
namespace Text {

class Paragraph
{
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.Size; }

private:
    struct TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    } Text;
    char pad1[32];
    UPInt StartIndex;
};

template<class T> class ArrayLH
{
public:
    class Iterator
    {
        ArrayLH* pArray;
        SPInt    CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator operator+(int n) const { return Iterator(pArray, CurIndex + n); }
        T& operator*() const { return (*pArray)[CurIndex]; }
        T* operator->() const { return &(*pArray)[CurIndex]; }
    };

    T*      pData;
    UPInt   Size;
    UPInt   Capacity;

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
    Iterator Begin() { return Iterator(this); }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    ParagraphPtrWrapper() : pPara(0) {}
    Paragraph* GetPtr() { return pPara; }
    const Paragraph* GetPtr() const { return pPara; }
    operator const Paragraph*() const { return pPara; }
};

class StyledText
{
public:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);

private:
    char                    pad0[16];
    void*                   pTextAllocator;
    ParagraphArrayType      Paragraphs;
};

StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetParagraphByIndex

// @f4 0x14227cb40  Scaleform/render/text/Text_StyledText.h:564
void Scaleform_Render_Text_StyledText_GetParagraphByIndex(void*, void*);

void* Scaleform_Render_Text_StyledText_GetParagraphByIndex_2(void* apArg1, void* apArg2)
{
    Scaleform_Render_Text_StyledText_GetParagraphByIndex(apArg1, apArg2);
    return apArg2;
}

// @f4 0x14227cbf0  Scaleform/render/text/Text_StyledText.cpp:863
namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_GetRemainingTextPtr {
// src: reasoned (peek: the slice holds data and length; report the remainder and point past the used run.
//              lengths are the pack's declared unsigned __int64, which is why the guard is jae, not jge)

struct TextBuffer
{
    wchar_t* m_data;     // +0x00
    uint64_t m_len;      // +0x08
};

struct CharactersIterator
{
    uint8_t  pad00[0x30];
    TextBuffer*   pText;    // +0x30
    uint64_t CurTextIndex;    // +0x38
    wchar_t const* GetRemainingTextPtr(uint64_t* out) const;
};

wchar_t const* CharactersIterator::GetRemainingTextPtr(uint64_t* plen) const
{
    if (pText == 0 || CurTextIndex >= pText->m_len)
    {
        *plen = 0;
        return 0;
    }

    if (plen)
        *plen = pText->m_len - CurTextIndex;

    return pText->m_data + CurTextIndex;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_CharactersIterator_GetRemainingTextPtr

// @f4 0x14227cc30  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_TextFormat {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_TextFormat();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_TextFormat()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TextFormat

// @f4 0x14227cc40  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_StyledText {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_StyledText();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_StyledText()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_StyledText

// @f4 0x14227cc50  Scaleform/render/text/Text_StyledText.h:254
namespace ns_Scaleform_Render_Text_Paragraph_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_Text_Paragraph_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_Text_Paragraph_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_GetSize

// @f4 0x14227cc60  Scaleform/render/text/Text_StyledText.h:104
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_Text_Paragraph_TextBuffer_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_Text_Paragraph_TextBuffer_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_GetSize

// @f4 0x14227cc70  Scaleform/render/text/Text_StyledText.h:250
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_Render_Text_Paragraph_GetStartIndex(const Record* record)
{
    return record->value;
}

// @f4 0x14227cc80  Scaleform/render/text/Text_StyledText.h:258
__int64 Scaleform_Render_Text_Paragraph_GetText(const __int64* value)
{
    return *value;
}

// @f4 0x14227cc90  Scaleform/render/text/Text_StyledText.h:257
namespace ns_Scaleform_Render_Text_Paragraph_GetText_Text_StyledText_2 {
// Scaleform::Render::Text::Paragraph layout from the development-build symbols.
namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph {
public:
    // TextBuffer holds the paragraph's wide-character text; its first member is
    // the pointer returned by GetText().
    struct TextBuffer {
        wchar_t const* pData;
    };

    TextBuffer Text;

    wchar_t const* GetText() const;
};

// src: PC_PDB_2019 0x14227cc90
wchar_t const* Paragraph::GetText() const {
    return Text.pData;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_Paragraph_GetText_Text_StyledText_2

// @f4 0x14227cca0  Scaleform/render/text/Text_StyledText.cpp:1700
void Scaleform_String_ctor_SF_String_2(void*, void*);
void Scaleform_Render_Text_StyledText_GetText_String(void*, void*);

void* Scaleform_Render_Text_StyledText_GetText(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_SF_String_2(apArg2, apArg2);
    Scaleform_Render_Text_StyledText_GetText_String(apArg1, apArg2);
    return apArg2;
}

// @f4 0x14227cce0  Scaleform/render/text/Text_StyledText.cpp:1707
namespace ns_Scaleform_Render_Text_StyledText_GetText_String {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class String
    {
    public:
        void operator=(const char* pstr);
        void AppendString(const wchar_t* pstr, SPInt len = -1);

        void* pData;
    };

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator(const ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            const T& operator*() const { return (*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            const ArrayLH* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }
        ConstIterator Begin() const { return ConstIterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;
            class TextFormat;

            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;

                String& GetText(String* retStr) const;

                Ptr<Allocator> pTextAllocator;
                ParagraphArray Paragraphs;
                Ptr<ParagraphFormat> pDefaultParagraphFormat;
                Ptr<TextFormat> pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227cce0
            String& StyledText::GetText(String* retStr) const
            {
                *retStr = "";
                ParagraphArray::ConstIterator paraIter = Paragraphs.Begin();
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    const wchar_t* ptext = para.GetText();
                    retStr->AppendString(ptext, para.GetLength());
                }
                return *retStr;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetText_String

// @f4 0x14227cd80  Scaleform/render/text/Text_StyledText.cpp:1722
namespace ns_Scaleform_Render_Text_StyledText_GetText_WStringBuffer {
extern "C" void* memcpy(void* dst, const void* src, size_t n);

namespace Scaleform {

class WStringBuffer
{
public:
    bool Resize(unsigned __int64 newSize);
    wchar_t* pText;
    unsigned __int64 Length;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template<class T, int N> struct AllocatorLH {};

template<class T, class A, class P>
struct ArrayData
{
    T* Data;
    unsigned __int64 Size;
    P Policy;
};

template<class D>
class ArrayBase
{
public:
    unsigned __int64 GetSize() const { return Data.Size; }

    class Iterator
    {
    public:
        Iterator(const ArrayBase* a) : pArray(a), Index(0) {}
        bool IsFinished() const { return !pArray || Index < 0 || Index >= (__int64)(int)pArray->GetSize(); }
        void operator++() { if (Index < (__int64)pArray->GetSize()) ++Index; }
        const typename D::Type& operator*() const { return pArray->Data.Data[Index]; }
        const ArrayBase* pArray;
        __int64 Index;
    };

    D Data;
};

namespace Render { namespace Text {

class Paragraph
{
public:
    wchar_t* pText;
    unsigned __int64 Size;

    wchar_t* At(unsigned __int64 i) const
    {
        if (!pText || i >= Size)
            return 0;
        return pText + i;
    }
};

class StyledText
{
public:
    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };
    template<class T, class A, class P>
    struct Data2 : ArrayData<T, A, P> { typedef T Type; };
    typedef ArrayBase<Data2<ParagraphPtrWrapper, AllocatorLH<ParagraphPtrWrapper, 2>, ArrayDefaultPolicy> > ParagraphsArray;

    unsigned __int64 GetLength() const;
    void GetText(WStringBuffer* pBuffer) const;

    char pad[0x18];
    ParagraphsArray Paragraphs;
};

// src: PC_PDB_2019 0x14227cd80
void StyledText::GetText(WStringBuffer* pBuffer) const
{
    unsigned __int64 length = GetLength();
    pBuffer->Resize(length + 1);
    ParagraphsArray::Iterator it(&Paragraphs);
    unsigned __int64 position = 0;
    for (; !it.IsFinished(); ++it)
    {
        const Paragraph* paragraph = (*it).pPara;
        wchar_t* text = paragraph->pText;
        unsigned __int64 size = paragraph->Size;
        if (size)
        {
            if (*paragraph->At(size - 1) == 0)
                size = paragraph->Size - 1;
        }
        memcpy(pBuffer->pText + position, text, size * sizeof(wchar_t));
        position += size;
    }
    pBuffer->pText[position] = 0;
}

}}}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetText_WStringBuffer

// @f4 0x14227ce50  Scaleform/render/text/Text_StyledText.cpp:1742
namespace ns_Scaleform_Render_Text_StyledText_GetText_uint64 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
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
                    first = middle + 1;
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
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227ce50
            void StyledText::GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pBuffer->Resize(len + 1);

                UPInt indexInParagraph = 0;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInParagraph);
                UPInt nextPos = 0;
                for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    UPInt lengthToCopy = para.GetLength() - indexInParagraph;
                    if (lengthToCopy > len)
                        lengthToCopy = len;
                    memcpy(pBuffer->GetBuffer() + nextPos, para.GetText() + indexInParagraph, lengthToCopy * sizeof(wchar_t));
                    nextPos += lengthToCopy;
                    len -= lengthToCopy;
                    indexInParagraph = 0;
                }
                pBuffer->GetBuffer()[nextPos] = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetText_uint64

// @f4 0x14227d320  Scaleform/render/text/Text_StyledText.cpp:1416
namespace ns_Scaleform_Render_Text_StyledText_GetTextAndParagraphFormat_2 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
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
                    first = middle + 1;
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
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;
            class ParagraphFormat;

            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextFormat* GetTextFormatPtr(UPInt pos) const;
                ParagraphFormat* GetFormat() const { return pFormat; }

                TextBuffer Text;
                ParagraphFormat* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return this->GetParagraphByIndex(index, pindexInParagraph);
                }

                bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt index);
                const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
                const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                ParagraphFormat* pDefaultParagraphFormat;
                TextFormat* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227d320
            bool StyledText::GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt pos)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(pos, &indexInPara);
                const TextFormat* ptextfmt = 0;
                const ParagraphFormat* pparafmt = 0;
                bool rv = false;
                if (!paraIter.IsFinished())
                {
                    Paragraph* ppara = paraIter->operator->();
                    ptextfmt = ppara->GetTextFormatPtr(indexInPara);
                    pparafmt = ppara->GetFormat();
                    rv = true;
                }
                if (!ptextfmt)
                    ptextfmt = GetDefaultTextFormat();
                if (!pparafmt)
                    pparafmt = GetDefaultParagraphFormat();
                if (ppdestTextFmt)
                    *ppdestTextFmt = ptextfmt;
                if (ppdestParaFmt)
                    *ppdestParaFmt = pparafmt;
                return rv;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_GetTextAndParagraphFormat_2

// @f4 0x14227d8f0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_TextFormat {
// src: PC_PDB_2019 0x14227d8f0

extern "C" void* memmove_2(void* pDest, const void* pSrc, unsigned long long auiCount);

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class TextFormat
            {
            public:
                void AddRef()
                {
                    ++RefCount;
                }

                unsigned int Padding[2];
                long RefCount;
            };
        }
    }

    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }

        Ptr& operator=(const Ptr& src);

        T* pObject;
    };

    class Range
    {
    public:
        Range() : Start(0), End(0) {}
        Range(unsigned long long auiStart, unsigned long long auiEnd) : Start(auiStart), End(auiEnd) {}

        unsigned long long Start;
        unsigned long long End;
    };

    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData()
        {
        }

        RangeData(const RangeData& src) : Range(src.Start, src.End), Data(src.Data)
        {
        }

        T Data;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned long long GetCapacity() const
        {
            return Capacity;
        }

        unsigned long long Capacity;
    };

    template <class T, int kStaticCount>
    struct AllocatorLH
    {
        typedef T ValueType;

        static void Construct(T* pAddress, const T& aValue)
        {
            new (pAddress) T(aValue);
        }

        static void ConstructArray(unsigned long long auiCount, T* pAddress)
        {
            for (; auiCount; --auiCount, ++pAddress)
                new (pAddress) T;
        }

        static void CopyArrayBackward(T* pDest, const T* pSource, unsigned long long auiCount)
        {
            memmove_2(pDest, pSource, auiCount * sizeof(T));
        }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;

        void ResizeNoConstruct(const void* pHeapAddr, unsigned long long auiNewSize);

        ValueType* Data;
        unsigned long long Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(unsigned long long auiNewSize)
        {
            unsigned long long oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, auiNewSize);
            if (auiNewSize > oldSize)
                Allocator::ConstructArray(auiNewSize - oldSize, this->Data + oldSize);
        }
    };

    template <class Data>
    class ArrayBase
    {
    public:
        typedef typename Data::ValueType ValueType;
        typedef typename Data::AllocatorType AllocatorType;

        void InsertAt(unsigned long long index, ValueType const& val);

    protected:
        Data Data;
    };
}

void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2>, Scaleform::ArrayDefaultPolicy> >::InsertAt(unsigned long long index, Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> > const& val)
{
    Data.Resize(Data.Size + 1);

    if (index < Data.Size - 1)
        AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);

    AllocatorType::Construct(Data.Data + index, val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_TextFormat

// @f4 0x14227d9e0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_StyledText {
void* memmove_2(void* dst, const void* src, size_t count);   // memmove (statically linked)

namespace Scaleform {
struct ArrayDefaultPolicy {
};
template <class T, int SID>
struct AllocatorLH {
    static void Construct(T* p) { ::new (p) T(); }
    static void Construct(T* p, const T& src) { ::new (p) T(src); }
    static void ConstructArray(T* p, size_t count) {
        for (size_t i = 0; i < count; ++i, ++p)
            Construct(p);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;          // 00
    size_t Size;      // 08
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);
    ArrayDataT Data;
};

namespace Render { namespace Text {
class Paragraph;
class StyledText {
public:
    class ParagraphPtrWrapper {
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(const ParagraphPtrWrapper& o) : pPara(o.pPara) { const_cast<ParagraphPtrWrapper&>(o).pPara = 0; }
        Paragraph* pPara;
    };
};
}}
}

typedef Scaleform::Render::Text::StyledText::ParagraphPtrWrapper ParaPtr;
typedef Scaleform::AllocatorLH<ParaPtr, 2> ParaAllocator;

namespace Scaleform {
template <>
struct ArrayData<ParaPtr, ParaAllocator, ArrayDefaultPolicy> : ArrayDataBase<ParaPtr, ParaAllocator, ArrayDefaultPolicy> {
    typedef ParaPtr ValueType;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            ParaAllocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
}

typedef Scaleform::ArrayData<ParaPtr, ParaAllocator, Scaleform::ArrayDefaultPolicy> ParaArrayData;

// src: PC_PDB_2019 0x14227d9e0
template <>
void Scaleform::ArrayBase<ParaArrayData>::InsertAt(size_t index, const ParaPtr& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1)
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ParaPtr));
    ParaAllocator::Construct(Data.Data + index, val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_StyledText

// @f4 0x14227dd40  Scaleform/render/text/Text_StyledText.h:263
namespace ns_Scaleform_Render_Text_Paragraph_InsertString_Text_StyledText {
struct TextBuffer;

struct Paragraph
{
    uint8_t unk00[0x20];
    uint8_t unk20[0x24];
    uint16_t count;
    void InsertString(void* context, const wchar_t* text, const wchar_t* name, unsigned __int64 length);
};

wchar_t* Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition(void* table, void* context, const wchar_t* name, int64_t length);
void Scaleform_RangeDataArray_ExpandRange_Ptr(void* entries, const wchar_t* name, int64_t length);
extern "C" void Scaleform_Render_Text_Paragraph_SetTermNullFormat(TextBuffer*);

void Paragraph::InsertString(void* pallocator, const wchar_t* pstr, const wchar_t* pos, unsigned __int64 length)
{
    if (length == 0)
        return;

    if (length == -1)
    {
        int64_t index = 0;
        while (pstr[index] != 0)
            ++index;
        length = index;
    }

    if (length == 0)
        return;

    wchar_t* buffer = Scaleform_Render_Text_Paragraph_TextBuffer_CreatePosition(this, pallocator, pos, length);
    Scaleform_RangeDataArray_ExpandRange_Ptr(unk20, pos, length);
    ++count;

    if (buffer != 0)
    {
        memcpy(buffer, pstr, (size_t)(length * 2));
        Scaleform_Render_Text_Paragraph_SetTermNullFormat(reinterpret_cast<TextBuffer*>(this));
        ++count;
    }
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_InsertString_Text_StyledText

// @f4 0x14227de00  Scaleform/render/text/Text_StyledText.cpp:438
namespace ns_Scaleform_Render_Text_Paragraph_InsertString_TextFormat {
// src: PC_PDB_2019 0x14227de00

namespace Scaleform {

template<class T> class Ptr { public: T* pObject; };
template<class T> class RangeData {
public:
    unsigned __int64 StartIndex;
    unsigned __int64 Length;
    T Value;
};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned __int64);
    void SetRange(RangeData<T> const&);
};

namespace Render { namespace Text {

class Allocator;

class TextFormat {
public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned char pad10[32];
    void* pImageDesc;
    void* pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
    ~TextFormat();
};

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned __int64, unsigned __int64);
    };
    TextBuffer Text;
    void* pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
    void InsertString(Allocator*, wchar_t const*, unsigned __int64, unsigned __int64, TextFormat const*);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

void Paragraph::InsertString(Allocator* pallocator, wchar_t const* pstr,
                             unsigned __int64 pos, unsigned __int64 length,
                             TextFormat const* pnewFmt)
{
    if (length == 0)
        return;

    if (length == (unsigned __int64)-1)
    {
        unsigned __int64 len = 0;
        while (pstr[len])
            ++len;
        length = len;
    }

    if (length == 0)
        return;

    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange((long long)pos, length);
    ++ModCounter;
    if (p == 0)
        return;

    memcpy(p, pstr, length + length);
    if (pnewFmt)
    {
        ++((TextFormat*)pnewFmt)->RefCount;
        ++((TextFormat*)pnewFmt)->RefCount;
        RangeData<Ptr<TextFormat> > range;
        range.StartIndex = pos;
        range.Length = length;
        range.Value.pObject = (TextFormat*)pnewFmt;
        FormatInfo.SetRange(range);

        TextFormat* pRangeFmt = range.Value.pObject;
        if (pRangeFmt != 0)
        {
            if (--pRangeFmt->RefCount == 0)
            {
                pRangeFmt->~TextFormat();
                void* alloc = Scaleform_Memory_pGlobalHeap;
                void** vtable = *(void***)alloc;
                ((void (*)(void*, void*))vtable[0xc])(alloc, pRangeFmt);
            }
        }
        if (--((TextFormat*)pnewFmt)->RefCount == 0)
        {
            (pnewFmt)->~TextFormat();
            void* alloc = Scaleform_Memory_pGlobalHeap;
            void** vtable = *(void***)alloc;
            ((void (*)(void*, void*))vtable[0xc])(alloc, (TextFormat*)pnewFmt);
        }
    }
    SetTermNullFormat();
    ++ModCounter;
}

} // Text
} // Render
} // Scaleform
}   // namespace ns_Scaleform_Render_Text_Paragraph_InsertString_TextFormat

// @f4 0x14227df20  Scaleform/render/text/Text_StyledText.cpp:1844
namespace ns_Scaleform_Render_Text_StyledText_InsertString {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    namespace Render { namespace Text
    {
        class Allocator;
        class TextFormat;
        class ParagraphFormat;

        class StyledText : public RefCountNTSImplCore
        {
        public:
            enum NewLinePolicy
            {
                NLP_ReplaceCRLF,
                NLP_IgnoreCRLF,
                NLP_CompressCRLF
            };

            class ParagraphPtrWrapper;

            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy);
            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy,
                               const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);

            Ptr<Allocator>                      pTextAllocator;
            ArrayLHStandIn<ParagraphPtrWrapper> Paragraphs;
            Ptr<ParagraphFormat>                pDefaultParagraphFormat;
            Ptr<TextFormat>                     pDefaultTextFormat;
            uint8_t                             RTFlags;
        };

        // Inserts with the default text and paragraph formats.
        // src: PC_PDB_2019 0x14227df20
        UPInt StyledText::InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy)
        {
            return InsertString(pstr, pos, length, newLinePolicy, pDefaultTextFormat.GetPtr(), pDefaultParagraphFormat.GetPtr());
        }
    } }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_InsertString

// @f4 0x14227e610  Scaleform/render/text/Text_StyledText.cpp:2011
namespace ns_Scaleform_Render_Text_StyledText_InsertStyledText {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::InsertStyledText
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_Alg.h (inline helpers inlined by the game in this function)
// src: PC_PDB_2019 0x14227e610
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned char    UByte;

enum StatBasicValues
{
    StatGroup_Default = 0,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1
};

enum GStatRenderer
{
    StatRender_Default        = 64,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_RenderBuffer_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};

namespace Alg {

template <typename T>
const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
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

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T            ValueType;
    typedef Allocator    AllocatorType;
    typedef SizePolicy   SizePolicyType;

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType     ValueType;
    typedef typename ArrayData::AllocatorType AllocatorType;
    typedef ArrayBase<ArrayData>              SelfType;

    UPInt GetSize() const { return Data.Size; }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    class Iterator
    {
        SelfType* pArray;
        SPInt     CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const { return (*pArray)[CurIndex]; }
        ValueType* operator->() const { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        SPInt GetIndex() const { return CurIndex; }
    };

    void PushBack(const ValueType& value);
    void InsertAt(UPInt index, const ValueType& value);

    Iterator Begin() { return Iterator(this); }
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }

protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T>
struct RangeData
{
    char Pad[16];
};

template<class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render {
namespace Text {

class TextFormat
{
public:
    void Release() const;
};

class ParagraphFormat
{
public:
    void Release() const;
};

class Paragraph;

class Allocator
{
public:
    void Release() const;
    Paragraph* AllocateParagraph();
    Paragraph* AllocateParagraph(const Paragraph& para);
};

class Paragraph
{
    class TextBuffer
    {
public:
        ~TextBuffer();
    private:
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
    };

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

public:
    ~Paragraph();
    void SetStartIndex(UPInt i) { StartIndex = i; }

    bool HasTermNull() const;
    bool HasNewLine() const;

    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const { return Text.GetSize(); }

    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }

    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void Shrink(UPInt delta);

private:
    TextBuffer          Text;
    Ptr<ParagraphFormat> pFormat;
    TextFormatArrayType FormatInfo;
    UPInt               StartIndex;
    unsigned int        UniqueId;
    unsigned short      ModCounter;
};

class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(Paragraph* ptr) : pPara(ptr) {}
        ~ParagraphPtrWrapper() { delete pPara; }
        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }
        Paragraph* operator->() { return pPara; }
        const Paragraph* operator->() const { return pPara; }
        operator Paragraph*() { return pPara; }
        operator const Paragraph*() const { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;

private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };

public:
    UPInt GetLength() const;
    UPInt InsertStyledText(const StyledText& text, UPInt pos, UPInt length);

    void CheckIntegrity() const {}

protected:
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt) {}

    void SetMayHaveUrl() { RTFlags |= RTFlags_MayHaveUrl; }
    bool MayHaveUrl() const { return (RTFlags & RTFlags_MayHaveUrl) != 0; }

    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
    ParagraphsIterator GetParagraphIterator() const { return const_cast<StyledText*>(this)->Paragraphs.Begin(); }

    Allocator* GetAllocator() const;

    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
    Paragraph* InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara);

    Paragraph* GetLastParagraph();
    void EnsureTermNull();

protected:
    mutable Ptr<Allocator>       pTextAllocator;
    ParagraphArrayType           Paragraphs;
    Ptr<ParagraphFormat>         pDefaultParagraphFormat;
    Ptr<TextFormat>              pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte RTFlags;
};

inline bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}

inline bool Paragraph::HasNewLine() const
{
    UPInt l = Text.GetSize();
    if (l > 0)
    {
        wchar_t c = *Text.GetCharPtrAt(l - 1);
        return (c == '\r' || c == '\n');
    }
    return false;
}

inline UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}

inline void Paragraph::Shrink(UPInt delta)
{
    UPInt len = GetSize();
    delta = Alg::PMin(delta, len);
    Remove(len - delta, len);
}

inline StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    if (Paragraphs.GetSize() > 0)
    {
        UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
        if (i == Paragraphs.GetSize())
            --i;
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
        {
            *pindexInParagraph = index - (*it)->GetStartIndex();
        }
        return it;
    }
    return ParagraphsIterator();
}

inline Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}

inline void StyledText::EnsureTermNull()
{
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        ppara = AppendNewParagraph();
    if (ppara && !ppara->HasNewLine())
    {
        ppara->AppendTermNull(pTextAllocator, pDefaultTextFormat);
    }
}

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp:891 AppendNewParagraph,
// :912 AppendCopyOfParagraph, :932 InsertNewParagraph, :958 InsertCopyOfParagraph
// (defined in this TU before InsertStyledText, as in the real file; asserts stripped as in shipping)
Paragraph* StyledText::AppendNewParagraph(const ParagraphFormat* pdefParaFmt)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph());

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::AppendCopyOfParagraph(const Paragraph& srcPara)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph(srcPara));

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt)
{
    if (iter.IsFinished())
        return AppendNewParagraph(pdefParaFmt);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph());

    Paragraph* ppara = Paragraphs[index];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara)
{
    if (iter.IsFinished())
        return AppendCopyOfParagraph(srcPara);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph(srcPara));

    Paragraph* ppara = Paragraphs[index];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

UPInt StyledText::InsertStyledText(const StyledText& text, UPInt pos, UPInt length)
{
    UPInt textLen = text.GetLength();
    if (length == ~UPInt(0) || length > textLen)
        length = textLen;
    if (length == 0 || text.Paragraphs.GetSize() == 0)
        return 0;
    OnTextInserting(pos, length, "");

    UPInt indexInPara = 0;
    ParagraphsIterator destParaIter = GetNearestParagraphByIndex(pos, &indexInPara);

    if (destParaIter.IsFinished())
    {
        AppendNewParagraph();
        destParaIter = GetParagraphIterator();
        indexInPara = 0;
    }

    UPInt nextParaStartingPos = (!destParaIter.IsFinished()) ? (*destParaIter)->GetStartIndex() : 0;
    if (text.Paragraphs.GetSize() == 1)
    {
        Paragraph* pdestPara = *destParaIter;
        const Paragraph* psrcPara = text.Paragraphs[0];
        pdestPara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        if (indexInPara == 0)
            pdestPara->SetFormat(pTextAllocator, *psrcPara->GetFormat());

        nextParaStartingPos += pdestPara->GetSize();
        ++destParaIter;
    }
    else
    {
        UPInt remainedLen = length;
        ParagraphsIterator srcParaIter = text.GetParagraphIterator();
        Paragraph* ppara = *destParaIter;
        ParagraphsIterator newParaIter = destParaIter;
        ++newParaIter;
        Paragraph& newPara = *InsertNewParagraph(newParaIter, ppara->GetFormat());

        newPara.Copy(pTextAllocator, *ppara, indexInPara, 0, ppara->GetSize() - indexInPara);

        UPInt remLen = ppara->GetSize();
        remLen -= indexInPara;

        Paragraph* psrcPara = *srcParaIter;
        ppara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        remainedLen -= psrcPara->GetLength();
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, *psrcPara->GetFormat());
        }

        if (remLen > 0)
        {
            ppara->Shrink(remLen);
        }
        nextParaStartingPos += ppara->GetLength();

        ++destParaIter;
        ++srcParaIter;
        for (; !srcParaIter.IsFinished() && remainedLen > 0; ++srcParaIter, ++destParaIter)
        {
            const Paragraph* psrcPara = *srcParaIter;
            UPInt lenInPara = psrcPara->GetLength();

            if (lenInPara > remainedLen || (lenInPara == remainedLen && !psrcPara->HasNewLine()))
            {
                newPara.Copy(pTextAllocator, *psrcPara, 0, 0, lenInPara);
                newPara.SetFormat(pTextAllocator, *psrcPara->GetFormat());
                break;
            }
            InsertCopyOfParagraph(destParaIter, *psrcPara);
            remainedLen -= lenInPara;
            nextParaStartingPos += lenInPara;
        }
        newPara.SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += newPara.GetLength();
        ++destParaIter;
    }

    for (; !destParaIter.IsFinished(); ++destParaIter)
    {
        Paragraph* ppara = *destParaIter;
        if (ppara->GetStartIndex() == nextParaStartingPos)
            break;
        ppara->SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += ppara->GetSize();
    }
    EnsureTermNull();
    if (text.MayHaveUrl())
        SetMayHaveUrl();
    CheckIntegrity();
    return length;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_StyledText_InsertStyledText

// @f4 0x14227ec90  Scaleform/kernel/sf_range.h:261
namespace ns_Scaleform_RangeDataArray_Iterator_IsFinished_Ptr {
// src: PC_PDB_2019 0x14227ec90

namespace Scaleform
{
struct ArrayDefaultPolicy
{
};

template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace Render
{
namespace Text
{
class TextFormat
{
};
}
}

template <typename T>
class RangeData
{
};

template <typename T, class Policy>
class ArrayBase
{
public:
    T* pData;
    unsigned __int64 Size;
};

template <typename T, int N, class Policy>
class ArrayLH : public ArrayBase<T, Policy>
{
};

template <typename T, class Array>
class RangeDataArray : public Array
{
public:
    class Iterator
    {
    public:
        bool IsFinished() const { return Index < 0 || (unsigned __int64)Index >= pArray->Size; }

    private:
        RangeDataArray* pArray;
        __int64 Index;
    };
};

template class RangeDataArray<Ptr<Render::Text::TextFormat>,
                              ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >;
}
}   // namespace ns_Scaleform_RangeDataArray_Iterator_IsFinished_Ptr

// @f4 0x14227ecb0  Scaleform/kernel/sf_allocator.h:381
namespace ns_Scaleform_ConstructorMov_IsMovable_TextFormat {
// src: PC_PDB_2019 0x14227ecb0

namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class StyledText
			{
			public:
				class ParagraphPtrWrapper
				{
				};
			};
		}
	}

	template <class T>
	class ConstructorMov
	{
	public:
		static bool IsMovable();
	};
}

template <class T>
bool Scaleform::ConstructorMov<T>::IsMovable()
{
	return true;
}

template bool Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper>::IsMovable();
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_TextFormat

// @f4 0x14227ecc0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_Text()
{
    return true;
}

// @f4 0x14227ecd0  Scaleform/render/text/Text_StyledText.h:545
struct UnkObject {
    uint8_t unk00[0x40];
    uint8_t flags;
};

uint32_t Scaleform_Render_Text_StyledText_IsNewLine0D(const UnkObject* obj)
{
    return (obj->flags >> 1) & 1;
}

// @f4 0x14227ece0  Scaleform/kernel/sf_array.h:712
namespace ns_Scaleform_ArrayBase_Last_Text_StyledText {
struct Object;

struct Result
{
    Object* object;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[8];
    uint64_t count;
    Result Scaleform_ArrayBase_Last_Text_StyledText();
};

Result Object::Scaleform_ArrayBase_Last_Text_StyledText()
{
    Result result;
    uint64_t count = this->count;
    result.object = this;
    result.count = count - 1;
    return result;
}
}   // namespace ns_Scaleform_ArrayBase_Last_Text_StyledText

// @f4 0x14227ed00  Scaleform/kernel/sf_array.h:779
int64_t * Scaleform_ArrayBase_Last_Text_StyledText_2(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  *argument2 = argument1;
  argument2[1] = value1 + -1;
  return argument2;
}

// @f4 0x14227ed20  Scaleform/kernel/sf_range.h:105
namespace ns_Scaleform_Range_LastIndex {
// src: PC_PDB_2019 0x14227ed20

namespace Scaleform
{
    // A half-open range of indices: the first index and the number of entries.
    struct Range
    {
        __int64 LastIndex() const;

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PC_PDB_2019 0x14227ed20
    __int64 Range::LastIndex() const
    {
        return Index + Length - 1;
    }
}
}   // namespace ns_Scaleform_Range_LastIndex

// @f4 0x14227ed30  Scaleform/render/text/Text_StyledText.h:436
namespace ns_Scaleform_Render_Text_StyledText_ParagraphComparator_Less {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                uint8_t unknown000[0x8];
                uint64_t unknown008;
                uint8_t unknown010[0x28];
                uint64_t unknown038;
            };
        }
    }
}

int Scaleform_Render_Text_StyledText_ParagraphComparator_Less(const Scaleform::Render::Text::Paragraph* pp1, unsigned __int64 index)
{
    uint64_t start = pp1->unknown038;
    int cmp;
    if (index >= start && index < start + pp1->unknown008)
        cmp = 0;
    else
        cmp = (int)(start - index);
    return cmp < 0;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_ParagraphComparator_Less

// @f4 0x14227ed70  Scaleform/kernel/sf_range.h:74
// src: PC_PDB_2019 0x14227ed70
long long Scaleform_Range_MoveIndex(void* self, long long amount) {
    long long room = *(long long*)((char*)self + 8);
    if (amount > room) amount = room;
    *(long long*)self += amount;
    *(long long*)((char*)self + 8) = room - amount;
    return *(long long*)self;
}

// @f4 0x14227ed90  Scaleform/kernel/sf_range.h:82
namespace ns_Scaleform_Range_MoveRange {
// src: PC_PDB_2019 0x14227ed90

namespace Scaleform
{
    // A half-open range of indices: the first index and the number of entries.
    struct Range
    {
        __int64 MoveRange(__int64 delta);

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PC_PDB_2019 0x14227ed90
    __int64 Range::MoveRange(__int64 delta)
    {
        Index += delta;
        return Index;
    }
}
}   // namespace ns_Scaleform_Range_MoveRange

// @f4 0x14227eda0  Scaleform/render/text/Text_StyledText.h:546
namespace ns_Scaleform_Render_Text_StyledText_NewLineChar {
struct StyledText;

struct StyledText
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    int NewLineChar();
};


int StyledText::NewLineChar()
{
    return ((m40 & 2) != 0 ? 0xd : 0xa);
}
}   // namespace ns_Scaleform_Render_Text_StyledText_NewLineChar

// @f4 0x14227edc0  Scaleform/kernel/sf_range.h:103
namespace ns_Scaleform_Range_NextIndex {
namespace Scaleform {

class Range
{
public:
    __int64 NextIndex() const;

    __int64          Index;
    unsigned __int64 Length;
};

// src: PC_PDB_2019 0x14227edc0
// Range::NextIndex: the first index past the end of the range.
__int64 Range::NextIndex() const
{
    return Index + Length;
}

}
}   // namespace ns_Scaleform_Range_NextIndex

// @f4 0x14227edd0  Scaleform/render/text/Text_StyledText.h:635
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnDocumentChanged() {
}

// @f4 0x14227ede0  Scaleform/render/text/Text_StyledText.cpp:2285
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnParagraphRemoving() {
}

// @f4 0x14227edf0  Scaleform/render/text/Text_StyledText.h:631
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnTextInserted() {
}

// @f4 0x14227ee00  Scaleform/render/text/Text_StyledText.h:628
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnTextInserting_char() {
}

// @f4 0x14227ee10  Scaleform/render/text/Text_StyledText.cpp:2229
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnTextInserting_wchar_t() {
}

// @f4 0x14227ee20  Scaleform/render/text/Text_StyledText.cpp:2234
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Text_StyledText_OnTextRemoving() {
}

// @f4 0x14227ee30  Scaleform/kernel/sf_array.h:503
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ParagraphPtrWrapper(int64_t *self,uint64_t *val)
{
  uint64_t *value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (uint64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *val;
    *val = 0;
  }
  return;
}

// @f4 0x14227ee80  Scaleform/kernel/sf_array.h:242
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_StyledText(int64_t *self,uint64_t *val)
{
  uint64_t *value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (uint64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *val;
    *val = 0;
  }
  return;
}

// @f4 0x14227ef00  Scaleform/render/text/Text_Core.h:428
namespace ns_Scaleform_Render_Text_ParagraphFormat_Release {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(void);

void Scaleform_Render_Text_ParagraphFormat_Release(int64_t self)
{
  int *value1;

  value1 = (int *)(self + 8);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    Scaleform_Render_Text_ParagraphFormat_dtor();
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(self));
    return;
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_Release

// @f4 0x14227ef30  Scaleform/render/text/Text_Core.h:226
namespace ns_Scaleform_Render_Text_TextFormat_Release {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(void);

void Scaleform_Render_Text_TextFormat_Release(int64_t self)
{
  int *value1;

  value1 = (int *)(self + 8);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    Scaleform_Render_Text_TextFormat_dtor();
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(self));
    return;
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_Release

// @f4 0x14227efb0  Scaleform/render/text/Text_StyledText.cpp:557
namespace ns_Scaleform_Render_Text_Paragraph_Remove {
struct TextOperation
{
    uint64_t unk00;
};

struct Paragraph
{
    uint16_t* text;
    size_t length;
    uint64_t unk10;
    uint64_t unk18;
    TextOperation operation;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t revision;
    void Remove(size_t index, size_t count);
};

extern "C" void Scaleform_RangeDataArray_RemoveRange(TextOperation* operation, size_t index, size_t count);
extern "C" void Scaleform_Render_Text_Paragraph_SetTermNullFormat(Paragraph* buffer);
extern "C" void memmove_2(void* dest, const void* src, size_t count);

void Paragraph::Remove(size_t startPos, size_t endPos)
{
    size_t removeCount = endPos;
    if (endPos == (size_t)-1)
        removeCount |= endPos;
    else
    {
        removeCount = endPos - startPos;
        if (removeCount == 0)
            return;
    }

    size_t length = this->length;
    if (startPos < length)
    {
        size_t end = startPos + removeCount;
        if (end >= length)
            this->length = startPos;
        else
        {
            uint16_t* text = this->text;
            memmove_2(text + startPos, text + end, (length - removeCount - startPos) * 2);
            this->length -= removeCount;
        }
    }

    Scaleform_RangeDataArray_RemoveRange(&operation, startPos, removeCount);
    Scaleform_Render_Text_Paragraph_SetTermNullFormat(this);
    ++revision;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_Remove

// @f4 0x14227f450  Scaleform/render/text/Text_StyledText.cpp:131
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_Remove {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextBuffer
{
    uint16_t* data;
    uint64_t count;
    void Remove(uint64_t index, uint64_t removeCount);
};

void memmove_2(void* destination, const void* source, uint64_t count);

void TextBuffer::Remove(uint64_t pos, uint64_t length)
{
    if (pos < count)
    {
        uint64_t end = pos + length;
        if (end >= count)
        {
            count = pos;
            return;
        }
        uint16_t* data = this->data;
        uint64_t remaining = (count - pos - length) * 2;
        memmove_2(data + pos, data + end, remaining);
        count -= length;
    }
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_Remove

// @f4 0x14227f4c0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_TextFormat {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): removing one element; removing the last one clears the array.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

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
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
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

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

template <class T>
class RangeData
{
public:
    SPInt Index;
    UPInt Length;
    T Data;
};

namespace Render { namespace Text {
class TextFormat
{
public:
    ~TextFormat();
    static void operator delete(void* p) { Memory::Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    void* pUnk00;   // not modelled
    int RefCount;
};
} }

// src: PC_PDB_2019 0x14227f4c0
template void ArrayBase<ArrayData<RangeData<Ptr<Render::Text::TextFormat> >, AllocatorLH<RangeData<Ptr<Render::Text::TextFormat> >, 2>, ArrayDefaultPolicy> >::RemoveAt(UPInt index);

}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_TextFormat

// @f4 0x14227f570  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_StyledText {
struct PtrArray {
    void** data;
    uint64_t size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(PtrArray* array, PtrArray* self, uint64_t index);
void Scaleform_ConstructorMov_Destruct_ParagraphPtrWrapper(void** slot);
extern "C" void memmove_2(void*, const void*, size_t);

void Scaleform_ArrayBase_RemoveAt_StyledText(PtrArray* array, uint64_t index)
{
    if (array->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(array, array, 0);
        return;
    }

    Scaleform_ConstructorMov_Destruct_ParagraphPtrWrapper(&array->data[index]);

    void** dest = &array->data[index];
    memmove_2(dest, dest + 1, (array->size - index) * 8 - 8);
    --array->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_StyledText

// @f4 0x14227f5e0  Scaleform/render/text/Text_StyledText.cpp:2132
namespace ns_Scaleform_Render_Text_StyledText_RemoveParagraph {
struct StyledText;
struct MemoryHeap;
struct Paragraph;
struct Object4;
struct Object5;

struct StyledText
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*);
    void RemoveParagraph(Object4* apArg2, Paragraph* apArg3);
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

struct Paragraph
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayBase_RemoveAt_StyledText(void*, void*);

void StyledText::RemoveParagraph(Object4* paraIter, Paragraph* ppara)
{
    vf5(ppara, ppara);
    Scaleform_Memory_pGlobalHeap->vf12(ppara->m0);
    ppara->m0 = 0;
    ppara->m10 = 0;
    ppara->m8 = 0;
    if (paraIter->m0 != 0 && (__int64)paraIter->m8 >= 0)
    {
        if ((__int64)paraIter->m8 < (__int64)(__int64)paraIter->m0->m8)
        {
            Scaleform_ArrayBase_RemoveAt_StyledText(paraIter->m0, paraIter->m8);
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_StyledText_RemoveParagraph

// @f4 0x14227f980  Scaleform/render/text/Text_StyledText.cpp:522
namespace ns_Scaleform_Render_Text_Paragraph_RemoveTermNull {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C> class Ptr { public: C* pObject; };
    struct ArrayDefaultPolicy { UPInt Capacity; };
    template <class T, int SID, class SizePolicy> class ArrayLH { public: T* Data; UPInt Size; SizePolicy Policy; };
    template <class T> class RangeData { public: SPInt Index; UPInt Length; T Data; };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        void RemoveRange(SPInt startPos, UPInt length);
        Array Ranges;
    };

    namespace Render { namespace Text {

    class TextFormat;
    class ParagraphFormat;

    class Paragraph
    {
    public:
        class TextBuffer
        {
        public:
            wchar_t* pText;
            UPInt Size;
            UPInt Allocated;

            UPInt GetSize() const { return Size; }
            const wchar_t* GetCharPtrAt(UPInt pos) const
            {
                if (pText && pos < Size)
                    return &pText[pos];
                return 0;
            }
            void StripTrailingNull()
            {
                if (Size > 0 && pText[Size - 1] == 0)
                    --Size;
            }
        };

        bool HasTermNull() const
        {
            UPInt sz = Text.GetSize();
            return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
        }
        UPInt GetLength() const
        {
            UPInt sz = Text.GetSize();
            if (sz > 0 && HasTermNull())
                --sz;
            return sz;
        }

        void RemoveTermNull();

        TextBuffer Text;
        Ptr<ParagraphFormat> pFormat;
        RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
        UPInt StartIndex;
        unsigned long UniqueId;
        unsigned short ModCounter;
    };

    // src: PC_PDB_2019 0x14227f980
    void Paragraph::RemoveTermNull()
    {
        if (HasTermNull())
        {
            FormatInfo.RemoveRange(GetLength(), 1);
            Text.StripTrailingNull();
        }
    }

    }}
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_RemoveTermNull

// @f4 0x14227fa10  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TextFormat {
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
namespace Render {
namespace Text {
class TextFormat;
}
}
}

namespace Scaleform {
class Range
{
public:
    __int64 Index;
    UPInt Length;
};

template <class T>
class RangeData : public Range
{
public:
    T Data;
};

template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14227fa10
template <>
void ArrayDataBase<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>, 2> Allocator;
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
            Data = (Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>*)Allocator::Realloc(Data, sizeof(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>) * newCapacity);
        } else {
            Data = (Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TextFormat

// @f4 0x14227fab0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ParagraphPtrWrapper {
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
namespace Render {
namespace Text {
class Paragraph;
}
}
}

namespace Scaleform {
namespace Render {
namespace Text {
class StyledText
{
public:
    class ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14227fab0
template <>
void ArrayDataBase<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2> Allocator;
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
            Data = (Scaleform::Render::Text::StyledText::ParagraphPtrWrapper*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::StyledText::ParagraphPtrWrapper) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::StyledText::ParagraphPtrWrapper*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::StyledText::ParagraphPtrWrapper) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ParagraphPtrWrapper

// @f4 0x14227fb50  Scaleform/render/text/Text_StyledText.cpp:2375
namespace ns_Scaleform_Render_Text_Style_Reset {
struct RefCountedBlock;

struct Style;

struct Style
{
    uint8_t pad0[0x18];
    void* mTextFormat_FontList_pHeap;
    uint8_t pad20[0x30];
    unsigned char m50;
    void Reset();
};

struct StackObj20
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    uint64_t m18;
    int m20;
    uint8_t pad24[0x2c];
};

void* Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(void*, void*);
void Scaleform_Render_Text_ParagraphFormat_dtor(RefCountedBlock*);
void Scaleform_Render_Text_TextFormat_dtor(RefCountedBlock*);
void* Scaleform_Render_Text_ParagraphFormat_operator_assign(void*, void*);
void* Scaleform_Render_Text_TextFormat_operator_assign(Style*, void*);

void Style::Reset()
{
    __unaligned StackObj20 tmp;
    void* result = Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(&tmp, mTextFormat_FontList_pHeap);
    Scaleform_Render_Text_TextFormat_operator_assign(this, result);
    Scaleform_Render_Text_TextFormat_dtor((RefCountedBlock*)&tmp);
    tmp.m0 = 0;
    tmp.m8 = 1;
    tmp.m10 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    Scaleform_Render_Text_ParagraphFormat_operator_assign(&m50, &tmp);
    Scaleform_Render_Text_ParagraphFormat_dtor((RefCountedBlock*)&tmp);
}
}   // namespace ns_Scaleform_Render_Text_Style_Reset

// @f4 0x14227fbc0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_RangeData {
namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class TextFormat;
        }
    }

    template<class T>
    class Ptr;

    template<class T>
    class RangeData;

    template<class T, unsigned int N>
    class AllocatorLH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayData : public ArrayDataBase<T, A, P>
    {
    };

    template<class T>
    class ArrayBase
    {
    public:
        T Data;
        void Resize(unsigned __int64 newSize);
    };
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x14227fbc0
void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2>,Scaleform::ArrayDefaultPolicy> >::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)(this + 8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat(this, this, newSize);
    if (newSize > oldSize)
    {
        uint8_t* dest = *(uint8_t**)this + oldSize * 0x18;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(unsigned __int64*)dest = 0;
                    *(unsigned __int64*)(dest + 8) = 0;
                    *(unsigned __int64*)(dest + 0x10) = 0;
                }
                dest += 0x18;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_RangeData

// @f4 0x14227fc30  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_StyledText {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_Text(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_StyledText

// @f4 0x14227fc90  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TextFormat {
namespace Scaleform
{
	namespace Render { namespace Text { class TextFormat; } }

	template <class C> class Ptr
	{
	public:
		Ptr() : pObject(0) {}
		C* pObject;
	};

	template <class T> class RangeData
	{
	public:
		RangeData() : Index(0), Length(0), Data() {}
		intptr_t Index;   // 00
		size_t Length;    // 08
		T Data;           // 10
	};

	struct ArrayDefaultPolicy { size_t Capacity; };

	template <class T, int SID> struct AllocatorLH
	{
		static void ConstructArray(void* p, size_t count)
		{
			T* pdata = static_cast<T*>(p);
			for (size_t i = 0; i < count; ++i, ++pdata)
				::new (pdata) T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void Resize(size_t newSize);
	};

	typedef RangeData<Ptr<Render::Text::TextFormat> > FormatRange;

	// src: PC_PDB_2019 0x14227fc90
	template <>
	void ArrayData<FormatRange, AllocatorLH<FormatRange, 2>, ArrayDefaultPolicy>::Resize(size_t newSize)
	{
		const size_t oldSize = this->Size;
		this->ResizeNoConstruct(this, newSize);
		if (newSize > oldSize)
			AllocatorLH<FormatRange, 2>::ConstructArray(this->Data + oldSize, newSize - oldSize);
	}
}
}   // namespace ns_Scaleform_ArrayData_Resize_TextFormat

// @f4 0x14227fd00  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_StyledText {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_StyledText(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_StyledText

// @f4 0x14227fd60  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat {
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat;
}
}

template <class T>
class Ptr;

template <class T>
struct RangeData
{
    uint8_t data[24];
};

template <class T, unsigned N>
class AllocatorLH;

struct ArrayDefaultPolicy
{
    uint64_t Value;
    operator uint64_t() const { return Value; }
};

template <class T, class A, class P>
class ArrayDataBase
{
public:
    T* Data;
    uint64_t Size;
    P Policy;

    void Reserve(const void* pheapAddr, uint64_t newSize);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* data, uint64_t count);
};
}

void Scaleform_ConstructorMov_DestructArray_RangeData(Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >* data, uint64_t count);
void Scaleform_ArrayDataBase_Reserve_TextFormat(Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, Scaleform::AllocatorLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2>, Scaleform::ArrayDefaultPolicy>* array, const void* pheapAddr, uint64_t newSize);

namespace Scaleform {

// src: PC_PDB_2019 0x14227fd60
void ArrayDataBase<RangeData<Ptr<Render::Text::TextFormat> >, AllocatorLH<RangeData<Ptr<Render::Text::TextFormat> >, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        Scaleform_ConstructorMov_DestructArray_RangeData(Data + newSize, oldSize - newSize);
        uint64_t capacity = Policy >> 1;
        if (newSize < capacity)
        {
            Scaleform_ArrayDataBase_Reserve_TextFormat(this, pheapAddr, newSize);
        }
        Size = newSize;
        return;
    }
    if (newSize > Policy)
    {
        Scaleform_ArrayDataBase_Reserve_TextFormat(this, pheapAddr, newSize + (newSize >> 2));
        Size = newSize;
        return;
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_TextFormat

// @f4 0x14227fe00  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper {
// src: PC_PDB_2019 0x14227fe00
// Scaleform ArrayDataBase<ParagraphPtrWrapper, AllocatorLH>::ResizeNoConstruct: shrinking destroys the dropped elements
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace Render
{
namespace Text
{
namespace StyledText
{
class ParagraphPtrWrapper
{
public:
    void* data;
};
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::Text::StyledText::ParagraphPtrWrapper StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ParagraphPtrWrapper

// @f4 0x14227fea0  Scaleform/render/text/Text_StyledText.h:160
namespace ns_Scaleform_Render_Text_Paragraph_StyledTextRun_Set {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        Ptr& operator=(T* p)
        {
            if (p) ++p->RefCount;
            T* old = pObject;
            if (old && --old->RefCount == 0) delete old;
            pObject = p;
            return *this;
        }
    };

    namespace Render { namespace Text {
        class TextFormat {
        public:
            char pad[8];
            unsigned int RefCount;
            ~TextFormat() throw();
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class Paragraph {
        public:
            struct StyledTextRun {
                const wchar_t* pText;
                __int64 Index;
                unsigned __int64 Length;
                Ptr<TextFormat> pFormat;
                StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
            };
        };
    }}
}

// src: PC_PDB_2019 0x14227fea0
Scaleform::Render::Text::Paragraph::StyledTextRun& Scaleform::Render::Text::Paragraph::StyledTextRun::Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt)
{
    pText = ptext;
    Index = index;
    Length = len;
    if (pfmt) ++pfmt->RefCount;
    TextFormat* old = pFormat.pObject;
    if (old && --old->RefCount == 0) delete old;
    pFormat.pObject = pfmt;
    return *this;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_StyledTextRun_Set

// @f4 0x14227ff20  Scaleform/kernel/sf_range.h:162
namespace ns_Scaleform_RangeData_SetData {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);

void Scaleform_RangeData_SetData(int64_t self,int64_t *data)
{
  int *value1;
  int64_t value2;

  if (*data != 0) {
    value1 = (int *)(*data + 8);
    *value1 = *value1 + 1;
  }
  value2 = *(int64_t *)(self + 0x10);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *(int64_t *)(self + 0x10) = *data;
      return;
    }
  }
  *(int64_t *)(self + 0x10) = *data;
  return;
}
}   // namespace ns_Scaleform_RangeData_SetData

// @f4 0x14227ffa0  Scaleform/render/text/Text_StyledText.cpp:1457
namespace ns_Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);
extern uint64_t Scaleform_Render_Text_Allocator_AllocateParagraphFormat(uint64_t, uint64_t);
extern uint64_t Scaleform_Render_Text_StyledText_GetAllocator(void);

void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(int64_t self,uint64_t defaultParagraphFmt)
{
  int *value1;
  int64_t value2;
  uint64_t value3;

  value3 = Scaleform_Render_Text_StyledText_GetAllocator();
  value3 = Scaleform_Render_Text_Allocator_AllocateParagraphFormat((uint64_t)(value3), (uint64_t)(defaultParagraphFmt));
  value2 = *(int64_t *)(self + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *(uint64_t *)(self + 0x30) = value3;
      return;
    }
  }
  *(uint64_t *)(self + 0x30) = value3;
  return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat

// @f4 0x142280020  Scaleform/render/text/Text_StyledText.cpp:1476
namespace ns_Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat_2 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_ParagraphFormat_dtor(uint64_t);

void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat_2(int64_t self,int64_t pdefaultParagraphFmt)
{
  int *value1;
  int64_t value2;

  if (pdefaultParagraphFmt != 0) {
    *(int *)(pdefaultParagraphFmt + 8) = *(int *)(pdefaultParagraphFmt + 8) + 1;
  }
  value2 = *(int64_t *)(self + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *(int64_t *)(self + 0x30) = pdefaultParagraphFmt;
      return;
    }
  }
  *(int64_t *)(self + 0x30) = pdefaultParagraphFmt;
  return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat_2

// @f4 0x1422801a0  Scaleform/render/text/Text_StyledText.cpp:1463
namespace ns_Scaleform_Render_Text_StyledText_SetDefaultTextFormat_2 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_Render_Text_TextFormat_dtor(uint64_t);
extern uint64_t Scaleform_Render_Text_TextFormat_GetImageDesc(uint64_t);
extern void Scaleform_Render_Text_StyledText_SetDefaultTextFormat(uint64_t, uint64_t);

void Scaleform_Render_Text_StyledText_SetDefaultTextFormat_2(int64_t self,int64_t pdefaultTextFmt)
{
  int *value1;
  int64_t value2;

  value2 = Scaleform_Render_Text_TextFormat_GetImageDesc((uint64_t)(pdefaultTextFmt));
  if (value2 != 0) {
    Scaleform_Render_Text_StyledText_SetDefaultTextFormat((uint64_t)(self), (uint64_t)(pdefaultTextFmt));
    return;
  }
  if (pdefaultTextFmt != 0) {
    *(int *)(pdefaultTextFmt + 8) = *(int *)(pdefaultTextFmt + 8) + 1;
  }
  value2 = *(int64_t *)(self + 0x38);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *(int64_t *)(self + 0x38) = pdefaultTextFmt;
  return;
}
}   // namespace ns_Scaleform_Render_Text_StyledText_SetDefaultTextFormat_2

// @f4 0x1422802e0  Scaleform/render/text/Text_StyledText.cpp:397
namespace ns_Scaleform_Render_Text_Paragraph_SetFormat_Text_StyledText {
class MemoryHeap
{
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormat
{
public:
    ~ParagraphFormat() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
        {
            this->~ParagraphFormat();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    void* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class Paragraph
{
public:
    void SetFormat(const ParagraphFormat* pfmt);
    char Text[24];
    struct FmtPtr {
        ParagraphFormat* pObject;
        void SetPtr(ParagraphFormat* p) throw() {
            if (p) p->RefCount++;
            if (pObject) pObject->Release();
            pObject = p;
        }
    } pFormat;
    char FormatInfo[24];
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422802e0
void Paragraph::SetFormat(const ParagraphFormat* pfmt)
{
    pFormat.SetPtr(const_cast<ParagraphFormat*>(pfmt));
    ++ModCounter;
}

} } }
}   // namespace ns_Scaleform_Render_Text_Paragraph_SetFormat_Text_StyledText

// @f4 0x142280350  Scaleform/render/text/Text_StyledText.cpp:1307
namespace ns_Scaleform_Render_Text_StyledText_SetParagraphFormat {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::SetParagraphFormat
// src: PC_PDB_2019 0x142280350

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

extern "C" void* memmove(void* dst, const void* src, UPInt count);

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
    virtual void* v0b();
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory {
public:
    static inline void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
class NewOverrideBase {
public:
    void operator delete(void* p) { Memory::Free(p); }
};

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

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

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl {
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const { return pObject; }
    inline C* GetPtr() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
private:
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH
{
    enum { StatId = SID };
    static void Free(void* p) { Memory::Free(p); }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;

    ~ArrayDataBase();
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;

    void Resize(UPInt newSize)
    {
        BaseType::ResizeNoConstruct(this, newSize);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    typedef ArrayBase<ArrayData>                SelfType;

    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }

    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;

    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        void Remove()
        {
            if (!IsFinished())
                pArray->RemoveAt(CurIndex);
        }
    };

    Iterator Begin() { return Iterator(this); }

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH :
    public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template <class T>
class RangeData
{
public:
    T       Data;
    SPInt   Index;
    UPInt   Length;
};

template <class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render { namespace Text {

class TextFormat;
class Allocator;

class ParagraphFormat : public NewOverrideBase<2>
{
    Allocator* pAllocator;
    mutable unsigned RefCount;
public:
    ~ParagraphFormat();
    void Release() const { if (--RefCount == 0) delete this; }
};

class Paragraph : public NewOverrideBase<2>
{
    friend class StyledText;

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        ~TextBuffer() {}

        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
        void Free(Allocator* pallocator);
    };
public:
    ~Paragraph() {}

    void SetStartIndex(UPInt i) { StartIndex = i; }
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.GetSize(); }

    bool HasTermNull() const
    {
        UPInt l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
    }
    UPInt GetLength() const
    {
        UPInt len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void FreeText(Allocator* pallocator) { Text.Free(pallocator); }
    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);

    void CheckIntegrity() const {}

private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};

// Allocator::FreeText(pstr) is SF_HEAP_FREE(pHeap, pstr), i.e. Memory::Free(pstr).
inline void Paragraph::TextBuffer::Free(Allocator* pallocator)
{
    Memory::Free(pText);
    pText = 0;
    Size = Allocated = 0;
}

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ~ParagraphPtrWrapper() { delete pPara; }

        Paragraph& operator*() { return *pPara; }
        const Paragraph& operator*() const { return *pPara; }

        Paragraph* operator-> () { return pPara; }
        const Paragraph* operator-> () const { return pPara; }

        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }

        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
    void EnsureTermNull();
public:
    UPInt GetLength() const;

    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos);

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    void CheckIntegrity() const {}

    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
    virtual void OnTextRemoving(UPInt startPos, UPInt length);
    virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnParagraphRemoving(const Paragraph& para);
    virtual void OnDocumentChanged();
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    UByte                   RTFlags;
};

StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}

void StyledText::SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, fmt);
        }
        if (runLen == 0)
            break;
        UPInt paraLength = ppara->GetLength();
        if (runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    CheckIntegrity();
}

}}} // Scaleform::Render::Text
}   // namespace ns_Scaleform_Render_Text_StyledText_SetParagraphFormat

// @f4 0x142280960  Scaleform/kernel/sf_range.h:183
namespace ns_Scaleform_RangeDataArray_SetRange_Ptr_Render_Text_TextFormat_ArrayLH_int64 {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
void Scaleform_Render_Text_TextFormat_dtor(__int64);
void Scaleform_RangeDataArray_SetRange_Text_StyledText(__int64, __int64);

void Scaleform_RangeDataArray_SetRange_Ptr_Render_Text_TextFormat_ArrayLH_int64(__int64 index, __int64 length, __int64 data, __int64 dataPtr)
{
    __int64 sourcePtr;
    __int64 rangePtr;
    __int64 oldPtr;
    __int64 releasedPtr;
    __int64 manager;
    __int64 releaseArg;
    sourcePtr = (__int64)(*(__int64*)((char*)((__int64)(dataPtr))));
    {
        struct { __int64 q[3]; } callFrame;
        __int64 frameAddr;
        *(__int64*)((char*)((__int64)&callFrame)) = (__int64)((__int64)(length));
        *(__int64*)((char*)((__int64)&callFrame) + 8) = (__int64)((__int64)(data));
        if (sourcePtr != (__int64)0) {
            *(int*)((char*)(sourcePtr) + 8) += (int)1;
        }
        rangePtr = (__int64)(*(__int64*)((char*)((__int64)(dataPtr))));
        frameAddr = (__int64)((__int64)&callFrame);
        *(__int64*)((char*)((__int64)&callFrame) + 16) = (__int64)(rangePtr);
        Scaleform_RangeDataArray_SetRange_Text_StyledText((__int64)((__int64)(index)), (__int64)(frameAddr));
        oldPtr = (__int64)(*(__int64*)((char*)((__int64)&callFrame) + 16));
    }
    if (oldPtr != (__int64)0) {
        if (--*(int*)((char*)(oldPtr) + 8) == (int)0) {
            releasedPtr = (__int64)(oldPtr);
            Scaleform_Render_Text_TextFormat_dtor((__int64)(releasedPtr));
            manager = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
            releaseArg = (__int64)(oldPtr);
            return ((MemoryHeap*)(manager))->s12((__int64)(releaseArg));
        }
    }
    return;
}
}   // namespace ns_Scaleform_RangeDataArray_SetRange_Ptr_Render_Text_TextFormat_ArrayLH_int64

// @f4 0x1422809f0  Scaleform/render/text/Text_StyledText.cpp:70
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_SetString_char {
struct TextBuffer {
    char* data;
    size_t length;
    size_t capacity;
};

struct MemoryHeap {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual char* unk50(size_t size, uint32_t flags) = 0;
    virtual char* unk58(char* oldData, size_t size) = 0;
};

struct Allocator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* allocator;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
size_t Scaleform_UTF8Util_GetLength(const char* str, size_t length);
void Scaleform_UTF8Util_DecodeString(char* dest, const char* src, size_t length);

void Scaleform_Render_Text_Paragraph_TextBuffer_SetString_char(TextBuffer* buffer, Allocator* pallocator, const char* putf8Str, size_t utf8length)
{
    size_t count;
    if (utf8length == (size_t)-1) {
        count = Scaleform_UTF8Util_GetLength(putf8Str, strlen(putf8Str));
    } else {
        count = utf8length;
    }
    if (buffer->capacity < count) {
        char* newData;
        if (buffer->data == 0)
            newData = pallocator->allocator->unk50(count * 2, 0);
        else
            newData = Scaleform_Memory_pGlobalHeap->unk58(buffer->data, count * 2);
        buffer->data = newData;
        buffer->capacity = count;
    }
    if (count != 0)
        Scaleform_UTF8Util_DecodeString(buffer->data, putf8Str, utf8length);
    buffer->length = count;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_SetString_char

// @f4 0x142280ab0  Scaleform/render/text/Text_StyledText.cpp:92
namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_SetString_wchar_t {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_Paragraph_TextBuffer_SetString_wchar_t(int64_t *self,int64_t pallocator,short *pstr,uint64_t length)
{
  short value1;
  int64_t value2;

  if (length == 0xffffffffffffffff) {
    length = 0;
    value1 = *pstr;
    while (value1 != 0) {
      length = length + 1;
      value1 = pstr[length];
    }
  }
  if ((uint64_t)self[2] < length) {
    if (*self == 0) {
      value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(pallocator + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(pallocator + 0x30)), (uint64_t)(length * 2), (uint64_t)(0));
    }
    else {
      value2 = ((Callback3R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x58)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*self), (uint64_t)(length * 2));
    }
    *self = value2;
    self[2] = length;
  }
  if (length != 0) {
    memcpy((void *)(*self), (const void *)(pstr), (size_t)(length * 2));
  }
  self[1] = length;
  return;
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_TextBuffer_SetString_wchar_t

// @f4 0x142280b50  Scaleform/render/text/Text_StyledText.cpp:424
namespace ns_Scaleform_Render_Text_Paragraph_SetTermNullFormat {
namespace Scaleform {
template<class T> class Ptr { T* pObject; };
template<class T> class RangeData;
struct ArrayDefaultPolicy;
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size, Capacity;
};
template<class T, class Array = ArrayLH<RangeData<T>, 2, ArrayDefaultPolicy> > class RangeDataArray {
    Array Ranges;
public:
    void ExpandRange(__int64 pos, size_t length);
    void RemoveRange(__int64 pos, size_t length);
};
namespace Render { namespace Text {
class ParagraphFormat;
class TextFormat;
class Paragraph {
    struct TextBuffer {
        wchar_t* pText;
        size_t Size, Capacity;
        const wchar_t* GetCharPtr(size_t index) const {
            return pText && index < Size ? pText + index : 0;
        }
        // Q14: Both queries take a local copy of the buffer size.
        bool HasTermNull() const {
            const size_t size = Size;
            return size && *GetCharPtr(size - 1) == 0;
        }
        size_t GetLength() const {
            const size_t size = Size;
            return HasTermNull() ? size - 1 : size;
        }
    } Text;
    Ptr<ParagraphFormat> pFormat;
    RangeDataArray<Ptr<TextFormat> > FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
};

// src: PC_PDB_2019 0x142280b50
void Paragraph::SetTermNullFormat()
{
    if (Text.HasTermNull()) {
        const size_t pos = Text.GetLength();
        FormatInfo.ExpandRange(pos, 1);
        FormatInfo.RemoveRange(pos + 1, 1);
    }
}
} } }
}   // namespace ns_Scaleform_Render_Text_Paragraph_SetTermNullFormat

// @f4 0x142280be0  Scaleform/render/text/Text_StyledText.cpp:253
namespace ns_Scaleform_Render_Text_Paragraph_SetText {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef ptrdiff_t SPInt;

	const UPInt SF_MAX_UPINT = ~(UPInt)0;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	inline UPInt SFwcslen(const wchar_t* str)
	{
		UPInt i = 0;
		while (str[i] != 0)
			++i;
		return i;
	}

	namespace Render
	{
		namespace Text
		{
			class Allocator
			{
			public:
				wchar_t* AllocText(UPInt numChar) { return (wchar_t*)pHeap->Alloc(numChar * sizeof(wchar_t)); }
				wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
				{
					(void)oldLength;
					return (wchar_t*)Scaleform_Memory_pGlobalHeap->Realloc(pstr, newLength * sizeof(wchar_t));
				}

				virtual ~Allocator();
				int RefCount;
				void* TextFormatStorage;
				void* ParagraphFormatStorage;
				unsigned int TextFormatStorageCap;
				unsigned int ParagraphFormatStorageCap;
				unsigned long NewParagraphId;
				MemoryHeap* pHeap;
			};

			class ParagraphFormat;

			class Paragraph
			{
			public:
				class TextBuffer
				{
				public:
					void SetString(Allocator* pallocator, const wchar_t* pstr, UPInt length)
					{
						if (length == SF_MAX_UPINT)
							length = SFwcslen(pstr);
						if (Allocated < length)
						{
							pText = (!pText) ? pallocator->AllocText(length) : pallocator->ReallocText(pText, Allocated, length);
							Allocated = length;
						}
						if (length > 0)
							memcpy(pText, pstr, length * sizeof(wchar_t));
						Size = length;
					}

					wchar_t* pText;
					UPInt Size;
					UPInt Allocated;
				};

				void SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length);

				TextBuffer Text;
				ParagraphFormat* pFormat;
				void* FormatInfo[3];
				UPInt StartIndex;
				unsigned long UniqueId;
				unsigned short ModCounter;
			};

			// src: PC_PDB_2019 0x142280be0
			void Paragraph::SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length)
			{
				if (length != SF_MAX_UPINT)
				{
					// stop at a terminating zero inside the given length
					for (SPInt i = (SPInt)length - 1; i >= 0; --i)
					{
						if (pstring[i] == 0)
						{
							length = (UPInt)i;
							break;
						}
					}
				}
				Text.SetString(pallocator, pstring, length);
				++ModCounter;
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_SetText

// @f4 0x142280ca0  Scaleform/render/text/Text_StyledText.cpp:1219
extern void Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_Render_Text_StyledText_Clear(void);

void Scaleform_Render_Text_StyledText_SetText_char(int64_t self,uint64_t putf8String,uint64_t stringSize)
{
  Scaleform_Render_Text_StyledText_Clear();
  Scaleform_Render_Text_StyledText_AppendString_char_NewLinePolicy_TextFormat((uint64_t)(self), (uint64_t)(putf8String), (uint64_t)(stringSize), (uint64_t)(1), (uint64_t)(*(uint64_t *)(self + 0x38)), (uint64_t)(*(uint64_t *)(self + 0x30)));
  return;
}

// @f4 0x142280d00  Scaleform/render/text/Text_StyledText.cpp:1225
extern void Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_Render_Text_StyledText_Clear(void);

void Scaleform_Render_Text_StyledText_SetText_wchar_t(int64_t self,uint64_t pstr,uint64_t length)
{
  Scaleform_Render_Text_StyledText_Clear();
  Scaleform_Render_Text_StyledText_AppendString_wchar_t_NewLinePolicy((uint64_t)(self), (uint64_t)(pstr), (uint64_t)(length), (uint64_t)(1), (uint64_t)(*(uint64_t *)(self + 0x38)), (uint64_t)(*(uint64_t *)(self + 0x30)));
  return;
}

// @f4 0x142281170  Scaleform/render/text/Text_StyledText.cpp:1272
namespace ns_Scaleform_Render_Text_StyledText_SetTextFormat {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142281170
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform { namespace Alg {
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
}}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { ((void)0); return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
public:
    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void CheckIntegrity() const {}
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
// @f4-second-body 0x14227ca50
StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}
void StyledText::SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        UPInt paraLength = ppara->GetLength();
        if (indexInPara + runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        if (endIndexInPara == paraLength && ppara->HasTermNull())
        {
            ++endIndexInPara;
            if (runLen != Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
                ++runLen;
        }
        ppara->SetTextFormat(pTextAllocator, fmt, indexInPara, endIndexInPara);
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    if (fmt.IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
}
}}}
}   // namespace ns_Scaleform_Render_Text_StyledText_SetTextFormat

// @f4 0x142281370  Scaleform/render/text/Text_StyledText.cpp:770
namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_SetTextPos {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, Paragraph::FormatRunIterator::SetTextPos
// src: PC_PDB_2019 0x142281370
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> class ArrayLH
{
public:
    T*      pData;
    UPInt   Size;
    UPInt   Capacity;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render {
namespace Text {

class TextFormat;

class TextBuffer
{
public:
    const wchar_t* pText;
    UPInt          Size;
    UPInt          Allocated;
    UPInt GetSize() const { return Size; }
};

template<class T> class RangeData
{
public:
    SPInt   Index;
    UPInt   Length;
    T       Data;
};

template<class T> class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    ArrayLH<TypedRangeData> Ranges;

    UPInt Count() const { return Ranges.GetSize(); }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }

    class ConstIterator
    {
        const RangeDataArray* pArray;
        SPInt                 Index;
    public:
        ConstIterator() : pArray(0), Index(-1) {}
        explicit ConstIterator(const RangeDataArray& arr) : pArray(&arr), Index(0) {}

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };

    ConstIterator Begin() const { return ConstIterator(*this); }
};

class Paragraph
{
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat> pFormat;
    };

    typedef RangeDataArray<Ptr<TextFormat> > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> >      TextFormatRunType;

    class FormatRunIterator
    {
        StyledTextRun                               PlaceHolder;
        const TextFormatArrayType*                  pFormatInfo;
        TextFormatArrayType::ConstIterator          FormatIterator;
        const TextBuffer*                           pText;
        UPInt                                       CurTextIndex;

    public:
        bool IsFinished() const { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_mul();
        void operator++();
        void SetTextPos(UPInt newTextPos);
    };
};

void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}

void Paragraph::FormatRunIterator::SetTextPos(UPInt newTextPos)
{
    while (!IsFinished())
    {
        const StyledTextRun& stRun = Scaleform_Render_Text_Paragraph_FormatRunIterator_operator_mul();
        if (stRun.Index >= (SPInt)newTextPos)
            break;
        operator++();
    }
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_Paragraph_FormatRunIterator_SetTextPos
