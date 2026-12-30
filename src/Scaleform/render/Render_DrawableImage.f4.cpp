// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <Windows.h>

// @f4 0x1422d14b0  Scaleform/render/Render_DrawableImage_Queue.h:307
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels {
extern const void* const Scaleform_Render_DICommand_CopyPixels_vftable;   // vtable of Scaleform::Render::DICommand_SourceRectImpl<DICommand_CopyPixels>

#define SF_INLINE __forceinline   // Scaleform SDK

namespace Scaleform {


// src: Scaleform SDK (Ptr<C>: AddRef on copy)
template <class C> class Ptr
{
public:
    SF_INLINE Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::DrawableImage; AddRef is virtual slot 1)
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

// src: PC_PDB_2019 (Scaleform::Render::Point<long>)
template <class T> class Point
{
public:
    SF_INLINE Point(const Point& pt) { SetPoint(pt.x, pt.y); }
    SF_INLINE void SetPoint(T x0, T y0) { x = x0; y = y0; }
    T x, y;
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRect)
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* vftable;   // 00
    char Body[0x28];       // 08
};


// src: PC_PDB_2019 (Scaleform::Render::DICommand_SourceRectImpl<C>)
template <class C> struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(const DICommand_SourceRectImpl& src) : DICommand_SourceRect(src)
    {
        vftable = &Scaleform_Render_DICommand_CopyPixels_vftable;
    }
};

// src: PC_PDB_2019 (Scaleform::Render::DICommand_CopyPixels)
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    SF_INLINE DICommand_CopyPixels(const DICommand_CopyPixels& src)
        : DICommand_SourceRectImpl<DICommand_CopyPixels>(src), pAlphaSource(src.pAlphaSource),
          AlphaPoint(src.AlphaPoint), MergeAlpha(src.MergeAlpha)
    {
    }

    Ptr<DrawableImage> pAlphaSource;   // 30
    Point<long> AlphaPoint;            // 38
    bool MergeAlpha;                   // 40
};

// src: Scaleform SDK (Scaleform::Lock)
class Lock
{
public:
    void* cs[5];
};

class DICommandQueue;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(DICommandQueue* queue, unsigned int size, Lock* plock);   // DICommandQueue::allocCommandFromPage

// src: PC_PDB_2019 (Scaleform::Render::DICommandQueue)
class DICommandQueue
{
public:
    template <class C> bool AddCommand_NTS(const C& src);

protected:
    SF_INLINE void* allocCommandFromPage(unsigned int size, Lock* plock) { return Scaleform_Render_DICommandQueue_allocCommandFromPage(this, size, plock); }

public:
    void* vftable;                    // 00
    int32_t RefCount;                 // 08
    void* pPrev;                      // 10
    void* pNext;                      // 18
    void* CommandSetMutex[5];         // 20
    void* CommandSetWC;               // 48
    void* pRTCommands;                // 50
    void* pCPUModifiedImageList;      // 58
    void* pGPUModifiedImageList;      // 60
    void* pRTCommandQueue;            // 68
    Lock QueueLock;                   // 70
};

// src: PC_PDB_2019 0x1422d14b0
template <class C> bool DICommandQueue::AddCommand_NTS(const C& src)
{
    void* data = allocCommandFromPage(sizeof(C), &QueueLock);
    if (data)
    {
        new (data) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand_NTS<DICommand_CopyPixels>(const DICommand_CopyPixels& src);

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels
#pragma pop_macro("SF_INLINE")

// @f4 0x1422d15e0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FillRect {
// src: PC_PDB_2019 0x1422d15e0


namespace Scaleform {

class Lock {
public:
    char m_pad[40];
};

namespace Render {

struct DICommand_FillRect {
    DICommand_FillRect(const DICommand_FillRect& src);
    char m_pad[40];
};

class DICommandQueue {
public:
    template <class C>
    bool AddCommand_NTS(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock);

    char m_pad[0x70];
    Lock QueueLock;
    char m_padTail[0x58];
};

template <>
bool DICommandQueue::AddCommand_NTS<DICommand_FillRect>(const DICommand_FillRect& src) {
    void* mem = allocCommandFromPage(static_cast<unsigned int>(sizeof(DICommand_FillRect)), &QueueLock);
    if (mem) {
        ::new (mem) DICommand_FillRect(src);
        return true;
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FillRect

// @f4 0x1422d4310
namespace ns_Scaleform_Render_DICommand_Draw_ctor_DICommand_Draw {
extern const unsigned char Scaleform_Render_DICommand_vftable[];
extern const unsigned char Scaleform_Render_DICommand_Draw_vftable[];

namespace Scaleform {
namespace Render {

class TreeRoot {
public:
    virtual void AddRef();
};

struct RectLong {
    int left;
    int top;
    int right;
    int bottom;
};

class DICommand_2d4310 {
public:
    virtual ~DICommand_2d4310();
};

template <class Derived, class Base>
class DICommandImpl_2d4310 : public Base {
public:
    TreeRoot* pRefCount;
};

struct DICommand_Draw : DICommandImpl_2d4310<DICommand_Draw, DICommand_2d4310> {
    TreeRoot* pRoot;
    RectLong ClipRect;
    bool HasClipRect;

    DICommand_Draw(const DICommand_Draw& other);
};

// src: PC_PDB_2019 0x1422d4310
DICommand_Draw::DICommand_Draw(const DICommand_Draw& other)
{
    *(const void**)this = Scaleform_Render_DICommand_vftable;
    TreeRoot* ref = other.pRefCount;
    if (ref)
        ((void(__fastcall*)(TreeRoot*))*(void**)(*(uint8_t**)ref + 8))(ref);
    pRefCount = other.pRefCount;
    *(const void**)this = Scaleform_Render_DICommand_Draw_vftable;
    pRoot = other.pRoot;
    int left = other.ClipRect.left;
    int bottom = other.ClipRect.bottom;
    int right = other.ClipRect.right;
    int top = other.ClipRect.top;
    ClipRect.left = left;
    ClipRect.top = top;
    ClipRect.right = right;
    ClipRect.bottom = bottom;
    HasClipRect = other.HasClipRect;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ctor_DICommand_Draw

// @f4 0x1422d5330  Scaleform/render/Render_DrawableImage_Queue.h:973
namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DrawableImage {
// Render::DICommandImpl<DICommand_PixelDissolve, DICommand> vftable
extern const void* const Scaleform_Render_DICommand_PixelDissolve_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) { SetPoint(p.x, p.y); }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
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
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        class Color
        {
        public:
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned int Raw;
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_PixelDissolve, DICommand> vftable (Scaleform_Render_DICommand_PixelDissolve_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_PixelDissolve : public DICommandImpl<DICommand_PixelDissolve, DICommand>
        {
            DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                    unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result);

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
            unsigned RandomSeed;
            unsigned NumPixels;
            Color Fill;
            unsigned* Result;
        };

        // src: PC_PDB_2019 0x1422d5330
        DICommand_PixelDissolve::DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                                         unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result)
            : DICommandImpl<DICommand_PixelDissolve, DICommand>(image), pSource((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_PixelDissolve_vftable, source)),
              SourceRect(sourceRect), DestPoint(destPoint), RandomSeed(randomSeed), NumPixels(numPixels), Fill(fill), Result(result)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DrawableImage

// @f4 0x1422d5430  Scaleform/render/Render_DrawableImage_Queue.h:1046
namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DrawableImage {
// Render::DICommand_SourceRect vftable
extern const void* const Scaleform_Render_DICommand_SourceRect_vftable[];
// Render::DICommand_SourceRectImpl<DICommand_Scroll> vftable
extern const void* const Scaleform_Render_DICommand_Scroll_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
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
            Rect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };

        // stand-in: only the reference count and the size are reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual void vf20();
            virtual Size<unsigned long> GetSize() const;
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommand_SourceRect vftable (Scaleform_Render_DICommand_SourceRect_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) DICommand_SourceRect : public DICommand
        {
            DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand(image), pSource((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_SourceRect_vftable, source)), SourceRect(sourceRect), DestPoint(destPoint)
            {
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // The game's DICommand_SourceRectImpl<DICommand_Scroll> vftable (Scaleform_Render_DICommand_Scroll_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D>
        struct __declspec(novtable) DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand_SourceRect(image, source, sourceRect, destPoint)
            {
            }
        };

        struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
        {
            DICommand_Scroll(DrawableImage* image, int x, int y);

            int X;
            int Y;
        };

        // src: PC_PDB_2019 0x1422d5430
        DICommand_Scroll::DICommand_Scroll(DrawableImage* image, int x, int y)
            : DICommand_SourceRectImpl<DICommand_Scroll>(image, image, Rect<long>(0, 0, image->GetSize().Width, image->GetSize().Height), Point<long>(x, y)), X(x), Y((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_Scroll_vftable, y))
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DrawableImage

// @f4 0x1422d5ab0  Scaleform/render/Render_DrawableImage.cpp:169
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_DrawableImage_ctor_ImageBase {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable
extern const void* const Scaleform_Render_DrawableImage_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class DICommandQueue;
        class Palette;
        class RenderTarget;
        class Fence;

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual ImageFormat GetFormat() const;
            virtual Size<unsigned long> GetSize() const;
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        };

        // The game's DrawableImage vftable (Scaleform_Render_DrawableImage_vftable) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext);

        protected:
            void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* dicontext);

        public:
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
        };

        // src: PC_PDB_2019 0x1422d5ab0
        DrawableImage::DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext)
            : DrawableImageState((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DrawableImage_vftable, 0u)), Transparent(transparent),
              pDelegateImage(originalData), pContext(dicontext)
        {
            initialize(originalData->GetFormat(), originalData->GetSize(), dicontext);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_ctor_ImageBase
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d5ff0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_ApplyFilter {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d5ff0
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_ApplyFilter

// @f4 0x1422d6030
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_ColorTransform {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_ColorTransform(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_ColorTransform

// @f4 0x1422d6070
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Compare {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d6070
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Compare

// @f4 0x1422d60b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_CopyChannel {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_CopyChannel>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_CopyChannel(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_CopyChannel

// @f4 0x1422d60f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_CopyPixels {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Merge;

// src: PC_PDB_2019 0x1422d60f0
template <>
DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_CopyPixels

// @f4 0x1422d6130
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Merge {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Merge>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Merge(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Merge

// @f4 0x1422d6170
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_PaletteMap {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d6170
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_PaletteMap

// @f4 0x1422d61b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Scroll {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_SourceRectImpl<DICommand_Scroll>::~DICommand_SourceRectImpl() like another copy, so it carries its address
void DestroyDICommandSourceRectImpl_Scroll(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command)
{
    command->~DICommand_SourceRectImpl();
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Scroll

// @f4 0x1422d61f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Threshold {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_Threshold;

// src: PC_PDB_2019 0x1422d61f0
template <>
DICommand_SourceRectImpl<DICommand_Threshold>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_dtor_DICommand_Threshold

// @f4 0x1422d6340
namespace ns_Scaleform_Render_DICommand_ColorTransform_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
    ~DICommand_ColorTransform();
};

// src: PC_PDB_2019 0x1422d6340
DICommand_ColorTransform::~DICommand_ColorTransform()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_dtor

// @f4 0x1422d63d0
namespace ns_Scaleform_Render_DICommand_CopyChannel_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    ~DICommand_CopyChannel();
};

// src: PC_PDB_2019 0x1422d63d0
DICommand_CopyChannel::~DICommand_CopyChannel()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_dtor

// @f4 0x1422d6560
namespace ns_Scaleform_Render_DICommand_HitTest_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
    ~DICommand_Merge();
};

// src: PC_PDB_2019 0x1422d6560
DICommand_Merge::~DICommand_Merge()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_dtor

// @f4 0x1422d65a0
namespace ns_Scaleform_Render_DICommand_Merge_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Merge::~DICommand_Merge() like another copy, so it carries its address
void DestroyDICommand_Merge(Scaleform::Render::DICommand_Merge* command)
{
    command->~DICommand_Merge();
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_dtor

// @f4 0x1422d6690
namespace ns_Scaleform_Render_DICommand_PixelDissolve_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
    ~DICommand_Scroll();
};

// src: PC_PDB_2019 0x1422d6690
DICommand_Scroll::~DICommand_Scroll()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_dtor

// @f4 0x1422d66d0
namespace ns_Scaleform_Render_DICommand_Scroll_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Scroll::~DICommand_Scroll() like another copy, so it carries its address
void DestroyDICommand_Scroll(Scaleform::Render::DICommand_Scroll* command)
{
    command->~DICommand_Scroll();
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_dtor

// @f4 0x1422d6750
namespace ns_Scaleform_Render_DICommand_SourceRect_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
    ~DICommand_Threshold();
};

// src: PC_PDB_2019 0x1422d6750
DICommand_Threshold::~DICommand_Threshold()
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_dtor

// @f4 0x1422d6790
namespace ns_Scaleform_Render_DICommand_Threshold_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: reasoned name; PC_PDB_2019 names this address DICommand_Threshold::~DICommand_Threshold() like another copy, so it carries its address
void DestroyDICommand_Threshold(Scaleform::Render::DICommand_Threshold* command)
{
    command->~DICommand_Threshold();
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_dtor

// @f4 0x1422d67e0  Scaleform/render/Render_DrawableImage.cpp:237
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_DrawableImage_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable (no symbol-map name)
extern const void* const Scaleform_Render_DrawableImage_vftable[];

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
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

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        C* operator->() const { return this->Value; }
        operator C*() const { return this->Value; }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class TextureManager;
        class HAL;
        class Renderer2D;

        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            void Release();

            bool IsPending(FenceType waitType) const
            {
                if (!HasData)
                    return false;
                return pImpl ? pImpl->IsPending(waitType) : false;
            }
            void WaitFence(FenceType waitType) const
            {
                if (!HasData)
                    return;
                if (pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            unsigned short RefCount;
            bool HasData;
        };

        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        class Texture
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
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void ImageUpdated();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            void SetUnset(const Interfaces& src)
            {
                if (src.pTextureManager)
                    pTextureManager = src.pTextureManager;
                if (src.pHAL)
                    pHAL = src.pHAL;
                if (src.pRenderer2D)
                    pRenderer2D = src.pRenderer2D;
                if (src.RenderThreadID)
                    RenderThreadID = src.RenderThreadID;
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            UPInt RenderThreadID;
        };

        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command);
            virtual void GetRenderInterfaces(Interfaces* p);
        };

        class DICommandQueue : public RefCountVImpl
        {
        public:
            char Pad10[0x60];
            Lock QueueLock;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        public:
            void GetRenderInterfaces(Interfaces* rifs)
            {
                pRTCommandQueue->GetRenderInterfaces(rifs);
                rifs->SetUnset(RenderInterfaces);
            }

            char Pad10[0x140];
            ThreadCommandQueue* pRTCommandQueue;
            char Pad158[0x48];
            Interfaces RenderInterfaces;
        };

        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            enum DrawableImageStateFlags
            {
                DIState_CPUDirty = 0x01,
                DIState_GPUDirty = 0x02
            };

            ~DrawableImage();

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
        };

        // src: PC_PDB_2019 0x1422d67e0
        DrawableImage::~DrawableImage()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_DrawableImage_vftable;

            Interfaces rifs;
            pContext->GetRenderInterfaces(&rifs);

            if (DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty))
            {
                Lock::Locker lock(&pQueue->QueueLock);
                if ((DrawableImageState & (DIState_CPUDirty | DIState_GPUDirty)) && pTexture)
                {
                    pTexture->ImageUpdated();
                    DrawableImageState &= ~(DIState_CPUDirty | DIState_GPUDirty);
                }
            }

            if (pFence && pFence->IsPending(FenceType_Fragment))
                pFence->WaitFence(FenceType_Fragment);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d7160
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_ApplyFilter {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;
}
}

// src: PC_PDB_2019 0x1422d7160 (DICommand_SourceRectImpl<DICommand_ApplyFilter>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* DICommand_SourceRectImpl_ApplyFilter_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ApplyFilter>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_ApplyFilter

// @f4 0x1422d71c0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_ColorTransform {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;
}
}

// src: PC_PDB_2019 0x1422d71c0 (DICommand_SourceRectImpl<DICommand_ColorTransform>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* DICommand_SourceRectImpl_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_ColorTransform

// @f4 0x1422d7220
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Compare {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;
}
}

// src: PC_PDB_2019 0x1422d7220 (DICommand_SourceRectImpl<DICommand_Compare>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* DICommand_SourceRectImpl_Compare_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Compare>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Compare

// @f4 0x1422d7280
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_CopyChannel {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;
}
}

// src: PC_PDB_2019 0x1422d7280 (DICommand_SourceRectImpl<DICommand_CopyChannel>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* DICommand_SourceRectImpl_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyChannel>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_CopyChannel

// @f4 0x1422d72e0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_CopyPixels {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;
}
}

// src: PC_PDB_2019 0x1422d72e0 (DICommand_SourceRectImpl<DICommand_CopyPixels>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* DICommand_SourceRectImpl_CopyPixels_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_CopyPixels

// @f4 0x1422d7340
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Merge {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Merge;
}
}

// src: PC_PDB_2019 0x1422d7340 (DICommand_SourceRectImpl<DICommand_Merge>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* DICommand_SourceRectImpl_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Merge>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Merge

// @f4 0x1422d73a0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_PaletteMap {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_PaletteMap;
}
}

// src: PC_PDB_2019 0x1422d73a0 (DICommand_SourceRectImpl<DICommand_PaletteMap>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* DICommand_SourceRectImpl_PaletteMap_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_PaletteMap

// @f4 0x1422d7400
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Scroll {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;
}
}

// src: PC_PDB_2019 0x1422d7400 (DICommand_SourceRectImpl<DICommand_Scroll>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* DICommand_SourceRectImpl_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Scroll>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Scroll

// @f4 0x1422d7460
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Threshold {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Threshold;
}
}

// src: PC_PDB_2019 0x1422d7460 (DICommand_SourceRectImpl<DICommand_Threshold>::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* DICommand_SourceRectImpl_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_Threshold>* command, unsigned int flags)
{
    command->~DICommand_SourceRectImpl();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_scalar_deleting_dtor_DICommand_Threshold

// @f4 0x1422d7640
namespace ns_Scaleform_Render_DICommand_ColorTransform_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_ColorTransform : DICommand_SourceRectImpl<DICommand_ColorTransform>
{
};
}
}

// src: PC_PDB_2019 0x1422d7640 (DICommand_ColorTransform::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_ColorTransform* DICommand_ColorTransform_ScalarDeletingDestructor(Scaleform::Render::DICommand_ColorTransform* command, unsigned int flags)
{
    command->~DICommand_ColorTransform();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_scalar_deleting_dtor

// @f4 0x1422d7710
namespace ns_Scaleform_Render_DICommand_CopyChannel_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
};
}
}

// src: PC_PDB_2019 0x1422d7710 (DICommand_CopyChannel::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_CopyChannel* DICommand_CopyChannel_ScalarDeletingDestructor(Scaleform::Render::DICommand_CopyChannel* command, unsigned int flags)
{
    command->~DICommand_CopyChannel();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_scalar_deleting_dtor

// @f4 0x1422d7a60
namespace ns_Scaleform_Render_DICommand_HitTest_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_HitTest : DICommandImpl<DICommand_HitTest, DICommand>
{
    Ptr<Image> SecondImage;
};
}
}

// src: PC_PDB_2019 0x1422d7a60 (DICommand_HitTest::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_HitTest* DICommand_HitTest_ScalarDeletingDestructor(Scaleform::Render::DICommand_HitTest* command, unsigned int flags)
{
    command->~DICommand_HitTest();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_scalar_deleting_dtor

// @f4 0x1422d7ac0
namespace ns_Scaleform_Render_DICommand_Merge_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Merge : DICommand_SourceRectImpl<DICommand_Merge>
{
};
}
}

// src: PC_PDB_2019 0x1422d7ac0 (DICommand_Merge::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Merge* DICommand_Merge_ScalarDeletingDestructor(Scaleform::Render::DICommand_Merge* command, unsigned int flags)
{
    command->~DICommand_Merge();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_scalar_deleting_dtor

// @f4 0x1422d7bf0
namespace ns_Scaleform_Render_DICommand_PixelDissolve_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

template <class C, class B>
struct DICommandImpl : B
{
};

// Further fields are trivially destructible.
struct DICommand_PixelDissolve : DICommandImpl<DICommand_PixelDissolve, DICommand>
{
    Ptr<DrawableImage> pSource;
};
}
}

// src: PC_PDB_2019 0x1422d7bf0 (DICommand_PixelDissolve::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_PixelDissolve* DICommand_PixelDissolve_ScalarDeletingDestructor(Scaleform::Render::DICommand_PixelDissolve* command, unsigned int flags)
{
    command->~DICommand_PixelDissolve();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_scalar_deleting_dtor

// @f4 0x1422d7c50
namespace ns_Scaleform_Render_DICommand_Scroll_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Scroll : DICommand_SourceRectImpl<DICommand_Scroll>
{
};
}
}

// src: PC_PDB_2019 0x1422d7c50 (DICommand_Scroll::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Scroll* DICommand_Scroll_ScalarDeletingDestructor(Scaleform::Render::DICommand_Scroll* command, unsigned int flags)
{
    command->~DICommand_Scroll();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_scalar_deleting_dtor

// @f4 0x1422d7d50
namespace ns_Scaleform_Render_DICommand_SourceRect_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};
}
}

// src: PC_PDB_2019 0x1422d7d50 (DICommand_SourceRect::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_SourceRect* DICommand_SourceRect_ScalarDeletingDestructor(Scaleform::Render::DICommand_SourceRect* command, unsigned int flags)
{
    command->~DICommand_SourceRect();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_scalar_deleting_dtor

// @f4 0x1422d7db0
namespace ns_Scaleform_Render_DICommand_Threshold_scalar_deleting_dtor {
// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];

void FreeDefaultAlignedAllocation(void* memory);

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl() {}
};

// Further fields are trivially destructible.
struct DICommand_Threshold : DICommand_SourceRectImpl<DICommand_Threshold>
{
};
}
}

// src: PC_PDB_2019 0x1422d7db0 (DICommand_Threshold::`scalar deleting destructor', written as a free function)
Scaleform::Render::DICommand_Threshold* DICommand_Threshold_ScalarDeletingDestructor(Scaleform::Render::DICommand_Threshold* command, unsigned int flags)
{
    command->~DICommand_Threshold();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(command);
    }
    return command;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_scalar_deleting_dtor

// @f4 0x1422d7f40  Scaleform/render/Render_DrawableImage.cpp:144
namespace ns_Scaleform_Render_DrawableImageContext_AddTreeRootToKillList {
// src: PC_PDB_2019 0x1422d7f40
struct CRITICAL_SECTION { char data[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* cs);

namespace Scaleform {

class Mutex
{
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class T, int SID> struct AllocatorLH {};
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};

namespace Render {

class TreeRoot;

class DrawableImageContext
{
public:
    char pad[0x158];
    Mutex KillListLock;   // +0x158
    ArrayDataBase<TreeRoot*, AllocatorLH<TreeRoot*, 2>, ArrayDefaultPolicy> TreeRootKillList; // +0x180

    void AddTreeRootToKillList(TreeRoot* proot);
};

void DrawableImageContext::AddTreeRootToKillList(TreeRoot* proot)
{
    Mutex::Locker lock(&KillListLock);
    TreeRootKillList.PushBack(proot);
}

} }
}   // namespace ns_Scaleform_Render_DrawableImageContext_AddTreeRootToKillList

// @f4 0x1422dc350  Scaleform/render/Render_DrawableImage.cpp:346
namespace ns_Scaleform_Render_DrawableImage_addToCPUModifiedList {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422dc350
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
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
template<int Stat>
class NewOverrideBase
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
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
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
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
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
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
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
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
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
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum DrawableImageStateFlags
    {
        DIState_Mapped      = 0x00000001,
        DIState_MappedRead  = 0x00000002,
        DIState_CPUDirty    = 0x00000008,
        DIState_GPUDirty    = 0x00000010,
    };
protected:
    void addToCPUModifiedList();
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
struct DICommand
{
    friend class DICommandSet;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
protected:
    friend class DrawableImage;
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
}}
namespace Scaleform { namespace Render {
void DrawableImage::addToCPUModifiedList()
{
    Lock::Locker lock(&pQueue->QueueLock);
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (!(DrawableImageState&DIState_CPUDirty))
    {
        DrawableImageState |= DIState_CPUDirty;
        pCPUModifiedNext = pQueue->pCPUModifiedImageList;
        pQueue->pCPUModifiedImageList = this;
    }
}
}}
}   // namespace ns_Scaleform_Render_DrawableImage_addToCPUModifiedList

// @f4 0x1422dc410  Scaleform/render/Render_DrawableImage.cpp:363
namespace ns_Scaleform_Render_DrawableImage_addToGPUModifiedListRT {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();      // 0x08
    virtual void Release();     // 0x10
};

template <class T>
class Ptr
{
public:
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr& operator=(T* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    T* pObject;
};

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* plock) throw() { pLock = plock; pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

namespace Render {

class DrawableImage;

class DICommandQueue
{
public:
    char pad00[0x60];
    Ptr<DrawableImage> pGPUModifiedHead;    // 0x60
    char pad68[8];
    LockSafe QueueLock;                     // 0x70
};

struct DIContextData
{
    char pad00[0x93];
    bool bGPUModified;                      // 0x93
};

class DrawableImageContext
{
public:
    char pad00[0x148];
    DIContextData* pData;                   // 0x148
};

class Image : public RefCountBase
{
public:
    char pad08[0x38];
};

class DrawableImage : public Image
{
public:
    void addToGPUModifiedListRT();

    char pad40[4];
    volatile unsigned int DrawableImageState;   // 0x44
    char pad48[8];
    DICommandQueue* pQueue;                     // 0x50
    char pad58[0xa0 - 0x58];
    Ptr<DrawableImage> pGPUModifiedNext;        // 0xa0
    char padA8[8];
    DrawableImageContext* pContext;             // 0xb0
};

// src: PC_PDB_2019 0x1422dc410
void DrawableImage::addToGPUModifiedListRT()
{
    LockSafe::Locker lock(&pQueue->QueueLock);
    if (pContext && pContext->pData)
        pContext->pData->bGPUModified = true;
    if (!(DrawableImageState & 0x10))
    {
        DrawableImageState |= 0x10;
        pGPUModifiedNext = pQueue->pGPUModifiedHead;
        pQueue->pGPUModifiedHead = this;
    }
}
}
}
}   // namespace ns_Scaleform_Render_DrawableImage_addToGPUModifiedListRT

// @f4 0x1422dcde0  Scaleform/render/Render_DrawableImage.cpp:338
namespace ns_Scaleform_Render_DrawableImage_isMappedWithEmptyQueue {
namespace Scaleform
{
// src: reasoned from the intrusive pointer representation.
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == nullptr; }

private:
    T* pObject;
};

// src: reasoned from the linked image list.
template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

// src: reasoned from the Scaleform reference-counted base layout.
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

protected:
    volatile int RefCount;
};

// src: reasoned from the queue's critical section.
class Lock
{
public:
    class Locker
    {
    public:
        explicit Locker(Lock* lock) : pLock(lock)
        {
            EnterCriticalSection(&pLock->Section);
        }

        ~Locker() { LeaveCriticalSection(&pLock->Section); }

    private:
        Lock* pLock;
    };

private:
    CRITICAL_SECTION Section;
};

namespace Render
{
class ColorPalette;
class DrawableImage;
class DrawableImageContext;
class Fence;
class ImageUpdateSync;
class RenderTarget;
class Texture;
struct DIQueuePage;
template <class T>
class Matrix2x4;

// src: PC_PDB_2019 0x1422dcde0
enum ImageFormat : unsigned int;

template <class T>
struct Size
{
    T Width;
    T Height;
};

// src: reasoned from the image data layout.
struct ImagePlane
{
    unsigned int Width;
    unsigned int Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
    ImageFormat Format;
    unsigned char Use;
    unsigned char Flags;
    unsigned char LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<ColorPalette> pPalette;
    ImagePlane Plane0;
};

// src: reasoned from the image base size and the texture and matrix methods.
class ImageBase : public RefCountVImpl
{
};

class Image : public ImageBase
{
    Ptr<Texture> pTexture;
    ImageUpdateSync* pUpdateSync;
    Matrix2x4<float>* pInverseMatrix;
};

// src: reasoned from the queue's page lists and capture operations.
class DICommandQueue : public RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x1423f6360
    bool isQueueEmpty_NTS() const;

private:
    Ptr<DrawableImageContext> pContext;
    Ptr<DrawableImage> pCPUModifiedImage;
    Ptr<DrawableImage> pGPUModifiedImage;
    ListNode<DIQueuePage> ActivePages;
    ListNode<DIQueuePage> CapturedPages;
    ListNode<DIQueuePage> FreePages;
    ListNode<DIQueuePage> ExecutingPages;
    unsigned int PageCount;
    unsigned int FreePageCount;

public:
    Lock QueueLock;
};

// src: PC_PDB_2019 0x1422dcde0
class DrawableImage : public Image, public ListNode<DrawableImage>
{
protected:
    bool isMappedWithEmptyQueue() const;

private:
    // src: reasoned from the mapped-state mask.
    enum State
    {
        State_Mapped = 1,
        State_MappedReadOnly = 2,
    };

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
};

// src: PC_PDB_2019 0x1422dcde0
bool DrawableImage::isMappedWithEmptyQueue() const
{
    if ((DrawableImageState & (State_Mapped | State_MappedReadOnly)) && !pFence)
    {
        Lock::Locker lock(&pQueue->QueueLock);
        return pQueue->isQueueEmpty_NTS();
    }
    return false;
}
}
}
}   // namespace ns_Scaleform_Render_DrawableImage_isMappedWithEmptyQueue

// @f4 0x1422dce50  Scaleform/render/Render_DrawableImage.cpp:449
namespace ns_Scaleform_Render_DrawableImage_mapTextureRT {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

namespace Scaleform {
namespace Render {
class ImageData {
public:
    char pad00[0x50];
};
class ImageBase {};

struct Texture {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60();
    virtual bool Map(ImageData* pdata, unsigned int mipLevel, unsigned int levelCount); // +0x68
};

struct Context {
    char pad00[0x70];
    char CritSec[0x28]; // +0x70
};

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

class DrawableImage {
public:
    char pad00[0x10];
    Texture* volatile pTexture; // +0x10
    char pad18[0x2C];
    volatile unsigned int Flags;          // +0x44
    char pad48[0x08];
    Context* pContext;          // +0x50
    ImageData MappedData;                 // +0x58..+0xA8
    ImageBase* pImageSrc;                 // +0xA8

    static bool MapImageSource(ImageData* pdata, ImageBase* psrc);
protected:
    bool ensureRenderableRT();
public:
    bool LocalMap(bool allowDirect);
};

bool DrawableImage::LocalMap(bool readOnly) {
    LockLocker lock(pContext->CritSec);
    if (readOnly && MapImageSource(&MappedData, pImageSrc)) {
        Flags |= 2;
    } else {
        if (pImageSrc && !ensureRenderableRT()) {
            return false;
        }
        if (pTexture && pTexture->Map(&MappedData, 0, 0)) {
            Flags |= 3;
        }
    }
    return (Flags & 3) != 0;
}
}
}
}   // namespace ns_Scaleform_Render_DrawableImage_mapTextureRT

// @f4 0x1422dcf00  Scaleform/render/Render_DrawableImage.cpp:131
namespace ns_Scaleform_Render_DrawableImageContext_processTreeRootKillList {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422dcf00
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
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
template<class C>
class Ptr
{
};
}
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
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
public:
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const ;
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const;
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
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
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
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
    void            destroyHelper();
public:
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryData
{
};
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool   CaptureCalled;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
protected:
    void processTreeRootKillList();
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                    TreeRootKillListLock;
    ArrayLH<TreeRoot*>      TreeRootKillList;
};
}}
namespace Scaleform { namespace Render {
void DrawableImageContext::processTreeRootKillList()
{
    if (!RContext)
        return;
    Lock::Locker lock(&TreeRootKillListLock);
    for ( UPInt i = 0; i < TreeRootKillList.GetSize(); ++i )
    {
        TreeRootKillList[i]->Release();
    }
    TreeRootKillList.Clear();
}
}}
}   // namespace ns_Scaleform_Render_DrawableImageContext_processTreeRootKillList
