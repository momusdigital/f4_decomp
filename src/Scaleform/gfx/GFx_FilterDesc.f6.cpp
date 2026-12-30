// Functions of Scaleform/gfx/GFx_FilterDesc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14242a6b0  Scaleform/gfx/GFx_FilterDesc.cpp:179
// src: PC_PDB_2019 0x14242a6b0

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void pad08();
    virtual void pad10();
    virtual void pad18();
    virtual void pad20();
    virtual void pad28();
    virtual void pad30();
    virtual void pad38();
    virtual void pad40();
    virtual void pad48();
    virtual void* Alloc(size_t size, const void* debugInfo = 0);
    virtual void pad58();
    virtual void pad60();
    virtual void pad68();
    virtual void pad70();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class Memory {
public:
    static MemoryHeap* pGlobalHeap;
};

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    // SF_RefCount.h:72
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

template <class Base, int Stat>
class __declspec(novtable) RefCountBaseStatImpl : public Base {
public:
    RefCountBaseStatImpl() {}
    void* operator new(size_t n, MemoryHeap* pheap) {
        return pheap->Alloc(n, 0);
    }
    void operator delete(void*, MemoryHeap*) {}
    void operator delete(void*) {}
};

template <class T, int Stat>
class __declspec(novtable) RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {
public:
    RefCountBase() {}
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(C* p) : pObject(p) {
        if (p) p->AddRef();
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }

    Ptr<C>& operator=(C* p) {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }

    template <class R>
    Ptr<C>& operator=(const Ptr<R>& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    void SetRaw(C* p) {
        if (pObject) pObject->Release();
        pObject = p;
    }

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

enum FilterType {
    Filter_Blur = 0,
    Filter_Shadow = 1,
    Filter_Glow = 2,
    Filter_Bevel = 3,
    Filter_ColorMatrix = 4
};

struct Color {
    struct Channels {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };
    Channels c;

    Color() {}
    Color(const Color& o) : c(o.c) {}
    Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        SetRGBA(r, g, b, a);
    }
    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        c.Red = r;
        c.Green = g;
        c.Blue = b;
        c.Alpha = a;
    }
};

template <class T>
struct Point {
    T x;
    T y;
    Point() : x(0), y(0) {}
    Point(T px, T py) : x(px), y(py) {}
    Point(const Point<T>& p) : x(p.x), y(p.y) {}
};

struct BlurFilterParams {
    unsigned int Mode;
    unsigned int Passes;
    float BlurX;
    float BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];

    BlurFilterParams()
        : Mode(0)
        , Passes(1)
        , BlurX(100.0f)
        , BlurY(100.0f)
        , Offset(0.0f, 0.0f)
        , Strength(1.0f)
    {
        Colors[0].SetRGBA(0, 0, 0, 255);
        Colors[1].SetRGBA(0, 0, 0, 0);
    }
};

class __declspec(novtable) Filter : public RefCountBase<Filter, 2> {
public:
    Filter(FilterType type) : Type(type), Frozen(false) {}
    virtual Filter* Clone(MemoryHeap* pheap = 0) const = 0;

    FilterType Type;
    bool Frozen;
};

class __declspec(novtable) BlurFilterImpl : public Filter {
public:
    BlurFilterImpl(FilterType type, const BlurFilterParams& params)
        : Filter(type)
        , Params(params)
        , Distance(0.0f)
        , Angle(0.0f)
    {}

    BlurFilterParams Params;
    float Distance;
    float Angle;
};

class BlurFilter : public BlurFilterImpl {
public:
    BlurFilter(const BlurFilterParams& params)
        : BlurFilterImpl(Filter_Blur, params)
    {}
    virtual ~BlurFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class ShadowFilter : public BlurFilterImpl {
public:
    ShadowFilter(const BlurFilterParams& params, float angle, float dist);
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class GlowFilter : public BlurFilterImpl {
public:
    GlowFilter(const BlurFilterParams& params)
        : BlurFilterImpl(Filter_Glow, params)
    {}
    virtual ~GlowFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class BevelFilter : public BlurFilterImpl {
public:
    BevelFilter(const BlurFilterParams& params, float angle, float dist);
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
};

class ColorMatrixFilter : public Filter {
public:
    ColorMatrixFilter();
    virtual Filter* Clone(MemoryHeap* pheap = 0) const;
    float& operator[](unsigned int i) { return MatrixData[i]; }
    float MatrixData[20];
};

class FilterSet {
public:
    void AddFilter(Filter* filter);
};

// @f4-second-body
// Q14: non-escaping constructor body so BlurFilterParams copy interleaves in BlurFilter/GlowFilter
ShadowFilter::ShadowFilter(const BlurFilterParams& params, float angle, float dist)
    : BlurFilterImpl(Filter_Shadow, params) {
    Angle = angle;
    Distance = dist * 20.0f;
    for (int i = 0; i < 4; i++) {
        Params.Offset.x = cosf(Angle) * Distance;
        Params.Offset.y = sinf(Angle) * Distance;
    }
}

// @f4-second-body
// Q14: non-escaping constructor body so BlurFilterParams copy interleaves in BlurFilter/GlowFilter
BevelFilter::BevelFilter(const BlurFilterParams& params, float angle, float dist)
    : BlurFilterImpl(Filter_Bevel, params) {
    Angle = angle;
    Distance = dist * 20.0f;
    for (int i = 0; i < 4; i++) {
        Params.Offset.x = cosf(Angle) * Distance;
        Params.Offset.y = sinf(Angle) * Distance;
    }
}

} // namespace Render

namespace GFx {

struct StreamContext {
    const unsigned char* pData;
    size_t DataSize;
    size_t CurByteIndex;
    unsigned int CurBitIndex;

    void Align() {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    unsigned char ReadU8() {
        Align();
        return pData[CurByteIndex++];
    }

    float ReadFloat() {
        Align();
        const unsigned char* p = pData + CurByteIndex;
        unsigned int v = p[3];
        v = (v << 8) | p[2];
        v = (v << 8) | p[1];
        v = (v << 8) | p[0];
        CurByteIndex += 4;
        union {
            unsigned int i;
            float f;
        } u;
        u.i = v;
        return u.f;
    }
};

template <class T>
void ReadBlurFilter(T* ps, Render::BlurFilterParams* params, float* dist, float* angle,
                    unsigned int readFlags, Render::FilterType type, unsigned int passMask);

// @f4-second-body
// Q14: same-TU non-escaping body matching GFx_FilterDesc.obj mod-ref IPA
template <>
void ReadBlurFilter<StreamContext>(StreamContext* ps, Render::BlurFilterParams* params, float* dist, float* angle,
                                   unsigned int readFlags, Render::FilterType type, unsigned int passMask) {
    params->Mode = type;
    params->Passes = passMask;
    params->BlurX = ps->ReadFloat();
    params->BlurY = ps->ReadFloat();
    if (dist) *dist = ps->ReadFloat();
    if (angle) *angle = ps->ReadFloat();
    for (unsigned int i = 0; i < readFlags; i++) {
        params->Offset.x += ps->ReadFloat();
        params->Offset.y += ps->ReadFloat();
        params->Strength += ps->ReadFloat();
        params->Colors[0].c.Red = ps->ReadU8();
        params->Colors[1].c.Alpha = ps->ReadU8();
    }
}

template <class T>
unsigned int LoadFilters(T* ps, Render::FilterSet* filters) {
    // Q14: reference local to match operand-sort index order in Convolution filter case
    StreamContext& s = *ps;
    unsigned char numFilters = s.ReadU8();
    unsigned int count = 0;
    float angle = 0.0f;
    float distance = 0.0f;
    MemoryHeap* pheap = filters ? Memory::pGlobalHeap->GetAllocHeap(filters) : Memory::pGlobalHeap;

    while (numFilters--) {
        unsigned char filterType = s.ReadU8();
        unsigned int skipBytes = 0;
        Ptr<Render::Filter> filter;
        Render::BlurFilterParams params;

        switch (filterType) {
        case 0:
            ReadBlurFilter(ps, &params, &angle, &distance, 0xD, Render::Filter_Shadow, 0x1F);
            filter.SetRaw(new (pheap) Render::ShadowFilter(params, angle, distance));
            break;
        case 1:
            ReadBlurFilter(ps, &params, 0, 0, 0, Render::Filter_Blur, 0xF8);
            filter.SetRaw(new (pheap) Render::BlurFilter(params));
            break;
        case 2:
            ReadBlurFilter(ps, &params, 0, 0, 9, Render::Filter_Glow, 0x1F);
            filter.SetRaw(new (pheap) Render::GlowFilter(params));
            break;
        case 3:
            ReadBlurFilter(ps, &params, &angle, &distance, 0xF, Render::Filter_Bevel, 0xF);
            filter.SetRaw(new (pheap) Render::BevelFilter(params, angle, distance));
            break;
        case 5:
            {
                unsigned int cols = s.ReadU8();
                unsigned int rows = s.ReadU8();
                skipBytes = rows * cols * 4 + 13;
            }
            break;
        case 6:
            {
                static const unsigned char ColorMatrixIndex[20] = {
                    0, 1, 2, 3, 16,
                    4, 5, 6, 7, 17,
                    8, 9, 10, 11, 18,
                    12, 13, 14, 15, 19
                };
                Ptr<Render::ColorMatrixFilter> cmf;
                cmf.SetRaw(new (pheap) Render::ColorMatrixFilter());
                filter = cmf;
                for (unsigned int i = 0; i < 20; i++) {
                    (*cmf)[ColorMatrixIndex[i]] = s.ReadFloat();
                }
                for (unsigned int i = 16; i < 20; i++) {
                    (*cmf)[i] *= 1.0f / 255.0f;
                }
                count++;
            }
            break;
        case 4:
        case 7:
            {
                unsigned char numColors = s.ReadU8();
                skipBytes = numColors * 4 + numColors + 19;
            }
            break;
        }

        if (filters && filter) {
            filters->AddFilter(filter);
            count++;
        }

        while (skipBytes--) {
            s.ReadU8();
        }
    }

    return count;
}

template unsigned int LoadFilters<StreamContext>(StreamContext* ps, Render::FilterSet* filters);

} // namespace GFx
} // namespace Scaleform
