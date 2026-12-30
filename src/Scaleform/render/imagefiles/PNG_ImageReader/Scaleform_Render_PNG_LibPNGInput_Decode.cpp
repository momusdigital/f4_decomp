// src: Scaleform GFx 4.3.28 Src/Render/ImageFiles/PNG_ImageReader.cpp:249-398 (LibPNGInput::Decode, incl. the #if SF_FIX_PNG_ALPHA block at :351-396, which the game compiled in); calls libpng 1.5.13 png_* only (declarations)
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/PNG_ImageReader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142421810
#include <windows.h>
#include <setjmp.h>
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
public:
private:
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
};
class SysAllocPaged : public SysAllocBase
{
public:
protected:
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
protected:
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
};
template<class T>
class ConstructorPOD
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
template<class T>
class ConstructorCPP
{
public:
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
protected:
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    enum StandardColors
    {
        Black                   =(UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16))),
        White                   =(UInt32(((UInt32)255)|(((UInt32)255)<<8)|(((UInt32)255)<<16))),
        VeryLightGray           =(UInt32(((UInt32)224)|(((UInt32)224)<<8)|(((UInt32)224)<<16))),
        LightGray               =(UInt32(((UInt32)192)|(((UInt32)192)<<8)|(((UInt32)192)<<16))),
        Gray                    =(UInt32(((UInt32)128)|(((UInt32)128)<<8)|(((UInt32)128)<<16))),
        DarkGray                =(UInt32(((UInt32)64)|(((UInt32)64)<<8)|(((UInt32)64)<<16))),
        VeryDarkGray            =(UInt32(((UInt32)32)|(((UInt32)32)<<8)|(((UInt32)32)<<16))),
        Red                     =(UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)255)<<16))),
        LightRed                =(UInt32(((UInt32)128)|(((UInt32)128)<<8)|(((UInt32)255)<<16))),
        DarkRed                 =(UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)128)<<16))),
        VeryDarkRed             =(UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)64)<<16))),
        Green                   =(UInt32(((UInt32)0)|(((UInt32)255)<<8)|(((UInt32)0)<<16))),
        LightGreen              =(UInt32(((UInt32)128)|(((UInt32)255)<<8)|(((UInt32)128)<<16))),
        DarkGreen               =(UInt32(((UInt32)0)|(((UInt32)128)<<8)|(((UInt32)0)<<16))),
        VeryDarkGreen           =(UInt32(((UInt32)0)|(((UInt32)64)<<8)|(((UInt32)0)<<16))),
        Blue                    =(UInt32(((UInt32)255)|(((UInt32)0)<<8)|(((UInt32)0)<<16))),
        LightBlue               =(UInt32(((UInt32)255)|(((UInt32)128)<<8)|(((UInt32)128)<<16))),
        DarkBlue                =(UInt32(((UInt32)128)|(((UInt32)0)<<8)|(((UInt32)0)<<16))),
        VeryDarkBlue            =(UInt32(((UInt32)64)|(((UInt32)0)<<8)|(((UInt32)0)<<16))),
        Cyan                    =(UInt32(((UInt32)255)|(((UInt32)255)<<8)|(((UInt32)0)<<16))),
        LightCyan               =(UInt32(((UInt32)255)|(((UInt32)255)<<8)|(((UInt32)128)<<16))),
        DarkCyan                =(UInt32(((UInt32)128)|(((UInt32)128)<<8)|(((UInt32)0)<<16))),
        Magenta                 =(UInt32(((UInt32)255)|(((UInt32)0)<<8)|(((UInt32)255)<<16))),
        LightMagenta            =(UInt32(((UInt32)255)|(((UInt32)128)<<8)|(((UInt32)255)<<16))),
        DarkMagenta             =(UInt32(((UInt32)128)|(((UInt32)0)<<8)|(((UInt32)128)<<16))),
        Yellow                  =(UInt32(((UInt32)0)|(((UInt32)255)<<8)|(((UInt32)255)<<16))),
        LightYellow             =(UInt32(((UInt32)128)|(((UInt32)255)<<8)|(((UInt32)255)<<16))),
        DarkYellow              =(UInt32(((UInt32)0)|(((UInt32)128)<<8)|(((UInt32)128)<<16))),
        Purple                  =(UInt32(((UInt32)255)|(((UInt32)0)<<8)|(((UInt32)255)<<16))),
        DarkPurple              =(UInt32(((UInt32)128)|(((UInt32)0)<<8)|(((UInt32)128)<<16))),
        Pink                    =(UInt32(((UInt32)192)|(((UInt32)192)<<8)|(((UInt32)255)<<16))),
        DarkPink                =(UInt32(((UInt32)128)|(((UInt32)128)<<8)|(((UInt32)192)<<16))),
        Beige                   =(UInt32(((UInt32)128)|(((UInt32)192)<<8)|(((UInt32)255)<<16))),
        LightBeige              =(UInt32(((UInt32)192)|(((UInt32)224)<<8)|(((UInt32)255)<<16))),
        DarkBeige               =(UInt32(((UInt32)64)|(((UInt32)128)<<8)|(((UInt32)192)<<16))),
        Orange                  =(UInt32(((UInt32)0)|(((UInt32)128)<<8)|(((UInt32)255)<<16))),
        Brown                   =(UInt32(((UInt32)0)|(((UInt32)64)<<8)|(((UInt32)128)<<16))),
        LightBrown              =(UInt32(((UInt32)0)|(((UInt32)96)<<8)|(((UInt32)192)<<16))),
        DarkBrown               =(UInt32(((UInt32)0)|(((UInt32)32)<<8)|(((UInt32)64)<<16)))
    };
    enum StandardAlphas
    {
        Alpha0                  =(UInt32((UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16)))|(((UInt32)0)<<24))),
        Alpha25                 =(UInt32((UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16)))|(((UInt32)64)<<24))),
        Alpha50                 =(UInt32((UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16)))|(((UInt32)127)<<24))),
        Alpha75                 =(UInt32((UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16)))|(((UInt32)191)<<24))),
        Alpha100                =(UInt32((UInt32(((UInt32)0)|(((UInt32)0)<<8)|(((UInt32)0)<<16)))|(((UInt32)255)<<24)))
    };
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
}}
namespace Scaleform {
class RefCountImplCore
{
protected:
public:
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
{
public:
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
public:
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    __forceinline Ptr(C *pobj)
    ;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
};
template <class T>
class RectData
{
public:
};
template <class T>
class Rect : public RectData<T>
{
public:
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
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
};
}}
namespace Scaleform {
inline char* __cdecl SFstrcpy(char* dest, UPInt destsize, const char* src)
;
}
namespace Scaleform {
class FileConstants
{
public:
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
public:
    virtual const char* GetFilePath()                                                        = 0;
    virtual bool        IsValid()                                                           = 0;
    virtual int         Read(UByte *pbufer, int numBytes)                                  = 0;
private:
public:
};
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    UByte*          GetScanline(unsigned y)         { ((void)0); return pData + Pitch * y; }
};
class Palette
{
protected:
public:
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
private:
public:
    UInt32          GetWidth() const            { return pPlanes[0].Width; }
    UInt32          GetHeight() const           { return pPlanes[0].Height; }
    UByte*          GetScanline(unsigned y)         { return pPlanes[0].GetScanline(y); }
    void            SetPixelInScanline( UByte * pline, unsigned x, UInt32 color );
    Color           GetPixelInScanline( const UByte * pline, unsigned x ) const;
};
class Image;
class ImageUpdateSync
{
public:
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
};
class Image : public ImageBase
{
protected:
public:
};
class ImageSource : public ImageBase
{
public:
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandler
{
public:
};
class ImageFileReader : public ImageFileHandler
{
public:
};
template<class D, class B = ImageFileReader>
class ImageFileReader_Mixin : public B
{
public:
};
}}
namespace Scaleform { namespace Render { namespace PNG {
class Input : public NewOverrideBase<Stat_Default_Mem>
{
public:
    virtual ~Input() ;
    virtual int ReadData(void** ppData) =0;
    virtual int ReadScanline (UByte* prgbData) =0;
    virtual bool Decode(ImageFormat format, ImageData* pdest, Image::CopyScanlineFunc copyScanline, void* arg) =0;
};
}}}
namespace Scaleform { namespace Render {
class FileImageSource : public ImageSource
{
public:
protected:
};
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
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef unsigned short png_uint_16;
typedef unsigned char png_byte;
typedef size_t png_size_t;
typedef void                       * png_voidp;
typedef png_byte                   * png_bytep;
typedef const png_byte         * png_const_bytep;
typedef const char             * png_const_charp;
typedef png_byte         *  * png_bytepp;
extern "C" {
typedef struct png_info_def png_info;
typedef png_info  * png_infop;
typedef png_info  *  * png_infopp;
typedef struct png_struct_def png_struct;
typedef const png_struct  * png_const_structp;
typedef png_struct  * png_structp;
typedef void (__cdecl *png_error_ptr) (png_structp, png_const_charp);
typedef void (__cdecl *png_longjmp_ptr) (jmp_buf, int);
extern "C" void __cdecl longjmp_2(jmp_buf, int);
typedef png_struct  *  * png_structpp;
extern  int (__cdecl png_sig_cmp) (png_const_bytep sig, png_size_t start, png_size_t num_to_check);
extern  jmp_buf* (__cdecl png_set_longjmp_fn) (png_structp png_ptr, png_longjmp_ptr longjmp_fn, size_t jmp_buf_size);
extern  void (__cdecl png_read_end) (png_structp png_ptr, png_infop info_ptr);
extern  void (__cdecl png_destroy_read_struct) (png_structpp png_ptr_ptr, png_infopp info_ptr_ptr, png_infopp end_info_ptr_ptr);
}
namespace Scaleform { namespace Render { namespace PNG {
struct PngContext
{
    png_structp         png_ptr;
    png_infop           info_ptr;
    png_uint_32         width, height;
    int                 bitDepth;
    int                 colorType;
    int                 interlaceType;
    png_uint_32         ulRowBytes;
    char                errorMessage[100];
    char                filePath[256];
};
class LibPNGInput : public Input
{
private:
    PngContext Context;
    Ptr<File>  pFile;
public:
    bool IsInitialized;
    virtual int ReadData(void** ppData)
    ;
    virtual int ReadScanline (UByte* prgbData)
    ;
    LibPNGInput(File* pin);
    bool IsValid() const ;
    bool StartImage()
    ;
    bool Decode(ImageFormat format, ImageData* pdest, Image::CopyScanlineFunc copyScanline, void* arg);
};
bool LibPNGInput::Decode(ImageFormat format, ImageData* pdest, Image::CopyScanlineFunc copyScanline, void* arg)
    {
        unsigned            srcScanLineSize = 0;
        bool                success = true;
        ImageFormat         readFormat;
        if (!StartImage())
        {
            IsInitialized = false;
            return false;
        }
        switch(Context.colorType)
        {
        case (2):        readFormat = Image_R8G8B8;   srcScanLineSize = Context.width*3; break;
        case (2 | 4):  readFormat = Image_R8G8B8A8; srcScanLineSize = Context.width*4; break;
        default: readFormat = Image_None; break;
        }
        if (Context.ulRowBytes != 0)
            srcScanLineSize = Context.ulRowBytes;
        srcScanLineSize = (srcScanLineSize + 3) & (~3u);
        if (readFormat != Image_None)
        {
            ImageScanlineBuffer<1024*4> scanline(readFormat, Context.width, format);
            png_bytepp ppbRowPointers = 0;
            if (_setjmp((*png_set_longjmp_fn((Context.png_ptr), longjmp_2, sizeof (jmp_buf)))))
            {
                ((void)0);
                png_destroy_read_struct(&Context.png_ptr, &Context.info_ptr, 0);
                Scaleform::Memory::Free((ppbRowPointers));
                IsInitialized = false;
                return false;
            }
            if (!Context.interlaceType)
            {
                for (unsigned y = 0; y < Context.height; y++)
                {
                    if (!ReadScanline(scanline.GetReadBuffer()))
                    {
                        success = false;
                        break;
                    }
                    UByte* destScanline = pdest->GetScanline(y);
                    scanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
                }
            }
            else
            {
                ppbRowPointers =  (png_bytepp) Scaleform::Memory::Alloc((Context.height * sizeof(png_bytep) + Context.height * srcScanLineSize * sizeof(png_byte)));
                ppbRowPointers[0] = (png_bytep) (ppbRowPointers + Context.height);
                if (!ppbRowPointers)
                {
                    ((void)0);
                    png_destroy_read_struct(&Context.png_ptr, &Context.info_ptr, 0);
                    IsInitialized = false;
                    return false;
                }
                for (unsigned i = 1; i < Context.height; i++)
                {
                    ppbRowPointers[i] = ppbRowPointers[i-1] + srcScanLineSize;
                }
                if (!ReadData((void**)ppbRowPointers))
                {
                    ((void)0);
                    Scaleform::Memory::Free((ppbRowPointers));
                    png_destroy_read_struct(&Context.png_ptr, &Context.info_ptr, 0);
                    IsInitialized = false;
                    return false;
                }
                ImageScanlineBuffer<1024*4> scanline(readFormat, Context.width, format);
                for (unsigned y = 0; y < Context.height; y++)
                {
                    memcpy(scanline.GetReadBuffer(), ppbRowPointers[y], scanline.GetReadSize());
                    UByte* destScanline = pdest->GetScanline(y);
                    scanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
                }
                Scaleform::Memory::Free((ppbRowPointers));
            }
            png_read_end(Context.png_ptr, 0);
        }
        png_destroy_read_struct(&Context.png_ptr, &Context.info_ptr, 0);
        IsInitialized = false;
        for (unsigned y = 0; y < pdest->GetHeight(); ++y)
        {
            UByte* destScanline = pdest->GetScanline(y);
            for (unsigned x = 0; x < pdest->GetWidth(); ++x)
            {
                Color c = pdest->GetPixelInScanline(destScanline, x);
                if (c.GetAlpha() == 0)
                {
                    unsigned pixelColor[3];
                    unsigned contributingPixels = 0;
                    const int kernelSize = 1;
                    memset(pixelColor, 0, sizeof pixelColor);
                    for (int kernelY = (int)y-kernelSize; kernelY <= (int)y+kernelSize; kernelY++)
                    {
                        if (kernelY < 0 || kernelY >= (int)pdest->GetHeight())
                            continue;
                        UByte* kernelScanline = pdest->GetScanline(kernelY);
                        for (int kernelX = (int)x-kernelSize; kernelX <= (int)x+kernelSize; kernelX++)
                        {
                            if (kernelX < 0 || kernelX >= (int)pdest->GetWidth())
                                continue;
                            Color c = pdest->GetPixelInScanline(kernelScanline, kernelX);
                            if (c.GetAlpha() != 0)
                            {
                                pixelColor[0] += c.GetRed();
                                pixelColor[1] += c.GetGreen();
                                pixelColor[2] += c.GetBlue();
                                contributingPixels++;
                            }
                        }
                    }
                    Color finalColor(Color::Black|Color::Alpha0);
                    if (contributingPixels > 0)
                    {
                        finalColor.SetRed((UByte)Alg::Min<int>(255,pixelColor[0]/contributingPixels));
                        finalColor.SetGreen((UByte)Alg::Min<int>(255,pixelColor[1]/contributingPixels));
                        finalColor.SetBlue((UByte)Alg::Min<int>(255,pixelColor[2]/contributingPixels));
                    }
                    pdest->SetPixelInScanline(destScanline, x, finalColor.ToColor32());
                }
            }
        }
        return success;
    }
}}}
