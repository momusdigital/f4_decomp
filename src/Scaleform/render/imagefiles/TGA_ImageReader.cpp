// Functions of Scaleform/render/imagefiles/TGA_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include "shared/Member8_Object.h"
#include "shared/RefCountedBlock.h"

// @f4 0x14241fad0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:142
struct Object;

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void Scaleform_Render_FileHeaderReaderImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* Scaleform_Render_FileHeaderReader_18_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_FileHeaderReaderImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 0x12);
	return apThis;
}

// @f4 0x14241fb40  Scaleform/render/imagefiles/TGA_ImageReader.cpp:38
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ctor {
struct TGAFileImageSource;

struct TGAFileImageSource
{
	char* p0;
	char pad08[0x30];
	unsigned int u38;
	unsigned char u3c;
	char pad3d[0x3];
	unsigned __int64 u40;
};

extern char Scaleform_Render_TGA_TGAFileImageSource_vftable[];
void Scaleform_Render_FileImageSource_ctor(TGAFileImageSource*, unsigned __int64, unsigned __int64, unsigned int);

TGAFileImageSource* Scaleform_Render_TGA_TGAFileImageSource_ctor(TGAFileImageSource* apThis, unsigned __int64 file, unsigned __int64 format)
{
	Scaleform_Render_FileImageSource_ctor(apThis, file, format, 0);
	apThis->p0 = Scaleform_Render_TGA_TGAFileImageSource_vftable;
	apThis->u38 = 0;
	apThis->u3c = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ctor

// @f4 0x14241fbb0
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_dtor {

struct TGAFileImageSource
{
    uint8_t unk00[0x40];
    RefCountedBlock* block;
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
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_FileImageSource_dtor(TGAFileImageSource* owner);

void Scaleform_Render_TGA_TGAFileImageSource_dtor(TGAFileImageSource* owner)
{
    RefCountedBlock* block = owner->block;
    if (block != 0)
    {
        if (_InterlockedDecrement(&block->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->unk60(block);
    }
    Scaleform_Render_FileImageSource_dtor(owner);
}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_dtor

// @f4 0x14241fbf0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader {
struct SharedBuffer
{
    long references;
};

struct Heap;
struct HeapDispatch
{
    void* precedingMethods[12];
    void (*free)(Heap* heap, SharedBuffer* buffer);
};
struct Heap
{
    HeapDispatch* dispatch;
};
extern Heap* Scaleform_Memory_pGlobalHeap;

struct BufferOwner
{
    SharedBuffer* buffer;

    BufferOwner& Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader(SharedBuffer* replacement);
};

BufferOwner& BufferOwner::Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader(SharedBuffer* src)
{
    SharedBuffer* previous = buffer;
    if (previous && !_InterlockedDecrement(&previous->references))
    {
        Heap* heap = Scaleform_Memory_pGlobalHeap;
        heap->dispatch->free(heap, previous);
    }
    buffer = src;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Palette_operator_assign_TGA_ImageReader

// @f4 0x14241fc60
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_ImageFileHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_ImageFileHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_TGA

// @f4 0x14241fc90
namespace ns_Scaleform_Render_TGA_FileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_TGA_FileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_TGA_FileReader_scalar_deleting_dtor

// @f4 0x14241fcc0
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileHandler_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x14241fcf0
namespace ns_Scaleform_Render_ImageFileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_scalar_deleting_dtor

// @f4 0x14241fd20
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (the global heap pointer at 0x146577eb0)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned (Scaleform::MemoryHeap; the v-table slot at +0x60 frees)
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* apMemory);   // v-table +0x60
};

// src: reasoned (Scaleform::RefCountNTSImpl: count at +0)
class RefCounted {
public:
    volatile long m_refCount;   // +0x00
};

// src: reasoned (Scaleform::Render::Palette)
class Palette : public RefCounted {
};

// src: reasoned (Scaleform::Ptr)
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr() : pObject(0) {}
    ~Ptr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->m_refCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }
};

// src: PC_PDB_2019 (Scaleform's allocator base; the heap delete)
template <int N>
class NewOverrideBase {
public:
    static void operator delete(void* apMemory)
    {
        Scaleform_Memory_pGlobalHeap->Free(apMemory);
    }
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::FileImageSource)
class FileImageSource {
public:
    virtual ~FileImageSource() throw();
    uint8_t m_pad008[0x30];   // to +0x38
};

namespace TGA {

// src: PC_PDB_2019 0x14241fd20 (Scaleform::Render::TGA::TGAFileImageSource)
//
// The scalar deleting destructor is induced the same way as
// 0x1423ae590: the `Ptr` member's inline release runs first, then the base
// destructor call (0x142423400), and the `if (flags & 1)` tail reaches the
// Scaleform heap through NewOverrideBase's operator delete.  Declaring the Ptr
// and base destructors `throw()` keeps cl from adding exception-cleanup states
// under /EHsc, so this function really is 86 bytes with the pack's own flags.
class TGAFileImageSource : public FileImageSource, public NewOverrideBase<326> {
public:
    int SourceFormat;             // +0x38
    unsigned char ImageDesc;      // +0x3c
    uint8_t m_pad03d[3];
    Ptr<Palette> pColorMap;       // +0x40
};

}
}
}

// Emit the v-table (and with it the deleting destructor).  Inline + address
// taken keeps every emitted function a COMDAT, so the checker's size rule
// selects the one 86-byte ??_G.
inline void ForceTgaVTable()
{
    Scaleform::Render::TGA::TGAFileImageSource kSource;
    (void)kSource;
}
typedef void (*TgaVTableFn)();
TgaVTableFn g_pTgaVTable = &ForceTgaVTable;
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_scalar_deleting_dtor

// @f4 0x14241ff60  Scaleform/render/imagefiles/tga_imagefile.h:33
// Returns the fixed value 0x5; what the value means is not known yet.
int Scaleform_Render_TGA_FileReader_GetFormat()
{
    return 0x5;
}

// @f4 0x14241ff70  Scaleform/render/imagefiles/Render_ImageFile.h:81
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_ImageFileHandler_GetFormat()
{
    return 0x1;
}

// @f4 0x14241ff80  Scaleform/render/imagefiles/TGA_ImageReader.cpp:43
// Returns a constant nonzero status value.
// src: reasoned name -- unconditional "true"/success predicate.
int AlwaysTrue()
{
    return 1;
}

// @f4 0x14241ff90  Scaleform/render/imagefiles/Render_ImageFile.h:82
// Always false (a trivial override).
bool Scaleform_Render_ImageFileHandler_IsReader()
{
    return false;
}

// @f4 0x14241ffa0  Scaleform/render/imagefiles/Render_ImageFile.h:89
// Always true (a trivial override).
bool Scaleform_Render_ImageFileReader_IsReader()
{
    return true;
}

// @f4 0x14241ffb0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:173
struct UnknownData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

bool Scaleform_Render_ImageScanlineBufferImpl_IsValid(const UnknownData* object)
{
    if (object->unknown000 != 0 && object->unknown008 != 0 && object->unknown010 != NULL)
        return true;
    return false;
}

// @f4 0x14241ffd0  Scaleform/render/imagefiles/Render_ImageFile.h:83
// Always false (a trivial override).
bool Scaleform_Render_ImageFileHandler_IsWriter()
{
    return false;
}

// @f4 0x142420100  Scaleform/render/imagefiles/TGA_ImageReader.cpp:48
namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ReadHeader {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/TGA_ImageReader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:457).
// src: PC_PDB_2019 0x142420100
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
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
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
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
}
namespace Scaleform { namespace Alg {
namespace ByteUtil {
    inline UInt16   LEToSystem(UInt16 v)    { return v; }
}
}}
namespace Scaleform { namespace Render {
class Color
{
public:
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
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
}}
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
    __forceinline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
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
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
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
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
public:
    virtual const char* GetFilePath()                                                        = 0;
    virtual bool        IsValid()                                                           = 0;
    virtual bool        IsWritable()                                                        = 0;
    virtual int         Tell ()                                                             = 0;
    virtual SInt64      LTell ()                                                            = 0;
    virtual int         GetLength ()                                                        = 0;
    virtual SInt64      LGetLength ()                                                       = 0;
    virtual int         GetErrorCode()                                                      = 0;
    virtual int         Write(const UByte *pbufer, int numBytes)                           = 0;
    virtual int         Read(UByte *pbufer, int numBytes)                                  = 0;
    virtual int         SkipBytes(int numBytes)                                            = 0;
private:
    UInt16  PRead16()           { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt8   PRead8()            { UInt8  v = 0; Read((UByte*)&v, 1); return v; }
public:
    inline UByte   ReadUByte()                 { return (UByte)Alg::ByteUtil::LEToSystem(PRead8());    }
    inline UInt16  ReadUInt16()                { return (UInt16)Alg::ByteUtil::LEToSystem(PRead16());  }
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
class Palette
{
    mutable AtomicInt<int> RefCount;
protected:
    UInt16          ColorCount;
    Color           Colors[1];
public:
    Color&          operator[] (unsigned i)       { ((void)0); return Colors[i]; }
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
    static Palette* __stdcall Create(unsigned colorCount, bool hasAlpha, MemoryHeap* pheap = 0);
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class ImageSource : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandler
{
};
}}
namespace Scaleform { namespace Render { namespace TGA {
enum TGAColorMapType
{
    TGAColorMap_NotIncluded  = 0,
    TGAColorMap_Included     = 1,
};
enum TGAImageType
{
    TGAImage_NoData             = 0,
    TGAImage_ColorMapped        = 1,
    TGAImage_TrueColor          = 2,
    TGAImage_BlackAndWhite      = 3,
    TGAImage_RLE_ColorMapped    = 9,
    TGAImage_RLE_TrueColor      = 10,
    TGAImage_RLE_BlackAndWhite  = 11,
};
}}}
namespace Scaleform { namespace Render {
class FileImageSource : public ImageSource
{
protected:
    ImageFormat     Format;
    ImageSize       Size;
    Ptr<File>       pFile;
    SInt64          FilePos;
    UInt64          FileLen;
};
}}
namespace Scaleform { namespace Render { namespace TGA {
class TGAFileImageSource : public FileImageSource
{
    ImageFormat     SourceFormat;
    UByte           ImageDesc;
    Ptr<Palette>    pColorMap;
public:
    bool         ReadHeader(MemoryHeap *pheap);
};
bool TGAFileImageSource::ReadHeader(MemoryHeap *pheap)
{
    UByte           idLen        = pFile->ReadUByte();
    TGAColorMapType colorMapType = (TGAColorMapType) pFile->ReadUByte();
    TGAImageType    imageType    = (TGAImageType)pFile->ReadUByte();
    unsigned colorMapStartIndex,
             colorMapSize,
             colorMapEntrySize;
    colorMapStartIndex = pFile->ReadUInt16();
    colorMapSize       = pFile->ReadUInt16();
    colorMapEntrySize  = pFile->ReadUByte();
    if (colorMapEntrySize > 0 &&
        colorMapEntrySize != 24 && colorMapEntrySize != 32)
    {
        return false;
    }
    pFile->ReadUInt16();
    pFile->ReadUInt16();
    UInt16 width       = pFile->ReadUInt16();
    UInt16 height      = pFile->ReadUInt16();
    UByte  bitsPerPixel= pFile->ReadUByte();
    Size.SetSize(width, height);
    if (!((colorMapType == TGAColorMap_NotIncluded && imageType == TGAImage_TrueColor) ||
          (colorMapType == TGAColorMap_Included && imageType == TGAImage_ColorMapped)))
    {
        return false;
    }
    ImageDesc = pFile->ReadUByte();
    if (idLen > 0)
        pFile->SkipBytes(idLen);
    switch(bitsPerPixel)
    {
    case 8:  SourceFormat = Image_P8;       break;
    case 24: SourceFormat = Image_B8G8R8;   break;
    case 32: SourceFormat = Image_B8G8R8A8; break;
    default:
        ((void)0);
        return false;
    }
    if (Format == Image_None)
    {
        if (SourceFormat == Image_P8)
        {
            if (colorMapEntrySize < 32)
                Format = Image_B8G8R8;
            else
                Format = Image_B8G8R8A8;
        }
        else
        {
            Format = SourceFormat;
        }
    }
    if (colorMapType == TGAColorMap_Included)
    {
        bool colorMapHasAlpha = (colorMapEntrySize == 32);
        pColorMap = *Palette::Create(colorMapSize, colorMapHasAlpha, pheap);
        if (!pColorMap)
        {
            return false;
        }
        for (unsigned i = 0; i < colorMapSize; ++i)
        {
            Color& c = (*pColorMap)[i];
            UByte  b = pFile->ReadUByte(),
                   g = pFile->ReadUByte(),
                   r = pFile->ReadUByte();
            c.SetRGBA(r,g,b, 0xFF);
            if (colorMapHasAlpha)
                c.SetAlpha(pFile->ReadUByte());
        }
    }
    FilePos = pFile->LTell();
    return true;
}
}}}
}   // namespace ns_Scaleform_Render_TGA_TGAFileImageSource_ReadHeader

// @f4 0x142420410  Scaleform/render/imagefiles/TGA_ImageReader.cpp:232
namespace ns_Scaleform_Render_TGA_FileReader_ReadImageSource {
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
    virtual __int64 s10(int, int);
};

extern unsigned char Scaleform_Render_TGA_TGAFileImageSource_vftable[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
unsigned char Scaleform_Render_TGA_TGAFileImageSource_ReadHeader(__int64, __int64);
void Scaleform_Render_FileImageSource_ctor(__int64, __int64, int, int);

__int64 Scaleform_Render_TGA_FileReader_ReadImageSource(__int64 self, __int64 file, __int64 args)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    unsigned int v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1056;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned char readHeader;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1093;
    v1004 = (__int64)((__int64)(args));
    v1005 = (__int64)((__int64)(file));
    if ((__int64)(file) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(file))));
        v1007 = (__int64)((__int64)(file));
        v1012 = (unsigned char)((unsigned char (*)(__int64))(*(__int64*)((char*)(v1006) + 16)))((__int64)(v1007));
        if (v1012 != (unsigned char)0) {
            v1021 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
            v1022 = (unsigned int)((unsigned int)0);
            v1023 = (__int64)(*(__int64*)((char*)(v1021)));
            v1024 = (unsigned int)(v1022 + (unsigned int)72);
            v1029 = (__int64)((MemoryHeap*)(v1021))->s10((int)((int)(v1024)), (int)((int)(v1022)));
            v1038 = (__int64)(v1029);
            if (v1029 != (__int64)0) {
                v1039 = (unsigned int)(*(int*)((char*)(v1004) + 32));
                v1040 = (unsigned int)((unsigned int)0);
                v1041 = (__int64)(v1005);
                v1042 = (__int64)(v1029);
                Scaleform_Render_FileImageSource_ctor((__int64)(v1042), (__int64)(v1041), (int)((int)(v1039)), (int)((int)(v1040)));
                *(int*)((char*)(v1038) + 56) = (int)((int)0);
                *(unsigned char*)((char*)(v1038) + 60) = (unsigned char)((unsigned char)0);
                v1056 = (__int64)((__int64)Scaleform_Render_TGA_TGAFileImageSource_vftable);
                v1057 = (__int64)(v1038);
                *(__int64*)((char*)(v1038)) = (__int64)(v1056);
                (&(*(__int64*)((char*)(v1038) + 64)))[0] = (__int64)((__int64)0);
                v1058 = (__int64)(*(__int64*)((char*)(v1004) + 8));
                v1059 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1060 = (__int64)((v1058 != (__int64)0) ? v1058 : v1059);
                readHeader = (unsigned char)Scaleform_Render_TGA_TGAFileImageSource_ReadHeader((__int64)(v1057), (__int64)(v1060));
                if (readHeader != (unsigned char)0) goto LocalL;
                v1074 = (__int64)(*(__int64*)((char*)(v1038)));
                v1075 = (__int64)(v1038);
                ((void (*)(__int64))(*(__int64*)((char*)(v1074) + 16)))((__int64)(v1075));
            }
            v1038 = (unsigned int)((unsigned int)0);
            LocalL:;
            v1089 = (__int64)(v1038);
            return (__int64)(v1089);
        }
    }
    v1093 = (unsigned int)((unsigned int)0);
    return (__int64)((int)(v1093));
}
}   // namespace ns_Scaleform_Render_TGA_FileReader_ReadImageSource

// @f4 0x142b37e00  Scaleform/render/imagefiles/TGA_ImageReader.cpp:245
void atexit_Scaleform_Render_TGA_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_TGA_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_TGA_FileReader_Instance);
}

// @f4 0x142c01b90
namespace ns_atexit_Scaleform_Render_TGA_FileReader_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_TGA_FileReader_Instance;

void atexit_Scaleform_Render_TGA_FileReader_Instance()
{
    Scaleform_Render_TGA_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_TGA_FileReader_Instance
