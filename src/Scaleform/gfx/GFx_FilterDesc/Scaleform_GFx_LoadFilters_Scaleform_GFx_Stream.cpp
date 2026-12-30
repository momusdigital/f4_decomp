#include "f4_common.h"
#include <new>

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// Render filter vftables without symbol-map names.
extern const void* const Scaleform_Render_BlurFilterImpl_vftable[];   // RefCountVImpl
extern const void* const Scaleform_Render_BlurFilter_vftable[];   // BlurFilter
extern const void* const Scaleform_Render_GlowFilter_vftable[];   // GlowFilter
// SWF colour-matrix order -> ColorMatrixFilter element index.
extern const Scaleform::UByte Scaleform_GFx_LoadFilters_Scaleform_GFx_Stream_Index[20];
extern const float real_3b808081;   // 1.0f / 255.0f

namespace Scaleform
{
namespace Memory
{
    inline MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    inline MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
}
}

inline void* operator new(size_t sz, Scaleform::MemoryHeap* pheap) { return pheap->Alloc(sz, (const Scaleform::AllocInfo*)0); }
inline void operator delete(void*, Scaleform::MemoryHeap*) {}

namespace Scaleform
{
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class __declspec(novtable) RefCountVImpl : public RefCountImplCore
{
public:
    RefCountVImpl() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BlurFilterImpl_vftable; }

    void AddRef();
    void Release();
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr& operator=(C& obj)
    {
        if (pObject)
            pObject->Release();
        pObject = &obj;
        return *this;
    }

    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render
{
    template <class T>
    class Point
    {
    public:
        Point(T x_, T y_) : x(x_), y(y_) {}
        Point(const Point& pt) { SetPoint(pt.x, pt.y); }
        void SetPoint(T x_, T y_)
        {
            x = x_;
            y = y_;
        }

        T x;
        T y;
    };

    class Color
    {
    public:
        struct Rgb32
        {
            UByte Blue;
            UByte Green;
            UByte Red;
            UByte Alpha;
        };

        Color() {}
        void SetRGBA(UByte r, UByte g, UByte b, UByte a)
        {
            Channels.Red = r;
            Channels.Green = g;
            Channels.Blue = b;
            Channels.Alpha = a;
        }
        Color(const Color& c) { Raw = c.Raw; }
        void SetAlpha(UByte a) { Channels.Alpha = a; }

        union
        {
            Rgb32 Channels;
            unsigned int Raw;
        };
    };

    enum FilterType
    {
        Filter_Blur = 0,
        Filter_Shadow = 1,
        Filter_Glow = 2,
        Filter_Bevel = 3
    };

    struct BlurFilterParams
    {
        BlurFilterParams() : Mode(Filter_Blur), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0, 0), Strength(1.0f)
        {
            Colors[0].SetRGBA(0, 0, 0, 255);
            Colors[1].SetRGBA(0, 0, 0, 0);
        }

        unsigned int Mode;
        unsigned int Passes;
        float BlurX;
        float BlurY;
        Point<float> Offset;
        float Strength;
        Color Colors[2];
    };

    class __declspec(novtable) Filter : public RefCountVImpl
    {
    public:
        Filter(FilterType type) : Type(type), Frozen(false) {}

        FilterType Type;
        bool Frozen;
    };

    class __declspec(novtable) BlurFilterImpl : public Filter
    {
    public:
        BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params(params), Distance(0), Angle(0) {}

        BlurFilterParams Params;
        float Distance;
        float Angle;
    };

    class __declspec(novtable) BlurFilter : public BlurFilterImpl
    {
    public:
        BlurFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Blur, params)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BlurFilter_vftable;
        }
    };

    class __declspec(novtable) GlowFilter : public BlurFilterImpl
    {
    public:
        GlowFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Glow, params)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_GlowFilter_vftable;
        }
    };

    class ShadowFilter : public BlurFilterImpl
    {
    public:
        ShadowFilter(const BlurFilterParams& params, float angle, float distance);
    };

    class BevelFilter : public BlurFilterImpl
    {
    public:
        BevelFilter(const BlurFilterParams& params, float angle, float distance);
    };

    class ColorMatrixFilter : public Filter
    {
    public:
        ColorMatrixFilter();

        float& operator[](unsigned index) { return Matrix[index]; }

        float Matrix[20];
    };

    class FilterSet
    {
    public:
        void AddFilter(Filter* filter);
    };
}

namespace GFx
{
    class Stream
    {
    public:
        void Align() { UnusedBits = 0; }
        UByte ReadU8()
        {
            Align();
            if ((int)(DataSize - Pos) < 1)
                PopulateBuffer1();
            return pBuffer[Pos++];
        }
        unsigned int ReadU32()
        {
            Align();
            if ((int)(DataSize - Pos) < 4)
                PopulateBuffer(4);
            unsigned int val = (unsigned int)pBuffer[Pos] | ((unsigned int)pBuffer[Pos + 1] << 8) | ((unsigned int)pBuffer[Pos + 2] << 16) |
                               ((unsigned int)pBuffer[Pos + 3] << 24);
            Pos += 4;
            return val;
        }
        float ReadFloat()
        {
            union
            {
                unsigned int u;
                float f;
            } v;
            v.u = ReadU32();
            return v.f;
        }

    private:
        bool PopulateBuffer(int size);
        bool PopulateBuffer1();

    public:
        void* vfptr;
        void* pLog;
        void* pParseControl;
        unsigned int ParseFlags;
        void* pInput;
        UByte CurrentByte;
        UByte UnusedBits;
        char FileName[0x10];
        void* TagStack;
        unsigned int TagStackEntryCount;
        unsigned int Pos;
        unsigned int DataSize;
        unsigned int FilePos;
        bool ResyncFile;
        UByte* pBuffer;
        unsigned int BufferSize;
    };

    enum FilterTypeSwf
    {
        Filter_DropShadow = 0,
        Filter_BlurSwf = 1,
        Filter_GlowSwf = 2,
        Filter_BevelSwf = 3,
        Filter_GradientGlow = 4,
        Filter_Convolution = 5,
        Filter_AdjustColor = 6,
        Filter_GradientBevel = 7
    };

    template <class T>
    void ReadBlurFilter(T* ps, Render::BlurFilterParams* params, float* angle, float* distance, unsigned flags, Render::FilterType type,
                        unsigned modeMask);

    // src: PC_PDB_2019 0x14242af30
    template <class T>
    unsigned LoadFilters(T* ps, Render::FilterSet* filters)
    {
        UByte filterCount = ps->ReadU8();
        unsigned numFilters = 0;
        float angle = 0, distance = 0;
        MemoryHeap* pheap = filters ? Memory::GetHeapByAddress(filters) : Memory::GetGlobalHeap();

        while (filterCount--)
        {
            FilterTypeSwf filterType = (FilterTypeSwf)ps->ReadU8();
            unsigned len = 0;
            Ptr<Render::Filter> filter;
            Render::BlurFilterParams params;

            switch (filterType)
            {
            case Filter_DropShadow:
                ReadBlurFilter(ps, &params, &angle, &distance, 0xd, Render::Filter_Shadow, 0x1f);
                filter = *new (pheap) Render::ShadowFilter(params, angle, distance);
                break;

            case Filter_BlurSwf:
                ReadBlurFilter(ps, &params, (float*)0, (float*)0, 0, Render::Filter_Blur, 0xf8);
                filter = *new (pheap) Render::BlurFilter(params);
                break;

            case Filter_GlowSwf:
                ReadBlurFilter(ps, &params, (float*)0, (float*)0, 9, Render::Filter_Glow, 0x1f);
                filter = *new (pheap) Render::GlowFilter(params);
                break;

            case Filter_BevelSwf:
                ReadBlurFilter(ps, &params, &angle, &distance, 0xf, Render::Filter_Bevel, 0xf);
                filter = *new (pheap) Render::BevelFilter(params, angle, distance);
                break;

            case Filter_Convolution:
            {
                unsigned matrixX = ps->ReadU8();
                unsigned matrixY = ps->ReadU8();
                len = 4 * matrixX * matrixY + 13;
                break;
            }

            case Filter_AdjustColor:
            {
                Render::ColorMatrixFilter* cmf = new (pheap) Render::ColorMatrixFilter();
                filter = cmf;
                for (unsigned i = 0; i < 20; i++)
                    (*cmf)[Scaleform_GFx_LoadFilters_Scaleform_GFx_Stream_Index[i]] = ps->ReadFloat();
                (*cmf)[16] *= 1.0f / 255.0f;
                (*cmf)[17] *= 1.0f / 255.0f;
                (*cmf)[18] *= 1.0f / 255.0f;
                (*cmf)[19] *= 1.0f / 255.0f;
                numFilters++;
                cmf->Release();
                break;
            }

            case Filter_GradientGlow:
            case Filter_GradientBevel:
            {
                UByte numColors = ps->ReadU8();
                len = numColors * 5 + 19;
                break;
            }
            }

            if (filters && filter)
            {
                filters->AddFilter(filter);
                numFilters++;
            }
            while (len--)
                ps->ReadU8();
        }
        return numFilters;
    }

    template unsigned LoadFilters<Stream>(Stream* ps, Render::FilterSet* filters);

}
}
