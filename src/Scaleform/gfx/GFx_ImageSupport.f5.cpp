// Functions of Scaleform/gfx/GFx_ImageSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142302410  Scaleform/gfx/GFx_ImageSupport.cpp:593
#pragma push_macro("SF_ASSERT")
#pragma push_macro("SF_FREE")
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:592 (MemoryBufferZlibImage::Decode),
//      with the unit's own static decoder scaffolding (GFx_ImageSupport.cpp:46-553: the
//      GFx_UndoPremultiplyTable, UndoPremultiplyAlphaScanline, the anonymous-namespace Params
//      struct and the five ZlibDecode* functions) and the library inline members it emits
//      (MemoryFile ctor, SF_File.h:512; Ptr<File>, SF_RefCount.h:359; String dtor, SF_String.h:181;
//      ImageScanlineBuffer, Render/ImageFiles/Render_ImageFileUtil.h:149-207; Alg::Swap, SF_Alg.h:28).
// src: PC_PDB_2019 0x142302410
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator=
//      (Kernel/SF_RefCount.h:450,457) and Alg::Swap (Kernel/SF_Alg.h:28).

#define SF_ASSERT(p)    ((void)0)

extern const char str_empty[];   // the compiler's empty-string constant ("") used for the MemoryFile path

namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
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
template<class T, class B = T> class List
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAlloc : public SysAllocBase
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
public:
    virtual ~MemoryHeap() { }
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
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void  __stdcall Free(void *p)                          { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
#define SF_FREE(p)                          Scaleform::Memory::Free((p))
namespace Scaleform {
class String
{
public:
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    struct DataDesc
    {
        UPInt   Size;
        long    RefCount;
        char    Data[1];
        UPInt   GetSize() const { return Size & ~GetLengthFlagBit(); }
        UPInt   GetLengthFlag() const { return Size & GetLengthFlagBit(); }
        static UPInt GetLengthFlagBit()     { return UPInt(1) << (sizeof(UPInt)*8 - 1); }
    };
protected:
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline HeapType    GetHeapType() const { return (HeapType) (HeapTypeBits & HT_Mask); }
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String();
    String(const char* data);
    // src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:181 (~String) with :99 (DataDesc::Release:
    //      ExchangeAdd_NoSync(&RefCount,-1)-1 == 0 frees via SF_FREE), reduced to the masked decrement.
    ~String()
    {
        DataDesc* d = (DataDesc*)((UPInt)HeapTypeBits & ~(UPInt)HT_Mask);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            SF_FREE(d);
    }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    bool        IsEmpty() const         { return GetSize() == 0; }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringLH : public String
{
};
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
public:
    typedef typename ArrayData::ValueType ValueType;
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    UPInt       GetSize() const          { return Data.Size; }
};
template<class T>
class ConstructorMov
{
};
template<int SID>
struct AllocatorBaseLH
{
};
template<class T, int SID>
struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T>
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     __forceinline RefCountImplCore() : RefCount(1) { }
     RefCountImplCore(const RefCountImplCore &) : RefCount(1) { }
     virtual ~RefCountImplCore();
     void operator = (const RefCountImplCore &) { }
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
    void    AddRef();
    void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    __forceinline RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:359 (Ptr). operator= forms are the library's own
//      (operator=(C&) SF_RefCount.h:457, operator=(C*) SF_RefCount.h:450), inline as in the header (SF_INLINE).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450,457).
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    __forceinline Ptr() : pObject(0)
    { }
    __forceinline Ptr(C &robj) : pObject(&robj) { }
    __forceinline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    __forceinline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    __forceinline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    __forceinline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline C* GetPtr() const               { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class FileConstants
{
public:
    enum SeekOps
    {
        Seek_Set        = 0,
        Seek_Cur        = 1,
        Seek_End        = 2
    };
};
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_File.h:108 (File).
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
public:
    File() { }
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual SInt64 LTell() = 0;
    virtual int GetLength() = 0;
    virtual SInt64 LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const UByte* buffer, int numBytes) = 0;
    virtual int Read(UByte* buffer, int numBytes) = 0;
    virtual int SkipBytes(int numBytes) = 0;
    virtual int BytesAvailable() = 0;
    virtual bool Flush() = 0;
    virtual int Seek(int offset, int origin = Seek_Set) = 0;
    virtual SInt64 LSeek(SInt64 offset, int origin = Seek_Set) = 0;
    virtual bool ChangeSize(int newSize) = 0;
    virtual int CopyFromStream(File* stream, int byteSize) = 0;
    virtual bool Close() = 0;
};
}
namespace Scaleform { namespace GFx {
class State : public RefCountBase<State, Stat_Default_Mem>
{
};
class ZlibSupportBase : public State
{
public:
    virtual File*   CreateZlibFile(File* in) = 0;
};
}}
namespace Scaleform {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_File.h:409 (MemoryFile). The constructor used by Decode is
//      the const char* form, SF_File.h:512; its members follow the header verbatim. The class has no
//      user-declared destructor in the header, so the destructor is implicit.
class MemoryFile : public File
{
public:
    const char* GetFilePath() { return FilePath.ToCStr(); }
    bool        IsValid()     { return Valid; }
    bool        IsWritable()  { return false; }
    bool        Flush()       { return true; }
    int         GetErrorCode() { return 0; }
    int         Tell()        { return FileIndex; }
    SInt64      LTell()       { return (SInt64)FileIndex; }
    int         GetLength()   { return FileSize; }
    SInt64      LGetLength()  { return (SInt64)FileSize; }
    bool        Close() { Valid = false; return false; }
    int         CopyFromStream(File* pstream, int byteSize)
    { (void)pstream; (void)byteSize; return 0; }
    int         Write(const UByte* pbuffer, int numBytes)
    { (void)pbuffer; (void)numBytes; return 0; }
    int         Read(UByte* pbuffer, int numBytes)
    {
        if (FileIndex + numBytes > FileSize) numBytes = FileSize - FileIndex;
        if (numBytes > 0) { ::memcpy(pbuffer, &FileData[FileIndex], numBytes); FileIndex += numBytes; }
        return numBytes;
    }
    int         SkipBytes(int numBytes)
    {
        if (FileIndex + numBytes > FileSize) numBytes = FileSize - FileIndex;
        FileIndex += numBytes;
        return numBytes;
    }
    int         BytesAvailable() { return FileSize - FileIndex; }
    int         Seek(int offset, int origin = Seek_Set)
    {
        switch (origin)
        {
        case Seek_Set: FileIndex = offset; break;
        case Seek_Cur: FileIndex += offset; break;
        case Seek_End: FileIndex = FileSize - offset; break;
        }
        return FileIndex;
    }
    SInt64      LSeek(SInt64 offset, int origin = Seek_Set)
    { return (SInt64)Seek((int)offset, origin); }
    bool        ChangeSize(int newSize) { FileSize = newSize; return true; }
    MemoryFile (const char* pfileName, const UByte *pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        FileData  = pBuffer;
        FileSize  = buffSize;
        FileIndex = 0;
        Valid     = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }
private:
    String       FilePath;
    const UByte *FileData;
    int          FileSize;
    int          FileIndex;
    bool         Valid;
};
}
namespace Scaleform {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Alg.h:28.
namespace Alg {
template <typename T> __forceinline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
}
}
namespace Scaleform { namespace Render {
class Color
{
};
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.h (Palette).
class Palette
{
};
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
class Texture;
class ImageUpdateSync;
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
public:
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall CopyScanlineDefault(UByte* pd, const UByte* ps, UPInt size,
                                               Palette* psrcColorMap, void* arg);
protected:
    Texture*           pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
template <class T>
class Size
{
public:
    // src: Scaleform GFx 4.3.28, Src/Kernel/SF_Types.h (Size<T>), memberwise copy so the assignment
    //      keeps the game's per-field 32-bit moves (SF_Types.h form: explicit copy ctor + operator=).
    Size() { }
    Size(const Size<T> &s) : Width(s.Width), Height(s.Height) { }
    const Size<T>& operator = (const Size<T> &s) { Width = s.Width; Height = s.Height; return *this; }
    T   Width;
    T   Height;
};
typedef Scaleform::Render::Size<UInt32> ImageSize;
class ImageData
{
public:
    UByte* GetScanline(unsigned y);
};
class MemoryBufferImage : public Image
{
public:
    typedef Image::CopyScanlineFunc CopyScanlineFunc;
public:
    ImageFormat     Format;
    ImageSize       Size;
    unsigned        Use;
    Scaleform::ArrayLH<UByte> FileData;
    Scaleform::StringLH       FilePath;
};
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/Render_ImageFileUtil.h:149 (ImageScanlineBufferImpl)
//      and :197 (ImageScanlineBuffer). Constructor/destructor/ConvertReadBuffer are the library's
//      out-of-line members (Render_ImageFileUtil.cpp).
class ImageScanlineBufferImpl
{
    typedef Image::CopyScanlineFunc CopyFunc;

    ImageFormat ReadFormat, ConvertSourceFormat;
    unsigned    Width;
    UByte      *pReadScanline, *pConvertScanline;
    UPInt       ReadScanlineSize, ConvertScanlineSize;
    CopyFunc    pConvertFunc;
    bool        BuffersAllocated;
public:
    ImageScanlineBufferImpl(ImageFormat readFormat,
                            unsigned width, ImageFormat convertSourceFormat,
                            UByte* tempBuffer = 0, UPInt tempBufferSize = 0);
    ~ImageScanlineBufferImpl();

    bool IsValid() const
    { return (ReadFormat != Image_None) && Width && pReadScanline; }

    UByte* GetReadBuffer() const    { return pReadScanline; }
    UPInt  GetReadSize() const      { return ReadScanlineSize; }

    void   ConvertReadBuffer(UByte* dest, Palette* pal,
                             CopyFunc copyScanline = &Image::CopyScanlineDefault,
                             void* scanlineArg = 0);
};
template<int SZ>
class ImageScanlineBuffer : public ImageScanlineBufferImpl
{
    UByte   TempBuffer[SZ];

public:
    ImageScanlineBuffer(ImageFormat readFormat, unsigned width,
        ImageFormat convertSourceFormat)
        : ImageScanlineBufferImpl(readFormat, width, convertSourceFormat,
        TempBuffer, SZ)
    { }
};
}}
namespace Scaleform { namespace GFx {
    using Scaleform::Render::ImageData;
    using Scaleform::Render::ImageSize;
    using Scaleform::Render::ImageFormat;
    using Scaleform::Render::Image;
    using Scaleform::Render::ImageScanlineBuffer;
class ZlibImageSource
{
public:
    enum SourceBitmapDataFormat
    {
        ColorMappedRGB,
        RGB16,
        RGB24,
        ColorMappedRGBA,
        RGBA
    };
};
class MemoryBufferZlibImage : public Scaleform::Render::MemoryBufferImage
{
public:
    typedef ZlibImageSource::SourceBitmapDataFormat SourceBitmapDataFormat;
protected:
    Ptr<ZlibSupportBase>    Zlib;
    UInt16                  ColorTableSize;
    SourceBitmapDataFormat  BitmapFormatId;
public:
    virtual bool Decode(ImageData* pdest, Scaleform::Render::Image::CopyScanlineFunc copyScanline, void* arg) const;
};
}}
namespace Scaleform { namespace GFx {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:46 (GFx_UndoPremultiplyTable), declared
//      here so the unit's UndoPremultiplyAlphaScanline below can name it; the game defines it at
//      0x142c4bb83 (the table literal in the image), bound by the checker's data rule.
static const UInt16 GFx_UndoPremultiplyTable[256] =
{
    65280,65280,32640,21760,16320,13056,10880, 9325, 8160, 7253, 6528, 5934, 5440, 5021, 4662, 4352,
     4080, 3840, 3626, 3435, 3264, 3108, 2967, 2838, 2720, 2611, 2510, 2417, 2331, 2251, 2176, 2105,
     2040, 1978, 1920, 1865, 1813, 1764, 1717, 1673, 1632, 1592, 1554, 1518, 1483, 1450, 1419, 1388,
     1360, 1332, 1305, 1280, 1255, 1231, 1208, 1186, 1165, 1145, 1125, 1106, 1088, 1070, 1052, 1036,
     1020, 1004,  989,  974,  960,  946,  932,  919,  906,  894,  882,  870,  858,  847,  836,  826,
      816,  805,  796,  786,  777,  768,  759,  750,  741,  733,  725,  717,  709,  701,  694,  687,
      680,  672,  666,  659,  652,  646,  640,  633,  627,  621,  615,  610,  604,  598,  593,  588,
      582,  577,  572,  567,  562,  557,  553,  548,  544,  539,  535,  530,  526,  522,  518,  514,
      510,  506,  502,  498,  494,  490,  487,  483,  480,  476,  473,  469,  466,  462,  459,  456,
      453,  450,  447,  444,  441,  438,  435,  432,  429,  426,  423,  421,  418,  415,  413,  410,
      408,  405,  402,  400,  398,  395,  393,  390,  388,  386,  384,  381,  379,  377,  375,  373,
      370,  368,  366,  364,  362,  360,  358,  356,  354,  352,  350,  349,  347,  345,  343,  341,
      340,  338,  336,  334,  333,  331,  329,  328,  326,  324,  323,  321,  320,  318,  316,  315,
      313,  312,  310,  309,  307,  306,  305,  303,  302,  300,  299,  298,  296,  295,  294,  292,
      291,  290,  288,  287,  286,  285,  283,  282,  281,  280,  278,  277,  276,  275,  274,  273,
      272,  270,  269,  268,  267,  266,  265,  264,  263,  262,  261,  260,  259,  258,  257,  256
};
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:68.
__forceinline static void    UndoPremultiplyAlpha(UByte *prgb, UByte a)
{
    unsigned undoVal = GFx_UndoPremultiplyTable[a];
    prgb[0] = UByte((undoVal * ((prgb[0] <= a) ? prgb[0] : a)) >> 8);
    prgb[1] = UByte((undoVal * ((prgb[1] <= a) ? prgb[1] : a)) >> 8);
    prgb[2] = UByte((undoVal * ((prgb[2] <= a) ? prgb[2] : a)) >> 8);
}
namespace {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:82-113 (Params).
struct Params
{
    ImageScanlineBuffer<1024*2> SourceScanline;
    ImageScanlineBuffer<1024>   AlphaScanline;

    ImageScanlineBuffer<1024*2> ScanlineWithAlpha0;
    ImageScanlineBuffer<1024*2> ScanlineWithAlpha1;
    ImageScanlineBuffer<1024*2> ScanlineWithAlpha2;
    ImageScanlineBuffer<1024*2>* ScanlineWithAlphas[3];
    ImageScanlineBuffer<1024*4> FinalScanline;
    Ptr<File>                   ZlibFile;
    void*                       Jin;
    unsigned                    Width;
    bool                        Success;

    Params(void *jin, unsigned width, ImageFormat format) :
        SourceScanline(Scaleform::Render::Image_R8G8B8, width, Scaleform::Render::Image_R8G8B8),
        AlphaScanline(Scaleform::Render::Image_A8, width, Scaleform::Render::Image_A8),
        ScanlineWithAlpha0(Scaleform::Render::Image_R8G8B8A8, width + 2, Scaleform::Render::Image_R8G8B8A8),
        ScanlineWithAlpha1(Scaleform::Render::Image_R8G8B8A8, width + 2, Scaleform::Render::Image_R8G8B8A8),
        ScanlineWithAlpha2(Scaleform::Render::Image_R8G8B8A8, width + 2, Scaleform::Render::Image_R8G8B8A8),
        FinalScanline(Scaleform::Render::Image_R8G8B8A8, width, format),
        Jin(jin),
        Width(width),
        Success(true)
    {
        ScanlineWithAlphas[0] = &ScanlineWithAlpha0; ScanlineWithAlphas[1] = &ScanlineWithAlpha1; ScanlineWithAlphas[2] = &ScanlineWithAlpha2;
        memset(ScanlineWithAlpha0.GetReadBuffer(), 0, ScanlineWithAlpha0.GetReadSize());
    }
};
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:116 (UndoPremultiplyAlphaScanline).
static void UndoPremultiplyAlphaScanline(Params& params)
{
    UByte* imgSl = params.FinalScanline.GetReadBuffer();
    const UByte* line0 = params.ScanlineWithAlphas[0]->GetReadBuffer();
    const UByte* line1 = params.ScanlineWithAlphas[1]->GetReadBuffer();
    const UByte* line2 = params.ScanlineWithAlphas[2]->GetReadBuffer();
    memcpy(imgSl, line1 + 4, params.FinalScanline.GetReadSize());
    for (unsigned x = 0; x < params.Width; ++x)
    {
        const UByte* pl1 = line1 + x * 4 + 4;
        const UByte* p5 = pl1;
        UByte* pi = imgSl + x * 4;

        if (pi[3] < 16)
        {
            const UByte* pl0 = line0 + x * 4 + 4;
            const UByte* pl2 = line2 + x * 4 + 4;
            const UByte* p1 = pl0 - 4;
            const UByte* p2 = pl0;
            const UByte* p3 = pl0 + 4;
            const UByte* p4 = pl1 - 4;
            const UByte* p6 = pl1 + 4;
            const UByte* p7 = pl2 - 4;
            const UByte* p8 = pl2;
            const UByte* p9 = pl2 + 4;

            // Calculate the weighted mean of 9 pixels. Sum(x[i] * w[i]) / Sum(w[i]);
            unsigned den = unsigned(p1[3]) + p2[3] + p3[3] + p4[3] + p5[3] + p6[3] + p7[3] + p8[3] + p9[3];
            if (den)
            {
                unsigned r = ((p1[0] + p2[0] + p3[0] + p4[0] + p5[0] + p6[0] + p7[0] + p8[0] + p9[0]) << 8) / den;
                unsigned g = ((p1[1] + p2[1] + p3[1] + p4[1] + p5[1] + p6[1] + p7[1] + p8[1] + p9[1]) << 8) / den;
                unsigned b = ((p1[2] + p2[2] + p3[2] + p4[2] + p5[2] + p6[2] + p7[2] + p8[2] + p9[2]) << 8) / den;
                pi[0] = UByte((r <= 255) ? r : 255);
                pi[1] = UByte((g <= 255) ? g : 255);
                pi[2] = UByte((b <= 255) ? b : 255);
            }
        }
        else
        {
            UndoPremultiplyAlpha(pi, pi[3]);
        }
    }
}
/// ZLIB ////
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:307. The game's decorated names of the
//      ZlibDecode* callees carry ZlibDecodeParams directly at Scaleform::GFx scope
//      (ZlibDecodeParams@12@, no ?A0x anonymous-namespace hash), so it is declared without the
//      wrapping namespace{} here (the 4.3.28 header nests it; the binary's mangling does not).
struct ZlibDecodeParams
{
    ImageFormat                             Format;
    ZlibImageSource::SourceBitmapDataFormat SrcFormat;
    ImageSize                               Size;
    Ptr<File>                               ZlibFile;
    unsigned                                ColorTableSize;
};
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:317.
// ZlibDecodeColorMapped at 0x142302b10, as called by MemoryBufferZlibImage::Decode.
static bool Scaleform_GFx_ZlibDecodeColorMapped(const ZlibDecodeParams& params, ImageData* pdest,
                                  Image::CopyScanlineFunc copyScanline, void* arg)
{
    ImageScanlineBuffer<256*3> colorMap(Scaleform::Render::Image_R8G8B8, params.ColorTableSize, Scaleform::Render::Image_R8G8B8);
    ImageScanlineBuffer<1024> sourceScanline(Scaleform::Render::Image_A8, params.Size.Width, Scaleform::Render::Image_A8);
    ImageScanlineBuffer<1024*2> finalScanline(Scaleform::Render::Image_R8G8B8, params.Size.Width, params.Format);
    int colorMapSize = (int)params.ColorTableSize*3;

    const int bytesPerPixel = 1;
    const int pitch = (params.Size.Width * bytesPerPixel + 3) & ~3;
    // read color table first
    if (params.ZlibFile->Read(colorMap.GetReadBuffer(), colorMapSize) != colorMapSize)
        return false; // read error!
    UByte* inRow = sourceScanline.GetReadBuffer();
    UByte* outRow = finalScanline.GetReadBuffer();
    UByte* colorTable = colorMap.GetReadBuffer();

    for (unsigned y = 0; y < params.Size.Height; ++y)
    {
        // read zlib scanline
        if (params.ZlibFile->Read(inRow, pitch) != pitch)
            return false; // read error!

        for (unsigned x = 0; x < params.Size.Width; ++x)
        {
            UByte   pixel = inRow[x];
            outRow[x * 3 + 0] = colorTable[pixel * 3 + 0]; // r
            outRow[x * 3 + 1] = colorTable[pixel * 3 + 1]; // g
            outRow[x * 3 + 2] = colorTable[pixel * 3 + 2]; // b
        }
        UByte* destScanline = pdest->GetScanline(y); // we read one line ahead
        finalScanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
    }
    return true;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:353.
// ZlibDecodeColorMappedAlpha at 0x142302d30, as called by MemoryBufferZlibImage::Decode.
static bool Scaleform_GFx_ZlibDecodeColorMappedAlpha(const ZlibDecodeParams& params, ImageData* pdest,
                                       Image::CopyScanlineFunc copyScanline, void* arg)
{
    ImageScanlineBuffer<256*4> colorMap(Scaleform::Render::Image_R8G8B8A8, params.ColorTableSize, Scaleform::Render::Image_R8G8B8A8);
    Params data(0, params.Size.Width, params.Format);
    unsigned finalScanlineIdx = 1;
    unsigned linesRead = 0;

    UByte* colorTable = colorMap.GetReadBuffer();
    int colorMapSize = (int)params.ColorTableSize*4;

    const int bytesPerPixel = 1;
    const int pitch = (params.Size.Width * bytesPerPixel + 3) & ~3;
    // read color table first
    if (params.ZlibFile->Read(colorMap.GetReadBuffer(), colorMapSize) != colorMapSize)
        return false; // read error!

    for (unsigned y = 0; y < params.Size.Height + 1; ++y)
    {
        UByte* fullData = data.ScanlineWithAlphas[finalScanlineIdx]->GetReadBuffer();
        fullData[0] = 0;
        fullData[params.Size.Width + 1] = 0;
        if (y < params.Size.Height)
        {
            UByte* scanline = data.AlphaScanline.GetReadBuffer();
            if (params.ZlibFile->Read(scanline, pitch) != pitch)
                return false;
            UByte* outRow = fullData + 4;
            for (unsigned x = 0; x < params.Size.Width; ++x)
            {
                UByte   pixel = scanline[x];
                outRow[x * 4 + 0] = colorTable[pixel * 4 + 0]; // r
                outRow[x * 4 + 1] = colorTable[pixel * 4 + 1]; // g
                outRow[x * 4 + 2] = colorTable[pixel * 4 + 2]; // b
                outRow[x * 4 + 3] = colorTable[pixel * 4 + 3]; // alpha
            }
        }
        else
            memset(fullData, 0, data.ScanlineWithAlphas[finalScanlineIdx]->GetReadSize());
        ++linesRead;
        if (linesRead >= 2)
        {
            // so we can undo alpha pre-multiplication here.
            // always do it for line with index 1.
            UndoPremultiplyAlphaScanline(data);

            UByte* destScanline = pdest->GetScanline(y - 1); // we read one line ahead
            data.FinalScanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
        }
        if (finalScanlineIdx == 2)
        {
            Alg::Swap(data.ScanlineWithAlphas[0], data.ScanlineWithAlphas[2]);
            Alg::Swap(data.ScanlineWithAlphas[0], data.ScanlineWithAlphas[1]);
        }
        else
            ++finalScanlineIdx;
    }
    return true;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:413.
// ZlibDecodeRGB16 at 0x142303090, as called by MemoryBufferZlibImage::Decode.
static bool Scaleform_GFx_ZlibDecodeRGB16(const ZlibDecodeParams& params, ImageData* pdest,
                            Image::CopyScanlineFunc copyScanline, void* arg)
{
    ImageScanlineBuffer<1024*2> sourceScanline(Scaleform::Render::Image_A8, params.Size.Width*2, Scaleform::Render::Image_A8);
    ImageScanlineBuffer<1024*4> finalScanline(Scaleform::Render::Image_R8G8B8A8, params.Size.Width, params.Format);

    UByte* inRow = sourceScanline.GetReadBuffer();
    const int bytesPerPixel = 2;
    const int pitch = (params.Size.Width * bytesPerPixel + 3) & ~3;
    UByte* outRow = finalScanline.GetReadBuffer();

    for (unsigned y = 0; y < params.Size.Height; ++y)
    {
        // read zlib scanline
        if (params.ZlibFile->Read(inRow, pitch) != pitch)
            return false; // read error!

        for (unsigned x = 0; x < params.Size.Width; ++x)
        {
            UInt16  pixel = inRow[x * 2] | (inRow[x * 2 + 1] << 8);

            // Format must be RGB 555.
            outRow[x * 4 + 0] = UByte( (pixel >> 7) & 0xF8 );  // red
            outRow[x * 4 + 1] = UByte( (pixel >> 2) & 0xF8 );  // green
            outRow[x * 4 + 2] = UByte( (pixel << 3) & 0xF8 );  // blue
            outRow[x * 4 + 3] = 0xff;                          // alpha
        }
        UByte* destScanline = pdest->GetScanline(y); // we read one line ahead
        finalScanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
    }
    return true;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:446.
// ZlibDecodeRGB24 at 0x142303260, as called by MemoryBufferZlibImage::Decode.
static bool Scaleform_GFx_ZlibDecodeRGB24(const ZlibDecodeParams& params, ImageData* pdest,
                            Image::CopyScanlineFunc copyScanline, void* arg)
{
    ImageScanlineBuffer<1024*4> scanline(Scaleform::Render::Image_R8G8B8A8, params.Size.Width, params.Format);

    UByte* scanlinePtr = scanline.GetReadBuffer();
    const int bytesPerPixel = 4;
    const int pitch = (params.Size.Width * bytesPerPixel + 3) & ~3;

    for (unsigned y = 0; y < params.Size.Height; ++y)
    {
        // read zlib scanline
        if (params.ZlibFile->Read(scanlinePtr, pitch) != pitch)
            return false; // read error!

        for (unsigned x = 0; x < params.Size.Width; ++x)
        {
            // Need to re-arrange ARGB into RGB.
            //UByte   a = scanlinePtr[x * 4 + 0]; // not used, reserved
            UByte   r = scanlinePtr[x * 4 + 1];
            UByte   g = scanlinePtr[x * 4 + 2];
            UByte   b = scanlinePtr[x * 4 + 3];
            scanlinePtr[x * 4 + 0] = r;
            scanlinePtr[x * 4 + 1] = g;
            scanlinePtr[x * 4 + 2] = b;
            scanlinePtr[x * 4 + 3] = 0xff;
        }
        UByte* destScanline = pdest->GetScanline(y); // we read one line ahead
        scanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
    }
    return true;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:479.
// ZlibDecodeRGBA at 0x1423033b0, as called by MemoryBufferZlibImage::Decode.
static bool Scaleform_GFx_ZlibDecodeRGBA(const ZlibDecodeParams& params, ImageData* pdest,
                           Image::CopyScanlineFunc copyScanline, void* arg)
{
    Params data(0, params.Size.Width, params.Format);
    unsigned finalScanlineIdx = 1;
    unsigned linesRead = 0;

    for (unsigned y = 0; y < params.Size.Height + 1; ++y)
    {
        UByte* fullData = data.ScanlineWithAlphas[finalScanlineIdx]->GetReadBuffer();
        fullData[0] = 0;
        fullData[params.Size.Width + 1] = 0;
        if (y < params.Size.Height)
        {
            int numBytes = params.Size.Width * 4;
            UByte* scanline = fullData + 4;
            if (params.ZlibFile->Read(scanline, numBytes) != numBytes)
                return false;
            for (unsigned x = 0; x < params.Size.Width; ++x)
            {
                // Need to re-arrange ARGB into RGBA.
                UByte   a = scanline[x * 4 + 0];
                UByte   r = scanline[x * 4 + 1];
                UByte   g = scanline[x * 4 + 2];
                UByte   b = scanline[x * 4 + 3];
                scanline[x * 4 + 0] = r;
                scanline[x * 4 + 1] = g;
                scanline[x * 4 + 2] = b;
                scanline[x * 4 + 3] = a;
            }
        }
        else
            memset(fullData, 0, data.ScanlineWithAlphas[finalScanlineIdx]->GetReadSize());
        ++linesRead;
        if (linesRead >= 2)
        {
            // so we can undo alpha pre-multiplication here.
            // always do it for line with index 1.
            UndoPremultiplyAlphaScanline(data);

            UByte* destScanline = pdest->GetScanline(y - 1); // we read one line ahead
            data.FinalScanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
        }
        if (finalScanlineIdx == 2)
        {
            Alg::Swap(data.ScanlineWithAlphas[0], data.ScanlineWithAlphas[2]);
            Alg::Swap(data.ScanlineWithAlphas[0], data.ScanlineWithAlphas[1]);
        }
        else
            ++finalScanlineIdx;
    }
    return true;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:533.
static bool ZlibDecodeHelper(const ZlibDecodeParams& params, ImageData* pdest, Image::CopyScanlineFunc copyScanline, void* arg)
{
    switch(params.SrcFormat)
    {
    case ZlibImageSource::ColorMappedRGB: // color mapped, no alpha
        return Scaleform_GFx_ZlibDecodeColorMapped(params, pdest, copyScanline, arg);
    case ZlibImageSource::ColorMappedRGBA: // color mapped with alpha
        return Scaleform_GFx_ZlibDecodeColorMappedAlpha(params, pdest, copyScanline, arg);
    case ZlibImageSource::RGB16:
        return Scaleform_GFx_ZlibDecodeRGB16(params, pdest, copyScanline, arg);
    case ZlibImageSource::RGB24:
        return Scaleform_GFx_ZlibDecodeRGB24(params, pdest, copyScanline, arg);
    case ZlibImageSource::RGBA: // rgba
        return Scaleform_GFx_ZlibDecodeRGBA(params, pdest, copyScanline, arg);
    default:
        SF_ASSERT(0);
    }
    return false;
}
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp:592 (MemoryBufferZlibImage::Decode).
bool MemoryBufferZlibImage::Decode(ImageData* pdest, Image::CopyScanlineFunc copyScanline, void* arg) const
{
    ZlibDecodeParams params;
    params.Format     = Format;
    params.SrcFormat  = BitmapFormatId;
    params.Size       = Size;
    MemoryFile mfile("", &FileData[0], (int)FileData.GetSize());
    params.ZlibFile   = *Zlib->CreateZlibFile(&mfile);
    params.ColorTableSize = ColorTableSize;
    bool rv = ZlibDecodeHelper(params, pdest, copyScanline, arg);
    params.ZlibFile   = NULL;
    return rv;
}
}}
#pragma pop_macro("SF_ASSERT")
#pragma pop_macro("SF_FREE")
