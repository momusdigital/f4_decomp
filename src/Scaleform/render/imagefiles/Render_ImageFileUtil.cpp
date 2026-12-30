// Functions of Scaleform/render/imagefiles/Render_ImageFileUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142422fe0  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:120
namespace ns_Scaleform_Render_FileHeaderReaderImpl_ctor {
struct Item;

class File
{
public:
    virtual void v0();
    virtual void GetFilePath();
    virtual bool IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual Item* LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual int Read(void* arg, int flag);
    virtual void SkipBytes();
    virtual void BytesAvailable();
    virtual void Flush();
    virtual void Seek();
    virtual void LSeek(Item* item, int flag);
};

struct FileHeaderReaderImpl
{
    void* pHeader;
};

FileHeaderReaderImpl* Scaleform_Render_FileHeaderReaderImpl_ctor(FileHeaderReaderImpl* out, File* file, void* header, uint64_t headerSize, void* tempBuffer, uint8_t sizeNeeded)
{
    out->pHeader = 0;
    if (file && file->IsValid())
    {
        if (header && headerSize >= sizeNeeded)
        {
            out->pHeader = header;
        }
        else
        {
            Item* item = file->LTell();
            int result = file->Read(tempBuffer, sizeNeeded);
            file->LSeek(item, 0);
            if (result >= sizeNeeded)
                out->pHeader = tempBuffer;
        }
    }
    return out;
}
}   // namespace ns_Scaleform_Render_FileHeaderReaderImpl_ctor

// @f4 0x1424230c0  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:30
namespace ns_Scaleform_Render_FileImageSource_ctor {
struct FileImageSource;
struct File;

struct FileImageSource
{
    void* __restrict m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    int Format; // +0x10
    uint8_t pad14[0x8];
    int Use; // +0x1c
    void* pFile; // +0x20
    void* volatile m28; // +0x28
    void* FileLen; // +0x30
    __forceinline FileImageSource(const FileImageSource& rhs_) { m8 = rhs_.m8; Format = rhs_.Format; Use = rhs_.Use; pFile = rhs_.pFile; FileLen = rhs_.FileLen; memcpy(padc, (&rhs_.padc)[0], sizeof(padc)); memcpy(pad14, rhs_.pad14, sizeof(pad14)); }
    FileImageSource() {}
};

struct File
{
    virtual void vf0();
    virtual void GetFilePath() throw();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void* LTell();
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_FileImageSource_vftable[];
void Scaleform_RefCountImpl_AddRef(void*, void*, int, void*);

FileImageSource* Scaleform_Render_FileImageSource_ctor(FileImageSource* apArg1, File* file, int format, void* len)
{
    (&apArg1->m0)[0] = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m8)[0] = 1;
    (&apArg1->Format)[0] = format;
    (&apArg1->Use)[0] = 0;
    apArg1->m0 = Scaleform_Render_FileImageSource_vftable;
    if (0 != file)
    {
        Scaleform_RefCountImpl_AddRef(file, file, format, len);
    }
    (&apArg1->pFile)[0] = file;
    (&apArg1->FileLen)[0] = len;
    (&apArg1->m28)[0] = file->LTell();
    return apArg1;
}
}   // namespace ns_Scaleform_Render_FileImageSource_ctor

// @f4 0x142423140  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:154
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_ctor {
// Scaleform::Render::ImageScanlineBufferImpl's constructor: sizes the read and convert scanline buffers and
// places them in the caller's temporary buffer, or in a heap block when that is too small.
// src: symbol map (??0ImageScanlineBufferImpl@Render@Scaleform@@...)

namespace Scaleform
{
typedef unsigned char UByte;
typedef size_t UPInt;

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
    virtual void* Alloc(UPInt size, const void* info);
};

namespace Render
{
enum ImageFormat
{
    Image_None = 0
};

class Palette;

typedef void (*ImageConvertFunc)(UByte* pdest, const UByte* psource, UPInt width, Palette* pal, void* arg);

ImageConvertFunc GetImageConvertFunc(ImageFormat destFormat, ImageFormat sourceFormat);

class ImageData
{
public:
    static unsigned GetFormatBitsPerPixel(ImageFormat fmt, unsigned plane);
};

class ImageScanlineBufferImpl
{
public:
    ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width, ImageFormat convertSourceFormat,
        UByte* tempBuffer, UPInt tempBufferSize);

    ImageFormat ReadFormat;
    ImageFormat SourceFormat;
    unsigned Width;
    UByte* pReadBuffer;
    UByte* pConvertBuffer;
    UPInt ReadBufferSize;
    UPInt ConvertBufferSize;
    ImageConvertFunc pConvertFunc;
    bool BufferAllocated;
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
namespace Render
{

ImageScanlineBufferImpl::ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width,
    ImageFormat convertSourceFormat, UByte* tempBuffer, UPInt tempBufferSize)
    : ReadFormat(readFormat),
      SourceFormat(convertSourceFormat ? convertSourceFormat : readFormat),
      Width(width),
      pReadBuffer(0),
      pConvertBuffer(0),
      ReadBufferSize((ImageData::GetFormatBitsPerPixel(readFormat, 0) * width) / 8),
      ConvertBufferSize(0),
      pConvertFunc(0),
      BufferAllocated(false)
{
    if (ReadFormat != SourceFormat)
    {
        ConvertBufferSize = (ImageData::GetFormatBitsPerPixel(SourceFormat, 0) * width) / 8;
        pConvertFunc = GetImageConvertFunc(SourceFormat, ReadFormat);
        if (!pConvertFunc)
            return;
    }

    UPInt readSize = (ReadBufferSize + 16) & ~(UPInt)15;
    UPInt totalSize = readSize + ConvertBufferSize;
    if (totalSize <= tempBufferSize)
    {
        pReadBuffer = tempBuffer;
    }
    else
    {
        pReadBuffer = (UByte*)Scaleform_Memory_pGlobalHeap->Alloc(totalSize, 0);
        BufferAllocated = true;
    }
    if (pConvertFunc)
        pConvertBuffer = pReadBuffer + readSize;
}

}
}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_ctor

// @f4 0x142423400  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:36
namespace ns_Scaleform_Render_FileImageSource_dtor {
struct ScaleformReference;
extern const void* const Scaleform_Render_FileImageSource_vftable[];

struct FileImageSource
{
    const void* const* dispatch;
    void* resourceState;
    void* resourceOwner;
    void* resourceData;
    ScaleformReference* pFile;

    void Scaleform_Render_FileImageSource_dtor();
};

void Scaleform_RefCountImpl_Release(ScaleformReference* resource);
void Scaleform_RefCountImplCore_dtor(FileImageSource* holder);

void FileImageSource::Scaleform_Render_FileImageSource_dtor()
{
    dispatch = Scaleform_Render_FileImageSource_vftable;
    if (pFile)
        Scaleform_RefCountImpl_Release(pFile);
    return Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_FileImageSource_dtor

// @f4 0x142423430  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:184
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_dtor {
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_ImageScanlineBufferImpl_dtor(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x38);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    reinterpret_cast<MemoryHeap*>(value2)->Invoke(value3);
    return;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_dtor

// @f4 0x142423450  Scaleform/kernel/sf_array.h:487
// src: REASONED adds the offset to the stored base address.
uintptr_t AddReferencedOffset(const uintptr_t* base, uintptr_t offset) {
    return *base + offset;
}

// @f4 0x142423460
namespace ns_Scaleform_Render_FileImageSource_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_FileImageSource_vftable;
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct FileImageSource {
    void* vtable;
    uint8_t unk08[0x18];
    void* pFile;
};

extern "C" FileImageSource* Scaleform_Render_FileImageSource_scalar_deleting_dtor(FileImageSource* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_FileImageSource_vftable;
    if (self->pFile != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFile);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_FileImageSource_scalar_deleting_dtor

// @f4 0x1424234c0
namespace ns_Scaleform_Render_MemoryBufferImage_scalar_deleting_dtor {
class MemoryHeap
{
public:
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

struct Block
{
    uint64_t pad;
    volatile long refCount;     // 0x08
};

struct MemoryBufferImage
{
    char pad[0x38];
    void* buffer;               // 0x38
    char pad2[0x10];
    uint64_t tagged;            // 0x50
};

void Scaleform_Render_Image_dtor(MemoryBufferImage* self) throw();

MemoryBufferImage* Scaleform_Render_MemoryBufferImage_scalar_deleting_dtor(MemoryBufferImage* self, uint32_t flags)
{
    Block* block = (Block*)(self->tagged & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0) {
        Scaleform_Memory_pGlobalHeap->Free(block);
    }
    Scaleform_Memory_pGlobalHeap->Free(self->buffer);
    Scaleform_Render_Image_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_scalar_deleting_dtor

// @f4 0x142423530  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:191
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_ConvertReadBuffer {
namespace Scaleform { namespace Render {

class Palette;
typedef void (*CopyScanlineFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal);
typedef void (*ReadConvertFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal, void* arg);

class ImageScanlineBufferImpl
{
public:
    void ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg);

    char pad0[0x10];
    uint8_t* pReadBuffer;
    uint8_t* pConvertBuffer;
    size_t ReadSize;
    size_t ConvertSize;
    ReadConvertFunc pReadConvert;
};

// src: PC_PDB_2019 0x142423530
void ImageScanlineBufferImpl::ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg)
{
    if (pReadConvert)
    {
        pReadConvert(pConvertBuffer, pReadBuffer, ReadSize, pal, 0);
        copyScanline(dest, pConvertBuffer, ConvertSize, 0);
    }
    else
        copyScanline(dest, pReadBuffer, ReadSize, pal);
}

}}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_ConvertReadBuffer

// @f4 0x1424235b0  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:89
namespace ns_Scaleform_Render_MemoryBufferImage_GetTexture {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/Render_ImageFileUtil.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720), Value (Kernel/SF_Atomic.h:733).
// src: PC_PDB_2019 0x1424235b0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline operator T() const { return Value; }
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
};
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
class TextureManager;
}}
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
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
    TextureManager* pManager;
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    TextureManager* GetTextureManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
    void    initTexture_NoAddRef(Texture* ptexture);
};
}}
namespace Scaleform { namespace Render {
class MemoryBufferImage : public Render::Image
{
public:
    virtual Texture*    GetTexture(TextureManager* pmanager);
protected:
    ImageFormat     Format;
    ImageSize       Size;
    unsigned        Use;
};
}}
namespace Scaleform { namespace Render {
Texture* MemoryBufferImage::GetTexture(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetTextureManager() == pmanager)
    {
        return pTexture;
    }
    pTexture = 0;
    Texture* ptexture = pmanager->CreateTexture(Format, 1, Size, Use, this);
    initTexture_NoAddRef(ptexture);
    return ptexture;
}
}}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_GetTexture

// @f4 0x142423640  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH {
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
// src: PC_PDB_2019 0x142423640
template <>
void ArrayDataBase<unsigned char, AllocatorLH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<unsigned char, 2> Allocator;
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
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH

// @f4 0x1424236f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_uchar_2 {
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(void* self, void* param_rdx, uint64_t param_r8);

struct Scaleform_ArrayData_Resize_UserDataState_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_uchar_2(Scaleform_ArrayData_Resize_UserDataState_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_uchar_2

// @f4 0x142423770  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH {
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorLH

// @f4 0x1424237d0  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:40
struct Target
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual uint64_t v15(uint64_t key, int arg);
};

struct Owner
{
    bool Scaleform_Render_FileImageSource_seekFileToDecodeStart();

    char pad[0x20];
    Target* target;   // 0x20
    uint64_t key;               // 0x28
};

bool Owner::Scaleform_Render_FileImageSource_seekFileToDecodeStart()
{
    if (target)
    {
        if (target->v15(key, 0) == key)
            return true;
    }
    return false;
}
