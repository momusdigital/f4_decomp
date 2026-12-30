// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::GetHtml(StringBuffer*)
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, Text_Core.h (Paragraph, FormatRunIterator, TextFormat, ParagraphFormat)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h, SF_StackMemPool.h (Format, MsgFormat::FormatD1, StackMemPool)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Range.h, SF_Array.h, SF_String.h, SF_RefCount.h
// The unions are the library's own: String's pData/HeapTypeBits pair and DataDescUnion (SF_String.h),
// MsgFormat::Sink::SinkDataType and MsgFormat::fmt_value (SF_MsgFormat.h).
// FormatRunIterator::operator* is defined out of class without 'inline', as in Text_StyledText.cpp.
// src: PC_PDB_2019 0x14227aae0

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef __int64 SInt64;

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
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory {
public:
    static void* Alloc(UPInt size, UPInt align) { return Scaleform_Memory_pGlobalHeap->Alloc(size, align); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align) { return heap->Alloc(size, align); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
class NewOverrideBase {
public:
    void operator delete(void* p) { Memory::Free(p); }
};

class RefCountNTSImplCore {
public:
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
    void operator delete(void* p) { Memory::Free(p); }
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

        static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
        UPInt   GetSize() const         { return Size & ~GetLengthFlagBit() ; }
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

public:
    struct InitStruct
    {
        virtual ~InitStruct() { }
        virtual void InitString(char* pbuffer, UPInt size) const = 0;
    };

    const char* ToCStr() const          { return GetData()->Data; }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    bool        IsEmpty() const         { return GetSize() == 0; }
    UPInt       GetLength() const;
};

class StringLH : public String
{
};

class StringDH : public String
{
    MemoryHeap* pHeap;
};

class StringBuffer
{
    char*       pData;
    UPInt       Size;
    UPInt       BufferSize;
    UPInt       GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;
public:
    void        operator =  (const char* str);
    void        operator += (const String& src)      { AppendString(src.ToCStr(),src.GetSize()); }
    void        operator += (const char* psrc)       { AppendString(psrc); }

    void        AppendChar(UInt32 ch);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
};

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}

    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;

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
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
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
        ValueType& operator*() const    { return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };

    Iterator Begin() { return Iterator(this); }

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH :
    public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template<class T>
class ArrayPOD
{
    T*      Data;
    UPInt   Size;
    UPInt   Capacity;
};

class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};

template <class T>
class RangeData : public Range
{
public:
    T       Data;

    T& GetData()                           { return Data; }
    const T& GetData() const               { return Data; }
};

template <class T, class Array>
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;

    RangeArrayType Ranges;

    TypedRangeData& operator[](UPInt position)             { return Ranges[position]; }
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
        ConstIterator():pArray(0), Index(-1) {}

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    ConstIterator Begin() const { return ConstIterator(*this); }
};

// ***** SF_StackMemPool.h

struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap* pheap) : pHeap(pheap) {}

    void* Alloc(UPInt nbytes, UPInt align)
    {
        return pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align);
    }

private:
    MemoryHeap*    pHeap;
};

template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
public:
    void* Alloc(UPInt nbytes)
    {
        void* tmpBuffPtr = 0;

        if (nbytes <= BuffSize)
        {
            // Allocate in Buffer.
            tmpBuffPtr = BuffPtr;

            BuffPtr = AlignMem(BuffPtr + nbytes);
            const UPInt curSize = BuffPtr - Buff;
            BuffSize = buff_max_size > curSize ? buff_max_size - curSize : 0;
        } else
        {
            // Allocate in heap.
            tmpBuffPtr = AFP::Alloc(nbytes, align);
        }

        return tmpBuffPtr;
    }

private:
    static
    char* AlignMem(char* offset)
    {
        return reinterpret_cast<char*>(A + ((reinterpret_cast<UPInt>(offset) - 1) & ~(A - 1)));
    }

private:
    enum { buff_max_size = N, align = A };

    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};

} // Scaleform

template <UPInt N, UPInt A>
inline
void* operator new (UPInt nbytes, Scaleform::StackMemPool<N, A>& pool)
{
    return pool.Alloc(nbytes);
}

template <UPInt N, UPInt A>
inline
void operator delete (void* p, Scaleform::StackMemPool<N, A>& pool)
{
}

namespace Scaleform {

// ***** SF_MsgFormat.h

template <typename T> struct FmtInfo;

class MsgFormat;

class FmtResource
{
public:
    virtual ~FmtResource();
};

class Formatter : public FmtResource
{
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

class StrFormatter : public Formatter
{
public:
    StrFormatter(MsgFormat& f, const char* v);
    StrFormatter(MsgFormat& f, const StringDataPtr& v);
    StrFormatter(MsgFormat& f, const String& v);

private:
    const StringDataPtr    Value;
};

class BoolFormatter : public Formatter
{
public:
    BoolFormatter(MsgFormat& f, bool v);

private:
    bool            Value:1;
    bool            SwitchStmt:1;
    StringDataPtr   result;
};

class NumericBase
{
protected:
    unsigned Precision:5;
    unsigned Width:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    bool     BlankPrefix:1;
    bool     AlignLeft:1;
    bool     SharpSign:1;

    char*    ValueStr;
};

class LongFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    LongFormatter(MsgFormat& f, int v);
    LongFormatter(MsgFormat& f, unsigned int v);

    LongFormatter(MsgFormat& f, long v);
    LongFormatter(MsgFormat& f, unsigned long v);

    virtual void        InitString(char* pbuffer, UPInt size) const;

private:
    unsigned        Base:5;
    const bool      SignedValue:1;
    bool            IsLongLong:1;

    const SInt64    Value;
    char            Buff[29];
};

class DoubleFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    enum PresentationType { FmtDecimal, FmtScientific, FmtSignificant };

    DoubleFormatter(MsgFormat& f, double v);

    virtual void        InitString(char* pbuffer, UPInt size) const;

private:
    PresentationType    Type;
    const double        Value;
    UPInt               Len;

    char                Buff[347 + 1];
};

template <> struct FmtInfo<String>        { typedef StrFormatter formatter; };
template <> struct FmtInfo<StringLH>      { typedef StrFormatter formatter; };
template <> struct FmtInfo<bool>          { typedef BoolFormatter formatter; };
template <> struct FmtInfo<int>           { typedef LongFormatter formatter; };
template <> struct FmtInfo<unsigned int>  { typedef LongFormatter formatter; };
template <> struct FmtInfo<long>          { typedef LongFormatter formatter; };
template <> struct FmtInfo<unsigned long> { typedef LongFormatter formatter; };
template <> struct FmtInfo<float>         { typedef DoubleFormatter formatter; };
template <> struct FmtInfo<double>        { typedef DoubleFormatter formatter; };

class LocaleProvider;

class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
        friend class MsgFormat;

    public:
        Sink(String& str)
            : Type(tStr), SinkData(str) {}
        Sink(StringBuffer& buffer)
            : Type(tStrBuffer), SinkData(buffer) {}
        Sink(const StringDataPtr& strData)
            : Type(tDataPtr), SinkData(strData) {}

    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};

        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };

        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }

        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };

        DataType            Type;
        SinkDataType        SinkData;
    };

public:
    MsgFormat(const Sink& r);
    ~MsgFormat();

public:
    typedef UInt8 ArgNumType;
    typedef StackMemPool<> MemoryPoolType;

    void Parse(const char* fmt);

    MemoryPoolType& GetMemoryPool()
    {
        return MemPool;
    }

    UPInt GetStrSize() const
    {
        return StrSize;
    }

public:
    template <typename T>
    void FormatD1(const T& v)
    {
        while (NextFormatter())
        {
            Bind(new (GetMemoryPool()) typename FmtInfo<T>::formatter(*this, v), true);
        }

        ++FirstArgNum;
    }

    void FinishFormatD();

private:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

private:
    bool NextFormatter();
    void Bind(Formatter* formatter, const bool allocated);

    virtual void InitString(char* pbuffer, UPInt size) const;

private:
    template <typename T, UPInt SS = 8, class DA = ArrayPOD<T> >
    class StackArray
    {
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;

    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;

    DataType                Data;
    MemoryPoolType          MemPool;
};

template <typename T1>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1
    )
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template <typename T1, typename T2>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1,
    const T2& v2
    )
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

namespace Render {

class Image;

struct __declspec(align(16)) Matrix2F
{
    float M[2][4];
};

namespace Text {

template <typename T> T FixpToPixels(T x) { return T((x) / T(20.)); }
template <> inline float  FixpToPixels(float x)  { return x * 0.05f; }

class Allocator;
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
    ~TextFormat();

    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }

    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }

    UInt32 GetColor32() const     { return ColorV; }
    UInt8 GetAlpha() const  { return UInt8((ColorV >> 24) & 0xFF); }

    float GetLetterSpacing() const             { return FixpToPixels(LetterSpacing); }
    float GetFontSize() const       { return FixpToPixels((float)FontSize); }

    const String& GetFontList() const;

    HTMLImageTagDesc* GetImageDesc() const { return (IsImageDescSet()) ? pImageDesc : 0; }

    const String& GetUrl() const    { return Url; }

    bool IsFontSizeSet() const  { return (PresentMask & PresentMask_FontSize) != 0; }
    bool IsFontListSet() const  { return (PresentMask & PresentMask_FontList) != 0; }
    bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    bool IsColorSet() const     { return (PresentMask & PresentMask_Color) != 0; }
    bool IsAlphaSet() const     { return (PresentMask & PresentMask_Alpha) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }

    bool IsHTMLFontTagSame(const TextFormat& fmt) const;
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
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }

    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }

    unsigned GetBlockIndent() const        { return BlockIndent; }
    bool IsBlockIndentSet() const      { return (PresentMask & PresentMask_BlockIndent) != 0; }

    int  GetIndent() const        { return Indent; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }

    int  GetLeading() const        { return Leading; }
    bool IsLeadingSet() const      { return (PresentMask & PresentMask_Leading) != 0; }

    unsigned GetLeftMargin() const        { return LeftMargin; }
    bool IsLeftMarginSet() const      { return (PresentMask & PresentMask_LeftMargin) != 0; }

    unsigned GetRightMargin() const        { return RightMargin; }
    bool IsRightMarginSet() const      { return (PresentMask & PresentMask_RightMargin) != 0; }

    const unsigned* GetTabStops(unsigned* pnum) const;
    bool IsTabStopsSet() const      { return (PresentMask & PresentMask_TabStops) != 0; }
};

class Paragraph : public NewOverrideBase<74>
{
    friend class StyledText;

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;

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
        UPInt GetLength() const;
        const wchar_t* GetCharPtrAt(UPInt pos) const;
    };

public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;

        StyledTextRun():pText(0), Index(0), Length(0) {}

        StyledTextRun& Set(const wchar_t* ptext, SPInt index, UPInt len, TextFormat* pfmt)
        {
            pText   = ptext;
            Index   = index;
            Length  = len;
            pFormat = pfmt;
            return *this;
        }
    };

    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;

        UPInt                               CurTextIndex;
    public:
        FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle);

        inline bool IsFinished() const  { return CurTextIndex >= pText->GetSize(); }

        const StyledTextRun& operator* ();
        void operator++();
    };

    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }

    FormatRunIterator GetIterator() const;

    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }

    bool HasTermNull() const;

private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

    struct HTMLImageTagInfo
    {
        enum
        {
            Align_BaseLine,
            Align_Right,
            Align_Left
        };
    };

    enum
    {
        RTFlags_MayHaveUrl      = 0x1,
        RTFlags_NewLine0D       = 0x2
    };

    StringBuffer& GetHtml(StringBuffer*) const;

    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }

    ParagraphsIterator GetParagraphIterator() const { return const_cast<StyledText*>(this)->Paragraphs.Begin(); }

protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    UByte                   RTFlags;
};

inline const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}

inline Paragraph::FormatRunIterator Paragraph::GetIterator() const
{
    return FormatRunIterator(FormatInfo, Text);
}

inline bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}

inline UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}

inline Paragraph::FormatRunIterator::FormatRunIterator(const TextFormatArrayType& fmts, const TextBuffer& textHandle)
:   pFormatInfo(&fmts), FormatIterator(fmts.Begin()), pText(&textHandle),
    CurTextIndex(0)
{
}

const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator* ()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < (UPInt)fmtRange.Index)
        {
            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex,
                                   CurTextIndex, fmtRange.Index - CurTextIndex, 0);
        }
        else
        {
            return PlaceHolder.Set(pText->ToWStr() + fmtRange.Index,
                fmtRange.Index, fmtRange.Length, fmtRange.GetData());
        }
    }
    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, 0);
}

inline void Paragraph::FormatRunIterator::operator++()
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

StringBuffer& StyledText::GetHtml(StringBuffer* strBuf) const
{
    StringBuffer& retStr = *strBuf;
    retStr = "";
    ParagraphsIterator paraIter = GetParagraphIterator();
    for(UPInt np = 0, nn = Paragraphs.GetSize(); !paraIter.IsFinished(); ++paraIter, ++np)
    {
        Paragraph* ppara = *paraIter;
        if (np + 1 == nn && ppara->GetLength() == 0)
        {
            // this is the last empty paragraph - ignore it
            continue;
        }
        retStr += "<TEXTFORMAT";
        const ParagraphFormat& paraFormat = *ppara->GetFormat();
        if (paraFormat.IsIndentSet())
            Format(retStr, " INDENT=\"{0}\"", paraFormat.GetIndent());
        if (paraFormat.IsBlockIndentSet())
            Format(retStr, " BLOCKINDENT=\"{0}\"", paraFormat.GetBlockIndent());
        if (paraFormat.IsLeftMarginSet())
            Format(retStr, " LEFTMARGIN=\"{0}\"", paraFormat.GetLeftMargin());
        if (paraFormat.IsRightMarginSet())
            Format(retStr, " RIGHTMARGIN=\"{0}\"", paraFormat.GetRightMargin());
        if (paraFormat.IsLeadingSet())
            Format(retStr, " LEADING=\"{0}\"", paraFormat.GetLeading());
        if (paraFormat.IsTabStopsSet())
        {
            retStr += " TABSTOPS=\"";
            unsigned n;
            const unsigned *ptabStops = paraFormat.GetTabStops(&n);
            for (unsigned i = 0; i < n; ++i)
                Format(retStr, "{0:sw:,:}{1}", i > 0, ptabStops[i]);
            retStr += "\"";
        }
        retStr += "><";
        if (!paraFormat.IsBullet())
            retStr += "P";
        else
            retStr += "LI";
        retStr += " ALIGN=\"";
        switch(paraFormat.GetAlignment())
        {
        case ParagraphFormat::Align_Left: retStr += "LEFT"; break;
        case ParagraphFormat::Align_Right: retStr += "RIGHT"; break;
        case ParagraphFormat::Align_Center: retStr += "CENTER"; break;
        case ParagraphFormat::Align_Justify: retStr += "JUSTIFY"; break;
        }
        retStr += "\">";
        Paragraph::FormatRunIterator it = ppara->GetIterator();
        Ptr<TextFormat> pprevFmt;
        bool fontTagOpened = false;
        for(; !it.IsFinished(); ++it)
        {
            const Paragraph::StyledTextRun& run = *it;
            bool isImageTag = false;

            if (run.pFormat)
            {
                Ptr<HTMLImageTagDesc> pimage = run.pFormat->GetImageDesc();
                if (pimage)
                {
                    isImageTag = true;
                    if (run.pFormat->IsUrlSet())
                        Format(retStr, "<A HREF=\"{0}\">", run.pFormat->GetUrl());
                    retStr += "<IMG SRC=\"";

                    retStr += pimage->Url;
                    retStr += "\"";
                    if (pimage->ScreenWidth > 0)
                        Format(retStr, " WIDTH=\"{0}\"", (int)FixpToPixels(pimage->ScreenWidth));
                    if (pimage->ScreenHeight > 0)
                        Format(retStr, " HEIGHT=\"{0}\"", (int)FixpToPixels(pimage->ScreenHeight));
                    if (pimage->VSpace != 0)
                        Format(retStr, " VSPACE=\"{0}\"", (int)FixpToPixels(pimage->VSpace));
                    if (pimage->HSpace != 0)
                        Format(retStr, " HSPACE=\"{0}\"", (int)FixpToPixels(pimage->HSpace));
                    if (!pimage->Id.IsEmpty())
                        Format(retStr, " ID=\"{0}\"", pimage->Id);
                    retStr += " ALIGN=\"";
                    switch(pimage->Alignment)
                    {
                    case StyledText::HTMLImageTagInfo::Align_Left:
                        retStr += "left";
                        break;
                    case StyledText::HTMLImageTagInfo::Align_Right:
                        retStr += "right";
                        break;
                    case StyledText::HTMLImageTagInfo::Align_BaseLine:
                        retStr += "baseline";
                        break;
                    default: break;
                    }
                    retStr += "\">";

                    if (run.pFormat->IsUrlSet())
                        retStr += "</A>";
                }
                else
                {
                    if (fontTagOpened && pprevFmt && !pprevFmt->IsHTMLFontTagSame(*run.pFormat))
                    {
                        retStr += "</FONT>";
                        fontTagOpened = false;
                    }

                    if (!fontTagOpened)
                    {
                        retStr += "<FONT";
                        if (run.pFormat->IsFontListSet())
                            Format(retStr, " FACE=\"{0}\"", run.pFormat->GetFontList());
                        if (run.pFormat->IsFontSizeSet())
                            Format(retStr, " SIZE=\"{0}\"", (unsigned)run.pFormat->GetFontSize());
                        if (run.pFormat->IsColorSet())
                            Format(retStr, " COLOR=\"#{0:X:.6}\"", (run.pFormat->GetColor32() & 0xFFFFFFu));
                        if (run.pFormat->IsLetterSpacingSet())
                            Format(retStr, " LETTERSPACING=\"{0}\"", run.pFormat->GetLetterSpacing());
                        if (run.pFormat->IsAlphaSet())
                            Format(retStr, " ALPHA=\"#{0:X:.2}\"", (run.pFormat->GetAlpha() & 0xFFu));

                        Format(retStr, " KERNING=\"{0:sw:1:0}\"", run.pFormat->IsKerning());

                        retStr += ">";
                        fontTagOpened = true;
                    }

                    if (run.pFormat->IsUrlSet())
                        Format(retStr, "<A HREF=\"{0}\">", run.pFormat->GetUrl());

                    if (run.pFormat->IsBold())
                        retStr += "<B>";
                    if (run.pFormat->IsItalic())
                        retStr += "<I>";
                    if (run.pFormat->IsUnderline())
                        retStr += "<U>";
                    pprevFmt = run.pFormat;
                }
            }
            if (!isImageTag)
            {
                for (UPInt i = 0; i < run.Length; ++i)
                {
                    if (run.pText[i] == NewLineChar() || run.pText[i] == '\0')
                        continue;
                    switch(run.pText[i])
                    {
                    case '<': retStr += "&lt;"; break;
                    case '>': retStr += "&gt;"; break;
                    case '&': retStr += "&amp;"; break;
                    case '\"': retStr += "&quot;"; break;
                    case '\'': retStr += "&apos;"; break;
                    case 160: retStr += "&nbsp;"; break;
                    default: retStr.AppendChar(run.pText[i]);
                    }
                }
                if (run.pFormat)
                {
                    if (run.pFormat->IsUnderline())
                        retStr += "</U>";
                    if (run.pFormat->IsItalic())
                        retStr += "</I>";
                    if (run.pFormat->IsBold())
                        retStr += "</B>";
                    if (run.pFormat->IsUrlSet())
                        retStr += "</A>";
                }
            }
        }
        if (fontTagOpened)
        {
            retStr += "</FONT>";
            fontTagOpened = false;
        }

        retStr += "</";
        if (!paraFormat.IsBullet())
            retStr += "P";
        else
            retStr += "LI";
        retStr += "></TEXTFORMAT>";
    }
    return *strBuf;
}

}}} // Scaleform::Render::Text
