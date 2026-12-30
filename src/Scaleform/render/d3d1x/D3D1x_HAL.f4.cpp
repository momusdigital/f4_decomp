// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <d3d11.h>
#include <intrin.h>
#include "enums/Scaleform_Render_D3D1x_ShaderDesc.h"

// @f4 0x142146430  Scaleform/render/d3d1x/d3d1x_sync.h:37
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_ctor {
// Scaleform::Render::D3D1x::FenceWrapper vftable
extern const void* const Scaleform_Render_D3D1x_FenceWrapper_vftable[];

struct IUnknown
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

enum D3D11_QUERY
{
    D3D11_QUERY_EVENT = 0
};

struct D3D11_QUERY_DESC
{
    D3D11_QUERY Query;
    unsigned int MiscFlags;
};

struct ID3D11Query : public IUnknown
{
};

struct ID3D11Device : public IUnknown
{
    virtual void __stdcall CreateBuffer() = 0;
    virtual void __stdcall CreateTexture1D() = 0;
    virtual void __stdcall CreateTexture2D() = 0;
    virtual void __stdcall CreateTexture3D() = 0;
    virtual void __stdcall CreateShaderResourceView() = 0;
    virtual void __stdcall CreateUnorderedAccessView() = 0;
    virtual void __stdcall CreateRenderTargetView() = 0;
    virtual void __stdcall CreateDepthStencilView() = 0;
    virtual void __stdcall CreateInputLayout() = 0;
    virtual void __stdcall CreateVertexShader() = 0;
    virtual void __stdcall CreateGeometryShader() = 0;
    virtual void __stdcall CreateGeometryShaderWithStreamOutput() = 0;
    virtual void __stdcall CreatePixelShader() = 0;
    virtual void __stdcall CreateHullShader() = 0;
    virtual void __stdcall CreateDomainShader() = 0;
    virtual void __stdcall CreateComputeShader() = 0;
    virtual void __stdcall CreateClassLinkage() = 0;
    virtual void __stdcall CreateBlendState() = 0;
    virtual void __stdcall CreateDepthStencilState() = 0;
    virtual void __stdcall CreateRasterizerState() = 0;
    virtual void __stdcall CreateSamplerState() = 0;
    virtual long __stdcall CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery) = 0;
};

struct ID3D11DeviceContext : public IUnknown
{
};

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
        Ptr() : pObject(0) {}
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
        C** GetRawRef() { return &pObject; }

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
        // the list node is declared first (constructed first) but laid out after the
        // polymorphic RefCountBase subobject
        class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 2>
        {
        public:
            FenceWrapper() : ListNode<FenceWrapper>() {}
        };

        namespace D3D1x
        {
            // The game's D3D1x::FenceWrapper vftable (Scaleform_Render_D3D1x_FenceWrapper_vftable) has no symbol-map name,
            // so the ctor stores it by hand.
            class __declspec(novtable) FenceWrapper : public Render::FenceWrapper
            {
            public:
                FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx);

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query> pQuery;
            };

            // src: PC_PDB_2019 0x142146430
            FenceWrapper::FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx)
                : pDeviceContext((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_FenceWrapper_vftable, (ID3D11DeviceContext*)0))
            {
                D3D11_QUERY_DESC desc;
                memset(&desc, 0, sizeof(desc));
                desc.Query = D3D11_QUERY_EVENT;
                pdevice->CreateQuery(&desc, pQuery.GetRawRef());
                pDeviceContext = pdeviceCtx;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_ctor

// @f4 0x142146e10  Scaleform/render/d3d1x/d3d1x_sync.h:141
namespace ns_Scaleform_Render_D3D1x_RenderSync_ctor {
struct ID3D11Device;
struct ID3D11DeviceContext;

// Scaleform::Render::D3D1x::RenderSync vftable
extern const void* const Scaleform_Render_D3D1x_RenderSync_vftable[];
// vftables of D3D1x::FenceWrapperList and its base
extern const void* const Scaleform_Render_FenceWrapperList_vftable[];
extern const void* const Scaleform_Render_D3D1x_FenceWrapperList_vftable[];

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

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

        C* pObject;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // (its own vftable store is dead here: the D3D1x ctor overwrites it)
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false) {}

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    namespace Render
    {
        namespace D3D1x
        {
            class FenceWrapper : public RefCountBase<FenceWrapper, 2>, public ListNode<FenceWrapper>
            {
            public:
                void AddRef();
            };

            // Stand-in for the query list's base class: its vftable (Scaleform_Render_FenceWrapperList_vftable) has no
            // symbol-map name, so it is stored by hand.
            class FenceWrapperListBase
            {
            public:
                FenceWrapperListBase() { vfptr = Scaleform_Render_FenceWrapperList_vftable; }

                const void* const* vfptr;
            };

            class FenceWrapperList : public FenceWrapperListBase
            {
            public:
                FenceWrapperList() : unkD8((vfptr = Scaleform_Render_D3D1x_FenceWrapperList_vftable, 4)) {}

                List<FenceWrapper, FenceWrapper> Wrappers;
                unsigned int unkD8;
                Ptr<FenceWrapper> unkE0;
                Ptr<FenceWrapper> unkE8;
            };

            // The game's D3D1x::RenderSync vftable (Scaleform_Render_D3D1x_RenderSync_vftable) has no symbol-map name,
            // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
            class __declspec(novtable) RenderSync : public Render::RenderSync
            {
            public:
                RenderSync();

                Ptr<FenceWrapper> pNextEndFrameFence;
                Ptr<ID3D11Device> pDevice;
                Ptr<ID3D11DeviceContext> pDeviceContext;
                FenceWrapperList QueryList;
            };

            // src: PC_PDB_2019 0x142146e10
            RenderSync::RenderSync() : pNextEndFrameFence((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_RenderSync_vftable, (FenceWrapper*)0))
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_ctor

// @f4 0x142147430  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_BlendStackEntry {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
class RefCountVImplStandIn {
public:
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
};
class VirtualRefObject {
public:
    virtual ~VirtualRefObject();
    virtual void AddRef();
    virtual void Release();
};
template <class C> class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <> class Ptr<RefCountVImplStandIn> {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    RefCountVImplStandIn* pObject;
};
namespace Render { namespace HAL {
struct BlendStackEntry {
    Ptr<RefCountVImplStandIn> pPrimitive;   // 00
    Ptr<VirtualRefObject> pRenderTarget;    // 08
    Ptr<VirtualRefObject> pLayerTarget;     // 10
    uint64_t unk18;
};
}}
template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* pobj, size_t count) {
        T* p = pobj + count - 1;
        for (; count; --count) {
            p->~T();
            --p;
        }
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template <int A, int B, int C>
struct ArrayConstPolicy {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef Render::HAL::BlendStackEntry BlendEntry;

// src: PC_PDB_2019 0x142147430
template <>
ArrayDataBase<BlendEntry, AllocatorLH<BlendEntry, 2>, ArrayConstPolicy<0, 8, 1> >::~ArrayDataBase() {
    AllocatorLH<BlendEntry, 2>::DestructArray(Data, Size);
    AllocatorLH<BlendEntry, 2>::Free(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_BlendStackEntry

// @f4 0x142148210
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        ~RenderTargetEntry();

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

// src: PC_PDB_2019 0x142148210
HAL::RenderTargetEntry::~RenderTargetEntry() {
    static_assert(offsetof(MatrixState, S3DImpl) == 0x288, "matrix stereo implementation layout");
    static_assert(offsetof(RenderTargetEntry, OldMatrixState) == 0x10, "render target matrix layout");
}
}
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_dtor

// @f4 0x142149750
namespace ns_Scaleform_Render_ShaderHAL_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform { namespace Render {
class HAL {
public:
    virtual ~HAL();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
};
namespace D3D1x {
class ShaderManager { public: virtual ~ShaderManager(); uint64_t unk08; };
class ShaderInterface;
}
template <class SManager, class SInterface>
class __declspec(novtable) ShaderHAL : public HAL {
public:
    void* Scaleform_Render_ShaderHAL_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
    SManager SManager_;   // 358
};
}}

using namespace Scaleform::Render;
typedef ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface> D3DShaderHAL;

// unnamed scalar deleting destructor of ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>
template <>
void* D3DShaderHAL::Scaleform_Render_ShaderHAL_scalar_deleting_dtor(unsigned int flags) {
    this->D3DShaderHAL::~ShaderHAL();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_ShaderHAL_scalar_deleting_dtor

// @f4 0x142149ca0
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x14210ec90
    void Release();
};

}

struct RenderBuffer
{
    virtual void Method00();
    virtual void Method08();
    virtual void Release();
};

struct TargetPointer
{
    RenderBuffer* object;

    ~TargetPointer()
    {
        if (object)
            object->Release();
    }
};

struct SharedPointer
{
    Scaleform::RefCountVImpl* object;

    ~SharedPointer()
    {
        if (object)
            object->Release();
    }
};

struct MatrixData
{
    char pad000[0x288];

    ~MatrixData()
    {
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct MatrixState
{
    MatrixData data;
    SharedPointer shared;
    char pad290[0x30];
};

struct RenderTargetEntry
{
    TargetPointer renderTarget;
    char pad008[8];
    MatrixState oldMatrixState;
};

// src: PC_PDB_2019 0x142149ca0
RenderTargetEntry* Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor(RenderTargetEntry* entry, unsigned int flags)
{
    entry->~RenderTargetEntry();
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(entry);
    return entry;
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_scalar_deleting_dtor

// @f4 0x14214a4d0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:754
namespace ns_Scaleform_Render_D3D1x_HAL_CreateTempRenderTarget {
// src: PC_PDB_2019 0x14214a4d0 (function name; parameter names size and needsStencil; local name prtView)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: the same count with virtual AddRef and Release at slots 0x008 and 0x010)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; a pointer or another Ptr is taken with a reference, a reference
    // as it is). Written after the Scaleform GFx 4.3 source.
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        const Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }
        const Ptr<T>& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }
        T*& GetRawRef() { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size: only the copy constructor and the setter it calls are used here)
        template <class T>
        class Size
        {
        public:
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class Texture: the image size sits at +0x30)
        class Texture
        {
        public:
            virtual ~Texture();

            ImageSize GetSize() const { return ImgSize; }

            unsigned char unknown008[0x28];
            ImageSize ImgSize;                      // +0x30
        };

        class DepthStencilBuffer;

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl with the render target data pointer)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            // src: PDB 1.10.155 (class RenderBuffer::RenderTargetData: a polymorphic record, the buffer at +0x8, the depth stencil buffer at +0x10)
            class RenderTargetData
            {
            public:
                virtual ~RenderTargetData();

                RenderBuffer* pBuffer;                          // +0x8
                Ptr<DepthStencilBuffer> pDepthStencilBuffer;    // +0x10
                unsigned __int64 CacheID;                       // +0x18
            };

            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }

            unsigned char unknown010[0x10];
            RenderTargetData* pRenderTargetData;    // +0x20
        };

        // src: PDB 1.10.155 (class RenderTarget: GetTexture is virtual slot 3)
        class RenderTarget : public RenderBuffer
        {
        public:
            virtual Texture* GetTexture() const;
        };

        // src: PDB 1.10.155 (class DepthStencilSurface: the surface views of the renderer sit in its derived class)
        class DepthStencilSurface
        {
        public:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class DepthStencilBuffer: GetSurface is virtual slot 3)
        class DepthStencilBuffer : public RenderBuffer
        {
        public:
            virtual DepthStencilSurface* GetSurface() const;
        };

        // src: PDB 1.10.155 (class RenderBufferManager: the slots 0x08 to 0x30 are not used here)
        class RenderBufferManager : public RefCountBase<RenderBufferManager, 72>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size) = 0;
            virtual DepthStencilBuffer* CreateDepthStencilBuffer(const ImageSize& size, bool temporary) = 0;
        };

        namespace D3D1x
        {
            class ShaderManager;
            class ShaderInterface;

            // src: PDB 1.10.155 (class Texture of the renderer: the hardware texture descriptors)
            class Texture : public Render::Texture
            {
            public:
                // src: PDB 1.10.155 (struct Texture::HWTextureDesc)
                struct HWTextureDesc
                {
                    ImageSize Size;
                    ID3D11Texture2D* pTexture;              // +0x8
                    ID3D11ShaderResourceView* pView;        // +0x10
                    ID3D11Texture2D* pStagingTexture;       // +0x18
                };

                unsigned char unknown038[0x20];
                HWTextureDesc* pTextures;                   // +0x58
                HWTextureDesc Texture0;                     // +0x60
            };

            // src: PDB 1.10.155 (class DepthStencilSurface of the renderer: the depth stencil view)
            class DepthStencilSurface : public Render::DepthStencilSurface
            {
            public:
                ID3D11DepthStencilView* pDepthStencilSurfaceView;       // +0x40
            };

            // src: PDB 1.10.155 (class RenderTargetData of the renderer: the two views)
            class RenderTargetData : public RenderBuffer::RenderTargetData
            {
            public:
                static void UpdateData(RenderBuffer* prt, ID3D11View* prtView, DepthStencilBuffer* pdsb, ID3D11View* pdsView);

                ID3D11View* pRenderSurface;                 // +0x20
                ID3D11View* pDSSurface;                     // +0x28
            };
        }

        // src: PDB 1.10.155 (class HAL: the render buffer manager sits at +0xa0; the slots are named by their offset except CreateTempRenderTarget)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;

            unsigned char gap010[0x90];
            Ptr<RenderBufferManager> pRenderBufferManager;      // +0xa0
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state fills the space up to the renderer's members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            unsigned char gap0a8[0x385e0];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class HAL of the renderer: the device sits at +0x38688)
            class HAL : public ShaderHAL<ShaderManager, ShaderInterface>
            {
            public:
                virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil);

                ID3D11Device* pDevice;                      // +0x38688
            };

            // src: PC_PDB_2019 0x14214a4d0
            RenderTarget* HAL::CreateTempRenderTarget(const ImageSize& size, bool needsStencil)
            {
                RenderTarget* renderTarget = pRenderBufferManager->CreateTempRenderTarget(size);
                if (!renderTarget)
                    return 0;

                RenderTargetData* targetData = static_cast<RenderTargetData*>(renderTarget->GetRenderTargetData());
                if (targetData && (!needsStencil || targetData->pDepthStencilBuffer))
                    return renderTarget;

                Texture* texture = static_cast<Texture*>(renderTarget->GetTexture());

                Ptr<ID3D11RenderTargetView> prtView;
                ID3D11DepthStencilView* depthView = 0;
                if (FAILED(pDevice->CreateRenderTargetView(texture->pTextures[0].pTexture, 0, &prtView.GetRawRef())))
                    return 0;

                Ptr<DepthStencilBuffer> depthBuffer = 0;
                if (needsStencil)
                {
                    depthBuffer = *pRenderBufferManager->CreateDepthStencilBuffer(texture->GetSize(), true);
                    if (depthBuffer)
                    {
                        DepthStencilSurface* depthSurface = static_cast<DepthStencilSurface*>(depthBuffer->GetSurface());
                        if (depthSurface)
                            depthView = depthSurface->pDepthStencilSurfaceView;
                    }
                }

                RenderTargetData::UpdateData(renderTarget, prtView, depthBuffer, depthView);
                return renderTarget;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_CreateTempRenderTarget

// @f4 0x14214a660  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_RenderTargetEntry_Destruct {
extern "C" void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

}

template <class T> struct ConstructorMov {
    static void Destruct(T* value);
};

// src: PC_PDB_2019 0x14214a660
template <>
void ConstructorMov<Render::HAL::RenderTargetEntry>::Destruct(Render::HAL::RenderTargetEntry* p) {
    p->~RenderTargetEntry();
}
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_RenderTargetEntry_Destruct

// @f4 0x14214a6b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_BlendStackEntry {
// src: PC_PDB_2019 0x14214a6b0
// Scaleform ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray: destroys count blend-stack entries, last
// first (each drops its two render targets and its primitive).

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

template <class C>
class PtrPrim
{
public:
    ~PtrPrim()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class PtrTarget
{
public:
    ~PtrTarget()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

class HAL
{
public:
    struct BlendStackEntry
    {
        PtrPrim<Primitive> pPrimitive;
        PtrTarget<RenderTarget> pRT;
        PtrTarget<RenderTarget> pLayerRT;
        void* pUnused;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <>
void ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray(Render::HAL::BlendStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~BlendStackEntry();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_BlendStackEntry

// @f4 0x14214a710  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_FilterStackEntry {
// src: PC_PDB_2019 0x14214a710
// Scaleform ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray: destroys count filter-stack entries (render
// target, then primitive), last first.

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

class HAL
{
public:
    struct FilterStackEntry
    {
        struct PrimRef
        {
            ~PrimRef()
            {
                if (p)
                    p->Scaleform_RefCountImpl_Release();
            }
            Primitive* p;
        };
        struct TargetRef
        {
            ~TargetRef()
            {
                if (p)
                    p->Release();
            }
            RenderTarget* p;
        };

        PrimRef pPrimitive;
        TargetRef pRenderTarget;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray(Render::HAL::FilterStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~FilterStackEntry();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_FilterStackEntry

// @f4 0x14214a7c0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_RenderTargetEntry {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		void Release();
	};

	class RefCountImplCore
	{
	public:
		virtual ~RefCountImplCore();

		uint32_t RefCount;  // 08
	};

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	namespace Render
	{
		class RenderTarget
		{
		public:
			virtual void v00();
			virtual void v08();
			virtual void Release();
		};

		namespace HAL
		{
			struct RenderTargetEntry
			{
				Ptr<RenderTarget>  pRenderTarget;  // 000
				uint64_t           unk008;         // 008
				struct Data
				{
					RefCountImplCore   core;       // 000
					uint64_t unk010;
					uint64_t unk018;
					uint64_t unk020;
					uint64_t unk028;
					uint64_t unk030;
					uint64_t unk038;
					uint64_t unk040;
					uint64_t unk048;
					uint64_t unk050;
					uint64_t unk058;
					uint64_t unk060;
					uint64_t unk068;
					uint64_t unk070;
					uint64_t unk078;
					uint64_t unk080;
					uint64_t unk088;
					uint64_t unk090;
					uint64_t unk098;
					uint64_t unk0A0;
					uint64_t unk0A8;
					uint64_t unk0B0;
					uint64_t unk0B8;
					uint64_t unk0C0;
					uint64_t unk0C8;
					uint64_t unk0D0;
					uint64_t unk0D8;
					uint64_t unk0E0;
					uint64_t unk0E8;
					uint64_t unk0F0;
					uint64_t unk0F8;
					uint64_t unk100;
					uint64_t unk108;
					uint64_t unk110;
					uint64_t unk118;
					uint64_t unk120;
					uint64_t unk128;
					uint64_t unk130;
					uint64_t unk138;
					uint64_t unk140;
					uint64_t unk148;
					uint64_t unk150;
					uint64_t unk158;
					uint64_t unk160;
					uint64_t unk168;
					uint64_t unk170;
					uint64_t unk178;
					uint64_t unk180;
					uint64_t unk188;
					uint64_t unk190;
					uint64_t unk198;
					uint64_t unk1A0;
					uint64_t unk1A8;
					uint64_t unk1B0;
					uint64_t unk1B8;
					uint64_t unk1C0;
					uint64_t unk1C8;
					uint64_t unk1D0;
					uint64_t unk1D8;
					uint64_t unk1E0;
					uint64_t unk1E8;
					uint64_t unk1F0;
					uint64_t unk1F8;
					uint64_t unk200;
					uint64_t unk208;
					uint64_t unk210;
					uint64_t unk218;
					uint64_t unk220;
					uint64_t unk228;
					uint64_t unk230;
					uint64_t unk238;
					uint64_t unk240;
					uint64_t unk248;
					uint64_t unk250;
					uint64_t unk258;
					uint64_t unk260;
					uint64_t unk268;
					uint64_t unk270;
					uint64_t unk278;
					uint64_t unk280;
					Ptr<RefCountVImpl> pResource;  // 288
				};
				Data               data;           // 010
				uint64_t unk2A0;
				uint64_t unk2A8;
				uint64_t unk2B0;
				uint64_t unk2B8;
				uint64_t unk2C0;
				uint64_t unk2C8;
				uint64_t unk2D0;
				uint64_t unk2D8;
				uint64_t unk2E0;
				uint64_t unk2E8;
				uint64_t unk2F0;
				uint64_t unk2F8;
				uint64_t unk300;
				uint64_t unk308;
			};
		}
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x14214a7c0
	template <>
	void ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Render::HAL::RenderTargetEntry* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~RenderTargetEntry();
	}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_RenderTargetEntry

// @f4 0x14214b320  Scaleform/render/render_shaderhal.h:750
namespace ns_Scaleform_Render_ShaderHAL_DrawProcessedPrimitive {
// src: PC_PDB_2019 0x14214b320 (function name, parameter names, local name fillFlags)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructors stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assigned from a pointer it takes one, assigned from a reference it keeps that one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        Ptr& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template ListNode and class template List: the intrusive doubly linked list, the node pointers first; ListNode::RemoveNode, List::GetFirst, List::PushFront)
    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~(size_t)0);
            pNext = reinterpret_cast<T*>(~(size_t)0);
        }

        T* pPrev;
        T* pNext;
    };

    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        void PushFront(T* p)
        {
            p->pNext = Root.pNext;
            p->pPrev = (T*)&Root;
            Root.pNext->pPrev = p;
            Root.pNext = p;
        }

        ListNode<T> Root;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayDataBase, ArrayDefaultPolicy and class template ArrayBase: only the element access the meshes need)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DrawPrimitive = 9
        };

        // src: PDB 1.10.155 (class RenderEvent: Begin at slot 2, the event name travels as a String)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent: begins an event for the lifetime of the object, written after the Scaleform GFx 4.3 source)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent()
            {
                EventObj.End();
            }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class template Matrix2x4: only the type is named here)
        template <class T>
        class Matrix2x4;

        // src: PDB 1.10.155 (class Color: the raw value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        class Primitive;
        class PrimitiveBatch;
        class PrimitiveFill;
        class HAL;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (class Fence: the reference count is a 16-bit field; Release stays in the library)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            void* Data;
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (class RenderSync: InsertFence)
        class RenderSync
        {
        public:
            Fence* InsertFence();
        };

        // src: PDB 1.10.155 (class RenderQueueItem::Interface: the polymorphic interface a queued primitive offers; only its vptr matters here)
        class RenderQueueItem
        {
        public:
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        // src: PDB 1.10.155 (class MatrixState: only named)
        class MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            virtual void unknown008();
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl::DataHeader, EntryHandle and HMatrix: the format bits sit in the header's last byte)
        namespace MatrixPoolImpl
        {
            struct DataHeader
            {
                void* pHandle;
                unsigned long RefCount;
                short DataPageOffset;
                unsigned char UnitSize;
                unsigned char Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool Has3D() const { return (pHandle->pHeader->Format & 0x10) != 0; }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (enum MeshCacheListType)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        class MeshCacheItem;

        // src: PDB 1.10.155 (class MeshCacheListSet: the six cache lists with the byte size each holds)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            void PushFront(MeshCacheListType type, MeshCacheItem* p);
            void RemoveNode(MeshCacheItem* p);

            void* pCache;
            ListSlot Slots[6];
        };

        // src: PDB 1.10.155 (class MeshCacheItem: the base the D3D1x item derives from)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            void MoveToCacheListFront(MeshCacheListType list)
            {
                pCacheList->RemoveNode(this);
                pCacheList->PushFront(list, this);
            }

            MeshCacheListSet* pCacheList;               // +0x10
            MeshCacheListType ListType;                 // +0x18
            unsigned char unknown01c[0x18];
            unsigned MeshCount;                         // +0x34
            unsigned char unknown038[8];
            unsigned __int64 AllocSize;                 // +0x40
            unsigned VertexCount;                       // +0x48
            unsigned IndexCount;                        // +0x4c
            Ptr<Fence> GPUFence;                        // +0x50
        };

        inline void MeshCacheListSet::PushFront(MeshCacheListType type, MeshCacheItem* p)
        {
            p->ListType = type;
            Slots[type].PushFront(p);
            Slots[type].Size += p->AllocSize;
        }

        inline void MeshCacheListSet::RemoveNode(MeshCacheItem* p)
        {
            p->RemoveNode();
            Slots[p->ListType].Size -= p->AllocSize;
        }

        // src: PDB 1.10.155 (struct MeshCacheItemUseNode: the batch's link to its cache item)
        struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
        {
            MeshCacheItem* pMeshItem;
        };

        // src: PDB 1.10.155 (class PrimitiveBatch: a list node with the batch type, vertex format and the mesh range)
        class PrimitiveBatch : public ListNode<PrimitiveBatch>
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            unsigned GetMeshIndex() const { return MeshIndex; }
            unsigned GetMeshCount() const { return MeshCount; }
            MeshCacheItem* GetCacheItem() const { return MeshNode.pMeshItem; }
            PrimitiveBatch* GetNext() { return pNext; }

            MeshCacheItemUseNode MeshNode;              // +0x10
            BatchType Type;                             // +0x28
            const VertexFormat* pFormat;                // +0x30
            bool LargeMesh;
            Primitive* pPrimitive;                      // +0x40
            unsigned MeshCount;                         // +0x48
            unsigned MeshIndex;                         // +0x4c
        };

        // src: PDB 1.10.155 (class Primitive: the fill, the batch list and the mesh entries)
        class Primitive : public RefCountBase<Primitive, 67>, public RenderQueueItem::Interface
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;
                void* pMesh;
            };

            unsigned GetMeshCount() const { return (unsigned)Meshes.Data.Size; }

            HAL* pHAL;                                  // +0x18
            Ptr<PrimitiveFill> pFill;                   // +0x20
            List<PrimitiveBatch> Batches;               // +0x28
            const unsigned char MatricesPerMesh;        // +0x38
            ArrayBase<ArrayDataBase<MeshEntry, AllocatorLH<MeshEntry, 2>, ArrayDefaultPolicy> > Meshes;   // +0x40
            unsigned ModifyIndex;                       // +0x58
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; SetBatch is the slot at +0x78, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void SetBatch(HAL* phal, Primitive* pprimitive, unsigned batchIndex);

            unsigned char unknown008x[0x28];
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl element size table is not touched here)

        namespace D3D1x
        {
            class Texture;
            struct Uniform;
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct FragShaderDesc;

            // src: PDB 1.10.155 (struct VertexShader and FragShader: the description and the program)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;
                Ptr<ID3D11VertexShader> pProg;
            };

            struct FragShader
            {
                const FragShaderDesc* pDesc;
                Ptr<ID3D11PixelShader> pProg;
            };

            // src: PDB 1.10.155 (struct ShaderPair, written after the Scaleform GFx 4.3 source: the pair of current shaders, true when both programs and the vertex format are set)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;

                operator bool() const { return pVS && pFS && pVS->pProg && pFS->pProg && pVFormat; }
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void Finish(unsigned meshCount);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader tables and the fill setup)
        template <class ShaderDescT, class VShaderDescT, class UniformT, class SInterfaceT, class TextureT>
        class StaticShaderManager
        {
        public:
            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                const VertexFormat* pvf, unsigned batchMeshCount, const MatrixState* pmatrices,
                const Primitive::MeshEntry* pmeshes, SInterfaceT* psi);

            unsigned char unknown000[0x38];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static shader tables follow the base)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown038[0x37138];
            };
        }

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x00008,
                HS_ViewValid = 0x00020
            };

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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void applyBlendModeEnable(bool enable);
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual RenderSync* GetRenderSync();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();

            // src: PDB 1.10.155 (HAL::checkState_EmitWarnings; the shared map has no name at this address)
            void checkState_EmitWarnings(unsigned stateFlags, const char* funcName);

            bool checkState(unsigned stateFlags, const char* funcName)
            {
                if ((HALState & stateFlags) != stateFlags)
                {
                    checkState_EmitWarnings(stateFlags, funcName);
                    return false;
                }
                return true;
            }

            unsigned HALState;                          // +0x10
            unsigned char gap014[0x14];
            Ptr<MatrixState> Matrices;                  // +0x28
            ProfileViews Profiler;                      // +0x30
            unsigned char gap060[4];
            unsigned long FillFlags;                    // +0x64
            unsigned char gap068[0x2c8];
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state; the stream and draw entry points sit in the virtual table)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual unsigned __int64 setVertexArray(PrimitiveBatch* pbatch, MeshCacheItem* pmesh);
            virtual void setLinearStreamSource(PrimitiveBatch::BatchType type);
            virtual void setInstancedStreamSource(unsigned __int64 meshCount, unsigned __int64 indexCount);
            virtual void unknown2e8();
            virtual void drawIndexedPrimitive(unsigned indexCount, unsigned vertexCount, unsigned meshCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);
            virtual void drawIndexedInstanced(unsigned indexCount, unsigned vertexCount, unsigned instanceCount, unsigned __int64 indexOffset, unsigned __int64 baseVertex);

        public:
            virtual void DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend);

            unsigned char unknown330[0x28];
            SManagerT SManager;                         // +0x358
            SInterfaceT ShaderData;                     // +0x374c8
        };

        // src: PC_PDB_2019 0x14214b320 (function name, parameter names)
        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawProcessedPrimitive(Primitive* pprimitive, PrimitiveBatch* pstart, PrimitiveBatch* pend)
        {
            if (!checkState(HS_InDisplay, "HAL::DrawProcessedPrimitive") || !pprimitive->GetMeshCount())
                return;

            ScopedRenderEvent GPUEvent(GetEvent(Event_DrawPrimitive), "HAL::DrawProcessedPrimitive");

            PrimitiveBatch* pbatch = pstart ? pstart : pprimitive->Batches.GetFirst();

            unsigned bidx = 0;
            while (pbatch != pend)
            {
                MeshCacheItem* pmesh = pbatch->GetCacheItem();
                unsigned meshIndex = pbatch->GetMeshIndex();
                unsigned batchMeshCount = pbatch->GetMeshCount();

                if (pmesh)
                {
                    unsigned fillFlags = FillFlags;
                    if (batchMeshCount > 0)
                        fillFlags |= pprimitive->Meshes[0].M.Has3D() ? 0x10 : 0;   // the library's FF_3DProjection

                    ShaderData.BeginPrimitive();

                    Profiler.SetBatch(this, pprimitive, bidx);

                    const D3D1x::ShaderPair& pShader = SManager.SetPrimitiveFill(pprimitive->pFill, fillFlags, pbatch->Type,
                        pbatch->pFormat, batchMeshCount, Matrices, &pprimitive->Meshes[meshIndex], &ShaderData);

                    if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                        setLinearStreamSource(pbatch->Type);
                    else
                        setInstancedStreamSource(pbatch->GetMeshCount(), pmesh->IndexCount);

                    ShaderData.Finish(batchMeshCount);

                    if ((HALState & HS_ViewValid) && pShader)
                    {
                        bool blend = (fillFlags & 0x20) != 0;   // the library's FF_Blending
                        applyBlendModeEnable(blend);

                        unsigned __int64 indexOffset = setVertexArray(pbatch, pmesh);

                        if (pbatch->Type != PrimitiveBatch::DP_Instanced)
                            drawIndexedPrimitive(pmesh->IndexCount, pmesh->VertexCount, pmesh->MeshCount, indexOffset, 0);
                        else
                            drawIndexedInstanced(pmesh->IndexCount, pmesh->VertexCount, pbatch->GetMeshCount(), indexOffset, 0);
                    }

                    if (GetRenderSync())
                        pmesh->GPUFence = GetRenderSync()->InsertFence();
                    pmesh->MoveToCacheListFront(MCL_ThisFrame);
                }

                pbatch = pbatch->GetNext();
                bidx++;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawProcessedPrimitive

// @f4 0x14214b6f0  Scaleform/render/render_shaderhal.h:979
namespace ns_Scaleform_Render_ShaderHAL_DrawableCompare {
// ---------------------------------------------------------------------------
// Engine types this function touches (stand-ins for the Scaleform headers that
// are not part of the shared set).
// ---------------------------------------------------------------------------

namespace Scaleform
{

// The global heap pointer: pGlobalHeap->Free releases a string buffer.
class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* pValue);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" long _InterlockedDecrement(long volatile* pAddend);

// A reference-counted text string: the pointer carries two low flag bits and the
// buffer it leads to keeps its use count 8 bytes in.
class String
{
public:
    String(const char* pszText);
    String(const String& src);
    ~String();

private:
    struct Buffer
    {
        char pad00[8];
        long RefCount;                 // 08
    };

    const char* pData;                 // 00
};

inline String::~String()
{
    Buffer* pBuffer = (Buffer*)((uintptr_t)pData & ~(uintptr_t)3);
    if (_InterlockedDecrement(&pBuffer->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pBuffer);
}

} // namespace Scaleform


namespace Scaleform
{
namespace Render
{

// The rendering events the GPU capture tools bracket.
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};

class RenderEvent
{
public:
    virtual ~RenderEvent() { }
    virtual bool GetListenerStatus() const { return 0; }
    virtual void Begin(String eventName) { (void)eventName; }
    virtual void End() { }
};

// Helper class for scoped GPU events: brackets a range with Begin and End.
class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
    {
        if (trigger)
            EventObj.Begin(eventName);
    }
    ~ScopedRenderEvent()
    {
        EventObj.End();
    }

    ScopedRenderEvent& operator=(const ScopedRenderEvent&) { return *this; }

private:
    RenderEvent& EventObj;
};

class Texture;
struct VertexFormat;

template<class T>
class Matrix2x4
{
public:
    T m[8];
};

template<class T>
class Size
{
public:
    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& src) : Width(src.Width), Height(src.Height) {}

    T Width;
    T Height;
};

template<class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
};

typedef Size<int> ImageSize;

class RenderTarget
{
public:
    char pad00[0x30];
    Rect<int> ViewRect;                // 30

    ImageSize GetSize() const
    {
        ImageSize sz;
        sz.Width = ViewRect.Width();
        sz.Height = ViewRect.Height();
        return sz;
    }
};

// One entry of the render target stack, 0x310 bytes each.
class RenderTargetEntry
{
public:
    RenderTarget* pRenderTarget;       // 00
    char pad08[0x308];
};

// The stack itself: the storage and its element count.
template<class T>
class ArrayLH
{
public:
    T& Back() { return pData[Size - 1]; }

    T* pData;                          // 00
    uintptr_t Size;                    // 08
};

class PrimitiveBatch
{
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_DrawableCount = DP_Instanced + 1
    };
};

// HAL's virtual interface: this function reaches the render event lookup at
// 0x1e0 and the screen quad draw at 0x258.
class HAL
{
public:
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual RenderEvent& GetEvent(EventType eventType);          // 1e0
    virtual void vf061(); virtual void vf062(); virtual void vf063(); virtual void vf064();
    virtual void vf065(); virtual void vf066(); virtual void vf067(); virtual void vf068();
    virtual void vf069(); virtual void vf070(); virtual void vf071(); virtual void vf072();
    virtual void vf073(); virtual void vf074();
    virtual void drawScreenQuad();                              // 258
};

namespace D3D1x
{
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;
class ShaderInterface;
}

template<class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** ptex, const Matrix2x4<float>* texgen, Size<int> size,
                            const VertexFormat* pVertexFormat, D3D1x::ShaderInterface* pShaderInterface,
                            unsigned flags);
};

namespace D3D1x
{

class ShaderInterface
{
public:
    char unk000[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
    static unsigned GetDrawableImageFlags() { return 0; }

    char unk000[0x37170];
};

} // namespace D3D1x

template<class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
    char unk008[0x270];                                                    // 008
    ArrayLH<RenderTargetEntry> RenderTargetStack;                          // 278
    char unk288[0xD0];                                                     // 288
    ShaderManagerType SManager;                                            // 358
    ShaderInterfaceType ShaderData;                                        // 374C8
    VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];  // 38658
    VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];    // 38670

    virtual void DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen);
};

// src: PC_PDB_2019 0x14214b6f0
// Performs a DrawableImage compare on the GPU: brackets it as a render event,
// hands the textures, their generation matrices and the render target extent to
// the shader manager, and draws the screen quad.
template<class ShaderManagerType, class ShaderInterfaceType>
void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICompare), "HAL::DrawableCompare");
    SManager.SetDrawableCompare(tex, texgen, RenderTargetStack.Back().pRenderTarget->GetSize(),
        MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData, ShaderManagerType::GetDrawableImageFlags());
    drawScreenQuad();
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCompare

// @f4 0x14214b820  Scaleform/render/render_shaderhal.h:998
namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyPixels {
namespace Scaleform {
class MemoryHeap;
struct HeapVTable { void* reserved[12]; void (*Free)(MemoryHeap*,void*); };
class MemoryHeap { public: HeapVTable* vtable; };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
class String {
public:
 uintptr_t data;
 String(const char*);
 String(const String&);
 inline ~String() {
  unsigned char* buffer=reinterpret_cast<unsigned char*>(data&~uintptr_t(3));
  if(_InterlockedDecrement(reinterpret_cast<long*>(buffer+8))==0)
   Scaleform_Memory_pGlobalHeap->vtable->Free(Scaleform_Memory_pGlobalHeap,buffer);
 }
};
namespace Render {
class Texture;
struct VertexFormat;
template<class T> class Matrix2x4 { public: T M[2][4]; };
template<class T> class Size {
public: T Width,Height;
 inline Size() {}
 inline Size(T width,T height):Width(width),Height(height){}
 inline Size(const Size& other):Width(other.Width),Height(other.Height){}
};
class ProfileEvent;
struct ProfileEventVTable {
 void* reserved[2];
 void (*Begin)(ProfileEvent*,String);
 void (*End)(ProfileEvent*);
};
class ProfileEvent { public: ProfileEventVTable* vtable; };
class ProfileEventScope {
 ProfileEvent* event;
public:
 inline ProfileEventScope(void* hal,unsigned int type,String name);
 inline ~ProfileEventScope() { event->vtable->End(event); }
};
struct HALVTable {
 void* reserved0[60];
 ProfileEvent* (*GetEvent)(void*,unsigned int);
 void* reserved1[14];
 void (*DrawScreenQuad)(void*);
};
inline ProfileEventScope::ProfileEventScope(void* hal,unsigned int type,String name) {
 event=(*static_cast<HALVTable**>(hal))->GetEvent(hal,type);
 event->vtable->Begin(event,name);
}
namespace D3D1x {
 struct ShaderDesc;
 struct VertexShaderDesc;
 struct Uniform;
 class ShaderInterface;
 class Texture;
}
template<class S,class V,class U,class I,class T> class StaticShaderManager {
public:
 bool SetDrawableCopyPixelsFill(Texture**,const Matrix2x4<float>*,Size<int>,const Matrix2x4<float>&,bool,bool,const VertexFormat*,I*,unsigned int);
};
namespace D3D1x {
 class ShaderManager:public StaticShaderManager<ShaderDesc,VertexShaderDesc,Uniform,ShaderInterface,Texture> {};
 class ShaderInterface {};
}
class RenderTarget {
public: unsigned char inherited[0x30];
 int x1,y1,x2,y2;
 inline Size<int> GetSize() const { Size<int> size; size.Width=x2-x1; size.Height=y2-y1; return size; }
};
struct RenderTargetEntry {
 RenderTarget* target;
 unsigned char state[0x310-sizeof(RenderTarget*)];
};
template<class M,class I> class ShaderHAL {
public:
 virtual void DrawableCopyPixels(Texture**,const Matrix2x4<float>*,const Matrix2x4<float>&,bool,bool);
};
// src: PC_PDB_2019 0x14214b820
template<> void ShaderHAL<D3D1x::ShaderManager,D3D1x::ShaderInterface>::DrawableCopyPixels(Texture** tex,const Matrix2x4<float>* texgen,const Matrix2x4<float>& mvp,bool mergeAlpha,bool destAlpha)
{
 ProfileEventScope event(this,18,String("HAL::DrawableCopyPixels"));
 unsigned char* bytes=reinterpret_cast<unsigned char*>(this);
 RenderTargetEntry* stack=*reinterpret_cast<RenderTargetEntry**>(bytes+0x278);
 size_t count=*reinterpret_cast<size_t*>(bytes+0x280);
 RenderTarget* target=stack[count-1].target;

 D3D1x::ShaderManager* manager=reinterpret_cast<D3D1x::ShaderManager*>(bytes+0x358);
 D3D1x::ShaderInterface* shader=reinterpret_cast<D3D1x::ShaderInterface*>(bytes+0x374c8);
 const VertexFormat* format=*reinterpret_cast<VertexFormat**>(bytes+0x38660);
 manager->SetDrawableCopyPixelsFill(tex,texgen,target->GetSize(),mvp,mergeAlpha,destAlpha,format,shader,0);
 (*reinterpret_cast<HALVTable**>(this))->DrawScreenQuad(this);
}
}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyPixels

// @f4 0x14214bbb0  Scaleform/render/render_shaderhal.h:970
namespace ns_Scaleform_Render_ShaderHAL_DrawableCxform {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bbb0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCxform(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Cxform* cx)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCxform), "HAL::DrawableCxform");
    SManager.SetDrawableCxform(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), cx,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCxform

// @f4 0x14214bfc0  Scaleform/render/render_shaderhal.h:988
namespace ns_Scaleform_Render_ShaderHAL_DrawableMerge {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bfc0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableMerge(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Matrix4x4<float>* cxmul)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableMerge), "HAL::DrawableMerge");
    SManager.SetDrawableMergeFill(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), cxmul,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableMerge

// @f4 0x14214c0f0  Scaleform/render/render_shaderhal.h:1009
namespace ns_Scaleform_Render_ShaderHAL_DrawablePaletteMap {
// src: PC_PDB_2019 0x14214c0f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations; the pointer parameters are volatile where the PDB prototypes declare them, the members they take are volatile too).
    // Written after the Scaleform GFx 4.3 source, in our own words.
    typedef volatile long* InterlockTPtr;

    struct AtomicOpsRaw_4ByteImpl
    {
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };
    template<class Impl> struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template<int Bytes> struct AtomicOpsRaw;
    template<> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Ops;
        union C2T_union
        {
            T c;
            long t;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            C2T_union u;
            u.c = delta;
            u.t = Ops::ExchangeAdd_NoSync(reinterpret_cast<InterlockTPtr>(dest), u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class template AtomicValueBase: the volatile value; AtomicInt adds ExchangeAdd_NoSync)
    template<class T> class AtomicValueBase
    {
    public:
        volatile T Value;
    };
    template<class T> class AtomicInt : public AtomicValueBase<T>
    {
    public:
        T ExchangeAdd_NoSync(T val) { return AtomicOps<T>::ExchangeAdd_NoSync(&this->Value, val); }
    };

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountVImpl: vptr and RefCount; AddRef and Release stay in the library)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int RefCount;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a reference it takes the reference as it is)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DIPaletteMap = 0x14
        };

        // src: PDB 1.10.155 (enum BlendMode, the one mode used here)
        enum BlendMode
        {
            Blend_OverwriteAll = 0x10
        };

        // src: PDB 1.10.155 (enum ImageUse, the one value used here)
        enum ImageUse
        {
            ImageUse_Map_Mask = 0xc0
        };

        // src: PDB 1.10.155 (enum ImageFormat: only the first value and the type are used)
        enum ImageFormat
        {
            Image_None = 0
        };

        // src: PDB 1.10.155 (class template Size: the converting constructor builds the integer form from the unsigned one)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}
            template <class Other>
            Size(const Size<Other>& sz) : Width((T)sz.Width), Height((T)sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, class template Rect and the stand-in class and struct: only named, they are passed by reference or pointer)
        template <class T>
        class Matrix2x4;
        struct VertexFormat;
        class ImageBase;
        class MemoryManager;

        // src: PDB 1.10.155 (class template Rect: the corners; Left, Top, Right, Bottom in the library)
        template <class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class Palette: reference count, color count; the release frees through the heap)
        class Palette
        {
        public:
            void Release()
            {
                if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }

            AtomicInt<int> RefCount;
            unsigned short ColorCount;
            bool HasAlphaFlag;
        };

        // src: PDB 1.10.155 (struct ImagePlane)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned char* GetScanline(unsigned y) { return pData + Pitch * y; }

            unsigned long Width;
            unsigned long Height;
            unsigned long long Pitch;
            unsigned long long DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (class ImageData: freePlanes stays in the library; the pixel store is the 32-bit form)
        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0), pPalette() {}
            ~ImageData() { freePlanes(); }

            unsigned char* GetScanline(unsigned y) { return pPlanes[0].GetScanline(y); }
            void SetPixelInScanline(unsigned char* scanline, unsigned x, unsigned long c) { ((unsigned long*)scanline)[x] = c; }

            ImageFormat Format;
            unsigned Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;

        private:
            void freePlanes();
        };

        // src: PDB 1.10.155 (class Texture: Map and Unmap, the other slots are named by their offset)
        class Texture : public RefCountVImpl
        {
        public:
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
            virtual void unknown060();
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
        };

        // src: PDB 1.10.155 (class TextureManager: CreateTexture at slot 1, GetDrawableImageFormat at slot 13)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size, unsigned use,
                                           ImageBase* pimage, MemoryManager* pmanager) = 0;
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
            virtual void unknown060();
            virtual ImageFormat GetDrawableImageFormat() const;
        };

        // src: PDB 1.10.155 (class RenderTarget: the view rectangle sits at +0x30)
        class RenderTarget
        {
        public:
            unsigned char unknown000[0x30];
            Rect<int> ViewRect;

            const Size<int> GetSize() const { Size<int> r; r.Width = ViewRect.x2 - ViewRect.x1; r.Height = ViewRect.y2 - ViewRect.y1; return r; }
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (struct HAL::RenderTargetEntry: the target pointer is the first member)
        struct RenderTargetEntry
        {
            Ptr<RenderTarget> pRenderTarget;
            unsigned char unknown008[0x308];
        };

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset; RenderTargetStack at +0x278)
        class HAL : public RefCountImplCore
        {
        public:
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual TextureManager* GetTextureManager() const = 0;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void drawScreenQuad() = 0;

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);

            unsigned char gap010[0x268];
            RenderTargetEntry* RenderTargetStackData;       // +0x278
            unsigned long long RenderTargetStackSize;       // +0x280
            unsigned char gap288[0xa8];

            RenderTargetEntry& RenderTargetStackBack() { return RenderTargetStackData[RenderTargetStackSize - 1]; }
        };
    }

    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, class and class stand-ins that name the shader manager's template arguments)
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class Texture;

            // src: PDB 1.10.155 (class ShaderInterface: the shader data block, 0x1190 bytes)
            class ShaderInterface
            {
            public:
                unsigned char unknown000[0x1190];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: only SetDrawablePaletteMap is used here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            bool SetDrawablePaletteMap(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int> texsize,
                                       const Matrix2x4<float>& mvp, Render::Texture* paletteMap, const VertexFormat* pvf,
                                       SI* psi, unsigned flags = 0);
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static manager plus its tables, 0x37170 bytes in all)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown000[0x37170];
            };

            // src: PDB 1.10.155 (struct ShaderPair: the current shader set, five pointers)
            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (class template ShaderHAL: DrawablePaletteMap, the shader manager and shader data members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen, const Matrix2x4<float>& mvp,
                                            unsigned channelMask, const unsigned long* values);

            const D3D1x::ShaderPair Shader;                     // +0x330
            SManagerT SManager;                                 // +0x358
            SInterfaceT ShaderData;                             // +0x374c8
            const VertexFormat* MappedXY16iAlphaTexture[3];    // +0x38658
        };

        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen,
            const Matrix2x4<float>& mvp, unsigned channelMask, const unsigned long* values)
        {
            ScopedRenderEvent GPUEvent(GetEvent(Event_DIPaletteMap), "HAL::DrawablePaletteMap");

            ImageData data;
            TextureManager* mgr = GetTextureManager();
            Ptr<Texture> ptex = *mgr->CreateTexture(mgr->GetDrawableImageFormat(), 1, ImageSize(256, 4), ImageUse_Map_Mask, 0, 0);
            if (!ptex || !ptex->Map(&data, 0, 1))
                return;
            for (int channel = 0; channel < 4; ++channel)
            {
                unsigned long* dst = (unsigned long*)data.GetScanline(channel);
                if (channelMask & (1 << channel))
                {
                    memcpy(dst, values + channel * 256, 256 * sizeof(unsigned long));
                }
                else
                {
                    for (unsigned n = 0; n < 256; ++n)
                        *dst++ = (n << (channel * 8));
                }
            }
            if (!ptex->Unmap())
                return;

            applyBlendMode(Blend_OverwriteAll, true, true);
            SManager.SetDrawablePaletteMap(tex, texgen, RenderTargetStackBack().pRenderTarget->GetSize(), mvp, ptex,
                                           MappedXY16iAlphaTexture[1], &ShaderData, 0);
            drawScreenQuad();
        }
    }
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawablePaletteMap

// @f4 0x14214e410  Scaleform/render/d3d1x/D3D1x_HAL.cpp:878
namespace ns_Scaleform_Render_D3D1x_HAL_PopRenderTarget {
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

struct ID3D11DepthStencilView
{
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11DeviceContext
{
    virtual void pad00() = 0;
    virtual void pad01() = 0;
    virtual void pad02() = 0;
    virtual void pad03() = 0;
    virtual void pad04() = 0;
    virtual void pad05() = 0;
    virtual void pad06() = 0;
    virtual void pad07() = 0;
    virtual void pad08() = 0;
    virtual void pad09() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual void pad12() = 0;
    virtual void pad13() = 0;
    virtual void pad14() = 0;
    virtual void pad15() = 0;
    virtual void pad16() = 0;
    virtual void pad17() = 0;
    virtual void pad18() = 0;
    virtual void pad19() = 0;
    virtual void pad20() = 0;
    virtual void pad21() = 0;
    virtual void pad22() = 0;
    virtual void pad23() = 0;
    virtual void pad24() = 0;
    virtual void pad25() = 0;
    virtual void pad26() = 0;
    virtual void pad27() = 0;
    virtual void pad28() = 0;
    virtual void pad29() = 0;
    virtual void pad30() = 0;
    virtual void pad31() = 0;
    virtual void pad32() = 0;
    virtual void OMSetRenderTargets(unsigned int NumViews, ID3D11RenderTargetView* const* ppRenderTargetViews, ID3D11DepthStencilView* pDepthStencilView) = 0;
};

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void pad00() = 0;
        virtual void pad01() = 0;
        virtual void pad02() = 0;
        virtual void pad03() = 0;
        virtual void pad04() = 0;
        virtual void pad05() = 0;
        virtual void pad06() = 0;
        virtual void pad07() = 0;
        virtual void pad08() = 0;
        virtual void pad09() = 0;
        virtual void pad10() = 0;
        virtual void pad11() = 0;
        virtual void Free(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            DataDesc* pdesc = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
            if (_InterlockedDecrement(&pdesc->RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(pdesc);
            }
        }
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        const Ptr<C>& operator=(C* psrc)
        {
            if (psrc) psrc->AddRef();
            if (pObject) pObject->Release();
            pObject = psrc;
            return *this;
        }
    };

    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    template <int MinCapacity = 0, int Granularity = 8, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T>
    struct ConstructorMov
    {
        static void ConstructArray(void* p, size_t count);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
            {
                ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
            }
        }
    };

    namespace Render
    {
        template <class T>
        struct Rect
        {
            T x1;
            T y1;
            T x2;
            T y2;

            void SetRect(T _x1, T _y1, T _x2, T _y2)
            {
                x1 = _x1;
                y1 = _y1;
                x2 = _x2;
                y2 = _y2;
            }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        struct Viewport
        {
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
            int Flags;
        };

        enum EventType
        {
            Event_RenderTarget = 11
        };

        class RenderEvent
        {
        public:
            virtual void pad0() = 0;
            virtual void pad1() = 0;
            virtual void Begin(String eventName) = 0;
            virtual void End() = 0;
        };

        class ScopedRenderEvent
        {
        public:
            RenderEvent& Event;

            ScopedRenderEvent(RenderEvent& event, String eventName = 0, bool begin = true)
                : Event(event)
            {
                if (begin)
                {
                    Event.Begin(eventName);
                }
            }

            ~ScopedRenderEvent()
            {
                Event.End();
            }
        };

        class DepthStencilBuffer
        {
        public:
            virtual void pad0() = 0;
            virtual void AddRef() = 0;
            virtual void Release() = 0;
        };

        struct RenderTargetData
        {
            uint8_t pad00[0x10];
            Ptr<DepthStencilBuffer> pDepthStencilBuffer;
            uint8_t pad18[0x08];
            ID3D11RenderTargetView* pRenderSurface;
            ID3D11DepthStencilView* pDSSurface;
        };

        enum RenderBufferType
        {
            RBuffer_Temporary = 3
        };

        class RenderTarget
        {
        public:
            uint8_t pad00[0x10];
            RenderBufferType Type;
            uint8_t pad14[0x0c];
            RenderTargetData* pRenderTargetData;

            RenderBufferType GetType() const { return Type; }
            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
        };

        class MatrixState
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4();
            virtual void v5();
            virtual void CopyFrom(MatrixState* state);
            uint8_t data[0x2b8];
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InRenderTarget = 0x10,
                HS_ViewValid = 0x20
            };

            enum PopRenderTargetFlags
            {
                PRT_NoSet = 0x04
            };

            struct RenderTargetEntry
            {
                Ptr<RenderTarget> pRenderTarget;
                uint8_t pad08[0x08];
                MatrixState OldMatrixState;
                Rect<int> OldViewRect;
                Viewport OldViewport;
                uint32_t pad30c;
            };

            struct Stats
            {
                uint32_t RTChanges;
            };

            typedef ArrayData<RenderTargetEntry, AllocatorLH<RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> > RenderTargetStackData;

            struct RenderTargetStackType
            {
                RenderTargetStackData Data;

                size_t GetSize() const { return Data.Size; }
                RenderTargetEntry& Back() { return Data.Data[Data.Size - 1]; }
                void PopBack() { Data.Resize(Data.Size - 1); }
            };

            virtual void pad00() = 0;
            virtual void pad01() = 0;
            virtual void pad02() = 0;
            virtual void pad03() = 0;
            virtual void pad04() = 0;
            virtual void pad05() = 0;
            virtual void pad06() = 0;
            virtual void pad07() = 0;
            virtual void pad08() = 0;
            virtual void pad09() = 0;
            virtual void pad10() = 0;
            virtual void pad11() = 0;
            virtual void pad12() = 0;
            virtual void pad13() = 0;
            virtual void pad14() = 0;
            virtual void pad15() = 0;
            virtual void pad16() = 0;
            virtual void updateViewport() = 0;
            virtual void pad18() = 0;
            virtual void pad19() = 0;
            virtual void pad20() = 0;
            virtual void pad21() = 0;
            virtual void pad22() = 0;
            virtual void pad23() = 0;
            virtual void pad24() = 0;
            virtual void pad25() = 0;
            virtual void pad26() = 0;
            virtual void pad27() = 0;
            virtual void pad28() = 0;
            virtual void pad29() = 0;
            virtual void pad30() = 0;
            virtual void pad31() = 0;
            virtual void pad32() = 0;
            virtual void pad33() = 0;
            virtual void pad34() = 0;
            virtual void pad35() = 0;
            virtual void pad36() = 0;
            virtual void pad37() = 0;
            virtual void pad38() = 0;
            virtual void pad39() = 0;
            virtual void pad40() = 0;
            virtual void pad41() = 0;
            virtual void pad42() = 0;
            virtual void pad43() = 0;
            virtual void pad44() = 0;
            virtual void pad45() = 0;
            virtual void pad46() = 0;
            virtual void pad47() = 0;
            virtual void pad48() = 0;
            virtual void pad49() = 0;
            virtual void pad50() = 0;
            virtual void pad51() = 0;
            virtual void pad52() = 0;
            virtual void pad53() = 0;
            virtual void pad54() = 0;
            virtual void pad55() = 0;
            virtual void pad56() = 0;
            virtual void pad57() = 0;
            virtual void pad58() = 0;
            virtual void pad59() = 0;
            virtual RenderEvent& GetEvent(EventType eventType) = 0;
            virtual void PopRenderTarget(unsigned int flags) = 0;

            uint8_t _pad08[0x08];
            unsigned int HALState;
            uint8_t _pad14[0x14];
            Ptr<MatrixState> Matrices;
            uint8_t _pad30[0x28];
            Stats AccumulatedStats;
            uint8_t _pad5c[0x21c];
            RenderTargetStackType RenderTargetStack;
            uint8_t _pad290[0x60];
            Viewport VP;
            Rect<int> ViewRect;
        };

        namespace D3D1x
        {
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned int stage, unsigned int viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);
            };

            class HAL : public Render::HAL
            {
            public:
                uint8_t pad330[0x38360];
                ID3D11DeviceContext* pDeviceContext;
                uint8_t pad38698[0x320];
                Ptr<TextureManager> pTextureManager;

                virtual void PopRenderTarget(unsigned int flags);
            };
        }
    }
}

// src: PC_PDB_2019 0x14214e410
void Scaleform::Render::D3D1x::HAL::PopRenderTarget(unsigned int flags)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_RenderTarget), 0, false);

    RenderTargetEntry& entry = RenderTargetStack.Back();
    if (entry.pRenderTarget->GetType() == RBuffer_Temporary)
    {
        RenderTargetData* prtd = entry.pRenderTarget->GetRenderTargetData();
        if (prtd->pDSSurface)
        {
            prtd->pDSSurface->Release();
            prtd->pDSSurface = 0;
        }
        prtd->pDepthStencilBuffer = 0;
    }

    Matrices->CopyFrom(&entry.OldMatrixState);
    ViewRect = entry.OldViewRect;
    VP = entry.OldViewport;

    RenderTargetStack.PopBack();

    ID3D11DepthStencilView* pds = 0;
    RenderTargetData* prtd = 0;
    if (RenderTargetStack.GetSize() > 0)
    {
        RenderTargetEntry& back = RenderTargetStack.Back();
        prtd = back.pRenderTarget->GetRenderTargetData();
        pds = prtd->pDSSurface;
    }

    if (RenderTargetStack.GetSize() == 1)
    {
        HALState &= ~HS_InRenderTarget;
    }

    ID3D11ShaderResourceView* clearViews[2];
    memset(clearViews, 0, sizeof(clearViews));
    pTextureManager->SetSamplerState(0, 2, clearViews, 0);

    if ((flags & PRT_NoSet) == 0)
    {
        pDeviceContext->OMSetRenderTargets(1, &prtd->pRenderSurface, pds);
        ++AccumulatedStats.RTChanges;
        HALState |= HS_ViewValid;
        updateViewport();
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_PopRenderTarget

// @f4 0x14214f600  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};


class RefCountVImpl
{
public:
    void Release() const;
};

extern "C" void Scaleform_RefCountImpl_Release(const RefCountVImpl* p);

class IFace
{
public:
    virtual void Method00() = 0;
    virtual void Method08() = 0;
    virtual void Method10() = 0;
};

class IFacePtr
{
public:
    ~IFacePtr()
    {
        if (m_ptr)
            m_ptr->Method10();
    }

private:
    IFace* m_ptr;
};

class RefCountPtr
{
public:
    ~RefCountPtr()
    {
        if (m_ptr)
            Scaleform_RefCountImpl_Release(m_ptr);
    }

private:
    RefCountVImpl* m_ptr;
};

namespace Render
{
namespace HAL
{
struct BlendStackEntry
{
    RefCountPtr m_field0;
    IFacePtr m_field8;
    IFacePtr m_field10;
    unsigned char m_pad[8];
};
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

template <int Min, int Grow, int Step>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x14214f600
template <>
void ArrayDataBase<Render::HAL::BlendStackEntry, AllocatorLH<Render::HAL::BlendStackEntry, 2>,
                   ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::HAL::BlendStackEntry, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry

// @f4 0x142152900  Scaleform/render/d3d1x/D3D1x_HAL.cpp:380
namespace ns_Scaleform_Render_D3D1x_HAL_applyDepthStencilMode {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* allocatorMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* methods;

public:
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t size;
        volatile long refCount;
    };
    uintptr_t heapTypeBits;

public:
    String(const char* text);
    String(const String& other);
    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(heapTypeBits & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

namespace Render {
enum BlendMode { Blend_None = 0 };
enum EventType { Event_DepthStencil = 14 };

class RenderEvent {
public:
    virtual ~RenderEvent();
    virtual bool IsEnabled() const;
    virtual void Begin(String name);
    virtual void End();
};

enum ColorWriteMode { ColorWrite_Disabled = 0 };
struct DepthStencilModeDesc {
    unsigned depthStencilModes[3];
    ColorWriteMode colorWrite;
    unsigned stencilOperations[5];
};
extern "C" const DepthStencilModeDesc Scaleform_Render_HAL_DepthStencilModeTable[];

class HAL {
public:
    virtual ~HAL();
    enum DepthStencilMode { DepthStencil_Disabled = 0 };

protected:
    unsigned char halState[0x218];
    BlendMode blendMode;
    bool sourceAlpha;
    bool forceAlpha;
    DepthStencilMode depthStencilMode;
    unsigned stencilRef;
};

namespace D3D1x {
class HAL : public Render::HAL {
    struct VTable {
        void* methodsBeforeBlend[42];
        void (*applyBlendModeImpl)(HAL*, BlendMode, bool, bool);
        void* methodsBeforeEvents[17];
        RenderEvent& (*GetEvent)(HAL*, EventType);
    };

    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char driverState[0x38460];
    ID3D11DeviceContext* deviceContext;
    unsigned char pipelineStates[0x478];
    ID3D11DepthStencilState* depthStencilStates[8];

public:
    virtual void applyDepthStencilMode(DepthStencilMode mode, unsigned stencilReference);

    RenderEvent& GetEvent(EventType event) { return Methods().GetEvent(this, event); }
    void applyBlendModeImpl(BlendMode mode, bool source, bool force) { Methods().applyBlendModeImpl(this, mode, source, force); }
};

class ScopedRenderEvent {
    RenderEvent& event;

public:
    ScopedRenderEvent(HAL& hal, EventType type, String name) : event(hal.GetEvent(type)) { event.Begin(name); }
    ~ScopedRenderEvent() { event.End(); }
};

// src: PC_PDB_2019 0x142152900
void HAL::applyDepthStencilMode(DepthStencilMode mode, unsigned stencilReference)
{
    ScopedRenderEvent event(*this, Event_DepthStencil, "Scaleform::Render::D3D1x::HAL::applyDepthStencilMode");
    if (mode != depthStencilMode || stencilRef != stencilReference) {
        deviceContext->OMSetDepthStencilState(depthStencilStates[mode], stencilReference);
        stencilRef = stencilReference;
        if (Scaleform_Render_HAL_DepthStencilModeTable[mode].colorWrite != Scaleform_Render_HAL_DepthStencilModeTable[depthStencilMode].colorWrite) {
            depthStencilMode = mode;
            applyBlendModeImpl(blendMode, sourceAlpha, forceAlpha);
        }
        depthStencilMode = mode;
    }
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_applyDepthStencilMode

// @f4 0x142152a40  Scaleform/render/d3d1x/D3D1x_HAL.cpp:399
namespace ns_Scaleform_Render_D3D1x_HAL_checkDepthStencilBufferCaps {
extern bool warned_D3D1x_HAL;

namespace Scaleform {
namespace Render {
namespace D3D1x {
template <class T>
class ContextResource {
public:
    ContextResource() : Pointer(0) {}
    ~ContextResource()
    {
        if (Pointer)
            Pointer->Release();
    }
    T* Pointer;
};

class HAL {
public:
    virtual bool checkDepthStencilBufferCaps();

private:
    unsigned char BaseState[0x228];
    bool DepthStencilCapsChecked;
    bool HasStencil;
    bool CanUseStencil;
    bool HasDepth;
    unsigned char RenderState[0x38690 - 0x234];
    ID3D11DeviceContext* DeviceContext;
};

// src: PC_PDB_2019 0x142152a40
bool HAL::checkDepthStencilBufferCaps()
{
    if (!DepthStencilCapsChecked) {
        HasStencil = false;
        HasDepth = false;
        ContextResource<ID3D11DepthStencilView> depthStencilTarget;
        ContextResource<ID3D11RenderTargetView> renderTarget;
        DeviceContext->OMGetRenderTargets(1, &renderTarget.Pointer, &depthStencilTarget.Pointer);
        if (depthStencilTarget.Pointer) {
            D3D11_DEPTH_STENCIL_VIEW_DESC desc;
            depthStencilTarget.Pointer->GetDesc(&desc);
            switch (desc.Format) {
            case DXGI_FORMAT_D32_FLOAT:
            case DXGI_FORMAT_D16_UNORM:
                HasDepth = true;
                break;
            case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
            case DXGI_FORMAT_D24_UNORM_S8_UINT:
                HasStencil = true;
                CanUseStencil = true;
                HasDepth = true;
                break;
            default:
                break;
            }
        }
        DepthStencilCapsChecked = true;
    }
    if (HasStencil || HasDepth)
        return true;
    if (!warned_D3D1x_HAL)
        warned_D3D1x_HAL = true;
    return false;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_checkDepthStencilBufferCaps

// @f4 0x1421544c0  Scaleform/render/render_shaderhal.h:1112
namespace ns_Scaleform_Render_ShaderHAL_drawMaskClearRectangles {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h, ShaderHAL::drawMaskClearRectangles (D3D1x instantiation)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h (ShaderInterfaceBase::BeginPrimitive/SetUniform/SetUniform0), Render_Color.h (GetRGBAFloat)
// src: PC_PDB_2019 0x1421544c0


namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap_heap;

struct StringData { UPInt Size; long RefCount; };

class String {
public:
    UPInt HData;
    String(const char* s);
    String(const String& s);
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap_heap->Free(d);
    }
};

namespace Render {

typedef unsigned char UByte;
typedef unsigned int UInt32;

struct Color {
    UByte Blue, Green, Red, Alpha;
    Color(UInt32 c) { *(UInt32*)this = c; }
    Color(const Color& c) { *this = *(const UInt32*)&c; }
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
    void GetRGBFloat(float* pr, float* pg, float* pb) const
    {
        *pr = GetRed()   == 0 ? 0 : GetRed()   / float(255);
        *pg = GetGreen() == 0 ? 0 : GetGreen() / float(255);
        *pb = GetBlue()  == 0 ? 0 : GetBlue()  / float(255);
    }
    void GetAlphaFloat(float* pa) const { *pa = GetAlpha() == 0 ? 0 : GetAlpha() / float(255); }
    void GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
    {
        GetRGBFloat(pr, pg, pb);
        GetAlphaFloat(pa);
    }
    void GetRGBAFloat(float* prgba) const { GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]); }
};

struct Matrix2F { float M[2][4]; };

class RenderEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual void Begin(String eventName);
    virtual void End();
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName) : EventObj(evt) { EventObj.Begin(eventName); }
    ~ScopedRenderEvent() { EventObj.End(); }
private:
    RenderEvent& EventObj;
};

class ProfileModifier {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual Color GetClearColor(Color c) const;
    unsigned FillFlags;
};

namespace D3D1x {

struct UniformVar {
    short         Location;
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

struct BatchVar {
    signed char   Array;
    signed char   Offset;
    unsigned char Size;
};

struct VertexShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct FragShaderDesc {
    int Type;
    int Version;
    unsigned Flags;
    const UByte* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar*   BatchUniforms;
};

struct VertexFormat;

struct ShaderPair {
    const void*             pVS;
    const VertexShaderDesc* pVDesc;
    const void*             pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const { return this; }
};

enum { SU_cxmul = 5, SU_mvp = 12, SU_Count = 25, SU_TotalSize = 1088 };

class ShaderInterface {
public:
    float      UniformData[SU_TotalSize];
    bool       UniformSet[SU_Count];
    void*      Textures[4];
    bool       PrimitiveOpen;
    void*      pHal;
    ShaderPair CurShaders;
    void*      pLastVS;
    void*      pLastFS;
    void*      pLastDecl;

    bool SetStaticShader(unsigned shader, const VertexFormat* pvf);
    void Finish(unsigned meshCount);
    void Scaleform_Render_ShaderInterfaceBase_SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }

    void SetUniform0(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        UniformSet[var] = 1;
    }

    void SetUniformInline(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
        }
        else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
        {
            unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
            SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
                        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
        }
        else
            SetUniform0(sd, var, v, n, index, batch);
    }
};

class ShaderHAL {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual RenderEvent& GetEvent(unsigned e);
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void setBatchUnitSquareVertexStream();
    virtual void setBatchUnitSquareVertexStreamPerDraw();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void drawPrimitive(unsigned indexCount, unsigned meshCount);
    char pad0[0x30 - 8];
    ProfileModifier Profiler;
    char pad1[0x374c8 - 0x30 - sizeof(ProfileModifier)];
    ShaderInterface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];

    void drawMaskClearRectangles(const Matrix2F* matrices, UPInt count);
};

void ShaderHAL::drawMaskClearRectangles(const Matrix2F* matrices, UPInt count)
{
    ScopedRenderEvent GPUEvent(GetEvent(8), "HAL::drawMaskClearRectangles");

    ShaderInterface* psi = &ShaderData;
    psi->SetStaticShader(::Scaleform::Render::D3D1x::ShaderDesc::ST_BatchSolid, MappedXY16iAlphaSolid[1]);
    psi->BeginPrimitive();
    const ShaderPair& pso = psi->CurShaders;
    unsigned drawRangeCount = 0;

    setBatchUnitSquareVertexStream();

    for (UPInt i = 0; i < count; i += (UPInt)drawRangeCount)
    {
        drawRangeCount = ((unsigned)count < 24u) ? (unsigned)count : 24u;

        if (i != 0)
            ShaderData.BeginPrimitive();

        for (unsigned j = 0; j < drawRangeCount; j++)
        {
            ShaderData.Scaleform_Render_ShaderInterfaceBase_SetUniform(pso, SU_mvp, &matrices[i + j].M[0][0], 8, 0, j);

            float colorf[4];
            Color c = Profiler.GetClearColor(0xFF00007F);
            c.GetRGBAFloat(colorf);
            ShaderData.SetUniformInline(pso, SU_cxmul, colorf, 4);
        }
        ShaderData.Finish(drawRangeCount);
        setBatchUnitSquareVertexStreamPerDraw();
        drawPrimitive(drawRangeCount * 6, drawRangeCount);
    }
}

}}}
}   // namespace ns_Scaleform_Render_ShaderHAL_drawMaskClearRectangles
