// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>

// @f4 0x1422d81d0  Scaleform/render/Render_DrawableImage.cpp:666
namespace ns_Scaleform_Render_DrawableImage_CalcFilterRect {
namespace Scaleform {
namespace Render {

template <typename T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Rect : public RectData<T> {
};

class Filter;

class TreeNode {
public:
    class NodeData {
    public:
        static void expandByFilterBounds(const Filter* filter, Rect<float>* bounds);
    };
};

class DrawableImage {
public:
    static void CalcFilterRect(Rect<float>* result, const Rect<long>& sourceRect, Filter* filter);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d81d0
void Scaleform::Render::DrawableImage::CalcFilterRect(Rect<float>* result, const Rect<long>& sourceRect, Filter* filter) {
    Rect<float> bounds;
    struct Float3 { float a, b, c; };
    Float3 f = { static_cast<float>(sourceRect.x1), static_cast<float>(sourceRect.y1), static_cast<float>(sourceRect.x2) };
    bounds.x1 = f.a; bounds.y1 = f.b; bounds.x2 = f.c;
    bounds.y2 = static_cast<float>(sourceRect.y2);
    TreeNode::NodeData::expandByFilterBounds(filter, &bounds);
    if (result) {
        *result = bounds;
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_CalcFilterRect

// @f4 0x1422d8330  Scaleform/render/Render_DrawableImage.cpp:676
namespace ns_Scaleform_Render_DrawableImage_ColorTransform {
namespace Scaleform {
namespace Render {
class DICommand;
class DICommandQueue;
class DrawableImage;
}
}
void Scaleform_Render_DrawableImage_ColorTransform(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace Scaleform {
namespace Render {
class DICommand {
public:
    bool ExecuteSWOnAddCommand(Scaleform::Render::DrawableImage *) const;
};
class DICommandQueue {
public:
    void ExecuteCommandsAndWait();
};
}
}

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint64_t security_cookie;
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(uint8_t *, uint8_t *);
uint64_t Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void Scaleform_Render_DrawableImage_ColorTransform(uint8_t *self,uint8_t *rect,uint8_t *cxform)
{
    int64_t v1;
    bool v2;
    uint8_t *this_00;
    uint64_t v3;
    __m128 buf_88[2];
    struct { uint8_t **f0; int64_t *f1; int64_t *f2; uint8_t rest[56]; } m_s68;
    uint64_t s18;

    s18 = security_cookie ^ (uint64_t)buf_88;
    this_00 = (uint8_t *) Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage((uint8_t *)&m_s68.f0,self,rect,cxform);
    if ((*(int64_t *)(self + 0xb0) != 0) && (v1 = *(int64_t *)(*(int64_t *)(self + 0xb0) + 0x148), v1 != 0)) {
        *(uint8_t *)(v1 + 0x93) = 1;
    }
    v2 = ((Scaleform::Render::DICommand *)(this_00))->ExecuteSWOnAddCommand((Scaleform::Render::DrawableImage *)(self));
    if (!v2) {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform (*(uint8_t **)(self + 0x50),this_00);
        v3 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)this_00 + 0x18))(this_00);
        if ((v3 & 0x10) != 0) {
            ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(self + 0x50)))->ExecuteCommandsAndWait();
        }
    }
    if (m_s68.f2 != (int64_t *)0x0) {
        (*(void (**)(int64_t *))(*m_s68.f2 + 0x10))(m_s68.f2);
    }
    m_s68.f0 = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (m_s68.f1 != (int64_t *)0x0) {
        (*(void (**)(int64_t *))(*m_s68.f1 + 0x10))(m_s68.f1);
    }
    return;
}
}   // namespace ns_Scaleform_Render_DrawableImage_ColorTransform

// @f4 0x1422db190  Scaleform/render/Render_DrawableImage.cpp:933
namespace ns_Scaleform_Render_DrawableImage_PaletteMap {
struct Object2
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};

struct Object3
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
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

struct Command
{
    void* vtable;
    Object3* field8;
    Object2* field10;
    uint8_t pad18[0x18];
    void* field30;
};

struct DrawableImage
{
    void PaletteMap(DrawableImage* source, void* sourceRect, void* destPoint, uint32_t** channels);
};

extern "C" unsigned char Scaleform_Render_DICommand_PaletteMap_vftable[];
extern "C" unsigned char Scaleform_Render_DICommand_vftable[];
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage(void*, void*, void*, void*, void*, void*);
extern "C" void Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap(void*, void*);

void DrawableImage::PaletteMap(DrawableImage* source, void* sourceRect, void* destPoint, uint32_t** channels)
{
    uint8_t commandStorage[0x40];
    void* commandResult = Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage(commandStorage, this, source, sourceRect, destPoint, channels);
    Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap(this, commandResult);

    Command* command = (Command*)commandStorage;
    command->vtable = Scaleform_Render_DICommand_PaletteMap_vftable;
    void* field30 = command->field30;
    if (field30 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(field30);
    }
    command->field30 = 0;

    Object2* field10 = command->field10;
    if (field10 != 0)
    {
        field10->Release();
    }

    command->vtable = Scaleform_Render_DICommand_vftable;
    Object3* field8 = command->field8;
    if (field8 != 0)
    {
        field8->Release();
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_PaletteMap

// @f4 0x1422db3f0  Scaleform/render/Render_DrawableImage.cpp:949
namespace ns_Scaleform_Render_DrawableImage_PixelDissolve {
namespace Scaleform
{

// src: PC_PDB_2019 queue allocator declaration.
class Lock
{
    void* pCriticalSection;
};

// src: PC_PDB_2019 smart pointer members of DrawableImage.
template <class T>
class Ptr
{
public:
    Ptr(T* object) throw()
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

    Ptr(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }

    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 layout of DrawableImage.
template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render
{

// src: PC_PDB_2019 0x1422db3f0.
template <class T>
class Point
{
public:
    T x;
    T y;

    Point() {}
    Point(const Point& other) : x(other.x), y(other.y) {}
};

// src: PC_PDB_2019 0x1422db3f0. Bounds are also indexed as four coordinates.
template <class T>
class RectData
{
public:
    union
    {
        struct
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };
        T Coordinates[4];
    };

    RectData(const RectData& other)
        {
        Coordinates[0] = other.Coordinates[0];
        Coordinates[1] = other.Coordinates[1];
        Coordinates[2] = other.Coordinates[2];
        Coordinates[3] = other.Coordinates[3];
    }
};

template <class T>
class Rect : public RectData<T>
{
};

// src: PC_PDB_2019 0x1422db3f0.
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

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    Color() {}
    Color(const Color& other) : Raw(other.Raw) {}
};

class DrawableImage;
class DrawableImageContext;
class Texture;
class ImageUpdateSync;
class ImagePalette;
class RenderTarget;
class Fence;
struct DICommandContext;
struct DISourceImages;
template <class T> class Matrix2x4;

enum ImageFormat : int;
enum DICommandType : int;

template <class T>
class Size
{
public:
    T Width;
    T Height;
};

// src: reasoned layout from ImageData and ImagePlane operations.
struct ImagePlane
{
    unsigned long Width;
    unsigned long Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
public:
    ImageFormat Format;
    unsigned int Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<ImagePalette> pPalette;
    ImagePlane Plane0;
};

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef() throw();
    virtual void Release() throw();

private:
    long RefCount;
};

// src: reasoned layout from image texture, update and matrix operations.
class Image : public ImageBase
{
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pMatrix;
};

struct DICommand;

// src: reasoned names for the command dispatch slots.
struct DICommandVTable
{
    void* (*Destroy)(DICommand*, unsigned int);
    DICommandType (*GetType)(const DICommand*);
    unsigned int (*GetSize)(const DICommand*);
    unsigned int (*GetCPUCaps)(const DICommand*);
};

// src: RTTI for the base command and the pixel-dissolve command's dispatch table.
extern const DICommandVTable Scaleform_Render_DICommand_vftable;
extern const DICommandVTable Scaleform_Render_DICommand_PixelDissolve_vftable;

// src: PC_PDB_2019 0x1423f5a40.
struct DICommand
{
    const DICommandVTable* pVTable;
    DrawableImage* pImage;

    void CopyImage(const DICommand& other);
    void ReleaseImage();

    bool ExecuteSWOnAddCommand(DrawableImage* image) const throw(); // Q14: Command dispatch has no exception cleanup.
};

// src: PC_PDB_2019 0x1423f5ec0. The queue lock follows the command lists and execution state.
class DICommandQueue
{
public:
    void ExecuteCommandsAndWait() throw(); // Q14: Queue execution has no exception cleanup.

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock) throw(); // Q14: Exhaustion is reported by a null pointer.

    // Earlier queue members are outside this layout fragment.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;

    Lock QueueLock;
    friend class DrawableImage;
};

namespace ContextImpl
{

// src: reasoned name for the image update notification flag.
class Context
{
public:
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64;
    unsigned char : 8, : 8, : 8;
    bool DIChangesRequired;
};

}

class DrawableImageContext
{
public:
    // Earlier context members are outside this layout fragment.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64;
    ContextImpl::Context* pControlContext;
};

// src: PC_PDB_2019 0x1422db3f0.
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    ImageFormat Format;
    Size<unsigned long> ISize;
    volatile unsigned int DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;
    ImageData MappedData;
    Ptr<DrawableImage> pCPUModifiedNext;
    Ptr<DrawableImage> pGPUModifiedNext;
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;

public:
    unsigned int PixelDissolve(
        DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
        unsigned int randomSeed, unsigned int numPixels, Color fill);
};

inline void DICommand::CopyImage(const DICommand& other)
{
    pVTable = &Scaleform_Render_DICommand_vftable;
    if (other.pImage)
        other.pImage->AddRef();
    pImage = other.pImage;
}

inline void DICommand::ReleaseImage()
{
    pVTable = &Scaleform_Render_DICommand_vftable;
    if (pImage)
        pImage->Release();
}

// src: reasoned name for the seed output and its adjacent fill copy.
struct PixelDissolveOutput
{
    unsigned int Seed;
    Color Fill;
};

// src: PC_PDB_2019 0x1422d5330. The command holds the inputs and the seed output.
struct DICommand_PixelDissolve : DICommand
{
    DrawableImage* pSource;
    long SourceBounds[4];
    Point<long> DestPoint;
    unsigned int RandomSeed;
    unsigned int NumPixels;
    Color Fill;
    unsigned int* pResult;

    void Init(
        DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect,
        const Point<long>& destPoint, unsigned int randomSeed, unsigned int numPixels,
        Color fill, PixelDissolveOutput& output)
    {
        pVTable = &Scaleform_Render_DICommand_vftable;
        output.Fill.Raw = fill.Raw;
        if (image)
            image->AddRef();
        pImage = image;
        pVTable = &Scaleform_Render_DICommand_PixelDissolve_vftable;
        if (source)
            source->AddRef();
        pSource = source;
        SourceBounds[0] = sourceRect.x1;
        SourceBounds[1] = sourceRect.y1;
        SourceBounds[2] = sourceRect.x2;
        SourceBounds[3] = sourceRect.y2;
        DestPoint.x = destPoint.x;
        DestPoint.y = destPoint.y;
        RandomSeed = randomSeed;
        NumPixels = numPixels;
        Fill.Raw = fill.Raw;
        pResult = &output.Seed;
    }

    void SetSourceBounds(long left, long top, long right, long bottom)
    {
        SourceBounds[0] = left;
        SourceBounds[1] = top;
        SourceBounds[2] = right;
        SourceBounds[3] = bottom;
    }

    void ReleaseImages()
    {
        if (pSource)
            pSource->Release();
        ReleaseImage();
    }
};

// src: PC_PDB_2019 0x1422db3f0
unsigned int DrawableImage::PixelDissolve(
    DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
    unsigned int randomSeed, unsigned int numPixels, Color fill)
{
    PixelDissolveOutput result;
    DICommand_PixelDissolve cmd;
    cmd.Init(this, source, sourceRect, destPoint, randomSeed, numPixels, fill, result);
    if (pContext)
    {
        ContextImpl::Context* control = pContext->pControlContext;
        if (control)
            control->DIChangesRequired = true;
    }

    if (!cmd.ExecuteSWOnAddCommand(this))
    {
        DICommandQueue* queue = pQueue;
        void* memory = queue->allocCommandFromPage(
            sizeof(DICommand_PixelDissolve), &queue->QueueLock);
        if (memory)
        {
            DICommand_PixelDissolve* queued = ::new (memory) DICommand_PixelDissolve;
            queued->CopyImage(cmd);
            queued->pVTable = &Scaleform_Render_DICommand_PixelDissolve_vftable;
            if (cmd.pSource)
                cmd.pSource->AddRef();
            queued->pSource = cmd.pSource;

            queued->SetSourceBounds(
                cmd.SourceBounds[0], cmd.SourceBounds[1], cmd.SourceBounds[2], cmd.SourceBounds[3]);

            const long x = cmd.DestPoint.x;
            const long y = cmd.DestPoint.y;
            queued->DestPoint.x = x;
            queued->DestPoint.y = y;
            queued->RandomSeed = cmd.RandomSeed;
            queued->NumPixels = cmd.NumPixels;
            queued->Fill.Raw = cmd.Fill.Raw;
            queued->pResult = cmd.pResult;
        }

        // src: reasoned name for the synchronous command capability.
        const unsigned int Sync = 0x10;
        if (cmd.pVTable->GetCPUCaps(&cmd) & Sync)
            pQueue->ExecuteCommandsAndWait();
    }
    unsigned int seed = result.Seed;
    cmd.ReleaseImages();
    return seed;
}

}
}
}   // namespace ns_Scaleform_Render_DrawableImage_PixelDissolve

// @f4 0x1422dcfd0  Scaleform/render/Render_DrawableImage.cpp:637
namespace ns_Scaleform_Render_DrawableImage_setViewProj3DHelper {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422dcfd0
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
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
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline Entry*       GetParent() const { return pParent; }
};
struct EntryListAccessor
{
};
class EntryData
{
public:
    virtual bool        PropagateUp(Entry* entry) const;
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        static Matrix3x4    Identity;
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    static Matrix4x4    Identity;
    Matrix4x4(const Matrix4x4 &mat)          { *this = mat;  }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        bool  HasProjectionMatrix3D() const     { return (Flags & NF_HasProjectionMatrix3D) != 0; }
        bool  HasViewMatrix3D() const           { return (Flags & NF_HasViewMatrix3D) != 0; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void SetViewMatrix3D(const Matrix3F& m);
    bool GetViewMatrix3D(Matrix3F *mat) const;
    void SetProjectionMatrix3D(const Matrix4F& m);
    bool GetProjectionMatrix3D(Matrix4F *mat) const;
    bool        HasProjectionMatrix3D() const   { return GetReadOnlyData()->HasProjectionMatrix3D(); }
    bool        HasViewMatrix3D() const   { return GetReadOnlyData()->HasViewMatrix3D(); }
    inline TreeNode*  GetParent() const;
};
class TreeContainer : public TreeNode
{
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
protected:
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
void DrawableImage::setViewProj3DHelper( TreeNode* subtree, TreeRoot* root )
{
    TreeNode* node = subtree;
    while (node && (!node->HasProjectionMatrix3D() && !node->HasViewMatrix3D()))
        node = node->GetParent();
    extern Scaleform::Render::Matrix3F Scaleform_Render_Matrix3x4_float_Identity;
    extern Scaleform::Render::Matrix4F Scaleform_Render_Matrix4x4_float_Identity;
    Matrix3F viewMatrix(Scaleform_Render_Matrix3x4_float_Identity);
    Matrix4F projMatrix(Scaleform_Render_Matrix4x4_float_Identity);
    if (node)
    {
        node->GetViewMatrix3D(&viewMatrix);
        node->GetProjectionMatrix3D(&projMatrix);
    }
    root->SetViewMatrix3D(viewMatrix);
    root->SetProjectionMatrix3D(projMatrix);
}
}}
}   // namespace ns_Scaleform_Render_DrawableImage_setViewProj3DHelper
