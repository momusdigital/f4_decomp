// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp, FontDataCompactedSwf::Read (line 1078) and Normalizer (line 925)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// Library templates and inline helpers copied (not #included) from:
//   Src/GFx/GFx_Stream.h (Stream::ReadU8/ReadU16/ReadU32/ReadS16/Tell/EnsureBufferSize/EnsureBufferSize1)
//   Src/Kernel/SF_Array.h (ArrayDefaultPolicy, ArrayDataBase incl. the real Reserve body, ArrayData, ArrayBase, Array)
//   Src/Kernel/SF_Allocator.h (AllocatorBaseGH, ConstructorMov, AllocatorGH), Src/Kernel/SF_Memory.h (Memory)
//   Src/Kernel/SF_String.h (String, DataDesc, the anonymous union and DataDescUnion member for member)
//   Src/Kernel/SF_RefCount.h (RefCountImplCore), Src/Render/Render_Types2D.h (RectData, Rect)
//   Src/GFx/GFx_ShapeSwf.h (ConstShapeNoStyles), Src/Render/Render_ShapeDataDefs.h (ShapePosInfo)
// src: PC_PDB_2019 0x14230d9b0
inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}

#include <intrin.h>

namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long SPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;

class MemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(UPInt size, const struct AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* memory);
    virtual void v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// Kernel/SF_String.h:60-184 (union and DataDescUnion copied member for member, SF_String.h:120-127)
class String
{
public:
    struct DataDesc
    {
        UPInt   Size;
        long    RefCount;
        char    Data[1];

        void    Release()
        {
            if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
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

    String();
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};

struct AllocInfo
{
    unsigned StatId;
    inline AllocInfo() : StatId(2) {}
    inline AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
};

// Kernel/SF_Memory.h
class Memory
{
public:
    static inline void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static inline void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static inline void  Free(void* p) { return Scaleform_Memory_pGlobalHeap->Free(p); }
};

// Kernel/SF_Array.h
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }

    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Kernel/SF_Allocator.h
template<int SID>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};

template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID = 2> struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     SelfType;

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
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, 0, 0);
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0);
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

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    typedef ArrayData    <T, Allocator, SizePolicy>     SelfType;

    ArrayData()
        : BaseType() { }

    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;

    ArrayBase()
        : Data() {}

    UPInt   GetSize()       const       { return Data.Size;  }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};

template<class T, int SID=2, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >       BaseType;
    Array() : BaseType() {}
};

template<class T, int PageShift, int PtrsPerPage, int StatId> class ArrayPagedLH_POD
{
    char data[40];
};

template<class T> class Ptr;

// Kernel/SF_RefCount.h:67-80 (RefCount is volatile in the library, SF_RefCount.h:70)
class RefCountImplCore
{
protected:
    volatile int RefCount;
public:
    inline RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

namespace Render {

// Render/Render_Types2D.h:335-341, 829-836 (SF_SIMD_ALIGN is __declspec(align(16)), SF_SIMD_SSE.h:27)
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};
typedef Rect<float> RectF;

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_MaxCoord = 6
};

enum PathEdgeType
{
    Edge_EndPath = 0,
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_MaxCoord = 6
};

class Font
{
public:
    virtual ~Font();
    int      RefCount;
    int      pad4;
    float    Ascent, Descent, Leading;
    unsigned Flags;
    char     pad[0x38 - 0x20];

    enum FontFlags
    {
        FF_Italic = 0x0001, FF_Bold = 0x0002,
        FF_CodePage_Mask = 0x0300, FF_CodePage_Unicode = 0x0000, FF_CodePage_Ansi = 0x0100, FF_CodePage_ShiftJis = 0x0200,
        FF_GlyphShapesStripped = 0x1000, FF_HasLayout = 0x2000, FF_WideCodes = 0x4000
    };
    inline bool IsItalic() const { return (Flags & FF_Italic) != 0; }
    inline bool IsBold() const { return (Flags & FF_Bold) != 0; }
    inline FontFlags GetCodePage() const { return (FontFlags)(Flags & FF_CodePage_Mask); }
    inline bool AreWideCodes() const { return (Flags & FF_WideCodes) != 0; }
    inline void SetItalic(bool v = true) { (v) ? Flags |= FF_Italic : Flags &= ~FF_Italic; }
    inline void SetBold(bool v = true) { (v) ? Flags |= FF_Bold : Flags &= ~FF_Bold; }
    inline void SetCodePage(FontFlags codePage) { Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask); }
    inline void SetGlyphShapesStripped() { Flags |= FF_GlyphShapesStripped; }
    inline void SetHasLayout(bool v = true) { (v) ? Flags |= FF_HasLayout : Flags &= ~FF_HasLayout; }
    inline void SetWideCodes(bool v = true) { (v) ? Flags |= FF_WideCodes : Flags &= ~FF_WideCodes; }
};

class ShapeDataInterface : public RefCountImplCore
{
public:
    virtual unsigned GetFillStyleCount() const = 0;
};

}

namespace GFx {

enum TagType { Tag_DefineShape2 = 22, Tag_DefineFont2 = 48, Tag_DefineFont3 = 75 };

struct TagInfo
{
    TagType TagType;
    int     TagOffset;
    int     TagLength;
    int     TagDataOffset;
};

class Stream;

template<class T> class LogBase
{
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;
    bool     ResyncFile;
    UByte*   pBuffer;
    unsigned BufferSize;

    unsigned ReadUInt(unsigned bitcount);
    bool ReadStringWithLength(String* pstr);
    bool IsVerboseParse() const;
    int  GetTagEndPosition();
    void SetPosition(int pos);
    void ReadRect(Render::RectF* prect);
private:
    bool PopulateBuffer(int size);     // private in the library (GFx_Stream.h)
    bool PopulateBuffer1();
public:

    inline void Align() { UnusedBits = 0; }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:221 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize-(int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:223 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize-(int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:91 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:93 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
        Pos += sizeof(UInt16);
        return val;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:95 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline UInt32 ReadU32()
    {
        EnsureBufferSize(sizeof(UInt32));
        UInt32 val = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos+1])<<8) |
                     (UInt32(pBuffer[Pos+2])<<16) | (UInt32(pBuffer[Pos+3])<<24);
        Pos += sizeof(UInt32);
        return val;
    }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:94 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline SInt16 ReadS16() { return (SInt16) ReadU16(); }
    // SF_INLINE in the library: Src/GFx/GFx_Stream.h:107 (SF_INLINE is __forceinline on MSVC, Kernel/SF_Types.h:388)
    __forceinline int Tell() { return FilePos - DataSize + Pos; }
};

class LoadProcess;

class PathAllocator
{
public:
    char pad[0x18];
    PathAllocator(unsigned pageSize = 8192);
    ~PathAllocator();
    void Clear();
};

class ShapeDataBase : public Render::ShapeDataInterface
{
public:
    const UByte* Paths;
    UByte        Flags;
    inline ShapeDataBase() : Paths(0), Flags(0) {}
    virtual unsigned GetStartingPos() const { return 0; }
    virtual Render::ShapePathType ReadPathInfo(Render::ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual Render::PathEdgeType ReadEdge(Render::ShapePosInfo* pos, float* coord) const;
    virtual bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle) = 0;
};

class ConstShapeNoStyles : public ShapeDataBase
{
public:
    inline ConstShapeNoStyles() {}
    virtual unsigned GetFillStyleCount() const { return 0; }
    virtual bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
};

class FontCompactorParams
{
public:
    char     pad[0x18];
    unsigned NominalSize;
    bool     MergeContours;
    inline unsigned GetNominalSize() const { return NominalSize; }
    inline bool NeedMergeContours() const { return MergeContours; }
};

struct LoadStatesInner { char pad[0x40]; FontCompactorParams* pFontCompactorParams; };
struct LoadStates { char pad[0x10]; LoadStatesInner* pInner; };

class LoadProcess
{
public:
    char        pad0[0x18];
    LoadStates* pLoadStates;
    char        pad1[0x50 - 0x20];
    char        ProcessInfoStream[0x418 - 0x50];
    Stream*     pAltStream;

    inline Stream* GetStream() { return pAltStream ? pAltStream : (Stream*)ProcessInfoStream; }
    inline bool IsLoadingFontShapes() const { return true; }
    inline LoadStates* GetLoadStates() const { return pLoadStates; }
};

class FontCompactor
{
public:
    void* body[33];   // 0x108 bytes after the vtable pointer; pointer-typed so the object is not a /GS buffer
    typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;
    FontCompactor(ContainerType& data);
    virtual ~FontCompactor();
    void StartFont(const char* name, unsigned flags, unsigned nominalSize, int ascent, int descent, int leading);
    void StartGlyph();
    void MoveTo(SInt16 x, SInt16 y);
    void LineTo(SInt16 x, SInt16 y);
    void QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay);
    void EndGlyph(bool mergeContours);
    void AssignGlyphCode(unsigned glyphIndex, unsigned glyphCode);
    void AssignGlyphAdvance(unsigned glyphIndex, int advanceX);
    void AddKerningPair(unsigned char1, unsigned char2, int adjustment);
    void UpdateMetrics(int ascent, int descent, int leading);
    void EndFont();
};

template<class ContainerType> class CompactedFont
{
public:
    char data[88];
    unsigned AcquireFont(unsigned startPos);
};

struct Normalizer
{
    enum { FontHeight = 1024 };
    inline Normalizer(unsigned nominalSize) : NominalSize(nominalSize) {}
    template<typename T>
    inline T denorm(T v) const { return v * T(NominalSize) / FontHeight; }
    unsigned NominalSize;
};

class FontDataCompactedSwf : public Render::Font
{
public:
    typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;
    ContainerType Container;
    CompactedFont<ContainerType> CompactedFontValue;
    unsigned NumGlyphs;

    void Read(LoadProcess* p, const TagInfo& tagInfo);
};

void FontDataCompactedSwf::Read(LoadProcess* p, const TagInfo& tagInfo)
{
    Stream * pin = p->GetStream();
    bool        isLoadingFontShapes = p->IsLoadingFontShapes();

    if ((tagInfo.TagType == Tag_DefineFont2) || (tagInfo.TagType == Tag_DefineFont3))
    {
        unsigned nominalSize = p->GetLoadStates()->pInner->pFontCompactorParams->GetNominalSize();
        bool mergeContours = p->GetLoadStates()->pInner->pFontCompactorParams->NeedMergeContours();
        FontCompactor compactor(Container);

        if (tagInfo.TagType == Tag_DefineFont2)
            pin->LogParse("reading DefineFont2: ");
        else
            pin->LogParse("reading DefineFont3: ");

        bool    hasLayout = (pin->ReadUInt(1) != 0);
        SetHasLayout(hasLayout);

        bool shiftJisFlag        = (pin->ReadUInt(1) != 0);
        bool pixelAlignedChars   = (pin->ReadUInt(1) != 0);
        bool ansiFlag            = (pin->ReadUInt(1) != 0);

        if (shiftJisFlag)  SetCodePage(FF_CodePage_ShiftJis);
        else if (ansiFlag) SetCodePage(FF_CodePage_Ansi);
        else               SetCodePage(FF_CodePage_Unicode);

        (void)pixelAlignedChars;

        bool    wideOffsets = (pin->ReadUInt(1) != 0);
        SetWideCodes(pin->ReadUInt(1) != 0);
        SetItalic(pin->ReadUInt(1) != 0);
        SetBold(pin->ReadUInt(1) != 0);
        UByte   langCode = pin->ReadU8();

        String name;
        pin->ReadStringWithLength(&name);

        NumGlyphs = pin->ReadU16();

        if (pin->IsVerboseParse())
        {
            pin->LogParse("  Name = %s, %d glyphs\n", name.ToCStr() ? name.ToCStr() : "(none)", NumGlyphs);

            const char* pcodePage = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
                pcodePage = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
                pcodePage = "ANSI";

            pin->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n",
                (int)hasLayout, pcodePage, IsItalic(), IsBold());
            pin->LogParse("  LangCode = %d\n", langCode);
        }

        int tableBase = pin->Tell();

        Array<int>    offsets;
        int fontCodeOffset;

        int offsetsCount = NumGlyphs;
        if (NumGlyphs > 0)
        {
            unsigned off0 = (wideOffsets) ? (unsigned)pin->ReadU32() : (unsigned)pin->ReadU16();
            if (off0 == 0)
            {
                isLoadingFontShapes = false;
                offsetsCount = 0;
            }
            else
                offsets.PushBack(off0);
        }
        if (wideOffsets)
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU32());
            }
            fontCodeOffset = pin->ReadU32();
        }
        else
        {
            for (int i = 1; i < offsetsCount; i++)
            {
                offsets.PushBack(pin->ReadU16());
            }
            fontCodeOffset = pin->ReadU16();
        }

        compactor.StartFont(name.ToCStr(), Flags, nominalSize, 0, 0, 0);
        Normalizer n(nominalSize);

        if (isLoadingFontShapes)
        {
            TagType fontGlyphShapeTag = (tagInfo.TagType == Tag_DefineFont2) ?
                                            Tag_DefineShape2 : tagInfo.TagType;

            AllocInfo allocInfo(0x102, 0, 0);
            void* pmem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(PathAllocator), &allocInfo);
            PathAllocator* ppathAllocator = pmem ? new (pmem) PathAllocator : 0;

            for (unsigned i = 0; i < NumGlyphs; i++)
            {
                int newPos = tableBase + offsets[i];
                pin->SetPosition(newPos);

                SPInt shapeDataLen;
                if (i + 1 < NumGlyphs)
                    shapeDataLen = offsets[i + 1] - offsets[i];
                else
                    shapeDataLen = fontCodeOffset - offsets[i];

                compactor.StartGlyph();
                ConstShapeNoStyles s;

                s.Read(p, fontGlyphShapeTag, (unsigned)shapeDataLen, false);

                Render::ShapePosInfo pos(s.GetStartingPos());
                Render::ShapePathType pathType;
                float coord[Render::Edge_MaxCoord];
                unsigned styles[3];

                while((pathType = s.ReadPathInfo(&pos, coord, styles)) != Render::Shape_EndShape)
                {
                    if (pathType == Render::Shape_NewLayer)
                        continue;

                    compactor.MoveTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]));

                    Render::PathEdgeType edgeType;
                    while((edgeType = s.ReadEdge(&pos, coord)) != Render::Edge_EndPath)
                    {
                        if(edgeType == Render::Edge_LineTo)
                        {
                            compactor.LineTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]));
                        }
                        else if(edgeType == Render::Edge_QuadTo)
                        {
                            compactor.QuadTo((SInt16)n.denorm(coord[0]),(SInt16)n.denorm(coord[1]),
                                (SInt16)n.denorm(coord[2]),(SInt16)n.denorm(coord[3]));
                        }
                    }
                }

                compactor.EndGlyph(mergeContours);

                ppathAllocator->Clear();
            }

            if (ppathAllocator)
            {
                ppathAllocator->~PathAllocator();
                Scaleform_Memory_pGlobalHeap->Free(ppathAllocator);
            }

            int currentPosition = pin->Tell();
            if (fontCodeOffset + tableBase != currentPosition)
            {
                return;
            }
        }
        else
        {
            int newPos = tableBase + fontCodeOffset;
            if (newPos >= pin->GetTagEndPosition())
            {
                return;
            }

            pin->SetPosition(newPos);
            SetGlyphShapesStripped();
        }

        pin->LogParse("reading code table at offset %d\n", pin->Tell());

        if (AreWideCodes())
        {
            for (UPInt i = 0, n = NumGlyphs; i < n; i++)
                compactor.AssignGlyphCode((unsigned)i, pin->ReadU16());
        }
        else
        {
            for (UPInt i = 0, n = NumGlyphs; i < n; i++)
                compactor.AssignGlyphCode((unsigned)i, pin->ReadU8());
        }

        if (hasLayout)
        {
            float sfactor = (tagInfo.TagType == Tag_DefineFont3) ? 1.0f / 20.0f : 1.0f;

            Ascent = (float) pin->ReadS16() * sfactor;
            Descent = (float) pin->ReadS16() * sfactor;
            Leading = (float) pin->ReadS16() * sfactor;

            compactor.UpdateMetrics(n.denorm((int)Ascent),n.denorm((int)Descent),n.denorm((int)Leading));

            if (pin->IsVerboseParse())
            {
                pin->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n",
                    (int)Ascent, (int)Descent, (int)Leading);
            }

            for (UPInt i = 0, k = NumGlyphs; i < k; i++)
                compactor.AssignGlyphAdvance((unsigned)i,n.denorm((int)(pin->ReadU16() * sfactor)));

            Render::RectF  dummyRect;
            {for (UPInt i = 0, k = NumGlyphs; i < k; i++)
            {
                pin->ReadRect(&dummyRect);
            }}

            int kerningCount = pin->ReadU16();
            if (pin->IsVerboseParse())
            {
                pin->LogParse("  KerningCount = %d\n", (int)kerningCount);
            }
            {for (int i = 0; i < kerningCount; i++)
            {
                UInt16  char0, char1;
                if (AreWideCodes())
                {
                    char0 = pin->ReadU16();
                    char1 = pin->ReadU16();
                }
                else
                {
                    char0 = pin->ReadU8();
                    char1 = pin->ReadU8();
                }
                float   adjustment = (float) pin->ReadS16() * sfactor;

                if (pin->IsVerboseParse())
                    pin->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)char0, (int)char1, (int)adjustment);

                compactor.AddKerningPair(char0, char1, n.denorm((int)adjustment));
            }}
        }
        compactor.EndFont();
        CompactedFontValue.AcquireFont(0);
    }
}

}}
