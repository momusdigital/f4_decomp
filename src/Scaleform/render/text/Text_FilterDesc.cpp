// Functions of Scaleform/render/text/Text_FilterDesc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <new>

// @f4 0x1423e59f0  Scaleform/render/text/Text_FilterDesc.cpp:45
namespace ns_Scaleform_Render_Text_TextFilter_LoadFilterDesc {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_FilterDesc.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e59f0
extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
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
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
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
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline bool            operator == (Color c) const        { return Raw == c.Raw; }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask     = 0x07,
        Mode_Knockout       = 0x10,
        Mode_Inner          = 0x20,
        Mode_HideObject     = 0x40,
        Mode_Highlight      = 0x80,
        Mode_FlagsMask      = 0xF0
    };
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    FilterType GetFilterType() const { return Type; }
protected:
    FilterType Type;
};
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
    float   GetDistance() const   { return Distance; }
    float   GetAngle() const      { return Angle; }
protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};
class BlurFilter : public BlurFilterImpl
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UInt8            ShadowAlpha;
    void UpdateShadowOffset()
    {
        ShadowParams.Offset =
            BlurFilterParams::CalcOffsetByAngleDistance(ShadowAngle, ShadowDistance);
    }
    void LoadFilterDesc(const Filter* filter);
};
}}}
namespace Scaleform { namespace Render {
struct GlyphParam
{
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
};
}}
namespace Scaleform { namespace Render { namespace Text {
void TextFilter::LoadFilterDesc(const Filter* filter)
{
    Render::FilterType filterType = filter->GetFilterType();
    if (filterType == Render::Filter_Blur)
    {
        const BlurFilter* f = (const BlurFilter*)filter;
        const BlurFilterParams &bfp = f->GetParams();
        BlurX        = bfp.BlurX;
        BlurY        = bfp.BlurY;
        BlurStrength = bfp.Strength;
        return;
    }
    else if ((filterType == Render::Filter_Shadow ||
              filterType == Render::Filter_Glow) &&
              (ShadowParams.Colors[0] == 0 || ShadowDistance == 0))
    {
        const BlurFilter* f = (const BlurFilter*)filter;
        const BlurFilterParams &bfp = f->GetParams();
        ShadowFlags = 0;
        if (bfp.Mode & BlurFilterParams::Mode_Knockout)
            ShadowFlags |= GlyphParam::KnockOut;
        if (bfp.Mode & BlurFilterParams::Mode_HideObject)
            ShadowFlags |= GlyphParam::HideObject;
        if (bfp.Passes >= 1)
            ShadowFlags |= GlyphParam::FineBlur;
        ShadowParams.Mode     = 0;
        ShadowParams.BlurX    = bfp.BlurX;
        ShadowParams.BlurY    = bfp.BlurY;
        ShadowParams.Strength = bfp.Strength;
        ShadowParams.Colors[0]= bfp.Colors[0];
        ShadowParams.Colors[1]= bfp.Colors[1];
        ShadowAlpha = ShadowParams.Colors[0].GetAlpha();
        ShadowAngle = f->GetAngle();
        ShadowDistance = f->GetDistance();
        UpdateShadowOffset();
        return;
    }
}
}}}
}   // namespace ns_Scaleform_Render_Text_TextFilter_LoadFilterDesc

// @f4 0x1423e5af0  Scaleform/render/text/Text_FilterDesc.cpp:24
namespace ns_Scaleform_Render_Text_TextFilter_SetDefaultShadow {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_FilterDesc.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e5af0
extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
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
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UInt8            ShadowAlpha;
    void SetDefaultShadow();
    void UpdateShadowOffset()
    {
        ShadowParams.Offset =
            BlurFilterParams::CalcOffsetByAngleDistance(ShadowAngle, ShadowDistance);
    }
};
}}}
namespace Scaleform { namespace Render {
struct GlyphParam
{
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
};
}}
namespace Scaleform { namespace Render { namespace Text {
void TextFilter::SetDefaultShadow()
{
    BlurX                 = 0;
    BlurY                 = 0;
    BlurStrength          = 1.0f;
    ShadowParams.Mode     = 0;
    ShadowParams.BlurX    = 0;
    ShadowParams.BlurY    = 0;
    ShadowParams.Strength = 1.0f;
    ShadowParams.Colors[0]= 0;
    ShadowFlags    = GlyphParam::FineBlur;
    ShadowAlpha    = 255;
    ShadowAngle    = 3.1415926535897932384626433832795f / 4.0f;
    ShadowDistance = 4.0;
    UpdateShadowOffset();
}
}}}
}   // namespace ns_Scaleform_Render_Text_TextFilter_SetDefaultShadow

// @f4 0x1423e5b80  Scaleform/render/text/Text_FilterDesc.h:57
struct Offset2
{
    float x;
    float y;

    void Set(const float& newX, const float& newY)
    {
        y = newY;
        x = newX;
    }
};

struct OrbitPoint
{
    unsigned char baseState[0x2c];
    Offset2 offset;
    unsigned char animationState[0x10];
    float phase;
    float radius;
};

void Scaleform_Render_Text_TextFilter_UpdateShadowOffset(OrbitPoint* point)
{
    const float x = cosf(point->phase) * point->radius;
    const float y = sinf(point->phase) * point->radius;
    point->offset.Set(x, y);
}
