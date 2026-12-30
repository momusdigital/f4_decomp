// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp:2812, TextField::GetFilters
#include <stddef.h>

#define SF_MATH_PI (double(3.14159265358979323846)) // src: Kernel/SF_Math.h:43
#define SF_DEGTORAD(d) (double(d)*(SF_MATH_PI)/(double(180.0))) // src: Kernel/SF_Math.h:57

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

class MemoryHeap
{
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
    virtual void* Alloc(UPInt size, const void* info = 0);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107
extern char Scaleform_Render_BlurFilter_vftable; // src: Render::BlurFilter vftable, Render/Render_Filters.h:129

namespace Scaleform {

class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL, operator new(UPInt) via SF_ALLOC)
// src: Kernel/SF_Memory.h:123 (Memory::Alloc -> pGlobalHeap->Alloc(size))
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { }
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

} // Scaleform

namespace Scaleform { namespace Render {

class Color
{
public:
    struct Rgb32
    {
        UInt8 Blue;
        UInt8 Green;
        UInt8 Red;
        UInt8 Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color() { }
    Color(UInt32 raw32) { SetColor(raw32); }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    void SetColor(UInt32 raw) { Raw = raw; }
    void SetRGBA(UInt8 r, UInt8 g, UInt8 b, UInt8 a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
};

template<class T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) : x(x2), y(y2) { }
};
typedef Point<float> PointF;

// src: Render/Render_Twips.h:25
template<typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }

// src: Render/Render_FilterParams.h:38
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
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80,
        Mode_FlagsMask  = 0xF0
    };
    unsigned Mode;
    unsigned Passes;
    float    BlurX, BlurY;
    PointF   Offset;
    float    Strength;
    Color    Colors[2];

    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0, 0), Strength(1)
    {
        Colors[0].SetRGBA(0, 0, 0, 0xFF);
        Colors[1].SetRGBA(0, 0, 0, 0);
    }
};

// src: Render/Render_Filters.h:38
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    Filter(FilterType type)
        : Type(type), Frozen(false)
    { }
    virtual Filter* Clone(MemoryHeap* heap = 0) const = 0;
    virtual bool    IsContributing() const = 0;
    virtual bool    CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const = 0;
    bool    IsFrozen() const { return Frozen; }
protected:
    FilterType Type;
    bool       Frozen;
};

// src: Render/Render_Filters.h:71
class BlurFilterImpl : public Filter
{
public:
    BlurFilterImpl(FilterType type)
        : Filter(type), Distance(0.0f), Angle(0.0f)
    {
        Params.Mode &= ~BlurFilterParams::Mode_FilterMask;
        Params.Mode |= type;
    }
    const BlurFilterParams& GetParams() const { return Params; }
    BlurFilterParams&       GetParams()       { return Params; }
    float GetDistance() const { return Distance; }
    float GetAngle() const    { return Angle; }
    virtual bool CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const;
protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};

// src: Render/Render_Filters.h:129
class BlurFilter : public BlurFilterImpl
{
public:
    BlurFilter(float blurx = 4.0f, float blury = 4.0f, unsigned passes = 1)
        : BlurFilterImpl(Filter_Blur)
    {
        Params.BlurX   = PixelsToTwips(blurx);
        Params.BlurY   = PixelsToTwips(blury);
        *reinterpret_cast<char**>(this) = &Scaleform_Render_BlurFilter_vftable;
        Params.Passes  = passes;
    }
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
};

// src: Render/Render_Filters.h:155
class ShadowFilter : public BlurFilterImpl
{
public:
    ShadowFilter(float angle = SF_DEGTORAD(45.0f), float dist = 4.0f,
                 float blurx = 4.0f, float blury = 4.0f,
                 unsigned passes = 1);
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
    virtual bool    CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const;
};

// src: Render/Render_Filters.h:188
class GlowFilter : public BlurFilterImpl
{
public:
    GlowFilter(float blurx = 6.0f, float blury = 6.0f,
               unsigned passes = 1);
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
};

// src: Render/Render_Filters.h:364
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    char pad[0x38 - 0x10];
    FilterSet(Filter* filter = 0);
    void AddFilter(Filter* filter);
};

}} // Scaleform::Render

namespace Scaleform { namespace Render {

class TreeNode
{
public:
    virtual ~TreeNode();
};

class TreeText : public TreeNode
{
public:
    enum FilterType
    {
        Filter_Unknown    = 0,
        Filter_DropShadow = 1,
        Filter_Blur       = 2,
        Filter_Glow       = 3
    };
    enum FilterFlagsType
    {
        FilterFlag_KnockOut   = 0x20,
        FilterFlag_HideObject = 0x40,
        FilterFlag_FineBlur   = 0x80
    };
    struct Filter
    {
        unsigned Type;
        union
        {
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
            } Blur;
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
                UInt32 Color;
                UInt8 Flags;
            } Glow;
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
                UInt32 Color;
                UInt8 Flags;
                float Angle;
                float Distance;
            } DropShadow;
        };
        Filter() : Type(Filter_Unknown) { InitByDefaultValues(); }
        Filter(FilterType ft) : Type(ft) { InitByDefaultValues(); }
        void InitByDefaultValues();
    };
    UPInt GetFilters(Filter* filtersBuf, UPInt filtersCntInBuf);
};

}} // Scaleform::Render

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    char pad[0xf0 - 8];
    virtual const Render::FilterSet* GetFilters() const;
    Render::TreeNode* GetRenderNode() const;
};

class TextField : public DisplayObjectBase
{
public:
    mutable Ptr<Render::FilterSet> pFilters;
    virtual const Render::FilterSet* GetFilters() const;
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx {

// src: GFx/GFx_TextField.cpp:2801
static unsigned TextFilterFlags2Mode(UInt8 flags)
{
    unsigned m = 0;
    if (flags & Render::TreeText::FilterFlag_KnockOut)
        m |= Render::BlurFilterParams::Mode_Knockout;
    if (flags & Render::TreeText::FilterFlag_HideObject)
        m |= Render::BlurFilterParams::Mode_HideObject;
    if (flags & Render::TreeText::FilterFlag_FineBlur)
        m |= Render::BlurFilterParams::Mode_Highlight;
    return m;
}

// src: GFx/GFx_TextField.cpp:2812
const Render::FilterSet* TextField::GetFilters() const
{
    if (GetRenderNode() && !pFilters)
    {
        Render::TreeText* textNode = static_cast<Render::TreeText*>(GetRenderNode());
        Render::TreeText::Filter filters[3];
        UPInt n = textNode->GetFilters(filters, sizeof(filters)/sizeof(filters[0]));
        if (n > 0)
        {
            pFilters = *new Render::FilterSet;
            for (UPInt i = 0; i < n; ++i)
            {
                const Render::TreeText::Filter& textFilter = filters[i];
                switch(textFilter.Type)
                {
                case Render::TreeText::Filter_Blur:
                    {
                        Ptr<Render::BlurFilter> f = *new Render::BlurFilter(
                            textFilter.Blur.BlurX, textFilter.Blur.BlurY);
                        f->GetParams().Strength = textFilter.Blur.Strength/100.f;
                        pFilters->AddFilter(f);
                    }
                    break;
                case Render::TreeText::Filter_DropShadow:
                    {
                        Ptr<Render::ShadowFilter> f = *new Render::ShadowFilter(
                            float(SF_DEGTORAD(textFilter.DropShadow.Angle)), textFilter.DropShadow.Distance,
                            textFilter.DropShadow.BlurX, textFilter.DropShadow.BlurY);
                        f->GetParams().Strength  = textFilter.DropShadow.Strength/100.f;
                        f->GetParams().Colors[0] = textFilter.DropShadow.Color;
                        f->GetParams().Mode = TextFilterFlags2Mode(textFilter.DropShadow.Flags);
                        pFilters->AddFilter(f);
                    }
                    break;
                case Render::TreeText::Filter_Glow:
                    {
                        Ptr<Render::GlowFilter> f = *new Render::GlowFilter(
                            textFilter.Glow.BlurX, textFilter.Glow.BlurY);
                        f->GetParams().Strength  = textFilter.Glow.Strength/100.f;
                        f->GetParams().Colors[0] = textFilter.Glow.Color;
                        f->GetParams().Mode = TextFilterFlags2Mode(textFilter.Glow.Flags);
                        pFilters->AddFilter(f);
                    }
                    break;
                default:;
                }
            }
        }
        else
            pFilters = NULL;
    }
    return pFilters;
}

}} // namespace Scaleform::GFx
