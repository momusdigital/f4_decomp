// Functions of Scaleform/render/text/Text_Core in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x14226ea00  Scaleform/render/text/Text_Core.cpp:63
namespace ns_Scaleform_Render_Text_TextFormat_dtor {
// src: PC_PDB_2019 0x14226ea00 (function name)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };


    // src: PDB 1.10.155 (class StringLH, a string in the local heap)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class StringDH, a string with its heap)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (the allocator argument of the hash set, with its statistics id)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (classes RefCountImplCore, RefCountImpl, RefCountNTSImplCore, RefCountNTSImpl: Release is out of line)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();

        void Release();
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void Release() const;
    };

    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    template <class OwnerT, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    public:
        virtual ~RefCountBase();
    };

    template <class OwnerT, int StatTag>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatTag>
    {
    public:
        virtual ~RefCountBaseNTS();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable and RemoveAlt, Remove)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        template <class QueryT>
        void RemoveAlt(const QueryT& key);

        template <class RefT>
        void Remove(const RefT& key)
        {
            RemoveAlt(key);
        }

        TableType* pTable;
    };

    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    };

    template <class ValT, class HashT, class AltHashT, int StatTag, class EntryT>
    class HashSetLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, StatTag>, EntryT>
    {
    };

    namespace Render
    {
        class Image;
        class Font;

        namespace Text
        {
            class FontManagerBase;
            class Allocator;

            // src: PDB 1.10.155 (class FontHandle: the font name, scale and font pointer behind the reference counted base)
            class FontHandle : public RefCountBase<FontHandle, 74>
            {
            public:
                FontManagerBase* pFontManager;
                unsigned int OverridenFontFlags;
                StringLH FontName;
                float FontScaleFactor;
                Ptr<Font> pFont;
            };

            // src: PDB 1.10.155 (struct ImageDesc and HTMLImageTagDesc: the reference counted image description of a tag)
            struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
            {
                Ptr<Image> pImage;
                float BaseLineX;
                float BaseLineY;
                float ScreenWidth;
                float ScreenHeight;
                unsigned char unknown028[0x8];
                float Matrix[8];
            };

            struct HTMLImageTagDesc : public ImageDesc
            {
                StringLH Url;
                StringLH Id;
                int VSpace;
                int HSpace;
                unsigned int ParaId;
                unsigned char Alignment;
            };

            // src: PDB 1.10.155 (class TextFormat, the members of the destructor)
            class TextFormat
            {
            public:
                struct HashFunctor
                {
                };

                ~TextFormat();

                Allocator* pAllocator;
                unsigned int RefCount;
                StringDH FontList;
                StringDH Url;
                Ptr<HTMLImageTagDesc> pImageDesc;
                Ptr<FontHandle> pFontHandle;
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (class Allocator: the text format storage)
            class Allocator : public RefCountBaseNTS<Allocator, 74>
            {
                friend class TextFormat;

            protected:
                void Remove(TextFormat* pfmt);

                HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74, HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > TextFormatStorage;
            };

            // Allocator::Remove is a library source-file function with no map name and no out-of-line copy in the game (inlined here).
            void Allocator::Remove(TextFormat* pfmt)
            {
                TextFormatStorage.Remove(pfmt);
            }

            TextFormat::~TextFormat()
            {
                if (pAllocator)
                    pAllocator->Remove(this);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_dtor

// @f4 0x14226fb00  Scaleform/render/text/Text_Core.h:304
namespace ns_Scaleform_Render_Text_TextFormat_GetImageDesc {
namespace Scaleform {

class RefCountNTSImplCore {
protected:
    mutable int refCount;
public:
    virtual ~RefCountNTSImplCore() {}
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { ++refCount; }
    void Release() const;  // 0x14210ecb0
};

struct StringData {
    uint64_t data;
    uint64_t sizeAndFlags;
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj) {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    operator C*() const { return pObject; }
};

namespace Render {
namespace Text {

struct HTMLImageTagDesc : RefCountNTSImpl {
    uint8_t reservedRest[112 - 16];
};

struct FontHandle {};

class TextFormat {
public:
    void* pAllocator;                    // 0
    unsigned int refCount;               // 8
    uint32_t pad0;                        // 12
    StringData FontList;                  // 16
    StringData Url;                       // 32
    Ptr<HTMLImageTagDesc> pImageDesc;     // 48
    Ptr<FontHandle> pFontHandle;          // 56
    unsigned long ColorV;                 // 64
    short LetterSpacing;                  // 68
    unsigned short FontSize;              // 70
    unsigned char FormatFlags;            // 72
    uint8_t pad1;                         // 73
    unsigned short PresentMask;           // 74
    uint8_t pad2[4];                      // 76

    bool IsImageDescSet() const { return (PresentMask & 0x200) != 0; }
    HTMLImageTagDesc* GetImageDesc() const;
};

HTMLImageTagDesc* TextFormat::GetImageDesc() const  // src: PC_PDB_2019 0x14226fb00
{
    return (IsImageDescSet()) ? pImageDesc : NULL;
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_TextFormat_GetImageDesc

// @f4 0x14226fdc0  Scaleform/render/text/Text_Core.cpp:452
namespace ns_Scaleform_Render_Text_ParagraphFormat_Intersection {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, ParagraphFormat::Intersection
// src: PC_PDB_2019 0x14226fdc0

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef short SInt16;

extern "C" void* memcpy(void* dest, const void* src, UPInt count);
extern "C" int memcmp(const void* a, const void* b, UPInt count);

namespace Scaleform {

class GlobalHeap {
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

namespace Render { namespace Text {
class ParagraphFormat;
}}
}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormatSet {
public:
    void Scaleform_HashSetBase_RemoveAlt_ParagraphFormat(ParagraphFormat* const& key);
};

class FormatAllocator {
public:
    char pad[0x18];
    ParagraphFormatSet ParagraphFormatStorage;

    void Remove(ParagraphFormat* pfmt)
    {
        ParagraphFormatStorage.Scaleform_HashSetBase_RemoveAlt_ParagraphFormat(pfmt);
    }
};

class ParagraphFormat {
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
    enum DisplayType
    {
        Display_Inline = 0,
        Display_Block  = 1,
        Display_None   = 2
    };
private:
    FormatAllocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,

        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}

    ParagraphFormat(const ParagraphFormat& src, FormatAllocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat()
    {
        if (pAllocator)
            pAllocator->Remove(this);
        FreeTabStops();
    }

    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }
    bool IsAlignmentSet() const        { return (PresentMask & PresentMask_Alignment) != 0; }
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }

    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }

    void SetBlockIndent(unsigned value)    { BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    unsigned GetBlockIndent() const        { return BlockIndent; }
    bool IsBlockIndentSet() const      { return (PresentMask & PresentMask_BlockIndent) != 0; }

    void SetIndent(int value)     { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    int  GetIndent() const        { return Indent; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }

    void SetLeading(int value)    { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    int  GetLeading() const        { return Leading; }
    bool IsLeadingSet() const      { return (PresentMask & PresentMask_Leading) != 0; }

    void SetLeftMargin(unsigned value)    { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    unsigned GetLeftMargin() const        { return LeftMargin; }
    bool IsLeftMarginSet() const      { return (PresentMask & PresentMask_LeftMargin) != 0; }

    void SetRightMargin(unsigned value)    { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }
    unsigned GetRightMargin() const        { return RightMargin; }
    bool IsRightMarginSet() const      { return (PresentMask & PresentMask_RightMargin) != 0; }

    void  SetTabStops(const unsigned* psrcTabStops)
    {
        if (psrcTabStops && psrcTabStops[0] > 0)
        {
            CopyTabStops(psrcTabStops);
            PresentMask |= PresentMask_TabStops;
        }
        else
            ClearTabStops();
    }
    const unsigned* GetTabStops() const { return pTabStops; }
    void ClearTabStops()            { FreeTabStops(); PresentMask &= ~PresentMask_TabStops; }
    bool IsTabStopsSet() const      { return (PresentMask & PresentMask_TabStops) != 0; }

    void SetDisplay(DisplayType display)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Display)) | ((display << Shift_Display) & Mask_Display));
        PresentMask |= PresentMask_Display;
    }
    bool IsDisplaySet() const            { return (PresentMask & PresentMask_Display) != 0; }
    DisplayType GetDisplay() const       { return (DisplayType)((PresentMask & Mask_Display) >> Shift_Display); }

    ParagraphFormat Intersection(const ParagraphFormat& fmt) const;

protected:
    void AllocTabStops(unsigned num)
    {
        FreeTabStops();
        pTabStops = (unsigned*)Scaleform_Memory_pGlobalHeap->Alloc((num + 1) * sizeof(unsigned), 0);
        pTabStops[0] = num;
    }
    void FreeTabStops()
    {
        Scaleform_Memory_pGlobalHeap->Free(pTabStops);
        pTabStops = 0;
    }
    void CopyTabStops(const unsigned* psrcTabStops);
    bool TabStopsEqual(const unsigned* psrcTabStops) const
    {
        if (pTabStops == psrcTabStops)
            return true;
        if (pTabStops && psrcTabStops)
        {
            unsigned c1 = pTabStops[0];
            unsigned c2 = psrcTabStops[0];
            if (c1 == c2)
            {
                return (memcmp(pTabStops + 1, psrcTabStops + 1, sizeof(unsigned) * c1) == 0);
            }
        }
        return false;
    }
};

ParagraphFormat ParagraphFormat::Intersection(const ParagraphFormat& fmt) const
{
    ParagraphFormat result;
    if (IsAlignmentSet() && fmt.IsAlignmentSet() && GetAlignment() == fmt.GetAlignment())
        result.SetAlignment(fmt.GetAlignment());
    if (IsBulletSet() && fmt.IsBulletSet() && IsBullet() == fmt.IsBullet())
        result.SetBullet(fmt.IsBullet());
    if (IsBlockIndentSet() && fmt.IsBlockIndentSet() && GetBlockIndent() == fmt.GetBlockIndent())
        result.SetBlockIndent(fmt.GetBlockIndent());
    if (IsIndentSet() && fmt.IsIndentSet() && GetIndent() == fmt.GetIndent())
        result.SetIndent(fmt.GetIndent());
    if (IsLeadingSet() && fmt.IsLeadingSet() && GetLeading() == fmt.GetLeading())
        result.SetLeading(fmt.GetLeading());
    if (IsLeftMarginSet() && fmt.IsLeftMarginSet() && GetLeftMargin() == fmt.GetLeftMargin())
        result.SetLeftMargin(fmt.GetLeftMargin());
    if (IsRightMarginSet() && fmt.IsRightMarginSet() && GetRightMargin() == fmt.GetRightMargin())
        result.SetRightMargin(fmt.GetRightMargin());
    if (IsTabStopsSet() && fmt.IsTabStopsSet() && TabStopsEqual(fmt.GetTabStops()))
        result.SetTabStops(fmt.GetTabStops());
    if (IsDisplaySet() && fmt.IsDisplaySet() && GetDisplay() == fmt.GetDisplay())
        result.SetDisplay(fmt.GetDisplay());
    return result;
}

}}}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_Intersection

// @f4 0x142270110  Scaleform/render/text/Text_Core.cpp:344
namespace ns_Scaleform_Render_Text_TextFormat_Intersection {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, TextFormat::Intersection (adapted to the game's listing:
//      LetterSpacing is a SInt16 in twips, FontSize a UInt16); header inlines from Text_Core.h
// src: PC_PDB_2019 0x142270110

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char  UInt8;
typedef short          SInt16;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap_heap;

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String
{
public:
    UPInt HData;
    static int Scaleform_String_CompareNoCase_SF_String(const char* a, const char* b);
    UPInt Scaleform_String_GetLength() const;
    void Scaleform_String_operator_assign_SF_String(const String& src);
    inline const char* ToCStr() const { return ((StringData*)(HData & ~(UPInt)3))->Data; }
    inline UPInt GetLength() const { return Scaleform_String_GetLength(); }
    inline int CompareNoCase(const String& str) const { return Scaleform_String_CompareNoCase_SF_String(ToCStr(), str.ToCStr()); }
    inline void operator=(const String& src) { Scaleform_String_operator_assign_SF_String(src); }
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap_heap->Free(d);
    }
};

class StringDH : public String
{
    IMemoryHeap* pHeap;
public:
    void Scaleform_StringDH_ctor_MemoryHeap_SF_String(IMemoryHeap* heap);
    void Scaleform_StringDH_CopyConstructHelper(const String& src, IMemoryHeap* heap);
    inline StringDH(IMemoryHeap* heap) { Scaleform_StringDH_ctor_MemoryHeap_SF_String(heap); }
    inline StringDH(IMemoryHeap* heap, const String& src) { Scaleform_StringDH_CopyConstructHelper(src, heap); }
    inline IMemoryHeap* GetHeap() const { return pHeap; }
    using String::operator=;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
    inline void AddRef() { Scaleform_RefCountImpl_AddRef(); }
    inline void Release() { Scaleform_RefCountImpl_Release(); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void Scaleform_RefCountNTSImpl_Release() const;
    inline void AddRef() { RefCount++; }
    inline void Release() const { Scaleform_RefCountNTSImpl_Release(); }
};

template<class C> class Ptr
{
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    inline Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    inline ~Ptr() { if (pObject) pObject->Release(); }
    inline const Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    inline C* GetPtr() const { return pObject; }
};

namespace Render {

class Color
{
public:
    UInt32 Raw;
    inline Color(const Color& c) { Raw = c.Raw; }
    inline Color(UInt32 raw32) { Raw = raw32; }
    inline UInt32 ToColor32() const { return Raw; }
    inline UInt8 GetAlpha() const { return UInt8((Raw >> 24) & 0xFF); }
    inline bool operator==(Color c) const { return Raw == c.Raw; }
};

namespace Text {

class FontHandle : public RefCountVImpl {};
class HTMLImageTagDesc : public RefCountNTSImpl {};
class TextFormat;

template<class T> inline bool PtrEq(T* a, T* b) { return a == b; }

struct HashSetStub
{
    void Scaleform_HashSetBase_RemoveAlt_TextFormat(TextFormat* const& key);
};

class TextAllocator
{
    char        pad[0x10];
    HashSetStub TextFormatSet;
public:
    inline void Remove(TextFormat* pfmt);
};

class TextFormat
{
private:
    TextAllocator*       pAllocator;
    mutable unsigned RefCount;
protected:
    StringDH               FontList;
    StringDH               Url;
    Ptr<HTMLImageTagDesc>  pImageDesc;
    Ptr<FontHandle>        pFontHandle;
    UInt32                 ColorV;
    SInt16                 LetterSpacing;
    UInt16                 FontSize;

    enum { Format_Bold = 0x1, Format_Italic = 0x2, Format_Underline = 0x4, Format_Kerning = 0x8 };
    UInt8  FormatFlags;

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
    UInt16 PresentMask;

public:
    FontHandle* Scaleform_Render_Text_TextFormat_GetFontHandle() const;
    const String& Scaleform_Render_Text_TextFormat_GetFontList() const;
    HTMLImageTagDesc* Scaleform_Render_Text_TextFormat_GetImageDesc() const;
    void Scaleform_Render_Text_TextFormat_SetFontList_String(const String& fontList);

    inline TextFormat(IMemoryHeap* pheap)
    : pAllocator(0), RefCount(1),
      FontList((pheap) ? pheap : Scaleform_Memory_pGlobalHeap_heap),
      Url((pheap) ? pheap : Scaleform_Memory_pGlobalHeap_heap),
      ColorV(0xFF000000u), LetterSpacing(0), FontSize(0), FormatFlags(0), PresentMask(0)
    {
    }
    inline TextFormat(const TextFormat& srcfmt, TextAllocator* allocator = 0)
    : pAllocator(allocator), RefCount(1), FontList(srcfmt.GetHeap(), srcfmt.FontList),
      Url(srcfmt.GetHeap(), srcfmt.Url),
      pImageDesc(srcfmt.pImageDesc), pFontHandle(srcfmt.pFontHandle),
      ColorV(srcfmt.ColorV), LetterSpacing(srcfmt.LetterSpacing),
      FontSize(srcfmt.FontSize), FormatFlags(srcfmt.FormatFlags), PresentMask(srcfmt.PresentMask)
    {
    }
    inline ~TextFormat()
    {
        if (pAllocator)
            pAllocator->Remove(this);
    }

    inline IMemoryHeap* GetHeap() const { return FontList.GetHeap(); }

    inline void ClearFontHandle() { pFontHandle = 0; PresentMask &= ~PresentMask_FontHandle; }

    inline void SetBold(bool bold)
    {
        if (IsFontHandleSet())
        {
            if (IsBold() != bold)
                ClearFontHandle();
        }
        if (bold) { FormatFlags |= Format_Bold; }
        else      { FormatFlags &= ~Format_Bold; }
        PresentMask |= PresentMask_Bold;
    }
    inline bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }

    inline void SetItalic(bool italic)
    {
        if (IsFontHandleSet())
        {
            if (IsItalic() != italic)
                ClearFontHandle();
        }
        if (italic) { FormatFlags |= Format_Italic; }
        else        { FormatFlags &= ~Format_Italic; }
        PresentMask |= PresentMask_Italic;
    }
    inline bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }

    inline void SetUnderline(bool underline)
    {
        if (underline) { FormatFlags |= Format_Underline; }
        else           { FormatFlags &= ~Format_Underline; }
        PresentMask |= PresentMask_Underline;
    }
    inline bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }

    inline void SetKerning(bool kerning)
    {
        if (kerning) { FormatFlags |= Format_Kerning; }
        else         { FormatFlags &= ~Format_Kerning; }
        PresentMask |= PresentMask_Kerning;
    }
    inline bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }

    inline void SetColor(const Color& color) { ColorV = color.ToColor32(); PresentMask |= PresentMask_Color; }
    inline Color GetColor() const { return Color(ColorV); }

    inline void SetAlpha(UInt8 alpha) { ColorV = (ColorV & 0xFFFFFFu) | (UInt32(alpha)<<24); PresentMask |= PresentMask_Alpha; }
    inline UInt8 GetAlpha() const { return UInt8((ColorV >> 24) & 0xFF); }

    inline float GetLetterSpacing() const { return float(SInt16(LetterSpacing / 20)); }
    inline void SetLetterSpacingInFixp(int letterSpacing)
    {
        LetterSpacing = (SInt16)letterSpacing; PresentMask |= PresentMask_LetterSpacing;
    }
    inline SInt16 GetLetterSpacingInFixp() const { return (SInt16)LetterSpacing; }

    inline void SetFontSizeInFixp(unsigned fontSize)
    {
        FontSize = (fontSize <= 65536) ? (UInt16)fontSize : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    inline unsigned GetFontSizeInFixp() const { return FontSize; }

    inline void SetFontList(const String& fontList) { Scaleform_Render_Text_TextFormat_SetFontList_String(fontList); }
    inline const String& GetFontList() const { return Scaleform_Render_Text_TextFormat_GetFontList(); }
    inline void SetFontHandle(FontHandle* pfontHandle) { pFontHandle = pfontHandle; PresentMask |= PresentMask_FontHandle; }
    inline FontHandle* GetFontHandle() const { return Scaleform_Render_Text_TextFormat_GetFontHandle(); }
    inline void SetImageDesc(HTMLImageTagDesc* pimage) { pImageDesc = pimage; PresentMask |= PresentMask_ImageDesc; }
    inline HTMLImageTagDesc* GetImageDesc() const { return Scaleform_Render_Text_TextFormat_GetImageDesc(); }
    inline void SetUrl(const String& url) { Url = url; PresentMask |= PresentMask_Url; }
    inline const String& GetUrl() const { return Url; }

    inline bool IsBoldSet() const      { return (PresentMask & PresentMask_Bold) != 0; }
    inline bool IsItalicSet() const    { return (PresentMask & PresentMask_Italic) != 0; }
    inline bool IsUnderlineSet() const { return (PresentMask & PresentMask_Underline) != 0; }
    inline bool IsKerningSet() const   { return (PresentMask & PresentMask_Kerning) != 0; }
    inline bool IsFontSizeSet() const  { return (PresentMask & PresentMask_FontSize) != 0; }
    inline bool IsFontListSet() const  { return (PresentMask & PresentMask_FontList) != 0; }
    inline bool IsFontHandleSet() const{ return (PresentMask & PresentMask_FontHandle) != 0; }
    inline bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    inline bool IsColorSet() const     { return (PresentMask & PresentMask_Color) != 0; }
    inline bool IsAlphaSet() const     { return (PresentMask & PresentMask_Alpha) != 0; }
    inline bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    inline bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }

    TextFormat Intersection(const TextFormat& fmt) const;
};

inline void TextAllocator::Remove(TextFormat* pfmt) { TextFormatSet.Scaleform_HashSetBase_RemoveAlt_TextFormat(pfmt); }

// src: PC_PDB_2019 0x142270110
TextFormat TextFormat::Intersection(const TextFormat& fmt) const
{
    TextFormat result(fmt.GetHeap());
    if (IsBoldSet() && fmt.IsBoldSet() && IsBold() == fmt.IsBold())
        result.SetBold(fmt.IsBold());
    if (IsItalicSet() && fmt.IsItalicSet() && IsItalic() == fmt.IsItalic())
        result.SetItalic(fmt.IsItalic());
    if (IsUnderlineSet() && fmt.IsUnderlineSet() && IsUnderline() == fmt.IsUnderline())
        result.SetUnderline(fmt.IsUnderline());
    if (IsKerningSet() && fmt.IsKerningSet() && IsKerning() == fmt.IsKerning())
        result.SetKerning(fmt.IsKerning());
    if (IsColorSet() && fmt.IsColorSet() && GetColor() == fmt.GetColor())
        result.SetColor(fmt.GetColor());
    if (IsAlphaSet() && fmt.IsAlphaSet() && GetAlpha() == fmt.GetAlpha())
        result.SetAlpha(fmt.GetAlpha());
    if (IsLetterSpacingSet() && fmt.IsLetterSpacingSet() && GetLetterSpacing() == fmt.GetLetterSpacing())
        result.SetLetterSpacingInFixp(fmt.GetLetterSpacingInFixp());
    if (IsFontSizeSet() && fmt.IsFontSizeSet() && GetFontSizeInFixp() == fmt.GetFontSizeInFixp())
        result.SetFontSizeInFixp(fmt.GetFontSizeInFixp());
    if (IsFontListSet() && fmt.IsFontListSet() && FontList.CompareNoCase(fmt.FontList) == 0)
        result.SetFontList(fmt.GetFontList());
    if (IsFontHandleSet() && fmt.IsFontHandleSet() && PtrEq(GetFontHandle(), fmt.GetFontHandle()))
        result.SetFontHandle(fmt.GetFontHandle());
    if (IsUrlSet() && fmt.IsUrlSet() && Url.CompareNoCase(fmt.Url) == 0)
        result.SetUrl(fmt.GetUrl());
    if (IsImageDescSet() && fmt.IsImageDescSet() && PtrEq(GetImageDesc(), fmt.GetImageDesc()))
        result.SetImageDesc(fmt.GetImageDesc());
    return result;
}

}}}
}   // namespace ns_Scaleform_Render_Text_TextFormat_Intersection

// @f4 0x142270a70  Scaleform/render/text/Text_Core.cpp:428
namespace ns_Scaleform_Render_Text_ParagraphFormat_Merge {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, ParagraphFormat::Merge
// src: PC_PDB_2019 0x142270a70

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef short SInt16;

extern "C" void* memcpy(void* dest, const void* src, UPInt count);

namespace Scaleform {

class GlobalHeap {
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

namespace Render { namespace Text {
class ParagraphFormat;
}}
}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormatSet {
public:
    void Scaleform_HashSetBase_RemoveAlt_ParagraphFormat(ParagraphFormat* const& key);
};

class FormatAllocator {
public:
    char pad[0x18];
    ParagraphFormatSet ParagraphFormatStorage;

    void Remove(ParagraphFormat* pfmt)
    {
        ParagraphFormatStorage.Scaleform_HashSetBase_RemoveAlt_ParagraphFormat(pfmt);
    }
};

class ParagraphFormat {
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
    enum DisplayType
    {
        Display_Inline = 0,
        Display_Block  = 1,
        Display_None   = 2
    };
private:
    FormatAllocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,

        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}

    ParagraphFormat(const ParagraphFormat& src, FormatAllocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat()
    {
        if (pAllocator)
            pAllocator->Remove(this);
        FreeTabStops();
    }

    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }
    bool IsAlignmentSet() const        { return (PresentMask & PresentMask_Alignment) != 0; }
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }

    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }

    void SetBlockIndent(unsigned value)    { BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    unsigned GetBlockIndent() const        { return BlockIndent; }
    bool IsBlockIndentSet() const      { return (PresentMask & PresentMask_BlockIndent) != 0; }

    void SetIndent(int value)     { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    int  GetIndent() const        { return Indent; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }

    void SetLeading(int value)    { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    int  GetLeading() const        { return Leading; }
    bool IsLeadingSet() const      { return (PresentMask & PresentMask_Leading) != 0; }

    void SetLeftMargin(unsigned value)    { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    unsigned GetLeftMargin() const        { return LeftMargin; }
    bool IsLeftMarginSet() const      { return (PresentMask & PresentMask_LeftMargin) != 0; }

    void SetRightMargin(unsigned value)    { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }
    unsigned GetRightMargin() const        { return RightMargin; }
    bool IsRightMarginSet() const      { return (PresentMask & PresentMask_RightMargin) != 0; }

    void  SetTabStops(const unsigned* psrcTabStops)
    {
        if (psrcTabStops && psrcTabStops[0] > 0)
        {
            Scaleform_Render_Text_ParagraphFormat_CopyTabStops(psrcTabStops);
            PresentMask |= PresentMask_TabStops;
        }
        else
            ClearTabStops();
    }
    const unsigned* GetTabStops() const { return pTabStops; }
    void ClearTabStops()            { FreeTabStops(); PresentMask &= ~PresentMask_TabStops; }
    bool IsTabStopsSet() const      { return (PresentMask & PresentMask_TabStops) != 0; }

    void SetDisplay(DisplayType display)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Display)) | ((display << Shift_Display) & Mask_Display));
        PresentMask |= PresentMask_Display;
    }
    bool IsDisplaySet() const            { return (PresentMask & PresentMask_Display) != 0; }
    DisplayType GetDisplay() const       { return (DisplayType)((PresentMask & Mask_Display) >> Shift_Display); }

    ParagraphFormat Merge(const ParagraphFormat& fmt) const;

protected:
    void AllocTabStops(unsigned num)
    {
        FreeTabStops();
        pTabStops = (unsigned*)Scaleform_Memory_pGlobalHeap->Alloc((num + 1) * sizeof(unsigned), 0);
        pTabStops[0] = num;
    }
    void FreeTabStops()
    {
        Scaleform_Memory_pGlobalHeap->Free(pTabStops);
        pTabStops = 0;
    }
    void Scaleform_Render_Text_ParagraphFormat_CopyTabStops(const unsigned* psrcTabStops);
    void CopyTabStops(const unsigned* psrcTabStops)
    {
        if (psrcTabStops)
        {
            unsigned n = psrcTabStops[0];
            if (!pTabStops || pTabStops[0] != n)
            {
                AllocTabStops(n);
            }
            memcpy(pTabStops + 1, psrcTabStops + 1, n * sizeof(unsigned));
        }
        else
            FreeTabStops();
    }
};

ParagraphFormat ParagraphFormat::Merge(const ParagraphFormat& fmt) const
{
    ParagraphFormat result(*this);
    if (fmt.IsAlignmentSet())
        result.SetAlignment(fmt.GetAlignment());
    if (fmt.IsBulletSet())
        result.SetBullet(fmt.IsBullet());
    if (fmt.IsBlockIndentSet())
        result.SetBlockIndent(fmt.GetBlockIndent());
    if (fmt.IsIndentSet())
        result.SetIndent(fmt.GetIndent());
    if (fmt.IsLeadingSet())
        result.SetLeading(fmt.GetLeading());
    if (fmt.IsLeftMarginSet())
        result.SetLeftMargin(fmt.GetLeftMargin());
    if (fmt.IsRightMarginSet())
        result.SetRightMargin(fmt.GetRightMargin());
    if (fmt.IsTabStopsSet())
        result.SetTabStops(fmt.GetTabStops());
    if (fmt.IsDisplaySet())
        result.SetDisplay(fmt.GetDisplay());
    return result;
}

}}}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_Merge

// @f4 0x142270d30  Scaleform/render/text/Text_Core.cpp:312
namespace ns_Scaleform_Render_Text_TextFormat_Merge {
namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *allocationMethods[12];
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
class String {
public:
  struct DataDesc {
    size_t Size;
    long RefCount;
  };
  size_t HeapTypeBits;
  String();
  ~String() {
    DataDesc *desc = reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
    if (!_InterlockedDecrement(&desc->RefCount))
      Scaleform_Memory_pGlobalHeap->methods->Free(Scaleform_Memory_pGlobalHeap, desc);
  }
  size_t GetLength() const;
  void Clear();
  void operator=(const String &);

protected:
  struct NoInit {};
  String(NoInit) {}
};
extern unsigned S1_Text_Core;
extern String emptyStr;
// Destroys the lazily constructed empty font list at shutdown.
extern void atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr();
class StringDH : public String {
public:
  MemoryHeap *pHeap;
  StringDH(const String &source, MemoryHeap *heap) : String(NoInit()) {
    CopyConstructHelper(source, heap);
  }

private:
  void CopyConstructHelper(const String &, MemoryHeap *);
};
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
class RefCountNTSImpl {
public:
  void *vtable;
  unsigned RefCount;
  void AddRef() { ++RefCount; }
  void Release() const;
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  Ptr(const Ptr &p) {
    if (p.pObject)
      p.pObject->AddRef();
    pObject = p.pObject;
  }
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
  void set(T *p) {
    if (p)
      p->AddRef();
    if (pObject)
      pObject->Release();
    pObject = p;
  }
  operator T *() const { return pObject; }
};
namespace Render {
namespace Text {
class FontHandle : public RefCountVImpl {};
struct HTMLImageTagDesc : public RefCountNTSImpl {};
class TextFormat;
struct TextAllocator {
  void *allocationData[2];
  void *TextFormatCache;
};
extern void Scaleform_HashSetBase_RemoveAlt_TextFormat(void *, TextFormat *const &);
class TextFormat {
public:
  TextAllocator *pAllocator;
  unsigned RefCount;
  StringDH FontList, Url;
  Ptr<HTMLImageTagDesc> pImageDesc;
  Ptr<FontHandle> pFontHandle;
  union {
    unsigned ColorV;
    struct {
      unsigned char Blue, Green, Red, Alpha;
    } Channels;
  };
  short LetterSpacing;
  unsigned short FontSize;
  unsigned char FormatFlags;
  unsigned short PresentMask;
  __forceinline TextFormat(const TextFormat &src)
      : pAllocator(0), RefCount(1), FontList(src.FontList, src.FontList.pHeap),
        Url(src.Url, src.FontList.pHeap), pImageDesc(src.pImageDesc), pFontHandle(src.pFontHandle),
        ColorV(src.ColorV), LetterSpacing(src.LetterSpacing), FontSize(src.FontSize),
        FormatFlags(src.FormatFlags), PresentMask(src.PresentMask) {}
  __forceinline ~TextFormat() {
    if (pAllocator)
      Scaleform_HashSetBase_RemoveAlt_TextFormat(&pAllocator->TextFormatCache, this);
  }
  const String &GetFontList() const {
    if (!(S1_Text_Core & 1)) {
      S1_Text_Core |= 1;
      new (&emptyStr) String;
      atexit(atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr);
    }
    return IsSet(2) ? static_cast<const String &>(FontList) : emptyStr;
  }
  void SetFontList(const String &);
  bool IsSet(unsigned bit) const { return ((PresentMask >> bit) & 1) != 0; }
  bool Flag(unsigned bit) const { return ((FormatFlags >> bit) & 1) != 0; }
  enum StyleBit { Bold, Italic, Underline, Kerning };
  template <unsigned Bit> void SetStyle(bool on) {
    if (Bit < 2 && IsSet(11) && Flag(Bit) != on) {
      pFontHandle.set(0);
      PresentMask &= ~0x800;
    }
    if (on)
      FormatFlags |= 1 << Bit;
    else
      FormatFlags &= ~(1 << Bit);
    PresentMask |= 16 << Bit;
  }
  FontHandle *GetFontHandle() const { return IsSet(11) ? pFontHandle : Ptr<FontHandle>(); }
  HTMLImageTagDesc *GetImageDesc() const { return IsSet(9) ? pImageDesc : Ptr<HTMLImageTagDesc>(); }
  bool HasUrl() const { return (PresentMask & 0x100) && Url.GetLength() != 0; }
  TextFormat Merge(const TextFormat &) const;
};
TextFormat TextFormat::Merge(const TextFormat &fmt) const {
  TextFormat result(*this);
  if (fmt.IsSet(4))
    result.SetStyle<Bold>(fmt.Flag(Bold));
  if (fmt.IsSet(5))
    result.SetStyle<Italic>(fmt.Flag(Italic));
  if (fmt.IsSet(6))
    result.SetStyle<Underline>(fmt.Flag(Underline));
  if (fmt.IsSet(7))
    result.SetStyle<Kerning>(fmt.Flag(Kerning));
  if (fmt.IsSet(0)) {
    result.ColorV = fmt.ColorV;
    result.PresentMask |= 1;
  }
  if (fmt.IsSet(10)) {
    result.ColorV = (result.ColorV & 0xffffff) | (unsigned(fmt.Channels.Alpha) << 24);
    result.PresentMask |= 0x400;
  }
  if (fmt.IsSet(1)) {
    result.LetterSpacing = fmt.LetterSpacing;
    result.PresentMask |= 2;
  }
  if (fmt.IsSet(3)) {
    unsigned size = fmt.FontSize;
    result.FontSize = static_cast<unsigned short>(size <= 65536 ? size : 65535);
    result.PresentMask |= 8;
  }
  if (fmt.IsSet(2))
    result.SetFontList(fmt.GetFontList());
  if (fmt.IsSet(11)) {
    FontHandle *font = fmt.GetFontHandle();
    result.pFontHandle.set(font);
    result.PresentMask |= 0x800;
  }
  if ((fmt.PresentMask & 0x100) && !fmt.Url.GetLength()) {
    result.Url.Clear();
    result.PresentMask &= ~0x100;
  } else if (fmt.HasUrl()) {
    static_cast<String &>(result.Url) = fmt.Url;
    result.PresentMask |= 0x100;
  }
  if (fmt.IsSet(9)) {
    HTMLImageTagDesc *image = fmt.GetImageDesc();
    result.pImageDesc.set(image);
    result.PresentMask |= 0x200;
  }
  return TextFormat(result);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_TextFormat_Merge
