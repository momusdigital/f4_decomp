// Functions of Scaleform/render/Render_DrawableImage_HW in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include "shared/Matrix3x4.h"

// @f4 0x1423f67b0  Scaleform/render/Render_DrawableImage_HW.cpp:137
namespace ns_Scaleform_Render_DICommand_Draw_ExecuteDiscard {
struct DICommand_Draw;
struct DrawableImage;

struct DICommand_Draw
{
	char pad00[0x8];
	DrawableImage* p8;
	unsigned __int64 u10;
};

struct DrawableImage
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

void Scaleform_Render_DrawableImageContext_AddTreeRootToKillList(unsigned __int64, unsigned __int64);

void Scaleform_Render_DICommand_Draw_ExecuteDiscard(DICommand_Draw* apThis)
{
	Scaleform_Render_DrawableImageContext_AddTreeRootToKillList(apThis->p8->ub0, apThis->u10);
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ExecuteDiscard

// @f4 0x1423fa310  Scaleform/render/Render_DrawableImage_HW.cpp:26
struct RenderImage;
struct TextureImage;
struct TextureManager;

struct RenderImageDispatch
{
    std::aligned_storage<0x1e8, 8>::type imageMethods;
    TextureManager* (*GetTextureManager)(RenderImage* image);
};

struct RenderImage
{
    const RenderImageDispatch* dispatch;
};

struct TextureImageRef
{
    const void* dispatch;
    TextureImage* image;
};

struct RenderImageRef
{
    const void* dispatch;
    RenderImage* image;
};

bool Scaleform_Render_DrawableImage_createTextureFromManager(TextureImage* destination, RenderImage* source, TextureManager* manager);

bool Scaleform_Render_DICommand_CreateTexture_ExecuteHW(TextureImageRef* destination, RenderImageRef* source)
{
    TextureManager* manager = source->image->dispatch->GetTextureManager(source->image);
    return Scaleform_Render_DrawableImage_createTextureFromManager(destination->image, source->image, manager);
}

// @f4 0x1423fa350  Scaleform/render/Render_DrawableImage_HW.cpp:109
namespace ns_Scaleform_Render_DICommand_Draw_ExecuteHW {
// src: PC_PDB_2019 0x1423fa350
// Scaleform::Render::DICommand_Draw::ExecuteHW (Render_DrawableImage_HW.cpp): draws a tree root into a drawable image,
// suspending the HAL display that is in progress and restoring it with the old viewport afterwards.

namespace Scaleform
{
namespace Render
{
    class TreeRoot;
    class DrawableImage;

    class Color
    {
    public:
        Color(unsigned int auiRaw) : Raw(auiRaw) {}
        Color(const Color& arColor) : Raw(arColor.Raw) {}

        unsigned int Raw;
    };

    class Viewport
    {
    public:
        Viewport(const Viewport& src) :
            BufferWidth(src.BufferWidth), BufferHeight(src.BufferHeight), Left(src.Left), Top(src.Top),
            Width(src.Width), Height(src.Height), Flags(src.Flags)
        {
            ScissorLeft = src.ScissorLeft;
            ScissorTop = src.ScissorTop;
            ScissorWidth = src.ScissorWidth;
            ScissorHeight = src.ScissorHeight;
        }

        int BufferWidth;
        int BufferHeight;
        int Left;
        int Top;
        int Width;
        int Height;
        int ScissorLeft;
        int ScissorTop;
        int ScissorWidth;
        int ScissorHeight;
        unsigned int Flags;
    };

    enum BlendMode
    {
        Blend_None = 0,
        Blend_Normal = 1
    };

    enum HALStateFlags
    {
        HS_InDisplay = 0x08
    };

    namespace ContextImpl
    {
        class RenderNotify;
    }

    class Renderer2D
    {
    public:
        ContextImpl::RenderNotify* GetContextNotify() const;
        void Display(TreeRoot* apRoot);  // Renderer2D::Display(TreeRoot*)
    };

    class HAL
    {
    public:
        virtual ~HAL();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
        virtual void PopRenderTarget(unsigned int auiFlags);

        void BeginDisplay(Color aBackgroundColor, const Viewport& arViewport);
        void EndDisplay();
        void applyBlendMode(BlendMode aMode, bool abSourceAc, bool abForceAc);

        unsigned char Pad08[8];
        unsigned int HALState;
        unsigned char Pad14[0x2f0 - 0x14];
        Viewport VP;
    };

    class DrawableImageContext
    {
    public:
        virtual ~DrawableImageContext();
        virtual void OnCapture(ContextImpl::RenderNotify* apNotify);

        void AddTreeRootToKillList(TreeRoot* apRoot);
    };

    struct DICommandContext
    {
        Renderer2D* pR2D;
        HAL* pHAL;
    };

    class DICommand_Draw
    {
    public:
        virtual void ExecuteHW(DICommandContext& context) const;

        DrawableImage* pImage;
        TreeRoot* pRoot;
    };

    class DrawableImage
    {
    public:
        unsigned char Pad00[0xb0];
        DrawableImageContext* pContext;
    };

    void DICommand_Draw::ExecuteHW(DICommandContext& context) const
    {
        DrawableImageContext* dicontext = pImage->pContext;
        dicontext->OnCapture(context.pR2D->GetContextNotify());

        Viewport oldVP = context.pHAL->VP;
        bool inDisplay = false;
        if (context.pHAL->HALState & HS_InDisplay)
        {
            inDisplay = true;
            context.pHAL->EndDisplay();
        }
        context.pHAL->PopRenderTarget(3);
        context.pHAL->applyBlendMode(Blend_Normal, true, true);
        context.pR2D->Display(pRoot);
        if (inDisplay)
            context.pHAL->BeginDisplay(Color(0), oldVP);
        dicontext->AddTreeRootToKillList(pRoot);
    }
}
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ExecuteHW

// @f4 0x1423faa60  Scaleform/render/Render_DrawableImage_HW.cpp:306
struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
};

struct Cls_arg2 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void* Scaleform_Render_DICommand_Compare_ExecuteHWCopyAction(Cls* self, Cls_arg2* context, void** out, void* r9)
{
    void* v1 = self->unk10;
    void** vtbl1 = *reinterpret_cast<void***>(v1);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl1[0x1a])(v1);
    void** vtbl2 = *reinterpret_cast<void***>(r);
    void* res1 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(r);
    *out = res1;

    void* v2 = self->unk30;
    void** vtbl3 = *reinterpret_cast<void***>(v2);
    void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl3[0x1a])(v2);
    void** vtbl4 = *reinterpret_cast<void***>(r2);
    void* res2 = reinterpret_cast<void*(*)(void*)>(vtbl4[3])(r2);
    out[1] = res2;

    void* v3 = context->unk08;
    void** vtbl5 = *reinterpret_cast<void***>(v3);
    return reinterpret_cast<void*(*)(void*, void**, void*)>(vtbl5[0x35])(v3, out, r9);
}

// @f4 0x1423fb300  Scaleform/render/Render_DrawableImage_HW.cpp:366
// Does nothing (an empty override or callback).
void Scaleform_Render_DICommand_Threshold_ExecuteHWCopyAction()
{
}

// @f4 0x1423fb310  Scaleform/render/Render_DrawableImage_HW.cpp:43
struct Src
{
    uint64_t a;      // 0x00
    uint64_t tag0;   // 0x08
    uint64_t tag1;   // 0x10
    int x0;          // 0x18
    int y0;          // 0x1c
    uint64_t c;      // 0x20
    int x1;          // 0x28
    int y1;          // 0x2c
};

struct F2 { float x, y; };

void Scaleform_Render_DICommand_ApplyFilter_ExecuteHWGetImages(Src* src, uint64_t* tags, float* out)
{
    tags[0] = src->tag0;
    F2 f1;
    f1.x = (float)src->x1;
    f1.y = (float)src->y1;
    out[0] = f1.x;
    out[1] = f1.y;
    tags[1] = src->tag1;
    F2 f0;
    f0.x = (float)src->x0;
    f0.y = (float)src->y0;
    out[2] = f0.x;
    out[3] = f0.y;
}

// @f4 0x1423fb360  Scaleform/render/Render_DrawableImage_HW.cpp:274
namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteHWGetImages {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fb360

namespace Scaleform {
typedef long                SInt32;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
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
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    inline void SetSize(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline const Size<T>& operator =  ( const Size<T> &sz )   { SetSize(sz); return *this; }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Point<T> TopLeft() const       { return Point<T>(this->x1, this->y1); }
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
};
}}
namespace Scaleform { namespace Render {
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    Ptr<DrawableImage>  pAlphaSource;
    Point<SInt32>       AlphaPoint;
    virtual void ExecuteHWGetImages( DrawableImage** images, Size<float>* readOffsets) const;
};
}}
namespace Scaleform { namespace Render {
void DICommand_CopyPixels::ExecuteHWGetImages( DrawableImage** images, Size<float>* readOffsets) const
{
    unsigned index = 0;
    images[index] = pImage;
    readOffsets[index++] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
    images[index] = pSource;
    readOffsets[index++] = Size<float>((float)SourceRect.TopLeft().x, (float)SourceRect.TopLeft().y);
    images[index] = pAlphaSource;
    readOffsets[index++] = Size<float>((float)AlphaPoint.x, (float)AlphaPoint.y);
}
}}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteHWGetImages

// @f4 0x1423fb3d0  Scaleform/render/Renderer2D.h:66
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_Render_Renderer2D_GetImpl(UnkObject* self) {
    return self->unk10;
}

// @f4 0x1423fb3e0  Scaleform/render/render_types2d.h:452
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

Arg1* Scaleform_Render_Rect_long_GetSize(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u8 - apThis->u0;
	apArg1->u4 = apThis->uc - apThis->u4;
	return apArg1;
}

// @f4 0x1423fb400  Scaleform/render/render_types2d.h:65
// movss dword ptr [rcx + 4], xmm1. // src: reasoned name

void Scaleform_Render_Size_float_SetHeight(void* self, float h)
{
    *(float*)((char*)self + 4) = h;
}

// @f4 0x1423fb410  Scaleform/render/render_types2d.h:64
// Stores the second of two incoming floats in the object's first field.
struct FloatHolder {
    float value;  // 0x00
};

void Scaleform_Render_Size_float_SetWidth(FloatHolder* object, float value)
{
    object->value = value;
}

// @f4 0x142b36570  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
