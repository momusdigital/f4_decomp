// Functions of Scaleform/render/Render_BufferGeneric in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14233cd20  Scaleform/render/Render_BufferGeneric.h:209
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_ctor {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// vftables of Render::RenderBuffer, Render::RenderTarget and RBGenericImpl::RenderTarget
extern const void* const Scaleform_Render_RenderBuffer_vftable[];
extern const void* const Scaleform_Render_RenderTarget_vftable[];
extern const void* const Scaleform_Render_RBGenericImpl_RenderTarget_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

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
        class Texture
        {
        public:
            void AddRef();
        };

        class RenderBufferManager;
        class RenderTargetData;

        enum RenderBufferType
        {
            RBuffer_Default
        };

        enum RenderTargetStatus
        {
            RTS_Available
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& s) { SetSize(s.Width, s.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }
            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE RenderBuffer : public RefCountBase<RenderBuffer, 2>
        {
        public:
            RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Type(type), pManager(manager), pRenderTargetData(0), BufferSize((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RenderBuffer_vftable, bufferSize))
            {
            }

            RenderBufferType Type;
            RenderBufferManager* pManager;
            RenderTargetData* pRenderTargetData;
            Size<unsigned long> BufferSize;
        };

        class SF_NOVTABLE RenderTarget : public RenderBuffer
        {
        public:
            RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : RenderBuffer(manager, type, bufferSize),
                  ViewRect((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RenderTarget_vftable, 0), 0, bufferSize.Width, bufferSize.Height)
            {
            }

            Rect<int> ViewRect;
        };

        namespace RBGenericImpl
        {
            class RenderBufferManager;

            class CacheData : public ListNode<CacheData>
            {
            public:
                CacheData(Render::RenderBuffer* buffer) : ListNode<CacheData>(), pBuffer(buffer), unk58(0), unk60(0) {}

                Render::RenderBuffer* pBuffer;
                void* unk58;
                void* unk60;
            };

            // The game's RenderTarget vftables (three levels) have no symbol-map names,
            // so each ctor stores its own by hand.
            class SF_NOVTABLE RenderTarget : public Render::RenderTarget, public CacheData
            {
            public:
                RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize);

                Ptr<Texture> pTexture;
                RenderTargetStatus RTStatus;
            };

            // src: PC_PDB_2019 0x14233cd20
            RenderTarget::RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Render::RenderTarget((Render::RenderBufferManager*)manager, type, bufferSize), CacheData(this),
                  pTexture((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RBGenericImpl_RenderTarget_vftable, (Texture*)0)), RTStatus(RTS_Available)
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_ctor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14233d1b0  Scaleform/render/Render_BufferGeneric.cpp:278
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateDepthStencilBuffer {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
};
class RefCountVImpl : public RefCountImplCore {
public:
    virtual void AddRef();
    virtual void Release();
};
struct MemoryHeap {
    struct Methods {
        void* allocationMethods[14];
        void* (*AllocAutoHeap)(MemoryHeap*, const void*, size_t, const unsigned*);
    } *methods;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size& s) : Width(s.Width), Height(s.Height) {}
};
typedef Size<unsigned long> ImageSize;
enum RenderBufferType { TemporaryDepth = 5, PermanentDepth = 6 };
enum ImageFormat { NoFormat };
class DepthStencilSurface : public RefCountVImpl {};
// The nonvirtual release call binds to this copy of the implementation.
extern void Scaleform_RefCountImpl_Release(void* self);
struct SurfaceRef {
    DepthStencilSurface* ptr;
    SurfaceRef(DepthStencilSurface* p) : ptr(p) {}
    ~SurfaceRef() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
};
struct TextureManager {
    struct Methods {
        void* textureMethods[5];
        DepthStencilSurface* (*CreateDepthStencilSurface)(TextureManager*, const ImageSize&, void*);
    } *methods;
};
class RenderBufferManager : public RefCountVImpl {};
class RenderBuffer : public RefCountVImpl {
public:
    virtual ~RenderBuffer();
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    void* pRenderTargetData;
    ImageSize BufferSize;
    RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : Type(type), pManager(manager), pRenderTargetData(0), BufferSize(size.Width, size.Height) {}
};
class __declspec(novtable) DepthStencilBuffer : public RenderBuffer {
public:
    DepthStencilBuffer(RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : RenderBuffer(manager, type, size) {}
};

namespace RBGenericImpl {
enum RBCacheListType { Unlisted, InUse };
enum DSSizeMode { Rounded, Exact };
struct ListNode {
    ListNode* pPrev;
    ListNode* pNext;
};
class CacheData : public ListNode {
public:
    RenderBuffer* pBuffer;
    RBCacheListType ListType;
    ImageFormat Format;
    size_t DataSize;
    CacheData(RenderBuffer* buffer) : ListNode(), pBuffer(buffer),
        ListType(Unlisted), Format(NoFormat), DataSize(0) {}
    void Remove() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = pPrev = reinterpret_cast<ListNode*>(-1);
    }
};
struct CacheList : ListNode {
    void PushFront(CacheData* item) {
        item->pNext = pNext;
        item->pPrev = this;
        pNext->pPrev = item;
        pNext = item;
    }
};
class DepthStencilBuffer : public Render::DepthStencilBuffer, public CacheData {
public:
    virtual ~DepthStencilBuffer();
    SurfaceRef pSurface;
    DepthStencilBuffer(Render::RenderBufferManager* manager, RenderBufferType type, const ImageSize& size)
        : Render::DepthStencilBuffer(manager, type, size), CacheData(this), pSurface(0) {}
};
// The surface initializer shares the texture initializer's entry point.
extern void Scaleform_Render_RBGenericImpl_DepthStencilBuffer_initSurface(DepthStencilBuffer* self, DepthStencilSurface* surface);
class RenderBufferManager : public Render::RenderBufferManager {
public:
    TextureManager* pTextureManager;
    size_t CtorReuseLimit, ReuseLimit, AbsoluteLimit, AllocSize;
    ImageFormat DefImageFormat;
    bool RequirePow2;
    DSSizeMode DepthStencilSizeMode;
    CacheList BufferCache[7];

    enum ReserveSpaceResult { Reuse, Allocate, Failed };
protected:
    ReserveSpaceResult reserveSpace(CacheData** pdata, const ImageSize& size, RenderBufferType type,
                                    ImageFormat format, size_t requestSize);
    static unsigned long Align(unsigned long x) {
        x = (x + 31) & ~31ul;
        return x < 32 ? 32 : x;
    }
    ImageSize RoundSize(const ImageSize& size) const {
        if (RequirePow2) {
            unsigned long w = 1, h = 1;
            while (w < size.Width) w *= 2;
            while (h < size.Height) h *= 2;
            return ImageSize(w, h);
        }
        return ImageSize(Align(size.Width), Align(size.Height));
    }
public:
    virtual Render::DepthStencilBuffer* CreateDepthStencilBuffer(const ImageSize& size, bool temporary);
};

// src: PC_PDB_2019 0x14233d1b0
Render::DepthStencilBuffer* RenderBufferManager::CreateDepthStencilBuffer(const ImageSize& size, bool temporary)
{
    if (!pTextureManager)
        return 0;

    CacheData* data = 0;
    DepthStencilBuffer* buffer = 0;
    ImageSize roundedSize = DepthStencilSizeMode == Exact ? ImageSize(size) : RoundSize(size);
    size_t requestSize = roundedSize.Width * roundedSize.Height * 4;
    ReserveSpaceResult result = temporary ?
        reserveSpace(&data, roundedSize, TemporaryDepth, NoFormat, requestSize) : Allocate;
    switch (result) {
    case Reuse: {
        CacheData* entry = data;
        entry->Remove();
        entry->ListType = InUse;
        BufferCache[InUse].PushFront(entry);
        buffer = static_cast<DepthStencilBuffer*>(entry->pBuffer);
        buffer->AddRef();
        break;
    }
    case Allocate:
        SurfaceRef surface(pTextureManager->methods->CreateDepthStencilSurface(
            pTextureManager, roundedSize, 0));
        if (surface.ptr) {
            unsigned stat = 72;
            void* memory = Scaleform_Memory_pGlobalHeap->methods->AllocAutoHeap(Scaleform_Memory_pGlobalHeap, this, sizeof(DepthStencilBuffer), &stat);
            buffer = new (memory) DepthStencilBuffer(this, temporary ? TemporaryDepth : PermanentDepth, roundedSize);
            if (buffer) {
                Scaleform_Render_RBGenericImpl_DepthStencilBuffer_initSurface(buffer, surface.ptr);
                if (temporary) {
                    CacheData* item = buffer;
                    item->ListType = InUse;
                    BufferCache[InUse].PushFront(item);
                    AllocSize += requestSize;
                }
                buffer->DataSize = requestSize;
            }
        }
        break;
    }
    return buffer;
}
}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateDepthStencilBuffer

// @f4 0x14233d480  Scaleform/render/Render_BufferGeneric.cpp:217
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateTempRenderTarget {
// src: Scaleform GFx 4.3.28, Src/Render/Render_BufferGeneric.cpp, RenderBufferManager::CreateTempRenderTarget / RoundUpImageSize
// src: PC_PDB_2019 0x14233d480

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C& r) : pObject(&r) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    ListNode<T> Root;
    void PushFront(T* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (T*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
};

namespace Alg {
template <typename T> const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}

namespace Render {

template<class T> class Size
{
public:
    T Width, Height;
    Size() { }
    Size(T w, T h) : Width(w), Height(h) { }
    Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) { }
    const Size<T>& operator = (const Size<T>& sz) { Width = sz.Width; Height = sz.Height; return *this; }
    T Area() const { return Width * Height; }
};
typedef Size<UInt32> ImageSize;

template<class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect(T w, T h) { SetRect(0, 0, w, h); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T> &rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    const Rect<T>& operator = (const Rect<T> &r) { SetRect(r); return *this; }
};

enum ImageFormat { Image_None = 0 };
enum RenderBufferType { RBuffer_None, RBuffer_Default, RBuffer_User, RBuffer_Temporary };
enum RenderTargetUse { RTUse_Unused, RTUse_InUse };
enum { ImageUse_RenderTarget = 0x0400 };

class ImageData
{
public:
    static unsigned GetFormatBitsPerPixel(ImageFormat fmt, unsigned plane = 0);
};

class Texture : public RefCountVImpl
{
};

class MemoryManager;
class ImageBase;

class TextureManager
{
public:
    virtual ~TextureManager();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels,
                                   const ImageSize& size,
                                   unsigned use, ImageBase* pimage = 0,
                                   MemoryManager* mmanager = 0) = 0;
    void Release();
};

class RenderBufferManager
{
public:
    virtual ~RenderBufferManager() { }
    void* pad;
};

class DepthStencilBuffer;

class RenderBuffer : public RefCountVImpl
{
public:
    class RenderTargetData
    {
    protected:
        RenderBuffer* pBuffer;
    public:
        Ptr<DepthStencilBuffer> pDepthStencilBuffer;
        UPInt CacheID;
        virtual ~RenderTargetData();
    };
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
    virtual void AddRef();
    virtual void Release();
protected:
    int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    UPInt padRB;
    RenderTargetData* pRenderTargetData;
    ImageSize BufferSize;
};

class RenderTarget : public RenderBuffer
{
public:
    virtual Texture* GetTexture() const;
    virtual int GetStatus() const;
    virtual void SetInUse(RenderTargetUse inUse);
protected:
    Rect<int> ViewRect;
};

namespace RBGenericImpl {

enum RBCacheListType
{
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_ThisFrame,
    RBCL_PrevFrame,
    RBCL_LRU,
    RBCL_Reuse_ThisFrame,
    RBCL_Reuse_LRU,
    RBCL_ItemCount
};

enum DSSizeMode { DSSM_None, DSSM_Exact, DSSM_EqualOrBigger };

class RenderTarget;

class CacheData : public ListNode<CacheData>
{
public:
    RenderBuffer*   pBuffer;
    RBCacheListType ListType;
    ImageFormat     Format;
    UPInt           DataSize;

    inline RenderTarget* GetRenderTarget() const;
};

class RenderTarget : public Render::RenderTarget, public CacheData
{
public:
    void initViewRect(const Rect<int>& viewRect)
    {
        ViewRect = viewRect;
    }
    Ptr<Texture>  pTexture;
    int           RTStatus;
};

inline RenderTarget* CacheData::GetRenderTarget() const { return (RenderTarget*)pBuffer; }

class RenderBufferManager : public Render::RenderBufferManager
{
public:
    virtual Render::RenderTarget* CreateTempRenderTarget(const ImageSize& size);

protected:
    RenderTarget* createRenderTarget(const ImageSize& size, RenderBufferType type,
                                     ImageFormat format, Texture* texture = 0);

    enum ReserveSpaceResult {
        RS_Match,
        RS_Alloc,
        RS_Fail
    };

    ImageSize RoundUpImageSize(const ImageSize& size) const;

    ReserveSpaceResult reserveSpace(CacheData **pdata,
                                    const ImageSize& size, RenderBufferType type,
                                    ImageFormat format, UPInt requestSize);

    void pushFront(RBCacheListType ltype, CacheData* p)
    {
        p->ListType = ltype;
        BufferCache[ltype].PushFront(p);
    }

    Ptr<TextureManager> pTextureManager;
    UPInt               CtorReuseLimit;
    UPInt               ReuseLimit, AbsoluteLimit;
    UPInt               AllocSize;
    ImageFormat         DefImageFormat;
    bool                RequirePow2;
    DSSizeMode          DepthStencilSizeMode;

    List<CacheData> BufferCache[RBCL_ItemCount];
};

inline ImageSize RenderBufferManager::RoundUpImageSize(const ImageSize& size) const
{
    if (RequirePow2)
    {
        ImageSize roundedSize(1,1);
        while (roundedSize.Width  < size.Width)  { roundedSize.Width <<= 1; }
        while (roundedSize.Height < size.Height) { roundedSize.Height <<= 1; }
        return roundedSize;
    }
    else
    {
        return ImageSize(Alg::Max<UInt32>(32, (size.Width + 31) & ~31),
                         Alg::Max<UInt32>(32, (size.Height + 31) & ~31));
    }
}

Render::RenderTarget*
RenderBufferManager::CreateTempRenderTarget(const ImageSize& size)
{
    if (!pTextureManager)
        return 0;

    CacheData*    data = 0;
    RenderTarget* target = 0;
    ImageSize     roundedSize = RoundUpImageSize(size);
    ImageFormat   format = DefImageFormat;
    UPInt         requestSize = roundedSize.Area() * ImageData::GetFormatBitsPerPixel(format) / 8;

    switch(reserveSpace(&data, roundedSize, RBuffer_Temporary, format, requestSize))
    {
    case RS_Match:
    {
        target = data->GetRenderTarget();
        target->SetInUse(RTUse_InUse);
        target->initViewRect(Rect<int>(size.Width, size.Height));
        target->AddRef();

        RenderBuffer::RenderTargetData* prt = target->GetRenderTargetData();
        if (prt)
            prt->CacheID = 0;
        break;
    }

    case RS_Alloc:
    {
        {
            Ptr<Texture> texture =
                *pTextureManager->CreateTexture(format, 1, roundedSize, ImageUse_RenderTarget);
            if (texture)
            {
                target = createRenderTarget(roundedSize, RBuffer_Temporary, format, texture);
                if (target)
                {
                    pushFront(RBCL_InUse, target);
                    target->initViewRect(Rect<int>(size.Width, size.Height));
                    target->DataSize = requestSize;
                    AllocSize += requestSize;
                }
            }
        }
        break;
    }

    case RS_Fail:
        break;
    }

    return target;
}

}}}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateTempRenderTarget

// @f4 0x14233dcd0  Scaleform/render/Render_BufferGeneric.cpp:193
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_createRenderTarget {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// vftables of Render::RenderBuffer, Render::RenderTarget and RBGenericImpl::RenderTarget
extern const void* const Scaleform_Render_RenderBuffer_vftable[];
extern const void* const Scaleform_Render_RenderTarget_vftable[];
extern const void* const Scaleform_Render_RBGenericImpl_RenderTarget_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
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

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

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
        class Texture : public RefCountVImpl
        {
        };

        enum ImageFormat
        {
            Image_None
        };

        class RenderBufferManager;
        class RenderTargetData;

        enum RenderBufferType
        {
            RBuffer_Default
        };

        enum RenderTargetStatus
        {
            RTS_Available
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& s) { SetSize(s.Width, s.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }
            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}
            Rect(const Size<unsigned long>& sz) { SetRect(sz); }
            void SetRect(const Size<unsigned long>& sz) { T w = (T)sz.Width; T h = (T)sz.Height; SetRect(0, 0, w, h); }
            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE RenderBuffer : public RefCountBase<RenderBuffer, 2>
        {
        public:
            RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Type(type), pManager(manager), pRenderTargetData(0), BufferSize((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RenderBuffer_vftable, bufferSize))
            {
            }

            RenderBufferType Type;
            RenderBufferManager* pManager;
            RenderTargetData* pRenderTargetData;
            Size<unsigned long> BufferSize;
        };

        class SF_NOVTABLE RenderTarget : public RenderBuffer
        {
        public:
            RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : RenderBuffer(manager, type, bufferSize),
                  ViewRect((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RenderTarget_vftable, 0), 0, bufferSize.Width, bufferSize.Height)
            {
            }

            Rect<int> ViewRect;
        };

        namespace RBGenericImpl
        {
            class RenderTarget;

            class RenderBufferManager
            {
            protected:
                RenderTarget* createRenderTarget(const Size<unsigned long>& size, RenderBufferType type, ImageFormat format, Texture* texture);
            };

            class CacheData : public ListNode<CacheData>
            {
            public:
                CacheData(Render::RenderBuffer* buffer) : ListNode<CacheData>(), pBuffer(buffer), unk58(0), Format(Image_None), unk60(0) {}

                Render::RenderBuffer* pBuffer;
                unsigned unk58;
                ImageFormat Format;
                void* unk60;
            };

            // The game's RenderTarget vftables (three levels) have no symbol-map names,
            // so each ctor stores its own by hand.
            class SF_NOVTABLE RenderTarget : public Render::RenderTarget, public CacheData
            {
            public:
                RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize);

                static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
                static void operator delete(void* p, const void* paddr);

                Ptr<Texture> pTexture;
                RenderTargetStatus RTStatus;
            };

            inline RenderTarget::RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Render::RenderTarget((Render::RenderBufferManager*)manager, type, bufferSize), CacheData(this),
                  pTexture((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_RBGenericImpl_RenderTarget_vftable, (Texture*)0)), RTStatus(RTS_Available)
            {
            }

            // src: PC_PDB_2019 0x14233dcd0
            RenderTarget* RenderBufferManager::createRenderTarget(const Size<unsigned long>& size, RenderBufferType type, ImageFormat format, Texture* texture)
            {
                RenderTarget* prt = new (this) RenderTarget(this, type, size);
                if (prt)
                {
                    prt->Format = format;
                    prt->pTexture = texture;
                    prt->ViewRect.SetRect(size);
                }
                return prt;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_createRenderTarget
#pragma pop_macro("SF_NOVTABLE")
