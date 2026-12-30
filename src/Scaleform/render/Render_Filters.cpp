// Functions of Scaleform/render/Render_Filters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <math.h>
#include <stddef.h>
#include <new>
#include "enums/Scaleform_Render.h"

// @f4 0x1423276e0  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_CacheAsBitmapFilter {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Filter_ctor_CacheAsBitmapFilter(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Filter_ctor_CacheAsBitmapFilter(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_ctor_CacheAsBitmapFilter

// @f4 0x1423277a0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_ctor

// @f4 0x142327810  Scaleform/render/Render_Filters.h:247
namespace ns_Scaleform_Render_BevelFilter_ctor_BlurFilterParams {
// The virtual function tables of the two filter classes; the shared symbols do not name them.
extern const void* const Scaleform_Render_BlurFilterImpl_vftable[];
extern const void* const Scaleform_Render_BevelFilter_vftable[];

extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform {

// The root of the counted classes.  The count is volatile in the library's own declaration (SF_RefCount.h:70).
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    RefCountImplCore() : RefCount(1) {}

    volatile int32_t RefCount;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
    Point(const Point& p) { SetPoint(p.x, p.y); }
    Point& operator=(const Point& p) { x = p.x; y = p.y; return *this; }
    void SetPoint(T px, T py) { x = px; y = py; }
};

struct Color {
    uint32_t Raw;
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}
};

struct BlurFilterParams {
    uint32_t Mode;
    uint32_t Passes;
    float BlurX;
    float BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
};

class __declspec(novtable) FilterImpl : public RefCountImplCore {
public:
    FilterImpl(uint32_t type) : Type(type), Frozen(false) {}

    uint32_t Type;
    bool Frozen;
};

// Stands for BlurFilterImpl's own virtual function table, which the shared symbols do not name: sets it where
// the compiler would.
class __declspec(novtable) BlurFilterImplTable : public FilterImpl {
public:
    BlurFilterImplTable(uint32_t type) : FilterImpl(type)
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BlurFilterImpl_vftable;
    }
};

class __declspec(novtable) BlurFilterImpl : public BlurFilterImplTable {
public:
    BlurFilterImpl(uint32_t type, const BlurFilterParams& params)
        : BlurFilterImplTable(type), Params(params), Distance(0.0f), Angle(0.0f) {}

    BlurFilterParams Params;
    float Distance;
    float Angle;
};

// Stands for BevelFilter's own virtual function table in the same way.
class __declspec(novtable) BevelFilterTable : public BlurFilterImpl {
public:
    BevelFilterTable(const BlurFilterParams& params) : BlurFilterImpl(3, params)
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BevelFilter_vftable;
    }
};

class __declspec(novtable) BevelFilter : public BevelFilterTable {
public:
    BevelFilter(const BlurFilterParams& params, float angle, float dist);
};

// src: PC_PDB_2019 0x142327810
BevelFilter::BevelFilter(const BlurFilterParams& params, float angle, float dist)
    : BevelFilterTable(params)
{
    Angle = angle;
    Distance = dist * 20.0f;
    Params.Offset = Point<float>(cosf(Angle) * Distance, sinf(Angle) * Distance);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_BevelFilter_ctor_BlurFilterParams

// @f4 0x142327a50  Scaleform/render/Render_Filters.cpp:110
namespace ns_Scaleform_Render_ColorMatrixFilter_ctor {
struct ColorMatrixFilter;

struct ColorMatrixFilter
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    uint8_t pad1c[0xc];
    float m28; // +0x28
    uint8_t pad2c[0xc];
    float m38; // +0x38
    uint8_t pad3c[0xc];
    float m48; // +0x48
    uint8_t pad4c[0xc];
    float m58; // +0x58
};


extern __m128 ColorMatrix_Identity;
extern __m128 ColorMatrix_Identity_4;
extern __m128 ColorMatrix_Identity_8;
extern __m128 ColorMatrix_Identity_12;
extern __m128 ColorMatrix_Identity_16;
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_ColorMatrixFilter_vftable[];

ColorMatrixFilter* Scaleform_Render_ColorMatrixFilter_ctor(ColorMatrixFilter* apThis)
{
    apThis->m10 = 8;
    apThis->m14 = 0;
    (&apThis->m0)[0] = Scaleform_RefCountImplCore_vftable;
    apThis->m8 = 1;
    apThis->m0 = Scaleform_Render_ColorMatrixFilter_vftable;
    _mm_storeu_ps(&apThis->m18, ColorMatrix_Identity);
    _mm_storeu_ps(&apThis->m28, ColorMatrix_Identity_4);
    _mm_storeu_ps(&apThis->m38, ColorMatrix_Identity_8);
    _mm_storeu_ps(&apThis->m48, ColorMatrix_Identity_12);
    _mm_storeu_ps(&apThis->m58, ColorMatrix_Identity_16);
    return apThis;
}
}   // namespace ns_Scaleform_Render_ColorMatrixFilter_ctor

// @f4 0x142327ac0  Scaleform/render/Render_Filters.cpp:159
namespace ns_Scaleform_Render_DisplacementMapFilter_ctor {
// src: PC_PDB_2019 0x142327ac0

extern "C" char Scaleform_RefCountImplCore_vftable[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char Scaleform_Render_DisplacementMapFilter_vftable[]; // DisplacementMapFilter vftable

namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CHANNEL_BITS_0 = 0 }; }

namespace DisplacementMapFilterNS { enum DisplacementMode { DISPLACEMENT_MODE_0 = 0 }; }

class Color {
public:
    Color() : Value(0) {}
    Color(const Color& o) : Value(o.Value) {}
    unsigned int Value;
};

struct RefCountImplCore {
    void* vptr;                                    // 0x00
    volatile int RefCount;                         // 0x08
    int pad0C;                                     // 0x0c
};

template <class T> struct Ptr {
    T* p;
};

struct DisplacementMapFilter : RefCountImplCore {
    int Type;                                      // 0x10
    bool Frozen;                                   // 0x14
    // 0x15..0x17 padding
    Ptr<Image> DisplacementMap;                    // 0x18
    float MapPointX;                               // 0x20
    float MapPointY;                               // 0x24
    int ComponentX;                                // 0x28
    int ComponentY;                                // 0x2c
    int Mode;                                      // 0x30
    float ScaleX;                                  // 0x34
    float ScaleY;                                  // 0x38
    unsigned int ColorValue;                       // 0x3c

    DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                          DrawableImage::ChannelBits compx,
                          DrawableImage::ChannelBits compy,
                          DisplacementMapFilterNS::DisplacementMode mode,
                          float scaleX, float scaleY, Color color);
};

// src: PC_PDB_2019 0x142327ac0  (Scaleform::Render::DisplacementMapFilter::DisplacementMapFilter)
DisplacementMapFilter::DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                                              DrawableImage::ChannelBits compx,
                                              DrawableImage::ChannelBits compy,
                                              DisplacementMapFilterNS::DisplacementMode mode,
                                              float scaleX, float scaleY, Color color)
{
    this->vptr = Scaleform_RefCountImplCore_vftable;
    this->RefCount = 1;
    this->Type = ::Scaleform::Render::Filter_DisplacementMap;
    this->vptr = Scaleform_Render_DisplacementMapFilter_vftable;
    this->Frozen = false;

    if (mapBitmap) {
        void** vt = *(void***)mapBitmap;
        ((void (__fastcall *)(void*))vt[1])(mapBitmap);
    }

    float py = mapPoint.Y;
    this->MapPointX = mapPoint.X;     // +0x20
    this->MapPointY = py;             // +0x24

    Image** pDisp = &this->DisplacementMap.p;
    *pDisp = mapBitmap;                          // +0x18
    this->ComponentY = (int)compy;              // +0x2c
    float* pSX = &this->ScaleX;
    float* pSY = &this->ScaleY;
    *pSX = scaleX;                              // +0x34
    *pSY = scaleY;                              // +0x38
    this->Mode = (int)mode;                     // +0x30
    this->ComponentX = (int)compx;              // +0x28
    this->ColorValue = color.Value;             // +0x3c
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DisplacementMapFilter_ctor

// @f4 0x142327b70  Scaleform/render/Render_Filters.cpp:175
namespace ns_Scaleform_Render_FilterSet_ctor {
// The reference-count core's vtable and this class's own vtable.  src: RTTI
extern "C" {
extern void* Scaleform_RefCountImplCore_vftable;
extern void* Scaleform_Render_FilterSet_vftable;
}

namespace Scaleform { namespace Render {

class Filter;

// A set of filters owned by one render node.  src: PC_PDB_2019 0x142327b70
class FilterSet {
public:
    void* volatile vtable;              // +0x00
    volatile int RefCount;              // +0x08
    int pad0c;                          // +0x0c
    void* FiltersData;                  // +0x10
    uint64_t FiltersSize;               // +0x18
    uint64_t FiltersCapacity;           // +0x20
    bool Frozen;                        // +0x28
    bool CacheAsBitmap;                 // +0x29
    void* pCacheAsBitmapFilter;         // +0x30

    FilterSet(Filter* filter);
    void AddFilter(Filter* filter);
};

// Installs the base vtable and count, then the final vtable, and clears every
// field before adding the first filter.  src: PC_PDB_2019 0x142327b70
FilterSet::FilterSet(Filter* filter)
{
    vtable = &Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    vtable = &Scaleform_Render_FilterSet_vftable;
    FiltersData = 0;
    FiltersSize = 0;
    FiltersCapacity = 0;
    Frozen = false;
    CacheAsBitmap = false;
    pCacheAsBitmapFilter = 0;
    if (filter)
        AddFilter(filter);
}

} } // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_FilterSet_ctor

// @f4 0x142327c40  Scaleform/render/Render_Filters.h:184
namespace ns_Scaleform_Render_ShadowFilter_ctor_BlurFilterParams {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::BlurFilterImpl vftable
extern const void* const Scaleform_Render_BlurFilterImpl_vftable[];
// Scaleform::Render::ShadowFilter vftable
extern const void* const Scaleform_Render_ShadowFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& o) { SetPoint(o.x, o.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            Color() {}
            Color(const Color& c) { Raw = c.Raw; }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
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

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class __declspec(novtable) BlurFilterImpl : public Filter
        {
        public:
            // Scaleform_Render_BlurFilterImpl_vftable (BlurFilterImpl vftable) has no symbol-map name: it is stored by hand before Params is copied.
            BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_BlurFilterImpl_vftable, params))
            {
            }
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::ShadowFilter vftable (Scaleform_Render_ShadowFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7ShadowFilter.
        class __declspec(novtable) ShadowFilter : public BlurFilterImpl
        {
        public:
            ShadowFilter(const BlurFilterParams& params, float angle, float dist);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x142327c40
        ShadowFilter::ShadowFilter(const BlurFilterParams& params, float angle, float dist) : BlurFilterImpl(Filter_Shadow, params)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_ShadowFilter_vftable;
            SetAngleDistance(angle, dist * 20.0f);
        }
    }
}
}   // namespace ns_Scaleform_Render_ShadowFilter_ctor_BlurFilterParams

// @f4 0x142327d20
namespace ns_Scaleform_Array_dtor_Filter {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_Filter(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->Free(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_Filter

// @f4 0x142327d90
namespace ns_Scaleform_ArrayBase_dtor_Filter {
// Scaleform::Render::Filter; the array stores Ptr<Filter> elements. // src: PDB 1.10.155
struct Filter;

// Scaleform::Ptr<Scaleform::Render::Filter>: a strong pointer to one filter. // src: PDB 1.10.155
struct FilterPtr
{
    Filter* pObject;
};

// Scaleform::ArrayData<Ptr<Filter>, ...>: element array followed by its count. // src: PDB 1.10.155
struct FilterArrayData
{
    FilterPtr* Data;
    size_t Size;
};

// Global heap: the Free virtual sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* block);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155
extern void Scaleform_RefCountImpl_Release(Filter* pObject); // Scaleform::RefCountImpl::Release // src: PDB 1.10.155

// Scaleform::ArrayBase<ArrayData<Ptr<Filter>, ...> >::~ArrayBase // src: PDB 1.10.155
void Scaleform_ArrayBase_dtor_Filter(FilterArrayData* self)
{
    size_t size = self->Size;
    FilterPtr* data = self->Data;
    FilterPtr* item = &data[size - 1];
    for (; size != 0; --size)
    {
        if (item->pObject != nullptr)
            Scaleform_RefCountImpl_Release(item->pObject);
        --item;
    }
    if (self->Data != nullptr)
    {
        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        heap->vtable->Free(heap, self->Data);
    }
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Filter

// @f4 0x142327e00
namespace ns_Scaleform_ArrayData_dtor_Filter {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_Filter(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayData_dtor_Filter

// @f4 0x142327e70  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Filter {
void Scaleform_RefCountImpl_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Filter(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_RefCountImpl_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Filter

// @f4 0x142327f30
namespace ns_Scaleform_Render_DisplacementMapFilter_dtor {
struct DisplacementMapFilter;
class RefCountVImpl;

struct DisplacementMapFilter
{
	char pad00[0x18];
	RefCountVImpl* DisplacementMap;
};

class RefCountVImpl
{

public:
	virtual void V0();
	virtual void AddRef();
	virtual void Release();
};

void Scaleform_RefCountImplCore_dtor(DisplacementMapFilter*);

void Scaleform_Render_DisplacementMapFilter_dtor(DisplacementMapFilter* apThis)
{
	RefCountVImpl* p182 = apThis->DisplacementMap;
	if (p182)
	{
	p182->Release();
	}
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_DisplacementMapFilter_dtor

// @f4 0x142327f60  Scaleform/render/Render_Filters.cpp:180
namespace ns_Scaleform_Render_FilterSet_dtor {
// Scaleform's reference-counted core: a vtable pointer followed by the count.
// src: RTTI (??_7RefCountImplCore@Scaleform@@6B@ seen on the base destructor).
struct RefCountImplCore {
    void* vtbl;
    int32_t refCount;
};

// Decrements the reference count and destroys at zero.  src: RTTI (the only
// callee that touches [rcx+8] with a locked decrement).
void Scaleform_RefCountImpl_Release(RefCountImplCore* obj);

// Base destructor: reinstalls the RefCountImplCore vtable.  src: RTTI.
void Scaleform_RefCountImplCore_dtor(RefCountImplCore* obj);

// The derived class's vtable, kept as data.  src: RTTI.
extern char Scaleform_Render_FilterSet_vftable;

// The allocator functor used by the array.  src: RTTI (its virtual
// deallocate is slot 12, at offset 0x60 in the vtable).
class MemoryHeap {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Deallocate(void* block) = 0;
};

// The global functor instance.  src: the code that loads it as a virtual call.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// One graph node: a vtable, the array of owned children and one owned child.
// src: reasoned (layout from the destructor's field accesses).
struct GraphNode {
    void* vtbl;                     // +0x00
    int32_t refCount;               // +0x08
    int32_t pad0c;                  // +0x0c
    RefCountImplCore** children;    // +0x10
    uint64_t childCount;            // +0x18
    void* pad20;                    // +0x20
    void* pad28;                    // +0x28
    RefCountImplCore* extraChild;   // +0x30
};

// Tears the node down: reinstall its vtable, release the extra child, release
// every owned child back to front, free the array, then run the base destructor.
// src: reasoned (destructor-shaped teardown of a Scaleform ref-counted child array)
void ReleaseGraphNodeChildren(GraphNode* self)
{
    self->vtbl = &Scaleform_Render_FilterSet_vftable;

    if (self->extraChild)
        Scaleform_RefCountImpl_Release(self->extraChild);

    uint64_t count = self->childCount;
    RefCountImplCore** children = self->children;
    RefCountImplCore** last = children + (count - 1);
    if (count) {
        do {
            RefCountImplCore* child = *last;
            if (child)
                Scaleform_RefCountImpl_Release(child);
            --last;
        } while (--count);
    }

    if (self->children)
        Scaleform_Memory_pGlobalHeap->Deallocate(self->children);

    Scaleform_RefCountImplCore_dtor((RefCountImplCore*)self);
}
}   // namespace ns_Scaleform_Render_FilterSet_dtor

// @f4 0x142327ff0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_CacheAsBitmapFilter_operator_assign

// @f4 0x1423280a0
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_Filter_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_scalar_deleting_dtor

// @f4 0x1423280e0
namespace ns_Scaleform_RefCountBase_Scaleform_Render_FilterSet_2_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Realloc();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_Scaleform_Render_FilterSet_2_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_FilterSet_2_scalar_deleting_dtor

// @f4 0x142328120
namespace ns_Scaleform_Render_BevelFilter_scalar_deleting_dtor {
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Release();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Stand-in for the destroyed type; its destructor is Scaleform_RefCountImplCore_dtor.
class Object_Scaleform_RefCountImplCore_dtor
{
public:
    ~Object_Scaleform_RefCountImplCore_dtor();

    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    void* Scaleform_Render_BevelFilter_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it through the heap when bit 0 of the flags is set.
void* Object_Scaleform_RefCountImplCore_dtor::Scaleform_Render_BevelFilter_scalar_deleting_dtor(uint32_t flags)
{
    this->Object_Scaleform_RefCountImplCore_dtor::~Object_Scaleform_RefCountImplCore_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_Render_BevelFilter_scalar_deleting_dtor

// @f4 0x142328160
namespace ns_Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor {
struct MemoryHeap {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Deallocate(void* block);
};

struct Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor_Object;

void Scaleform_RefCountImplCore_dtor(Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor_Object* object);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor_Object* Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor(Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    Scaleform_RefCountImplCore_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_CacheAsBitmapFilter_scalar_deleting_dtor

// @f4 0x1423281a0
namespace ns_Scaleform_Render_ColorMatrixFilter_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_ColorMatrixFilter_vftable;

struct ColorMatrixFilter {
    void* vtable;
};

extern "C" ColorMatrixFilter* Scaleform_Render_ColorMatrixFilter_scalar_deleting_dtor(ColorMatrixFilter* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_ColorMatrixFilter_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ColorMatrixFilter_scalar_deleting_dtor

// @f4 0x1423281f0
namespace ns_Scaleform_Render_DisplacementMapFilter_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct DisplacementMapFilter {
    uint8_t unk00[0x18];
    void* DisplacementMap;
};

extern "C" DisplacementMapFilter* Scaleform_Render_DisplacementMapFilter_scalar_deleting_dtor(DisplacementMapFilter* self, uint32_t flags)
{
    void* p = self->DisplacementMap;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void** vt = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        reinterpret_cast<void(*)(void*, void*)>(vt[12])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_DisplacementMapFilter_scalar_deleting_dtor

// @f4 0x142328240
namespace ns_Scaleform_Render_FilterSet_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

struct GraphNode;

void ReleaseGraphNodeChildren(GraphNode* node);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the node's children, then frees it from the global heap when flag bit 0 is set)
void* GraphNode_Destroy(GraphNode* object, unsigned int flags)
{
    ReleaseGraphNodeChildren(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_Render_FilterSet_scalar_deleting_dtor

// @f4 0x142328280  Scaleform/render/Render_Filters.cpp:214
namespace ns_Scaleform_Render_FilterSet_AddFilter {
void Scaleform_RefCountImpl_AddRef(void* object) throw();     // IncRef
void Scaleform_RefCountImpl_Release(void* object) throw();     // DecRef

struct Filter
{
    char pad00[0x10];
    int Type;           // 0x10
};

struct ValueArray
{
    Filter** data;     // 0x00
    uint64_t count;             // 0x08
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(ValueArray* array, ValueArray* same, uint64_t newCount);

struct FilterSet
{
    char pad00[0x10];
    ValueArray values;    // 0x10

    void Scaleform_Render_FilterSet_AddFilter(Filter* value);
};

void FilterSet::Scaleform_Render_FilterSet_AddFilter(Filter* filter)
{
    if (values.count == 1)
    {
        Filter** slot = values.data;
        if ((*slot)->Type == 0xb)
        {
            if (filter)
                Scaleform_RefCountImpl_AddRef(filter);
            if (*slot)
                Scaleform_RefCountImpl_Release(*slot);
            *slot = filter;
            return;
        }
    }
    if (filter)
        Scaleform_RefCountImpl_AddRef(filter);
    Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(&values, &values, values.count + 1);
    Filter** last = values.data + (values.count - 1);
    if (last)
    {
        if (filter)
            Scaleform_RefCountImpl_AddRef(filter);
        *last = filter;
    }
    if (filter)
        Scaleform_RefCountImpl_Release(filter);
}
}   // namespace ns_Scaleform_Render_FilterSet_AddFilter

// @f4 0x142328340  Scaleform/render/Render_Filters.cpp:92
extern "C" bool Scaleform_Render_BevelFilter_CanCacheAcrossTransform(void* self, void* deltaTrans, uint8_t deltaRot, uint8_t deltaScale)
{
    if (deltaRot != 0 || deltaScale != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x142328350  Scaleform/render/Render_Filters.cpp:23
// Returns true when the low byte of the fourth argument is zero.
bool Scaleform_Render_BlurFilterImpl_CanCacheAcrossTransform(int self, int deltaTrans, int deltaRot, unsigned char deltaScale)
{
    return deltaScale == 0;
}

// @f4 0x142328360  Scaleform/render/Render_Filters.h:316
bool Scaleform_Render_CacheAsBitmapFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}

// @f4 0x142328370  Scaleform/render/Render_Filters.h:297
bool Scaleform_Render_ColorMatrixFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}

// @f4 0x142328380  Scaleform/render/Render_Filters.h:339
bool Scaleform_Render_DisplacementMapFilter_CanCacheAcrossTransform(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}

// @f4 0x142328390  Scaleform/render/Render_Filters.cpp:331
class ChildVisitor14232 {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual bool Visit(bool a, bool b, bool c);
};

struct ChildList14232 {
    void* vtable;
    void* owner;
    ChildVisitor14232** children;
    uint64_t count;
};

// src: reasoned name (asks every child in turn, stopping at the first that refuses)
bool Scaleform_Render_FilterSet_CanCacheAcrossTransform(ChildList14232* list, bool a, bool b, bool c)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        ChildVisitor14232* child = list->children[i];
        if (child && !child->Visit(a, b, c))
            return false;
    }
    return true;
}

// @f4 0x142328420  Scaleform/render/Render_Filters.cpp:57
extern "C" bool Scaleform_Render_ShadowFilter_CanCacheAcrossTransform(void* self, void* deltaTrans, uint8_t deltaRot, uint8_t deltaScale)
{
    if (deltaRot != 0 || deltaScale != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x142328430  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_Ptr {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(void*, void*, int);

void Scaleform_ArrayBase_Clear_Ptr(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(apArg1, apArg1, 0);
}
}   // namespace ns_Scaleform_ArrayBase_Clear_Ptr

// @f4 0x142328440  Scaleform/render/Render_Filters.cpp:79
namespace ns_Scaleform_Render_BevelFilter_Clone {
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct BevelFilter;

class ShaderManager {
public:
    virtual void Unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Realloc();
    virtual void Free();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual MemoryHeap* GetAllocator(BevelFilter* desc);
};

extern ShaderManager* Scaleform_Memory_pGlobalHeap;

struct BevelFilter {
    void Scaleform_Render_BevelFilter_Clone(MemoryHeap* allocator);

    uint8_t unk00[0x18];
    uint8_t shape[0x24];
    float Distance;
    float Angle;
};

void Scaleform_Render_BevelFilter_ctor_BlurFilterParams(void* object, uint8_t* shape, float height, float radius);

// Creates the geometry object for the description.
void BevelFilter::Scaleform_Render_BevelFilter_Clone(MemoryHeap* heap) {
    if (!heap) {
        heap = Scaleform_Memory_pGlobalHeap->GetAllocator(this);
    }
    void* memory = heap->Allocate(0x48, 0);
    if (memory) {
        Scaleform_Render_BevelFilter_ctor_BlurFilterParams(memory, shape, Angle, Distance * 0.05f);
    }
}
}   // namespace ns_Scaleform_Render_BevelFilter_Clone

// @f4 0x142328570  Scaleform/render/Render_Filters.cpp:138
namespace ns_Scaleform_Render_CacheAsBitmapFilter_Clone {
// src: PC_PDB_2019 0x142328570

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" char Scaleform_RefCountImplCore_vftable[];   // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char Scaleform_Render_CacheAsBitmapFilter_vftable[];   // CacheAsBitmapFilter vtable

typedef void* (__fastcall *AllocFn)(void* self, unsigned __int64 size, unsigned flags);
typedef void* (__fastcall *GetHeapFn)(void* self, const void* filter);

struct FilterLayout {
    void* vptr;
    volatile unsigned int RefCount;
    unsigned int gap;
    unsigned int Type;
    bool Frozen;
};

class CacheAsBitmapFilter {
public:
    void* Clone(void* pheap) const;
};

// src: PC_PDB_2019 0x142328570
void* CacheAsBitmapFilter::Clone(void* pheap) const
{
    if (!pheap)
        pheap = ((GetHeapFn)(*(void***)Scaleform_Memory_pGlobalHeap)[15])(Scaleform_Memory_pGlobalHeap, this);
    void* mem = ((AllocFn)(*(void***)pheap)[10])(pheap, sizeof(FilterLayout), 0);
    if (mem) {
        FilterLayout* p = (FilterLayout*)mem;
        p->Type = 0xb;
        p->Frozen = false;
        p->vptr = Scaleform_RefCountImplCore_vftable;
        p->RefCount = 1;
        p->vptr = Scaleform_Render_CacheAsBitmapFilter_vftable;
        return mem;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_CacheAsBitmapFilter_Clone

// @f4 0x142328990  Scaleform/render/Render_Filters.cpp:45
namespace ns_Scaleform_Render_ShadowFilter_Clone {
// Scaleform::Render::ShadowFilter::Clone  // src: PDB 1.10.155 (Render_Filters.obj)

namespace Scaleform
{
    namespace Render
    {
        // Scaleform::MemoryHeap  // src: PDB 1.10.155
        // Filter clones are allocated through the heap that owns the filter;
        // when no heap is passed, the global heap resolves it for the object.
        struct MemoryHeap
        {
            virtual void reserved00();
            virtual void reserved01();
            virtual void reserved02();
            virtual void reserved03();
            virtual void reserved04();
            virtual void reserved05();
            virtual void reserved06();
            virtual void reserved07();
            virtual void reserved08();
            virtual void reserved09();
            virtual void* Alloc(unsigned int size, unsigned int flags); // src: PDB 1.10.155
            virtual void reserved11();
            virtual void reserved12();
            virtual void reserved13();
            virtual void reserved14();
            virtual MemoryHeap* GetAllocHeap(void* user); // src: PDB 1.10.155
        };

        // Scaleform::Render::ShadowFilter  // src: PDB 1.10.155
        struct ShadowFilter
        {
            unsigned char pad00[0x18];   // Filter base  // src: reasoned
            unsigned char Params[0x24];  // 0x18: filter parameters block  // src: PDB 1.10.155
            float Distance;              // 0x3c  // src: PDB 1.10.155
            float Angle;                 // 0x40  // src: PDB 1.10.155
            unsigned int pad44;          // 0x44  // src: reasoned

            ShadowFilter* Clone(MemoryHeap* heap); // src: PDB 1.10.155
        };

        // ShadowFilter placement constructor: builds the clone from the source
        // filter's parameters, angle and scaled distance.  // src: PDB 1.10.155
        extern ShadowFilter* Scaleform_Render_ShadowFilter_ctor_BlurFilterParams(
            void* mem, void* params, float angle, float scaledDistance);

        extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

        ShadowFilter* ShadowFilter::Clone(MemoryHeap* heap)
        {
            if (heap == nullptr)
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
            ShadowFilter* clone = reinterpret_cast<ShadowFilter*>(heap->Alloc(0x48, 0));
            if (clone != nullptr)
                return Scaleform_Render_ShadowFilter_ctor_BlurFilterParams(clone, Params, Angle, Distance * 0.05f);
            return clone;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShadowFilter_Clone

// @f4 0x142328a10  Scaleform/kernel/sf_allocator.h:326
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

extern "C" void Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_Render_Filter_Construct(void** self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* ptr = *src;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(ptr);
    }
    *self = *src;
}

// @f4 0x142328aa0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Filter {
// Releases a counted array of referenced objects in reverse order, skipping empty slots.
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_ConstructorMov_DestructArray_Filter(void** p, size_t count)
{
    void** entry = p + count - 1;
    while (count != 0) {
        void* object = *entry;
        if (object)
            Scaleform_RefCountImpl_Release(object);
        --entry;
        --count;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Filter

// @f4 0x142328b00  Scaleform/render/Render_Filters.cpp:184
struct Scaleform_Render_FilterSet_Freeze_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void** unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

extern "C" void Scaleform_Render_FilterSet_Freeze(Scaleform_Render_FilterSet_Freeze_Struct* self)
{
    if (self->unk28 == 0) {
        for (uint64_t i = 0; i < self->unk18; ++i) {
            uint8_t* item = reinterpret_cast<uint8_t*>(self->unk10[i]);
            item[0x14] = 1;
        }
        self->unk28 = 1;
    }
}

// @f4 0x142328b40  Scaleform/render/Render_Filters.cpp:267
namespace ns_Scaleform_Render_FilterSet_GetCacheAsBitmap {
// Owner of a one-byte flag at 0x29; the class is not identified yet.
class FilterSet {
public:
    void* unk00;
    void* unk08;
    void* Filters_Data_Data;
    void* Filters_Data_Size;
    void* Filters_Data_Policy;
    unsigned char Frozen;
    bool CacheAsBitmap;

    bool Scaleform_Render_FilterSet_GetCacheAsBitmap();
};

// Returns the flag stored at 0x29.
bool FilterSet::Scaleform_Render_FilterSet_GetCacheAsBitmap()
{
    return CacheAsBitmap;
}
}   // namespace ns_Scaleform_Render_FilterSet_GetCacheAsBitmap

// @f4 0x142328b50  Scaleform/kernel/sf_array.h:100
// Owner of an 8-byte pointer at 0x10; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;

    void* Scaleform_ArrayDataBase_GetCapacity_Filter();
};

// Returns the pointer stored at 0x10.
void* Unknown::Scaleform_ArrayDataBase_GetCapacity_Filter()
{
    return unk10;
}

// @f4 0x142328b60  Scaleform/render/Render_Filters.cpp:201
namespace ns_Scaleform_Render_FilterSet_GetFilter {
struct FilterSet {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t* Filters_Data_Data;
    uint64_t GetFilter(size_t idx);
};

uint64_t FilterSet::GetFilter(size_t index) {
    return Filters_Data_Data[index];
}
}   // namespace ns_Scaleform_Render_FilterSet_GetFilter

// @f4 0x142328b70  Scaleform/render/Render_Filters.cpp:195
namespace ns_Scaleform_Render_FilterSet_GetFilterCount {
struct FilterSet
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
    uint32_t GetFilterCount() const;
};

// Returns the 32-bit field at offset 0x18.
uint32_t FilterSet::GetFilterCount() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_FilterSet_GetFilterCount

// @f4 0x142328b80  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_GetPtr {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_Scaleform_Render_Filter_GetPtr(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_GetPtr

// @f4 0x142328b90  Scaleform/kernel/sf_array.h:451
// Scaleform_ArrayBase_GetSize_Filter: returns the pointer field at offset 8 of the object.
// The owning class is not declared by the pack, so a stand-in type is used.
struct Struct
{
    int unk00;
    void * ptr08;
};

void * Scaleform_ArrayBase_GetSize_Filter(Struct * a)
{
    return a->ptr08;
}

// @f4 0x142328c70  Scaleform/render/Render_Filters.cpp:224
namespace ns_Scaleform_Render_FilterSet_InsertFilterAt {
struct Filter
{
    char pad00[0x10];
    int Type;               // 0x10
};

void Scaleform_RefCountImpl_AddRef(void* obj) throw();      // add ref
void Scaleform_RefCountImpl_Release(void* obj) throw();      // release

struct Ref
{
    Filter* ptr;
};

struct Slot
{
    Filter* ptr;
};

void Scaleform_ArrayBase_InsertAt_Filter(void* list, uint64_t key, Ref* ref) throw();

struct FilterSet
{
    char pad00[0x10];
    Slot* Filters_Data_Data;      // 0x10
    uint64_t Filters_Data_Size;             // 0x18

    void Scaleform_Render_FilterSet_InsertFilterAt(uint64_t key, Filter* value);
};

void FilterSet::Scaleform_Render_FilterSet_InsertFilterAt(uint64_t index, Filter* filter)
{
    if (Filters_Data_Size == 1)
    {
        Slot* slot = Filters_Data_Data;
        if (slot->ptr->Type == 0xb)
        {
            if (filter)
                Scaleform_RefCountImpl_AddRef(filter);
            if (slot->ptr)
                Scaleform_RefCountImpl_Release(slot->ptr);
            slot->ptr = filter;
            return;
        }
    }
    if (filter)
        Scaleform_RefCountImpl_AddRef(filter);
    Ref ref = { filter };
    Scaleform_ArrayBase_InsertAt_Filter(&Filters_Data_Data, index, &ref);
    if (filter)
        Scaleform_RefCountImpl_Release(filter);
}
}   // namespace ns_Scaleform_Render_FilterSet_InsertFilterAt

// @f4 0x142328d10  Scaleform/render/Render_Filters.cpp:86
// Stand-in for the object whose state is inspected. Fields are named at their byte offsets.
struct RefState {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t count1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t flag37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t flag3b;
};

bool Scaleform_Render_BevelFilter_IsContributing(RefState* state)
{
    return (state->flag37 > 0 || state->flag3b > 0) && state->count1c > 0;
}

// @f4 0x142328d30  Scaleform/render/Render_Filters.cpp:38
struct BlurFilter;

struct BlurFilter
{
	char pad00[0x1c];
	unsigned int Params_Passes;
	float Params_BlurX;
	float Params_BlurY;
};

unsigned char Scaleform_Render_BlurFilter_IsContributing(BlurFilter* apThis)
{
	float f242 = apThis->Params_BlurY;
	if (apThis->Params_BlurX > 20.0f || f242 > 20.0f)
	{
	if (apThis->Params_Passes > 0)
	{
	return 1;
	}
	}
	return 0;
}

// @f4 0x142328d60  Scaleform/render/Render_Filters.h:315
// Always true (a trivial override).
bool Scaleform_Render_CacheAsBitmapFilter_IsContributing()
{
    return true;
}

// @f4 0x142328d70  Scaleform/render/Render_Filters.cpp:118
namespace ns_Scaleform_Render_ColorMatrixFilter_IsContributing {
uint64_t memcmp_2(uint64_t, uint64_t, uint32_t, uint64_t);

extern unsigned char ColorMatrix_Identity[];

bool Scaleform_Render_ColorMatrixFilter_IsContributing(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t memcmp = memcmp_2((self + 0x18), reinterpret_cast<uintptr_t>(ColorMatrix_Identity), 0x50, arg4);
    return static_cast<uint32_t>(memcmp) != 0;
}
}   // namespace ns_Scaleform_Render_ColorMatrixFilter_IsContributing

// @f4 0x142328da0  Scaleform/render/Render_Filters.h:338
// Always true (a trivial override).
bool Scaleform_Render_DisplacementMapFilter_IsContributing()
{
    return true;
}

// @f4 0x142328db0  Scaleform/render/Render_Filters.cpp:313
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010();
};

struct Container
{
    uint8_t unknown000[0x10];
    Element** elements;
    uint64_t count;
    uint8_t unknown020[9];
    uint8_t flag029;
};

bool Scaleform_Render_FilterSet_IsContributing(Container* object)
{
    if (object->flag029)
        return true;

    for (uint32_t i = 0; i < object->count; ++i)
    {
        Element* element = object->elements[i];
        if (element && element->unknown010())
            return true;
    }
    return false;
}

// @f4 0x142328e20  Scaleform/render/Render_Filters.cpp:72
struct GlowFilter;

struct GlowFilter
{
	char pad00[0x1c];
	unsigned int Params_Passes;
	char pad20[0x17];
	unsigned char u37;
};

unsigned char Scaleform_Render_GlowFilter_IsContributing(GlowFilter* apThis)
{
	if (apThis->u37 > 0)
	{
	if (apThis->Params_Passes > 0)
	{
	return 1;
	}
	}
	return 0;
}

// @f4 0x142328e40  Scaleform/render/Render_Filters.cpp:52
// Reasoned: whether both the byte at 0x37 and the count at 0x1c are nonzero.
struct Scaleform_Render_ShadowFilter_IsContributing_Object
{
    bool Scaleform_Render_ShadowFilter_IsContributing() const;

    uint8_t  unk00[0x1c];
    uint32_t count;  // 0x1c
    uint8_t  unk20[0x17];
    uint8_t  level;  // 0x37
};

bool Scaleform_Render_ShadowFilter_IsContributing_Object::Scaleform_Render_ShadowFilter_IsContributing() const
{
    if (level > 0 && count > 0)
        return true;
    return false;
}

// @f4 0x142328e60  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_Render_Filter_IsMovable()
{
    return true;
}

// @f4 0x142328e70  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Filter {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_Filter(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Filter

// @f4 0x142328ed0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Filter {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack_Filter(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Filter

// @f4 0x142328f30  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Filter {
// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// A heap array of reference counted objects.  src: reasoned name
struct PtrList {
    void** data;     // 0x00
    size_t count;    // 0x08
};

extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(PtrList* list, PtrList* source, size_t index);

// Removes the element at index: releases it, shifts the rest down and drops the count.
// src: reasoned name
void RemovePointerAt(PtrList* self, size_t index)
{
    if (self->count == 1)
        return Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(self, self, 0);
    void* item = self->data[index];
    if (item)
        Scaleform_RefCountImpl_Release(item);
    memmove(&self->data[index], &self->data[index + 1],
            (self->count - index - 1) * sizeof(void*));
    --self->count;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Filter

// @f4 0x142329250  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Filter {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { class Filter; }
	template <class C>
	class Ptr {
	public:
		C* pObject;
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142329250
	template <>
	void ArrayDataBase<Ptr<Render::Filter>, AllocatorGH<Ptr<Render::Filter>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Ptr<Render::Filter>, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Realloc(Data, sizeof(Ptr<Render::Filter>) * newCapacity);
			else
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Alloc(pheapAddr, sizeof(Ptr<Render::Filter>) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Filter

// @f4 0x1423292f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Filter {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Filter(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Filter

// @f4 0x142329350  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Filter {
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve_Filter(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_Filter(PointerArray* arr, void* pheapAddr, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Filter(arr, pheapAddr, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve_Filter(arr, pheapAddr, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Filter

// @f4 0x142329400  Scaleform/render/Render_Filters.cpp:272
namespace ns_Scaleform_Render_FilterSet_SetCacheAsBitmap {
extern "C" {
void Scaleform_RefCountImpl_Release(void* oldObject);
void Scaleform_Render_FilterSet_AddFilter(void* self, void* object);
void Scaleform_ArrayBase_RemoveAt_Filter(void* self, void* arg);
}

extern char Scaleform_RefCountImplCore_vftable;
extern char Scaleform_Render_CacheAsBitmapFilter_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

struct MemoryHeap {
    virtual void slot0() {}
    virtual void CreateArena() {}
    virtual void DestroyArena() {}
    virtual void ArenaIsEmpty() {}
    virtual void CreateHeap() {}
    virtual void SetLimitHandler() {}
    virtual void SetLimit() {}
    virtual void AddRef() {}
    virtual void Release() {}
    virtual void slot9() {}
    virtual void* Allocate(unsigned int size, unsigned int flags) { return 0; }
};

struct BaseVptr {
    void* volatile ptr;
};

union ObjectVptr {
    void* vptr;
    BaseVptr base;
};

struct CacheAsBitmapFilter {
    ObjectVptr header;
    int RefCount;
    int unused0C;
    int Type;
    char Frozen;
};

struct Wrapper {
    CacheAsBitmapFilter* obj;
};

struct Holder {
    Wrapper* wrapper;
};

struct FilterSet {
    void* unused00;
    void* unused08;
    Holder Filters;
    int state;
    int unused1C;
    int unused20;
    int unused24;
    char Frozen;
    bool CacheAsBitmap;
    char unused2A, unused2B, unused2C, unused2D, unused2E, unused2F;
    CacheAsBitmapFilter* pCacheAsBitmapFilter;
    void SetCacheAsBitmap(bool enable);
};

void FilterSet::SetCacheAsBitmap(bool enable) {
    CacheAsBitmap = enable;
    if (enable) {
        if (state != 0)
            return;
        if (!pCacheAsBitmapFilter) {
            MemoryHeap* allocator = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
            void* memory = allocator->Allocate(0x18, 0);
            CacheAsBitmapFilter* object;
            if (memory) {
                object = (CacheAsBitmapFilter*)memory;
                object->header.base.ptr = &Scaleform_RefCountImplCore_vftable;
                object->Type = 11;
                object->Frozen = 0;
                object->RefCount = 1;
                object->header.vptr = &Scaleform_Render_CacheAsBitmapFilter_vftable;
            } else {
                object = 0;
            }
            if (pCacheAsBitmapFilter)
                Scaleform_RefCountImpl_Release(pCacheAsBitmapFilter);
            pCacheAsBitmapFilter = object;
        }
        return Scaleform_Render_FilterSet_AddFilter(this, pCacheAsBitmapFilter);
    }
    if (state != 1)
        return;
    Wrapper* wrapper = Filters.wrapper;
    if (wrapper->obj->Type != 11)
        return;
    return Scaleform_ArrayBase_RemoveAt_Filter(&Filters, 0);
}
}   // namespace ns_Scaleform_Render_FilterSet_SetCacheAsBitmap

// @f4 0x1423294d0  Scaleform/render/Render_Filters.cpp:207
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

extern "C" void Scaleform_Render_FilterSet_SetFilter(void* self, uint64_t index, void* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** table = *reinterpret_cast<void***>(p + 0x10);
    void** slot = &table[index];
    if (value != nullptr) {
        Scaleform_RefCountImpl_AddRef(value);
    }
    void* old = *slot;
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    *slot = value;
}
