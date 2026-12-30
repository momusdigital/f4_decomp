// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_HTMLParser.cpp, StyledText::ParseHtmlImpl<wchar_t>
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_SGMLParser.h, Text_Core.h, Text_StyledText.h, Kernel/SF_Array.h (inline helpers)
// src: PC_PDB_2019 0x1423e0eb0
#include <intrin.h>

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned char UByte;
typedef unsigned char UInt8;

extern "C" int isdigit(int c);
extern "C" int isxdigit(int c);
extern "C" void* memcpy(void* dst, const void* src, UPInt count);
extern "C" UPInt strlen(const char* str);

inline void* operator new(UPInt, void* where) { return where; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned stat) : StatId(stat) {}
};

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* p);
    virtual void* v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const unsigned short Scaleform_UnicodeSpaceBits[];
extern void* Scaleform_Render_Text_Allocator_vftable[];

namespace Scaleform {

class Memory {
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};

struct MemAddressPtr
{
    explicit MemAddressPtr(const void* a) : pAddress(a) {}
    const void* pAddress;
};

template <int Stat>
class NewOverrideBase {
public:
    void* operator new(UPInt n, MemoryHeap* heap) { return heap->Alloc(n); }
    void* operator new(UPInt n, const MemAddressPtr& adr) { return Memory::AllocAutoHeap(adr.pAddress, n, AllocInfo(Stat)); }
    void operator delete(void* p) { Memory::Free(p); }
    void operator delete(void* p, MemoryHeap*) { Memory::Free(p); }
    void operator delete(void* p, const MemAddressPtr&) { Memory::Free(p); }
};

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

int SFiswalnum(wchar_t charCode);
wchar_t SFtowlower(wchar_t charCode);

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

class RefCountNTSImplCore {
public:
    RefCountNTSImplCore() : RefCount(1) {}
    virtual ~RefCountNTSImplCore();
    mutable int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl {
public:
    void* operator new(UPInt n, MemoryHeap* heap) { return heap->Alloc(n); }
    void* operator new(UPInt n, const MemAddressPtr& adr) { return Memory::AllocAutoHeap(adr.pAddress, n, AllocInfo(Stat)); }
    void operator delete(void* p) { Memory::Free(p); }
    void operator delete(void* p, MemoryHeap*) { Memory::Free(p); }
    void operator delete(void* p, const MemAddressPtr&) { Memory::Free(p); }
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    inline Ptr() : pObject(0) {}
    inline Ptr(C& robj) : pObject(&robj) {}
    inline Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    template <class R>
    inline const Ptr<C>& operator = (const Ptr<R>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C& operator * () const { return *pObject; }
    inline C* operator -> () const { return pObject; }
    inline operator C* () const { return pObject; }
    inline C* GetPtr() const { return pObject; }
};

class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        long    RefCount;
        char    Data[1];

        void    Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }
    };

    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

    struct NoConstructor { };
    String(const NoConstructor&) { }
public:
    ~String() { GetData()->Release(); }

    void operator = (const String& src);
    void AppendString(const wchar_t* pstr, SPInt len = -1);
};

class StringLH : public String
{
public:
    void operator = (const String& src) { String::operator = (src); }
};

class StringDH : public String
{
    MemoryHeap* pHeap;

    void CopyConstructHelper(const String& src, MemoryHeap* pheap);
public:
    StringDH(MemoryHeap* pheap);
    StringDH(const StringDH& src) : String(NoConstructor()) { CopyConstructHelper(src, src.GetHeap()); }

    void operator = (const String& src) { String::operator = (src); }

    MemoryHeap* GetHeap() const { return pHeap; }
};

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
}

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    bool NeverShrinking() const { return 0; }
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

template <class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static bool IsMovable() { return true; }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <int SID>
class AllocatorBaseDH
{
public:
    static void* Alloc(const void* pheap, UPInt size)
    {
        return ((MemoryHeap*)pheap)->Alloc(size);
    }
    static void* Realloc(void* p, UPInt newSize)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p) { Memory::Free(p); }
};

class AllocatorBaseLH
{
public:
    static void Free(void* p) { Memory::Free(p); }
};

template<class T, int SID = 2> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {};
template<class T, int SID = 2> struct AllocatorLH : AllocatorBaseLH, ConstructorMov<T> {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;

    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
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
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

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
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;

    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const MemoryHeap* pHeap;
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    typedef ArrayBase<ArrayData>                SelfType;

    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}

    UPInt   GetSize()       const       { return Data.Size;  }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }

    void    PopBack(UPInt count = 1)
    {
        Data.Resize(Data.Size - count);
    }

    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;

    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator--()
        {
            if (pArray)
            {
                if (CurIndex >= 0)
                    --CurIndex;
            }
            return *this;
        }
        ValueType& operator*() const    { return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };

    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH :
    public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH :
    public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > BaseType;

    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};

template <class T>
struct HashSetStub
{
    void* pTable;
    HashSetStub() : pTable(0) {}
};

namespace Render {

class Image;

struct __declspec(align(16)) Matrix2F
{
    float M[2][4];
};

namespace Text {

template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }

class Paragraph;
class Allocator;
class AllocatorImpl;
class FontHandle;

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    Ptr<Image>              pImage;
    float                   BaseLineX, BaseLineY;
    float                   ScreenWidth, ScreenHeight;
    Matrix2F                Matrix;
};

struct HTMLImageTagDesc : public ImageDesc
{
    StringLH    Url;
    StringLH    Id;
    int         VSpace, HSpace;
    unsigned    ParaId;
    enum
    {
        Align_BaseLine,
        Align_Right,
        Align_Left
    };
    UByte     Alignment;

    HTMLImageTagDesc();
};

class TextFormat : public NewOverrideBase<74>
{
private:
    Allocator*                      pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;

    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;

    enum
    {
        Format_Bold =       0x1,
        Format_Italic =     0x2,
        Format_Underline =  0x4,
        Format_Kerning =    0x8
    };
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
    TextFormat(MemoryHeap* pheap = 0);
    TextFormat(const TextFormat& srcfmt, Allocator* allocator = 0);
    ~TextFormat();

    TextFormat& operator=(const TextFormat& src);

    void SetBold(bool bold = true);
    void SetItalic(bool italic = true);
    void SetUnderline(bool underline = true);

    void Scaleform_Render_Text_TextFormat_SetKerning(bool kerning);
    void SetKerning(bool kerning = true) { Scaleform_Render_Text_TextFormat_SetKerning(kerning); }
    void ClearKerning()    { FormatFlags &= ~Format_Kerning; PresentMask &= ~PresentMask_Kerning; }

    void SetColor32(UInt32 color) { ColorV = (color & 0xFFFFFF) | (ColorV & 0xFF000000u); PresentMask |= PresentMask_Color; }
    void SetAlpha(UInt8 alpha) { ColorV = (ColorV & 0xFFFFFFu) | (UInt32(alpha)<<24); PresentMask |= PresentMask_Alpha; }

    void SetLetterSpacing(float letterSpacing)
    {
        PresentMask |= PresentMask_LetterSpacing;
        LetterSpacing = (SInt16)PixelsToFixp(letterSpacing);
    }

    void SetFontSize(float fontSize);
    void SetFontList(const wchar_t* pfontList, UPInt  fontListSz = ~UPInt(0));

    void SetImageDesc(HTMLImageTagDesc* pimage) { pImageDesc = pimage; PresentMask |= PresentMask_ImageDesc;}

    void SetUrl(const char* purl, UPInt  urlSz = ~UPInt(0));
    void SetUrl(const wchar_t* purl, UPInt  urlSz = ~UPInt(0));
    void SetUrl(const String& url);
    const String& GetUrl() const    { return Url; }

    bool IsUrlSet() const;

    TextFormat Merge(const TextFormat& fmt) const;
};

class ParagraphFormat : public NewOverrideBase<74>
{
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
    Allocator* pAllocator;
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

    ParagraphFormat(const ParagraphFormat& src, Allocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat();

    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }

    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }

    void SetBlockIndent(unsigned value)    { BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    void SetIndent(int value)     { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    void SetLeading(int value)    { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    void SetLeftMargin(unsigned value)    { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    void SetRightMargin(unsigned value)    { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }

    void SetTabStopsNum(unsigned num)   { AllocTabStops(num); PresentMask |= PresentMask_TabStops; }
    void SetTabStopsElement(unsigned idx, unsigned val);

    bool IsDisplaySet() const            { return (PresentMask & PresentMask_Display) != 0; }
    DisplayType GetDisplay() const       { return (DisplayType)((PresentMask & Mask_Display) >> Shift_Display); }

    ParagraphFormat Merge(const ParagraphFormat& fmt) const;

    ParagraphFormat& operator=(const ParagraphFormat& src);
protected:
    void AllocTabStops(unsigned num);
    void CopyTabStops(const unsigned* psrcTabStops);
};

struct AllocatorCountBase
{
    void*       pVTable;
    mutable int RefCount;
    AllocatorCountBase() : RefCount(1) {}
    void Release() const { ((const RefCountNTSImpl*)(const void*)this)->Release(); }
    void* operator new(UPInt n, MemoryHeap* heap) { return heap->Alloc(n); }
    void operator delete(void* p, MemoryHeap*) { Memory::Free(p); }
};

struct AllocatorVTableBase : AllocatorCountBase
{
    AllocatorVTableBase() { pVTable = Scaleform_Render_Text_Allocator_vftable; }
};

class AllocatorImpl : public AllocatorVTableBase
{
protected:
    enum
    {
        InitialFormatCacheCap = 100,
        FormatCacheCapacityDelta = 10
    };
    HashSetStub<TextFormat*>       TextFormatStorage;
    HashSetStub<ParagraphFormat*>  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;

    TextFormat                  EntryTextFormat;
    UInt8                       Flags;

public:
    AllocatorImpl(MemoryHeap* pheap, UInt8 flags = 0)
      : TextFormatStorageCap(InitialFormatCacheCap),ParagraphFormatStorageCap(InitialFormatCacheCap),
        NewParagraphId(1), pHeap(pheap), EntryTextFormat(pheap), Flags(flags) {}
};

struct Style : public NewOverrideBase<74>
{
    TextFormat          mTextFormat;
    ParagraphFormat     mParagraphFormat;
};

class StyleManagerBase
{
public:
    enum KeyType
    {
        CSS_Tag   = 0,
        CSS_Class = 1,
        CSS_None  = 2
    };

    virtual ~StyleManagerBase() {}

    virtual const Style*     GetStyle(KeyType type, const String& name) const =0;
    virtual const Style*     GetStyle(KeyType type, const char* name, UPInt len = ~UPInt(0)) const =0;
    virtual const Style*     GetStyle(KeyType type, const wchar_t* name, UPInt len = ~UPInt(0)) const =0;
};

class Paragraph : public NewOverrideBase<74>
{
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    UPInt GetLength() const;
    UInt32 GetId() const        { return UniqueId; }

    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = ~UPInt(0));

private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    void*                   FormatInfo[3];
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};

enum SGMLParserState
{
    SGMLPS_NONE,
    SGMLPS_ERROR,
    SGMLPS_START_ELEMENT,
    SGMLPS_CONTENT,
    SGMLPS_END_ELEMENT,
    SGMLPS_EMPTY_ELEMENT,
    SGMLPS_EMPTY_ELEMENT_NAME_END,
    SGMLPS_START_ELEMENT_ATTR,
    SGMLPS_START_ELEMENT_ATTR_VALUE,
    SGMLPS_START_ELEMENT_END_OF_ATTRS,

    SGMLPS_FINISHED = 0x8000,

    SGMLPS_EMPTY_ELEMENT_FINISHED = SGMLPS_EMPTY_ELEMENT | SGMLPS_FINISHED,
    SGMLPS_START_ELEMENT_FINISHED = SGMLPS_START_ELEMENT | SGMLPS_FINISHED,
    SGMLPS_END_ELEMENT_FINISHED = SGMLPS_END_ELEMENT | SGMLPS_FINISHED
};

template <typename Char>
class SGMLCharIter
{
    const Char*  pCurChar;
    const Char*  pNextChar;
    const Char*  pEnd;
    UInt32       CurChar;
    bool         DoContentParsing;

    UInt32 DecodeCurrentChar() { return 0; }
    UInt32 DecodeEscapedChar();
public:
    SGMLCharIter(const Char* p, UPInt sz):
      pCurChar(p), pNextChar(p), pEnd(p + sz), CurChar(0), DoContentParsing(false)
      { operator++(); }

    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 operator*() const { return CurChar; }
    void operator++()
    {
        pCurChar = pNextChar;
        if (IsEscapedChar())
            DecodeEscapedChar();
        else
            DecodeCurrentChar();
    }
    const Char* GetCurCharPtr() const { return pCurChar; }
    unsigned GetCurCharLength() const { return (unsigned)(pNextChar - pCurChar); }
    bool IsEscapedChar() const { return DoContentParsing && *pCurChar == '&'; }
    void StartContentParsing()
    {
        bool ov = DoContentParsing;
        DoContentParsing = true;
        if (!ov && IsEscapedChar())
            DecodeEscapedChar();
    }
    void EndContentParsing() { DoContentParsing = false; }

    static int EncodeCharTo(UInt32 uniChar, Char* pdestBuf, UPInt destBufSz) { return 0; }

    static bool IsSpace(UInt32 c)
    {
        return (SFiswspace((wchar_t)c) != 0);
    }
    static bool IsAlphaNum(UInt32 c)
    {
        return (SFiswalnum((wchar_t)c) != 0);
    }
    static bool IsDigit(UInt32 c)
    {
        return (isdigit((int)c) != 0);
    }
    static bool IsXDigit(UInt32 c)
    {
        return (isxdigit((int)c) != 0);
    }
    static UInt32 ToLower(UInt32 c)
    {
        return SFtowlower((wchar_t)c);
    }
    static int StrCompare(const Char* wstr, const char* str, UPInt len);
    static int StrCompare(const Char* dst, UPInt dstlen, const Char* src, UPInt srclen);
};

template <class Char>
UInt32 SGMLCharIter<Char>::DecodeEscapedChar()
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

                            while(pNextChar < pEnd && *pNextChar != ';')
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
                            while(pNextChar < pEnd && *pNextChar != ';')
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
            } while(0);
        }
        return CurChar;
    }
    return 0;
}

template <class Char>
int SGMLCharIter<Char>::StrCompare(const Char* wstr, const char* str, UPInt len)
{
    if (len)
    {
        int f,l;
        SPInt slen = (SPInt)len;
        const char *s = str;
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
        return (0-(int)strlen(str));
}

template <class Char>
int SGMLCharIter<Char>::StrCompare(const Char* dst, UPInt dstlen, const Char* src, UPInt srclen)
{
    if (dstlen)
    {
        int f,l;
        SPInt slen = (SPInt)srclen, dlen = (SPInt)dstlen;
        do {
            f = (int)ToLower((UInt32)(*(dst++)));
            l = (int)ToLower((UInt32)(*(src++)));
        } while (--dstlen && f && (f == l) && --srclen);

        if (f == l && (dstlen != 0 || srclen != 0))
        {
            return (int)(dlen - slen);
        }
        return f - l;
    }
    else
        return 0-(int)srclen;
}

template <>
inline UInt32 SGMLCharIter<wchar_t>::DecodeCurrentChar()
{
    if (pCurChar < pEnd)
    {
        CurChar = *pCurChar;
        pNextChar = pCurChar + 1;
        return CurChar;
    }
    return 0;
}

template <>
inline int SGMLCharIter<wchar_t>::EncodeCharTo(UInt32 uniChar, wchar_t* pdestBuf, UPInt destBufSz)
{
    *pdestBuf = (wchar_t)uniChar;
    return 1;
}

template <class Char>
class SGMLParser
{
protected:
    MemoryHeap*         pHeap;
    int                 CurState;
    SGMLCharIter<Char>  Iter;
    Char*               pBuffer;
    UPInt               BufSize;
    UPInt               BufPos;
    bool                CondenseWhite;

    void SkipName();
    void SkipSpaces();
    void SkipComment();
    void SkipAttribute();
    void ParseName(const Char** ppname, UPInt* plen);
public:
    SGMLParser(MemoryHeap* pheap, const Char* phtml, UPInt htmlSize) :
      pHeap(pheap),
      CurState(SGMLPS_NONE), Iter(phtml, htmlSize), pBuffer(0), BufSize(0),
      BufPos(0), CondenseWhite(false)
    { }
    ~SGMLParser()
    {
        Memory::Free(pBuffer);
    }

    void    ResetBuf() { BufPos = 0; }
    void    AppendToBuf(const Char*, UPInt);
    void    AppendCharToBuf(UInt32 uniChar);

    int     GetNext();
    bool    GetNextAttribute(const Char** ppattrName, UPInt* pattrNameSz);
    bool    GetNextAttributeValue(const Char** ppattrValue, UPInt* pattrValue);
    bool    ParseStartElement(const Char** ppelemName, UPInt* pelemLen);
    bool    ParseEndElement(const Char** ppelemName, UPInt* pelemLen);
    bool    ParseContent(const Char** ppContent, UPInt* pcontentSize);

    void    SetCondenseWhite() { CondenseWhite = true; }

    static int StrCompare(const Char* wstr, const char* str, UPInt len)
    {
        return SGMLCharIter<Char>::StrCompare(wstr, str, len);
    }
    static int StrCompare(const Char* pstr1, UPInt len1, const Char* pstr2, UPInt len2)
    {
        return SGMLCharIter<Char>::StrCompare(pstr1, len1, pstr2, len2);
    }
    static bool ParseInt(int* pdestVal, const Char* pstr, UPInt len);
    static bool ParseHexInt(UInt32* pdestVal, const Char* pstr, UPInt len);
    static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
};

template <class Char>
void    SGMLParser<Char>::AppendToBuf(const Char* pstr, UPInt sz)
{
    if (BufPos + sz > BufSize)
    {
        BufSize += sz;
        if (!pBuffer)
            pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
        else
            pBuffer = (Char*)Memory::Realloc(pBuffer, BufSize * sizeof(Char));
    }
    memcpy(pBuffer + BufPos, pstr, sz * sizeof(Char));
    BufPos += sz;
}

template <class Char>
void    SGMLParser<Char>::AppendCharToBuf(UInt32 uniChar)
{
    if (BufPos + 6 > BufSize)
    {
        BufSize += 6;
        if (!pBuffer)
            pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
        else
            pBuffer = (Char*)Memory::Realloc(pBuffer, BufSize * sizeof(Char));
    }
    BufPos += Iter.EncodeCharTo(uniChar, pBuffer + BufPos, (BufSize - BufPos));
}

template <class Char>
int SGMLParser<Char>::GetNext()
{
    if (CurState == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    if (!(CurState & SGMLPS_FINISHED))
    {
        switch(CurState)
        {
        case SGMLPS_NONE:
            break;
        case SGMLPS_START_ELEMENT:
            SkipName();
        case SGMLPS_START_ELEMENT_ATTR:
        case SGMLPS_START_ELEMENT_ATTR_VALUE:
            while (CurState == SGMLPS_START_ELEMENT_ATTR || CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
            {
                SkipAttribute();
            }
        case SGMLPS_START_ELEMENT_END_OF_ATTRS:
            if (*Iter == '>')
            {
                ++Iter;
                CurState = SGMLPS_FINISHED | SGMLPS_START_ELEMENT;
            }
            break;
        case SGMLPS_CONTENT:
            while (!Iter.IsFinished() && *Iter != '<')
            {
                ++Iter;
            }
            CurState = SGMLPS_FINISHED | SGMLPS_CONTENT;
            break;
        case SGMLPS_END_ELEMENT:
            while (!Iter.IsFinished() && *Iter != '>')
            {
                ++Iter;
            }
            if (*Iter == '>')
            {
                ++Iter;
                CurState = SGMLPS_FINISHED | SGMLPS_END_ELEMENT;
            }
            else
                CurState = SGMLPS_ERROR;
            break;
        default: break;
        }
    }

    if (CurState == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    SGMLParserState newState = SGMLPS_NONE;
    while(!Iter.IsFinished() && newState == SGMLPS_NONE)
    {
        switch (*Iter)
        {
        case 0: newState = SGMLPS_ERROR; break;

        case '<':
            {
                ++Iter;
                if (*Iter == '!')
                {
                    SkipComment();
                }
                else if (*Iter == '/')
                {
                    ++Iter;
                    newState = SGMLPS_END_ELEMENT;
                }
                else
                    newState = SGMLPS_START_ELEMENT;
                break;
            }
        case '/':
            {
                if (CurState == SGMLPS_START_ELEMENT_END_OF_ATTRS ||
                    CurState == SGMLPS_EMPTY_ELEMENT_NAME_END)
                {
                    ++Iter;

                    if (*Iter == '>')
                    {
                        ++Iter;
                        newState = SGMLPS_EMPTY_ELEMENT_FINISHED;
                    }
                    else
                    {
                        newState = SGMLPS_ERROR;
                    }
                }
                else
                    newState = SGMLPS_CONTENT;
                break;
            }
        default:
            {
                newState = SGMLPS_CONTENT;
            }
            break;
        }
    }
    if (newState == SGMLPS_NONE)
        CurState = SGMLPS_FINISHED;
    else
        CurState = newState;
    return CurState;
}

template <class Char>
bool      SGMLParser<Char>::GetNextAttribute(const Char** ppattrName, UPInt* pattrNameSz)
{
    if (CurState == SGMLPS_ERROR)
        return false;

    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
    {
        SkipAttribute();
    }
    bool rv = false;
    while(CurState == SGMLPS_START_ELEMENT_ATTR && !Iter.IsFinished())
    {
        ParseName(ppattrName, pattrNameSz);

        SkipSpaces();
        if (!Iter.IsFinished())
        {
            if (*Iter == '=')
            {
                ++Iter;
                SkipSpaces();
                CurState = SGMLPS_START_ELEMENT_ATTR_VALUE;
                rv = true;
            }
            else
            {
                SkipAttribute();
            }
        }
    }
    if (Iter.IsFinished())
        CurState = SGMLPS_ERROR;
    return rv;
}

template <class Char>
bool    SGMLParser<Char>::GetNextAttributeValue(const Char** ppattrValue, UPInt* pattrValueSz)
{
    bool rv = false;
    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
    {
        UInt32 quote = *Iter;
        if (quote == '\"' || quote == '\'')
        {
            ++Iter;
            *ppattrValue = Iter.GetCurCharPtr();
            *pattrValueSz = 0;
            bool isInBuf = false;

            Iter.StartContentParsing();
            while(!Iter.IsFinished() && *Iter != quote)
            {
                if (Iter.IsEscapedChar())
                {
                    if (!isInBuf)
                    {
                        ResetBuf();
                        AppendToBuf(*ppattrValue, *pattrValueSz);
                        isInBuf = true;
                    }

                    AppendCharToBuf(*Iter);
                }
                else
                {
                    if (isInBuf)
                        AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
                    else
                        (*pattrValueSz) += Iter.GetCurCharLength();
                }
                ++Iter;

            }
            Iter.EndContentParsing();
            if (isInBuf)
            {
                *ppattrValue = pBuffer;
                *pattrValueSz = BufPos;
            }

            if (Iter.IsFinished())
            {
                CurState = SGMLPS_ERROR;
            }
            else
            {
                rv = true;
                ++Iter;
                SkipSpaces();
                if (*Iter == '>' || *Iter == '/')
                    CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
                else
                    CurState = SGMLPS_START_ELEMENT_ATTR;
            }
        }
        else
        {
            CurState = SGMLPS_ERROR;
        }
    }
    if (Iter.IsFinished())
        CurState = SGMLPS_ERROR;
    return rv;
}

template <class Char>
void        SGMLParser<Char>::ParseName(const Char** ppname, UPInt* plen)
{
    *ppname = Iter.GetCurCharPtr();
    *plen = 0;
    bool isInBuf = false;

    while (!Iter.IsFinished() &&
        *Iter != '=' && *Iter != '>' && *Iter != '<' && *Iter != '>' && *Iter != '/' && !Iter.IsSpace(*Iter))
    {
        if (Iter.IsEscapedChar())
        {
            if (!isInBuf)
            {
                ResetBuf();
                AppendToBuf(*ppname, *plen);
                isInBuf = true;
            }

            AppendCharToBuf(*Iter);
        }
        else
        {
            if (isInBuf)
                AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
            else
                (*plen) += Iter.GetCurCharLength();
        }
        ++Iter;
    }
    if (isInBuf)
    {
        *ppname = pBuffer;
        *plen = BufPos;
    }
}

template <class Char>
bool        SGMLParser<Char>::ParseStartElement(const Char** ppelemName, UPInt* pelemLen)
{
    bool rv = false;
    if (CurState == SGMLPS_START_ELEMENT)
    {
        ParseName(ppelemName, pelemLen);

        rv = true;
        if (*Iter == '>')
        {
            CurState = SGMLPS_START_ELEMENT_FINISHED;
            ++Iter;
        }
        else if (*Iter == '/')
        {
            CurState = SGMLPS_EMPTY_ELEMENT_NAME_END;
        }
        else
        {
            CurState = SGMLPS_START_ELEMENT_ATTR;
            SkipSpaces();
        }
    }
    return rv;
}

template <class Char>
bool        SGMLParser<Char>::ParseEndElement(const Char** ppelemName, UPInt* pelemLen)
{
    bool rv = false;
    if (CurState == SGMLPS_END_ELEMENT)
    {
        ParseName(ppelemName, pelemLen);

        if (*Iter == '>')
        {
            CurState = SGMLPS_END_ELEMENT_FINISHED;
            ++Iter;
            rv = true;
        }
        else
        {
            CurState = SGMLPS_ERROR;
        }
    }
    return rv;
}
template <class Char>
bool        SGMLParser<Char>::ParseContent(const Char** ppContent, UPInt* pcontentSize)
{
    if (CurState == SGMLPS_CONTENT)
    {
        *ppContent = Iter.GetCurCharPtr();
        *pcontentSize = 0;
        bool isInBuf = false;

        Iter.StartContentParsing();
        while (!Iter.IsFinished() && (*Iter != '<' || Iter.IsEscapedChar()))
        {
            if (Iter.IsSpace(*Iter) && CondenseWhite)
            {
                if (!isInBuf)
                {
                    ResetBuf();
                    AppendToBuf(*ppContent, *pcontentSize);
                    isInBuf = true;
                }
                AppendCharToBuf(' ');
                SkipSpaces();
                continue;
            }

            if (Iter.IsEscapedChar())
            {
                if (!isInBuf)
                {
                    ResetBuf();
                    AppendToBuf(*ppContent, *pcontentSize);
                    isInBuf = true;
                }

                AppendCharToBuf(*Iter);
            }
            else
            {
                if (isInBuf)
                    AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
                else
                    (*pcontentSize) += Iter.GetCurCharLength();
            }
            ++Iter;
        }
        if (isInBuf)
        {
            *ppContent = pBuffer;
            *pcontentSize = BufPos;
        }

        if (Iter.IsFinished() || (*Iter == '<' && !Iter.IsEscapedChar()))
        {
            CurState |= SGMLPS_FINISHED;
        }
        else
            CurState = SGMLPS_ERROR;
        Iter.EndContentParsing();
    }
    return (CurState != SGMLPS_ERROR);
}

template <class Char>
void        SGMLParser<Char>::SkipName()
{
    if (CurState == SGMLPS_START_ELEMENT)
    {
        while (!Iter.IsFinished() &&
            *Iter != '=' && *Iter != '>' && *Iter != '<' && *Iter != '/' && !Iter.IsSpace(*Iter))
        {
            ++Iter;
        }
    }
}

template <class Char>
void        SGMLParser<Char>::SkipSpaces()
{
    while(!Iter.IsFinished() && Iter.IsSpace(*Iter))
    {
        ++Iter;
    }
}

template <class Char>
void        SGMLParser<Char>::SkipAttribute()
{
    if (CurState == SGMLPS_START_ELEMENT_ATTR)
    {
        SkipSpaces();
        while (!Iter.IsFinished() && Iter.IsAlphaNum(*Iter) && *Iter != '=')
        {
            ++Iter;
        }
        if (Iter.IsFinished())
        {
            CurState = SGMLPS_ERROR;
            return;
        }
        if (*Iter == '=')
        {
            ++Iter;
            SkipSpaces();
            CurState = SGMLPS_START_ELEMENT_ATTR_VALUE;
        }
        else if (*Iter == '/' || *Iter == '>')
            CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
        else
            CurState = SGMLPS_ERROR;
    }
    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
    {
        UInt32 quote = *Iter;
        if (quote == '\"' || quote == '\'')
        {
            do
            {
                ++Iter;
            } while(!Iter.IsFinished() && *Iter != quote);
            if (Iter.IsFinished())
            {
                CurState = SGMLPS_ERROR;
                return;
            }
            ++Iter;
            SkipSpaces();
            if (*Iter == '>' || *Iter == '/')
                CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
            else
                CurState = SGMLPS_START_ELEMENT_ATTR;
        }
        else
        {
            CurState = SGMLPS_ERROR;
            return;
        }
    }
}

template <class Char>
void        SGMLParser<Char>::SkipComment()
{
    int state = 0;
    while(!Iter.IsFinished() && *Iter != 0 && state != 3)
    {
        ++Iter;
        if (*Iter == '-')
        {
            if (state < 2)
                ++state;
        }
        else if (*Iter == '>')
        {
            if (state == 2)
                ++state;
        }
        else
            state = 0;
    }
    if (!Iter.IsFinished() && state == 3)
        ++Iter;
}

template <class Char>
bool SGMLParser<Char>::ParseInt(int* pdestVal, const Char* pstr, UPInt len)
{
    if (len == 0)
        return false;
    int v = 0, sign = 1;
    const Char* p = pstr;
    if (*p == '-')
    {
        sign = -1;
        ++p; --len;
    }
    else
    {
        if (*p == '+') { ++p; --len; }
    }
    for (UPInt i = 0; i < len; ++i, ++p)
    {
        if (!SGMLCharIter<Char>::IsDigit(*p))
            return false;
        v *= 10;
        v += (*p - '0');
    }
    *pdestVal = v * sign;
    return true;
}

template <class Char>
bool SGMLParser<Char>::ParseHexInt(UInt32* pdestVal, const Char* pstr, UPInt len)
{
    if (len == 0)
        return false;
    UInt32 v = 0;
    const Char* p = pstr;
    for (UPInt i = 0; i < len; ++i, ++p)
    {
        if (!SGMLCharIter<Char>::IsXDigit(*p))
            return false;
        v <<= 4;
        Char c = (Char)SGMLCharIter<Char>::ToLower(*p);
        if (c >= '0' && c <= '9')
            v |= ((c - '0') & 0xF);
        else if (c >= 'a' && c <= 'f')
            v |= (((c - 'a') & 0xF) + 10);
    }
    *pdestVal = v;
    return true;
}

template <class Char>
bool SGMLParser<Char>::ParseFloat(float* pdestVal, const Char* pstr, UPInt len)
{
    if (len == 0)
        return false;
    double v = 0, sign = 1;
    const Char* p = pstr;
    const Char* const pend = pstr + len;
    if (*p == '-')
    {
        sign = -1;
        ++p;
    }
    else
    {
        if (*p == '+') ++p;
    }
    for (; p < pend && *p != '.' && *p != ','; ++p)
    {
        if (!SGMLCharIter<Char>::IsDigit(*p))
            return false;
        v *= 10;
        v += (*p - '0');
    }
    if (p < pend && (*p == '.' || *p == ','))
    {
        ++p;
        double frac = 0;
        for (; p < pend; ++p)
        {
            if (!SGMLCharIter<Char>::IsDigit(*p))
                return false;
            frac += (*p - '0');
            frac *= double(0.1);
        }
        v += frac;
    }
    *pdestVal = (float)(v * sign);
    return true;
}

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    struct HTMLImageTagInfo : public NewOverrideBase<74>
    {
        Ptr<ImageDesc>  pTextImageDesc;
        StringDH        Url;
        StringDH        Id;
        unsigned        Width, Height;
        int             VSpace, HSpace;
        unsigned        ParaId;
        enum
        {
            Align_BaseLine,
            Align_Right,
            Align_Left
        };
        UByte        Alignment;

        HTMLImageTagInfo(MemoryHeap* pheap) : Url(pheap), Id(pheap), Width(0), Height(0),
            VSpace(0), HSpace(0), ParaId(~0u), Alignment(Align_BaseLine) {}
    };

    typedef ArrayDH<HTMLImageTagInfo>           HTMLImageTagInfoArray;
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

private:
    void EnsureTermNull();
public:
    UPInt GetLength() const;

    void SetDefaultTextFormat(const TextFormat& defaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat& defaultParagraphFmt);

    const TextFormat*          GetDefaultTextFormat() const
    { return pDefaultTextFormat; }
    const ParagraphFormat* GetDefaultParagraphFormat() const
    { return pDefaultParagraphFormat; }

    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const char* putf8String, UPInt stringSize = ~UPInt(0),
        NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt AppendString(const char* putf8String, UPInt stringSize,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    UPInt AppendString(const char* putf8String, UPInt stringSize,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt)
    {
        return AppendString(putf8String, stringSize, NLP_ReplaceCRLF, pdefTextFmt, pdefParaFmt);
    }
    UPInt AppendString(const wchar_t* pstr, UPInt length,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    UPInt AppendString(const wchar_t* pstr, UPInt length,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt)
    {
        return AppendString(pstr, length, NLP_ReplaceCRLF, pdefTextFmt, pdefParaFmt);
    }

    void Remove(UPInt startPos, UPInt length);

    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    const char*   NewLineStr()  const { return IsNewLine0D() ? "\r" : "\n"; }

    void CheckIntegrity() const {}

private:
    template <class Char>
    bool ParseHtmlImpl(const Char* phtml, UPInt  htmlSize, HTMLImageTagInfoArray* pimgInfoArr = 0,
        bool multiline = true, bool condenseWhite = false, const StyleManagerBase* pstyleMgr = 0,
        const TextFormat* defTxtFmt = 0, const ParagraphFormat* defParaFmt = 0);

protected:
    Allocator* GetAllocator() const
    {
        if (!pTextAllocator)
        {
            MemoryHeap* pheap = Memory::GetHeapByAddress(this);
            pTextAllocator = *new(pheap) AllocatorImpl(pheap);
        }
        return (Allocator*)pTextAllocator.GetPtr();
    }

    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }

    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);

    Paragraph* Scaleform_Render_Text_StyledText_GetLastParagraph();
    Paragraph* GetLastParagraph() { return Scaleform_Render_Text_StyledText_GetLastParagraph(); }

    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
    virtual void OnTextRemoving(UPInt startPos, UPInt length);
    virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnParagraphRemoving(const Paragraph& para);
    virtual void OnDocumentChanged();
protected:
    mutable Ptr<AllocatorImpl>  pTextAllocator;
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

enum HTMLElementsEnum
{
    GFxHTML_A,
    GFxHTML_B,
    GFxHTML_BR,
    GFxHTML_FONT,
    GFxHTML_I,
    GFxHTML_IMG,
    GFxHTML_LI,
    GFxHTML_P,
    GFxHTML_SPAN,
    GFxHTML_TAB,
    GFxHTML_TEXTFORMAT,
    GFxHTML_U,

    GFxHTML_ALIGN,
    GFxHTML_ALPHA,
    GFxHTML_BASELINE,
    GFxHTML_BLOCKINDENT,
    GFxHTML_CLASS,
    GFxHTML_COLOR,
    GFxHTML_FACE,
    GFxHTML_HEIGHT,
    GFxHTML_HREF,
    GFxHTML_HSPACE,
    GFxHTML_ID,
    GFxHTML_INDENT,
    GFxHTML_KERNING,
    GFxHTML_LEADING,
    GFxHTML_LEFTMARGIN,
    GFxHTML_LETTERSPACING,
    GFxHTML_RIGHTMARGIN,
    GFxHTML_SRC,
    GFxHTML_SIZE,
    GFxHTML_TARGET,
    GFxHTML_TABSTOPS,
    GFxHTML_VSPACE,
    GFxHTML_WIDTH,

    GFxHTML_LEFT,
    GFxHTML_RIGHT,
    GFxHTML_CENTER,
    GFxHTML_JUSTIFY
};

struct SGMLElementDesc
{
    const char*         ElemName;
    HTMLElementsEnum    ElemId;
    bool                ReqEndElement;
    bool                EmptyElement;

    template <class Char>
    struct Comparable
    {
        const Char* Str;
        UPInt       Size;

        Comparable(const Char* p, UPInt sz):Str(p), Size(sz) {}
    };

    template <class Char>
    struct Comparator
    {
        static int Compare(const SGMLElementDesc& p1, const Comparable<Char>& p2)
        {
            return -SGMLCharIter<Char>::StrCompare(p2.Str, p1.ElemName, p2.Size);
        }
        static int Less(const SGMLElementDesc& p1, const Comparable<Char>& p2)
        {
            return (-SGMLCharIter<Char>::StrCompare(p2.Str, p1.ElemName, p2.Size)) < 0;
        }
    };
    template <class Char>
    static const SGMLElementDesc* FindElem
        (const Char* lookForElemName, UPInt nameSize, const SGMLElementDesc* ptable, UPInt  tableSize)
    {
        Comparable<Char> e(lookForElemName, nameSize);
        UPInt i = Alg::LowerBoundSliced(ptable, 0, tableSize, e, Comparator<Char>::Less);
        if (i < tableSize && Comparator<Char>::Compare(ptable[i], e) == 0)
        {
            return &ptable[i];
        }
        return 0;
    }
};

template <class Char>
struct SGMLStackElemDesc
{
    const Char*                 pElemName;
    UPInt                       ElemNameSize;
    const SGMLElementDesc*   pElemDesc;
    UPInt                       StartPos;
    TextFormat               TextFmt;
    ParagraphFormat      ParaFmt;

    SGMLStackElemDesc()
        : pElemName(0),ElemNameSize(0), pElemDesc(0), TextFmt(Memory::GetHeapByAddress(&pElemName))
    { }
    SGMLStackElemDesc(MemoryHeap* pheap, const Char* pname, UPInt sz, const SGMLElementDesc* pelemDesc, UPInt startPos)
        : pElemName(pname), ElemNameSize(sz), pElemDesc(pelemDesc), StartPos(startPos),
          TextFmt(pheap)
    { }
};

}}}

extern const Scaleform::Render::Text::SGMLElementDesc Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_elementsTable[13];
extern const Scaleform::Render::Text::SGMLElementDesc Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_attributesTable[27];

namespace Scaleform { namespace Render { namespace Text {

typedef wchar_t Char;

// src: PC_PDB_2019 0x1423e0eb0
template <>
bool StyledText::ParseHtmlImpl<wchar_t>(const Char* phtml,
                                  UPInt htmlSize,
                                  StyledText::HTMLImageTagInfoArray* pimgInfoArr,
                                  bool multiline,
                                  bool condenseWhite,
                                  const StyleManagerBase* pstyleMgr,
                                  const TextFormat* defTxtFmt, const ParagraphFormat* defParaFmt)
{
    const SGMLElementDesc* const elementsTable = Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_elementsTable;
    const UPInt elementsTableSize = sizeof(Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_elementsTable)/sizeof(Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_elementsTable[0]);
    const SGMLElementDesc* const attributesTable = Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_attributesTable;
    const UPInt attributesTableSize = sizeof(Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_attributesTable)/sizeof(Scaleform_Render_Text_StyledText_ParseHtmlImpl_wchar_t_attributesTable[0]);

    if (htmlSize == 0)
    {
        EnsureTermNull();
        CheckIntegrity();
        return false;
    }

    MemoryHeap* pheap = Memory::GetHeapByAddress(this);

    ArrayDH<SGMLStackElemDesc<Char> > elementsStack(pheap);

    SGMLParser<Char> parser(pheap, phtml, htmlSize);
    if (condenseWhite)
        parser.SetCondenseWhite();

    int type;
    Paragraph* pcurPara = 0;
    const SGMLElementDesc* plastElemDesc = 0;
    int p_elem_is_opened = 0;

    TextFormat defaultTextFmt        = (defTxtFmt)  ? *defTxtFmt  : *GetDefaultTextFormat();
    ParagraphFormat defaultParaFmt   = (defParaFmt) ? *defParaFmt : *GetDefaultParagraphFormat();

    TextFormat lastFormat = defaultTextFmt;

    defaultTextFmt.SetUrl("");

    while((type = parser.GetNext()) != SGMLPS_FINISHED && type != SGMLPS_ERROR)
    {
        switch(type)
        {
        case SGMLPS_START_ELEMENT:
            {
                const Char* elemName;
                UPInt elemLen;

                parser.ParseStartElement(&elemName, &elemLen);

                const SGMLElementDesc* pelemDesc = SGMLElementDesc::FindElem<Char>
                    (elemName, elemLen, elementsTable, elementsTableSize);
                plastElemDesc = pelemDesc;

                int prevStackIndex = int(elementsStack.GetSize()-1);

                if (pelemDesc && pelemDesc->EmptyElement)
                {
                    switch(pelemDesc->ElemId)
                    {
                    case GFxHTML_BR:
                        if (multiline)
                            AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                        break;
                    case GFxHTML_TAB:
                        AppendString("\t", 1);
                        break;
                    case GFxHTML_IMG:
                        {
                            if (pimgInfoArr)
                            {
                                const Char* pattrName;
                                UPInt      attrSz;
                                pimgInfoArr->PushBack(HTMLImageTagInfo(pheap));
                                HTMLImageTagInfo&  imgInfo = (*pimgInfoArr)[pimgInfoArr->GetSize() - 1];
                                pcurPara = GetLastParagraph();
                                if (pcurPara == 0)
                                    pcurPara = AppendNewParagraph(&defaultParaFmt);
                                TextFormat imgCharFmt(defaultTextFmt);
                                imgInfo.ParaId = pcurPara->GetId();
                                while(parser.GetNextAttribute(&pattrName, &attrSz))
                                {
                                    const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                        (pattrName, attrSz, attributesTable, attributesTableSize);
                                    if (pattrDesc)
                                    {
                                        const Char* pattrVal;
                                        UPInt      attrValSz;
                                        if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                        {
                                            switch(pattrDesc->ElemId)
                                            {
                                            case GFxHTML_SRC:
                                                imgInfo.Url.AppendString(pattrVal, attrValSz);
                                                break;
                                            case GFxHTML_ID:
                                                imgInfo.Id.AppendString(pattrVal, attrValSz);
                                                break;
                                            case GFxHTML_ALIGN:
                                                pattrDesc = SGMLElementDesc::FindElem<Char>
                                                    (pattrVal, attrValSz, attributesTable, attributesTableSize);
                                                if (pattrDesc)
                                                {
                                                    switch(pattrDesc->ElemId)
                                                    {
                                                    case GFxHTML_LEFT:
                                                        imgInfo.Alignment = HTMLImageTagInfo::Align_Left;
                                                        break;
                                                    case GFxHTML_RIGHT:
                                                        imgInfo.Alignment = HTMLImageTagInfo::Align_Right;
                                                        break;
                                                    case GFxHTML_BASELINE:
                                                        imgInfo.Alignment = HTMLImageTagInfo::Align_BaseLine;
                                                        break;
                                                    default: break;
                                                    }
                                                }
                                                break;
                                            case GFxHTML_WIDTH:
                                                {
                                                    int v;
                                                    if (parser.ParseInt(&v, pattrVal, attrValSz) && v >= 0)
                                                    {
                                                        imgInfo.Width = PixelsToFixp((unsigned)v);
                                                    }
                                                }
                                                break;
                                            case GFxHTML_HEIGHT:
                                                {
                                                    int v;
                                                    if (parser.ParseInt(&v, pattrVal, attrValSz) && v >= 0)
                                                    {
                                                        imgInfo.Height = PixelsToFixp((unsigned)v);
                                                    }
                                                }
                                                break;
                                            case GFxHTML_VSPACE:
                                                {
                                                    int v;
                                                    if (parser.ParseInt(&v, pattrVal, attrValSz))
                                                    {
                                                        imgInfo.VSpace = PixelsToFixp(v);
                                                    }
                                                }
                                                break;
                                            case GFxHTML_HSPACE:
                                                {
                                                    int v;
                                                    if (parser.ParseInt(&v, pattrVal, attrValSz))
                                                    {
                                                        imgInfo.HSpace = PixelsToFixp(v);
                                                    }
                                                }
                                                break;
                                            default: break;
                                            }
                                        }
                                    }
                                }
                                Ptr<HTMLImageTagDesc> ptextImageDesc = *new(MemAddressPtr(this)) HTMLImageTagDesc;
                                imgCharFmt.SetImageDesc(ptextImageDesc);
                                ptextImageDesc->ScreenWidth     = (float)imgInfo.Width;
                                ptextImageDesc->ScreenHeight    = (float)imgInfo.Height;
                                ptextImageDesc->VSpace          = imgInfo.VSpace;
                                ptextImageDesc->HSpace          = imgInfo.HSpace;
                                ptextImageDesc->Url             = imgInfo.Url;
                                ptextImageDesc->Id              = imgInfo.Id;
                                ptextImageDesc->Alignment       = imgInfo.Alignment;
                                imgInfo.pTextImageDesc = ptextImageDesc;
                                TextFormat* ptextFmt;
                                const ParagraphFormat* pparaFmt;
                                if (prevStackIndex >= 0)
                                {
                                    ptextFmt = &elementsStack[prevStackIndex].TextFmt;
                                    pparaFmt = &elementsStack[prevStackIndex].ParaFmt;
                                }
                                else
                                {
                                    ptextFmt = &defaultTextFmt;
                                    pparaFmt = &defaultParaFmt;
                                }
                                if (ptextFmt->IsUrlSet())
                                    imgCharFmt.SetUrl(ptextFmt->GetUrl());
                                AppendString(" ", 1, &imgCharFmt, pparaFmt);
                                ptextFmt->SetImageDesc(0);
                                lastFormat.SetImageDesc(0);
                                SetDefaultTextFormat(*ptextFmt);
                            }
                        }
                        break;
                    default: break;
                    }
                }
                else
                {
                    UPInt curPos = GetLength();
                    elementsStack.PushBack(SGMLStackElemDesc<Char>(pheap, elemName, elemLen, pelemDesc, 0));
                    SGMLStackElemDesc<Char>& stackElem = elementsStack[elementsStack.GetSize()-1];
                    stackElem.StartPos = curPos;
                    if (prevStackIndex >= 0)
                    {
                        stackElem.TextFmt = elementsStack[prevStackIndex].TextFmt;
                        stackElem.ParaFmt = elementsStack[prevStackIndex].ParaFmt;
                    }
                    else
                    {
                        stackElem.TextFmt = defaultTextFmt;
                        stackElem.ParaFmt = defaultParaFmt;
                    }

                    if (!pelemDesc)
                    {
                        if (pstyleMgr)
                        {
                            const Style* pstyle =
                                pstyleMgr->GetStyle(StyleManagerBase::CSS_Tag, elemName, elemLen);
                            if (pstyle)
                            {
                                stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->mParagraphFormat);
                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                            }
                        }
                    }
                    else
                    {
                        switch(pelemDesc->ElemId)
                        {
                        case GFxHTML_A:
                            const Char* pattrName;
                            UPInt      attrSz;
                            while(parser.GetNextAttribute(&pattrName, &attrSz))
                            {
                                const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                    (pattrName, attrSz, attributesTable, attributesTableSize);
                                if (pattrDesc)
                                {
                                    const Char* pattrVal;
                                    UPInt       attrValSz;
                                    if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                    {
                                        switch(pattrDesc->ElemId)
                                        {
                                        case GFxHTML_HREF:
                                            stackElem.TextFmt.SetUrl(pattrVal, attrValSz);
                                            SetMayHaveUrl();
                                            break;
                                        default: break;
                                        }
                                    }
                                }
                            }
                            if (pstyleMgr)
                            {
                                const Style* pstyle =
                                    pstyleMgr->GetStyle(StyleManagerBase::CSS_Tag, "a");
                                if (pstyle)
                                {
                                    stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                }
                                if (stackElem.TextFmt.IsUrlSet())
                                {
                                    const Style* pstyle =
                                        pstyleMgr->GetStyle(StyleManagerBase::CSS_Tag, "a:link");
                                    if (pstyle)
                                    {
                                        stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                    }
                                }
                            }
                            break;
                        case GFxHTML_LI:
                        {
                            stackElem.ParaFmt.SetBullet();
                            pcurPara = GetLastParagraph();
                            if (pcurPara == 0)
                                pcurPara = AppendNewParagraph(&stackElem.ParaFmt);
                            else if (pcurPara->GetLength() == 0)
                                pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                            else
                            {
                                if (multiline)
                                    AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                                pcurPara = GetLastParagraph();
                                pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                            }
                            if (pstyleMgr)
                            {
                                const Style* pstyle =
                                    pstyleMgr->GetStyle(StyleManagerBase::CSS_Tag, elemName, elemLen);
                                if (pstyle)
                                {
                                    stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->mParagraphFormat);
                                    stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                    pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                                }
                            }
                            break;
                        }
                        case GFxHTML_P:
                        {
                            if ((pcurPara = GetLastParagraph()) == 0)
                            {
                                pcurPara = AppendNewParagraph(&defaultParaFmt);
                            }
                            else if (p_elem_is_opened)
                            {
                                if (multiline)
                                    AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                                pcurPara = GetLastParagraph();
                            }
                            if (pstyleMgr)
                            {
                                const Style* pstyle =
                                    pstyleMgr->GetStyle(StyleManagerBase::CSS_Tag, elemName, elemLen);
                                if (pstyle)
                                {
                                    stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->mParagraphFormat);
                                    stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                }
                            }

                            const Char* pattrName;
                            UPInt       attrSz;
                            while(parser.GetNextAttribute(&pattrName, &attrSz))
                            {
                                const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                    (pattrName, attrSz, attributesTable, attributesTableSize);
                                if (pattrDesc)
                                {
                                    const Char* pattrVal;
                                    UPInt       attrValSz;
                                    if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                    {
                                        switch(pattrDesc->ElemId)
                                        {
                                        case GFxHTML_CLASS:
                                            {
                                                if (pstyleMgr)
                                                {
                                                    const Style* pstyle =
                                                        pstyleMgr->GetStyle(StyleManagerBase::CSS_Class, pattrVal, attrValSz);
                                                    if (pstyle)
                                                    {
                                                        stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->mParagraphFormat);
                                                        stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                                    }
                                                }
                                            }
                                            break;
                                        case GFxHTML_ALIGN:
                                            {
                                                pattrDesc = SGMLElementDesc::FindElem<Char>
                                                    (pattrVal, attrValSz, attributesTable, attributesTableSize);
                                                if (pattrDesc)
                                                {
                                                    switch(pattrDesc->ElemId)
                                                    {
                                                    case GFxHTML_LEFT:
                                                        stackElem.ParaFmt.SetAlignment(ParagraphFormat::Align_Left);
                                                        break;
                                                    case GFxHTML_RIGHT:
                                                        stackElem.ParaFmt.SetAlignment(ParagraphFormat::Align_Right);
                                                        break;
                                                    case GFxHTML_CENTER:
                                                        stackElem.ParaFmt.SetAlignment(ParagraphFormat::Align_Center);
                                                        break;
                                                    case GFxHTML_JUSTIFY:
                                                        stackElem.ParaFmt.SetAlignment(ParagraphFormat::Align_Justify);
                                                        break;
                                                    default: break;
                                                    }
                                                }
                                            }
                                            break;
                                        default: break;
                                        }
                                    }
                                }
                            }
                            if (pcurPara->GetLength() == 0)
                                pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                            ++p_elem_is_opened;
                            break;
                        }
                        case GFxHTML_B:
                            stackElem.TextFmt.SetBold(true);
                            break;
                        case GFxHTML_I:
                            stackElem.TextFmt.SetItalic(true);
                            break;
                        case GFxHTML_U:
                            stackElem.TextFmt.SetUnderline(true);
                            break;
                        case GFxHTML_FONT:
                            {
                                const Char* pattrName;
                                UPInt       attrSz;
                                while(parser.GetNextAttribute(&pattrName, &attrSz))
                                {
                                    const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                        (pattrName, attrSz, attributesTable, attributesTableSize);
                                    if (pattrDesc)
                                    {
                                        const Char* pattrVal;
                                        UPInt       attrValSz;
                                        if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                        {
                                            switch(pattrDesc->ElemId)
                                            {
                                            case GFxHTML_COLOR:
                                                if (*pattrVal == '#')
                                                {
                                                    UInt32 color;
                                                    if (parser.ParseHexInt(&color, pattrVal+1, attrValSz-1))
                                                    {
                                                        stackElem.TextFmt.SetColor32(color);
                                                    }
                                                }
                                                break;
                                            case GFxHTML_FACE:
                                                stackElem.TextFmt.SetFontList(pattrVal, attrValSz);
                                                break;
                                            case GFxHTML_SIZE:
                                                int sz;
                                                if (parser.ParseInt(&sz, pattrVal, attrValSz) && sz >= 0)
                                                {
                                                    stackElem.TextFmt.SetFontSize((float)sz);
                                                }
                                                break;
                                            case GFxHTML_KERNING:
                                                int kern;
                                                if (parser.ParseInt(&kern, pattrVal, attrValSz) && kern >= 0)
                                                {
                                                    if (kern)
                                                        stackElem.TextFmt.SetKerning();
                                                    else
                                                        stackElem.TextFmt.ClearKerning();
                                                }
                                                break;
                                            case GFxHTML_LETTERSPACING:
                                                float ls;
                                                if (parser.ParseFloat(&ls, pattrVal, attrValSz))
                                                {
                                                    stackElem.TextFmt.SetLetterSpacing(ls);
                                                }
                                                break;
                                            case GFxHTML_ALPHA:
                                                if (*pattrVal == '#')
                                                {
                                                    UInt32 alpha;
                                                    if (parser.ParseHexInt(&alpha, pattrVal+1, attrValSz-1))
                                                    {
                                                        stackElem.TextFmt.SetAlpha(UInt8(alpha));
                                                    }
                                                }
                                                break;
                                            default: break;
                                            }
                                        }
                                    }
                                }
                                lastFormat = stackElem.TextFmt;
                            }

                            break;
                        case GFxHTML_TEXTFORMAT:
                            {
                                const Char* pattrName;
                                UPInt       attrSz;
                                while(parser.GetNextAttribute(&pattrName, &attrSz))
                                {
                                    const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                        (pattrName, attrSz, attributesTable, attributesTableSize);
                                    if (pattrDesc)
                                    {
                                        const Char* pattrVal;
                                        UPInt       attrValSz;
                                        if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                        {
                                            switch(pattrDesc->ElemId)
                                            {
                                            case GFxHTML_INDENT:
                                                {
                                                    int indent;
                                                    if (parser.ParseInt(&indent, pattrVal, attrValSz))
                                                    {
                                                        stackElem.ParaFmt.SetIndent(indent);
                                                    }
                                                    break;
                                                }
                                            case GFxHTML_BLOCKINDENT:
                                                {
                                                    int indent;
                                                    if (parser.ParseInt(&indent, pattrVal, attrValSz) && indent >= 0)
                                                    {
                                                        stackElem.ParaFmt.SetBlockIndent((unsigned)indent);
                                                    }
                                                    break;
                                                }
                                            case GFxHTML_LEADING:
                                                {
                                                    int leading;
                                                    if (parser.ParseInt(&leading, pattrVal, attrValSz))
                                                    {
                                                        stackElem.ParaFmt.SetLeading(leading);
                                                    }
                                                    break;
                                                }
                                            case GFxHTML_LEFTMARGIN:
                                                {
                                                    int margin;
                                                    if (parser.ParseInt(&margin, pattrVal, attrValSz) && margin >= 0)
                                                    {
                                                        stackElem.ParaFmt.SetLeftMargin((unsigned)margin);
                                                    }
                                                    break;
                                                }
                                            case GFxHTML_RIGHTMARGIN:
                                                {
                                                    int margin;
                                                    if (parser.ParseInt(&margin, pattrVal, attrValSz) && margin >= 0)
                                                    {
                                                        stackElem.ParaFmt.SetRightMargin((unsigned)margin);
                                                    }
                                                    break;
                                                }
                                            case GFxHTML_TABSTOPS:
                                                {
                                                    UPInt i = 0;
                                                    while(i < attrValSz && SGMLCharIter<Char>::IsSpace(pattrVal[i]))
                                                        ++i;
                                                    if (pattrVal[i] == '[')
                                                        ++i;
                                                    unsigned n = 1;
                                                    UPInt j;
                                                    for (j = i; j < attrValSz && pattrVal[j] != ']'; ++j)
                                                    {
                                                        if (pattrVal[j] == ',')
                                                            ++n;
                                                    }
                                                    stackElem.ParaFmt.SetTabStopsNum(n);
                                                    unsigned idx = 0;
                                                    for (j = i; j < attrValSz && pattrVal[j] != ']'; )
                                                    {
                                                        unsigned v = 0;
                                                        for (; j < attrValSz && SGMLCharIter<Char>::IsDigit(pattrVal[j]); ++j)
                                                        {
                                                            v *= 10;
                                                            v += (pattrVal[j] - '0');
                                                        }
                                                        while(j < attrValSz && SGMLCharIter<Char>::IsSpace(pattrVal[j]))
                                                            ++j;
                                                        stackElem.ParaFmt.SetTabStopsElement(idx, v);
                                                        ++idx;
                                                        if (pattrVal[j] == ',')
                                                        {
                                                            ++j;
                                                            while(j < attrValSz && SGMLCharIter<Char>::IsSpace(pattrVal[j]))
                                                                ++j;
                                                        }
                                                    }
                                                }
                                                break;
                                            default: break;
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        case GFxHTML_SPAN:
                            {
                                const Char* pattrName;
                                UPInt       attrSz;
                                while(parser.GetNextAttribute(&pattrName, &attrSz))
                                {
                                    const SGMLElementDesc* pattrDesc = SGMLElementDesc::FindElem<Char>
                                        (pattrName, attrSz, attributesTable, attributesTableSize);
                                    if (pattrDesc)
                                    {
                                        const Char* pattrVal;
                                        UPInt       attrValSz;
                                        if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                        {
                                            switch(pattrDesc->ElemId)
                                            {
                                                case GFxHTML_CLASS:
                                                    if (pstyleMgr)
                                                    {
                                                        const Style* pstyle =
                                                            pstyleMgr->GetStyle(StyleManagerBase::CSS_Class, pattrVal, attrValSz);
                                                        if (pstyle)
                                                        {
                                                            stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->mTextFormat);
                                                            lastFormat = stackElem.TextFmt;
                                                        }
                                                    }
                                                    break;
                                                default: break;
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        default: break;
                        }
                    }
                    lastFormat = stackElem.TextFmt;
                }
            }
            break;
        case SGMLPS_CONTENT:
            {
                const Char* content;
                UPInt  contentSize;
                if (parser.ParseContent(&content, &contentSize))
                {
                    if (contentSize > 0)
                    {
                        pcurPara = GetLastParagraph();
                        UPInt paraLen = (pcurPara) ? pcurPara->GetLength() : 0;
                        if (!condenseWhite || contentSize > 1 || content[0] != ' ' || paraLen > 0)
                        {
                            if (elementsStack.GetSize() > 0)
                            {
                                SGMLStackElemDesc<Char>& stackElem = elementsStack[elementsStack.GetSize()-1];
                                AppendString(content, contentSize, &stackElem.TextFmt, &stackElem.ParaFmt);
                                lastFormat = stackElem.TextFmt;
                            }
                            else
                            {
                                AppendString(content, contentSize, &defaultTextFmt, &defaultParaFmt);
                                lastFormat = defaultTextFmt;
                            }
                        }
                    }
                }
            }
            break;
        case SGMLPS_END_ELEMENT:
        case SGMLPS_EMPTY_ELEMENT_FINISHED:
            {
                const Char* elemName = 0;
                UPInt  elemLen       = 0;

                UPInt startPos;
                const SGMLStackElemDesc<Char>* pstackElem = 0;
                if (type == SGMLPS_END_ELEMENT)
                {
                    if (elementsStack.GetSize() > 0)
                        pstackElem = &elementsStack[elementsStack.GetSize()-1];
                    parser.ParseEndElement(&elemName, &elemLen);
                }
                else
                {
                    if (plastElemDesc)
                    {
                        if (plastElemDesc->EmptyElement)
                            break;
                    }
                    if (elementsStack.GetSize() > 0)
                    {
                        pstackElem = &elementsStack[elementsStack.GetSize()-1];
                        elemName = pstackElem->pElemName;
                        elemLen  = pstackElem->ElemNameSize;
                    }
                    else
                        break;
                }
                if (pstackElem)
                {
                    if (parser.StrCompare(elemName, elemLen, pstackElem->pElemName, pstackElem->ElemNameSize) != 0)
                    {
                        const SGMLElementDesc* pelemDesc = SGMLElementDesc::FindElem<Char>
                            (elemName, elemLen, elementsTable, elementsTableSize);
                        if (pelemDesc && p_elem_is_opened && (pelemDesc->ElemId == GFxHTML_P || pelemDesc->ElemId == GFxHTML_LI))
                        {
                            while(elementsStack.GetSize() > 0)
                            {
                                const SGMLStackElemDesc<Char>& stackElem = elementsStack[elementsStack.GetSize()-1];
                                if (stackElem.pElemDesc && pelemDesc->ElemId == stackElem.pElemDesc->ElemId)
                                    break;
                                elementsStack.PopBack();
                            }
                            if (elementsStack.GetSize() > 0)
                                pstackElem = &elementsStack[elementsStack.GetSize()-1];
                            else
                                break;
                        }
                        else
                            break;
                    }
                    bool isDisplaySet = pstackElem->ParaFmt.IsDisplaySet();
                    ParagraphFormat::DisplayType display = pstackElem->ParaFmt.GetDisplay();
                    plastElemDesc = pstackElem->pElemDesc;
                    startPos = pstackElem->StartPos;
                    elementsStack.PopBack();

                    if (plastElemDesc)
                    {
                        switch(plastElemDesc->ElemId)
                        {
                        case GFxHTML_P:
                            --p_elem_is_opened;
                            if (type == SGMLPS_EMPTY_ELEMENT_FINISHED)
                                break;
                        case GFxHTML_LI:
                            if (multiline)
                                AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                            break;
                        default: break;
                        }
                    }
                    else
                    {
                        if (pstyleMgr)
                        {
                            if (isDisplaySet)
                            {
                                switch(display)
                                {
                                case ParagraphFormat::Display_Block:
                                    if (multiline)
                                        AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                                    break;
                                case ParagraphFormat::Display_None:
                                    {
                                    UPInt curPos = GetLength();
                                    if (multiline)
                                    {
                                        AppendString(NewLineStr(), 1, &lastFormat, &defaultParaFmt);
                                    }
                                    Remove(startPos, curPos - startPos);
                                    break;
                                    }
                                default:;
                                }
                            }

                        }
                    }
                }
                else
                {
                    break;
                }
            }
            break;
        default: break;
        }
    }
    if (elementsStack.GetSize() > 0)
    {
        SGMLStackElemDesc<Char>& stackElem = elementsStack[elementsStack.GetSize()-1];
        SetDefaultTextFormat(stackElem.TextFmt);
        SetDefaultParagraphFormat(stackElem.ParaFmt);
        lastFormat = stackElem.TextFmt;
    }
    else
    {
        SetDefaultTextFormat(defaultTextFmt);
        SetDefaultParagraphFormat(defaultParaFmt);
    }
    EnsureTermNull();

    Paragraph* ppara = GetLastParagraph();
    if (ppara && ppara->GetLength() == 0)
    {
        ParagraphsIterator paraIter = Paragraphs.Last();
        while(!paraIter.IsFinished())
        {
            Paragraph* pcurPara = paraIter->GetPtr();
            if (pcurPara->GetLength() <= 1)
            {
                pcurPara->SetTextFormat(GetAllocator(), lastFormat, 0, ~UPInt(0));
            }
            else
                break;
            --paraIter;
        }
    }

    CheckIntegrity();
    return true;
}

}}} // Scaleform::Render::Text
