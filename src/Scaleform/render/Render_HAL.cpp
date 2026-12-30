// Functions of Scaleform/render/Render_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <windows.h>
#include <math.h>
#include "shared/Matrix.h"
#include "shared/ObjectSlot.h"
#include "shared/PointerPair.h"
#include "enums/Scaleform_Render.h"

// @f4 0x14232fd40  Scaleform/render/Render_Matrix4x4.h:655
namespace ns_Scaleform_Render_operator_mul_Matrix4x4 {
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix(void* apThis);

void* Scaleform_Render_operator_mul_Matrix4x4(void* apThis)
{
	Scaleform_Render_Matrix4x4_float_MultiplyMatrix(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_operator_mul_Matrix4x4

// @f4 0x142330160  Scaleform/render/Render_Matrix4x4.h:132
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix(void* apThis);

void* Scaleform_Render_Matrix4x4_float_ctor_Render_HAL(void* apThis)
{
	Scaleform_Render_Matrix4x4_float_MultiplyMatrix(apThis);
	return apThis;
}

// @f4 0x142330180  Scaleform/render/Render_Matrix4x4.h:136
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix2x4(void* apThis);

void* Scaleform_Render_Matrix4x4_float_ctor_Matrix2x4(void* apThis)
{
	Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix2x4(apThis);
	return apThis;
}

// @f4 0x1423301a0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL

// @f4 0x1423301e0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_ctor_Render_HAL_2

// @f4 0x142330230  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_MaskPrimitive_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MaskPrimitive_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MaskPrimitive_ctor(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MaskPrimitive_ctor

// @f4 0x1423303c0
namespace ns_Scaleform_Render_HAL_FilterStackEntry_ctor {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct FilterStackEntry {
    void* ptr0;
    void* ptr8;
};

extern "C" FilterStackEntry* Scaleform_Render_HAL_FilterStackEntry_ctor(FilterStackEntry* self, FilterStackEntry* src)
{
    void* p0 = src->ptr0;
    if (p0 != nullptr) {
        Scaleform_RefCountImpl_AddRef(p0);
    }
    self->ptr0 = src->ptr0;
    void* p8 = src->ptr8;
    if (p8 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p8);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(p8);
    }
    self->ptr8 = src->ptr8;
    return self;
}
}   // namespace ns_Scaleform_Render_HAL_FilterStackEntry_ctor

// @f4 0x142330420  Scaleform/render/Render_HAL.cpp:333
namespace ns_Scaleform_Render_HAL_ctor {
extern const char Scaleform_RefCountImplCore_vftable;
extern const char Scaleform_Render_HAL_vftable;
extern const char Scaleform_Render_ProfileViews_vftable;
extern const char Scaleform_Render_ProfileModifier_vftable;

namespace Scaleform {

class MemoryHeap;
void Link_RenderStats(); // src: PC_PDB_2019 0x14243e410

// src: reasoned layout of the reference-counted base
struct RefCountImplCore {
    RefCountImplCore(const void* derivedTable) : VTable(&Scaleform_RefCountImplCore_vftable)
    {
        static_cast<AtomicCounter&>(RefCount) = 1;
        VTable = derivedTable;
    }

private:
    typedef volatile int AtomicCounter;

    const void* VTable;
    int RefCount;
};

// src: reasoned layout of the intrusive list and its sentinel
template <class T>
struct ListNode {
    T* Prev;
    T* Next;
};

template <class T>
struct List {
    ListNode<T> Root;

    List()
    {
        T* sentinel = static_cast<T*>(&Root);
        Root.Prev = sentinel;
        Root.Next = sentinel;
    }
};

// src: reasoned layout of the local-heap array
template <class T>
struct ArrayLH {
    T* Data;
    size_t Size;
    size_t Capacity;

    ArrayLH() : Data(0), Size(0), Capacity(0) {}
};

// src: reasoned layout of the paged display-data allocator
template <class T, unsigned PageSize>
struct ListAllocLH_POD {
    struct Page;
    Page* Pages;
    T* FreeItems;
    unsigned NumElementsInPage;
    Page* LastPage;
    Page** NextPage;

    ListAllocLH_POD()
        : Pages(0), FreeItems(0), NumElementsInPage(PageSize), LastPage(0), NextPage(&Pages)
    {}
};

namespace Render {

class HAL;
class MatrixState;
class RenderBufferManager;
class ThreadCommandQueue;
struct BeginDisplayData;
struct RenderQueueItem;

// src: PC_PDB_2019 0x142330420
struct UserDataState {
    struct Data;
};

// src: reasoned layout of the polymorphic list node
struct HALNotify : ListNode<HALNotify> {
    virtual ~HALNotify();
};

// src: PC_PDB_2019 0x14232f790
class RenderQueue {
public:
    RenderQueue();

private:
    RenderQueueItem* Items;
    size_t Size;
    size_t Head;
    size_t Tail;
};

// src: PC_PDB_2019 0x14232f7b0
class RenderQueueProcessor {
public:
    RenderQueueProcessor(RenderQueue& queue, HAL* hal);

private:
    // src: reasoned storage for queue processing and its work buffers
    RenderQueue& Queue;
    HAL* Owner;
    void* CacheInterface;
    RenderQueueItem* CurrentItem;
    size_t PrepareBuffer[24];
    size_t EmitBuffer[13];
};

// src: reasoned name for the pass used outside a display
enum DisplayPass {
    DisplayPass_All = 3
};

// src: reasoned retail layout of the profiling state
struct ProfileViews {
    const void* VTable;
    struct ProfileModifier {
        const void* VTable;
        unsigned Flags;

        ProfileModifier() : Flags(0)
        {
            VTable = &Scaleform_Render_ProfileModifier_vftable;
        }
    };

    ProfileModifier Modifier;

    ProfileViews() : VTable(&Scaleform_Render_ProfileViews_vftable) {}
};

// src: reasoned layout of the viewport and rectangle
struct Viewport {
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
    unsigned Flags;

    Viewport()
    {
        BufferWidth = BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }
};

struct Rect {
    int Left;
    int Top;
    int Right;
    int Bottom;

    Rect() : Left(0), Top(0), Right(0), Bottom(0) {}
};

template <class T>
struct Matrix3x4;
template <class T>
struct Matrix4x4;

// src: PC_PDB_2019 0x142330420
class HAL : public RefCountImplCore {
public:
    HAL(ThreadCommandQueue* commandQueue);

private:
    struct Stats {
        size_t Primitives;
        size_t Meshes;
        size_t Triangles;

        Stats() : Primitives(0), Meshes(0), Triangles(0) {}
    };

    // src: reasoned names for default blend, stencil, and raster states
    struct HALBlendState {
        unsigned Mode;
        bool SourceAlpha;
        bool ForceAlpha;
        bool Enabled;

        HALBlendState() : Mode(0), SourceAlpha(false), ForceAlpha(false), Enabled(false) {}
    };

    enum DepthStencilMode {
        DepthStencil_Disabled = 1
    };

    enum RasterModeType {
        RasterMode_Solid = 0
    };

    struct BlendStackEntry;
    struct MaskStackEntry;
    struct RenderTargetEntry;
    struct FilterStackEntry;

    unsigned HALState;
    DisplayPass CurrentPass;
    List<HALNotify> NotifyList;
    MatrixState* Matrices;
    ProfileViews Profiler;
    Stats AccumulatedStats;
    unsigned long VMCFlags;
    unsigned long FillFlags;
    void* RenderThreadID;
    MemoryHeap* pHeap;
    ThreadCommandQueue* pRTCommandQueue;
    RenderQueue Queue;
    RenderBufferManager* pRenderBufferManager;
    RenderQueueProcessor QueueProcessor;
    ArrayLH<Matrix3x4<float> > ViewMatrix3DStack;
    ArrayLH<Matrix4x4<float> > ProjectionMatrix3DStack;
    HALBlendState CurrentBlendState;
    DepthStencilMode CurrentDepthStencilState;
    unsigned CurrentStencilRef;
    bool StencilChecked;
    bool StencilAvailable;
    bool MultiBitStencil;
    bool DepthBufferAvailable;
    RasterModeType NextSceneRasterMode;
    RasterModeType CurrentSceneRasterMode;
    RasterModeType AppliedSceneRasterMode;
    ArrayLH<BlendStackEntry> BlendModeStack;
    ArrayLH<MaskStackEntry> MaskStack;
    unsigned MaskStackTop;
    ArrayLH<RenderTargetEntry> RenderTargetStack;
    ArrayLH<FilterStackEntry> FilterStack;
    int CacheableIndex;
    int CacheablePrepIndex;
    ListAllocLH_POD<BeginDisplayData, 127> BeginDisplayDataList;
    ArrayLH<const UserDataState::Data*> UserDataStack;
    Viewport VP;
    Rect ViewRect;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x142330420
HAL::HAL(ThreadCommandQueue* commandQueue)
    : RefCountImplCore(&Scaleform_Render_HAL_vftable), HALState(0), CurrentPass(DisplayPass_All), Matrices(0),
      VMCFlags(0), FillFlags(0), RenderThreadID(0), pHeap(0), pRTCommandQueue(commandQueue),
      pRenderBufferManager(0), QueueProcessor(Queue, this),
      CurrentDepthStencilState(DepthStencil_Disabled), CurrentStencilRef(0),
      StencilChecked(false), StencilAvailable(false), MultiBitStencil(false), DepthBufferAvailable(false),
      NextSceneRasterMode(RasterMode_Solid), CurrentSceneRasterMode(RasterMode_Solid),
      AppliedSceneRasterMode(RasterMode_Solid), MaskStackTop(0), CacheableIndex(-1), CacheablePrepIndex(-1)
{
    pHeap = Scaleform_Memory_pGlobalHeap;
    Link_RenderStats();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_ctor

// @f4 0x142330670
namespace ns_Scaleform_Render_HAL_MaskStackEntry_ctor {
struct Arg1;
struct MaskStackEntry;

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x3];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

struct MaskStackEntry
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x3];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

MaskStackEntry* Scaleform_Render_HAL_MaskStackEntry_ctor(MaskStackEntry* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	if (v0)
	{
	Scaleform_RefCountImpl_AddRef(v0);
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = (unsigned char)apArg1->u8;
	unsigned int u182 = apArg1->u18;
	unsigned int u142 = apArg1->u14;
	unsigned int u102 = apArg1->u10;
	apThis->uc = apArg1->uc;
	apThis->u10 = u102;
	apThis->u14 = u142;
	apThis->u18 = u182;
	return apThis;
}
}   // namespace ns_Scaleform_Render_HAL_MaskStackEntry_ctor

// @f4 0x1423306f0  Scaleform/render/Render_HAL.cpp:26
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_MatrixState_ctor_HAL {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const Scaleform_Render_MatrixState_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x1423306f0
        MatrixState::MatrixState(HAL* phal)
            : RefCountBase<MatrixState, 65>(Scaleform_Render_MatrixState_vftable), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(phal)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace ns_Scaleform_Render_MatrixState_ctor_HAL
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142330a60  Scaleform/render/Render_HAL.cpp:34
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_MatrixState_ctor_Render_HAL {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const Scaleform_Render_MatrixState_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x142330a60
        MatrixState::MatrixState()
            : RefCountBase<MatrixState, 65>(Scaleform_Render_MatrixState_vftable), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(0)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace ns_Scaleform_Render_MatrixState_ctor_Render_HAL
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142330dc0  Scaleform/render/Render_Primitive.h:670
namespace ns_Scaleform_Render_PrimitiveFill_ctor {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Object
{
	char* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned __int64 u38;
};

extern char Scaleform_Render_PrimitiveFill_vftable[];
void Scaleform_Render_PrimitiveFillData_ctor_Render_HAL(void*);

Object* Scaleform_Render_PrimitiveFill_ctor(Object* apThis, void*, unsigned __int64 manager)
{
	apThis->u8 = 1;
	apThis->p0 = Scaleform_Render_PrimitiveFill_vftable;
	Scaleform_Render_PrimitiveFillData_ctor_Render_HAL(&apThis->k10);
	apThis->u38 = manager;
	return apThis;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_ctor

// @f4 0x142330e00  Scaleform/render/Render_Primitive.h:525
namespace ns_Scaleform_Render_PrimitiveFillData_ctor_Render_HAL {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

struct PrimitiveFillData {
    uint32_t Type;
    uint32_t SolidColor;
    uint8_t field8;
    uint8_t field9;
    uint8_t unknowna[6];
    uint64_t field10;
    uint64_t field18;
    uint64_t pFormat;
};

uint64_t Scaleform_Render_PrimitiveFillData_ctor_Render_HAL(uint64_t self, const PrimitiveFillData* src)
{
    const uint32_t value101 = src->Type;
    *reinterpret_cast<uint32_t*>(self) = value101;
    const uint32_t value201 = src->SolidColor;
    *reinterpret_cast<uint32_t*>(self + 0x4) = value201;
    *reinterpret_cast<uint16_t*>(self + 0x8) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    const uint64_t value401 = src->pFormat;
    *reinterpret_cast<uint64_t*>(self + 0x20) = value401;
    const uint8_t value481 = src->field8;
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    const uint8_t value551 = src->field9;
    *reinterpret_cast<uint8_t*>(self + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value551));
    const uint64_t value621 = src->field10;
    if (!(value621 == 0)) {
        Scaleform_RefCountImpl_AddRef(value621);
    }
    const uint64_t value761 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value761 == 0)) {
        Scaleform_RefCountImpl_Release(value761);
    }
    const uint64_t value901 = src->field10;
    *reinterpret_cast<uint64_t*>(self + 0x10) = value901;
    const uint64_t value981 = src->field18;
    if (!(value981 == 0)) {
        Scaleform_RefCountImpl_AddRef(value981);
    }
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value1121 == 0)) {
        Scaleform_RefCountImpl_Release(value1121);
    }
    const uint64_t value1261 = src->field18;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value1261;
    return self;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_ctor_Render_HAL

// @f4 0x142330ff0  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_new {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_new: registers its two arguments with the registry under type 0x41.  src: reasoned name (placeholder kept)
void* Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_new(void* sz, void* adr)
{
    uint32_t type = 0x41;
    return Scaleform_Memory_pGlobalHeap->unk70(adr, sz, &type);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_new

// @f4 0x142331040  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_FilterPrimitive_operator_assign(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}

// @f4 0x142331080  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_MaskPrimitive_operator_assign_Render_HAL {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MaskPrimitive_operator_assign_Render_HAL(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MaskPrimitive_operator_assign_Render_HAL(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MaskPrimitive_operator_assign_Render_HAL

// @f4 0x1423310c0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_MatrixState_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_MatrixState_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_MatrixState_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MatrixState_operator_assign

// @f4 0x142331100  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_Render_HAL {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_Render_HAL(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_Render_HAL(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_Render_HAL

// @f4 0x1423311a0
namespace ns_Scaleform_Render_HAL_FilterStackEntry_operator_assign {
class DispatchInterface_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Release() = 0;
};
class RenderBuffer {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t AddRef() = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t Scaleform_Render_HAL_FilterStackEntry_operator_assign(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value131 = typed2->field0;
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_AddRef(value131);
    }
    const uint64_t value291 = typed1->field0;
    if (!(value291 == 0)) {
        Scaleform_RefCountImpl_Release(value291);
    }
    const uint64_t value421 = typed2->field0;
    typed1->field0 = value421;
    const uint64_t value481 = typed2->field8;
    if (!(value481 == 0)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value481);
        reinterpret_cast<RenderBuffer*>(value481)->AddRef();
    }
    const uint64_t value631 = typed1->field8;
    if (!(value631 == 0)) {
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value631);
        reinterpret_cast<DispatchInterface_4b*>(value631)->Release();
    }
    const uint64_t value781 = typed2->field8;
    typed1->field8 = value781;
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_Render_HAL_FilterStackEntry_operator_assign

// @f4 0x142331310
namespace ns_Scaleform_RefCountBase_Scaleform_Render_HAL_65_scalar_deleting_dtor {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_Scaleform_Render_HAL_65_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_HAL_65_scalar_deleting_dtor

// @f4 0x142331350
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_StereoImplBase {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_StereoImplBase(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_StereoImplBase

// @f4 0x142331390
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_PrimitiveFill {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_PrimitiveFill(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_PrimitiveFill

// @f4 0x1423313d0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_71 {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_71(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_71

// @f4 0x142331410
namespace ns_Scaleform_Render_HAL_scalar_deleting_dtor {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_HAL_dtor(void* apThis);

void* Scaleform_Render_HAL_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_HAL_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_HAL_scalar_deleting_dtor

// @f4 0x142331450
namespace ns_Scaleform_Render_HALBeginDisplayItem_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_RenderQueueItem_Interface_vftable;

struct HALBeginDisplayItem {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
HALBeginDisplayItem *Scaleform_Render_HALBeginDisplayItem_scalar_deleting_dtor(HALBeginDisplayItem *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_RenderQueueItem_Interface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_HALBeginDisplayItem_scalar_deleting_dtor

// @f4 0x142331480
namespace ns_Scaleform_Render_HALEndDisplayItem_scalar_deleting_dtor {
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_HALEndDisplayItem_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_RenderQueueItem_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_HALEndDisplayItem_scalar_deleting_dtor

// @f4 0x1423314b0
extern void* Scaleform_Render_RenderEvent_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_RenderEvent_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_RenderEvent_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x1423314e0
namespace ns_Scaleform_Render_StereoImplBase_scalar_deleting_dtor {
class MemoryHeap
{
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_Render_StereoImplBase_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_StereoImplBase_scalar_deleting_dtor

// @f4 0x142331540  Scaleform/kernel/sf_listalloc.h:129
namespace ns_Scaleform_ListAllocBase_Alloc_BeginDisplayData {
struct NiPoint3 { float x, y, z;
  NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct BeginDisplayData
{
    void* p00;
    void* p08;
    NiPoint3 pts[4];
};
struct Pool
{
    BeginDisplayData* Scaleform_ListAllocBase_allocate_BeginDisplayData() throw();
    BeginDisplayData* Scaleform_ListAllocBase_Alloc_BeginDisplayData(const BeginDisplayData* src);
};
BeginDisplayData* Pool::Scaleform_ListAllocBase_Alloc_BeginDisplayData(const BeginDisplayData* v)
{
    BeginDisplayData* node = Scaleform_ListAllocBase_allocate_BeginDisplayData();
    *node = *v;
    return node;
}
}   // namespace ns_Scaleform_ListAllocBase_Alloc_BeginDisplayData

// @f4 0x1423316a0  Scaleform/render/render_events.h:73
namespace ns_Scaleform_Render_RenderEvent_Begin {
struct Scaleform_Render_RenderEvent_Begin_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

class MemoryHeap
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();    virtual void Free(Scaleform_Render_RenderEvent_Begin_Object* object); // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Reasoned: drops a reference to the object held in a tagged pointer; frees it at zero.
struct RenderEvent
{
    void Scaleform_Render_RenderEvent_Begin(uintptr_t* handle);
};

void RenderEvent::Scaleform_Render_RenderEvent_Begin(uintptr_t* eventName)
{
    Scaleform_Render_RenderEvent_Begin_Object* object = (Scaleform_Render_RenderEvent_Begin_Object*)(*eventName & ~(uintptr_t)3);
    if (_InterlockedDecrement(&object->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
}
}   // namespace ns_Scaleform_Render_RenderEvent_Begin

// @f4 0x1423316c0  Scaleform/render/Render_HAL.cpp:466
namespace ns_Scaleform_Render_HAL_BeginDisplay {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::BeginDisplay (no checkState branch in the game)
// src: PC_PDB_2019 0x1423316c0

namespace Scaleform {

typedef unsigned long long UPInt;
typedef unsigned long UInt32;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render {

class Color
{
public:
    UInt32 Raw;
    inline Color() {}
    inline Color(const Color &c) { Raw = c.Raw; }
    inline const Color& operator = (const Color &c) { Raw = c.Raw; return *this; }
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    Viewport() {}
    Viewport(const Viewport& src)
    {
        BufferWidth = src.BufferWidth; BufferHeight = src.BufferHeight;
        Left = src.Left; Top = src.Top; Width = src.Width; Height = src.Height; Flags = src.Flags;
        ScissorLeft = src.ScissorLeft; ScissorTop = src.ScissorTop; ScissorWidth = src.ScissorWidth; ScissorHeight = src.ScissorHeight;
    }
};

class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
    BeginDisplayData() { }
    BeginDisplayData( const Color & bgcol, const Viewport & vpin) :
    BackgroundColor(bgcol), VP(vpin) {}
    Color       BackgroundColor;
    Viewport    VP;
};

}

template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *) {}
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
};

template<class T, int SID = 2> struct AllocatorLH_POD : ConstructorPOD<T> {};

template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
    T* Alloc(const T& v)
    {
        T* ret = allocate();
        Allocator::Construct(ret, v);
        return ret;
    }
    void* FirstPage;
    void* LastPage;
    unsigned NumElementsInPage;
    void* FirstEmptySlot;
    void* pHeapOrPtr;
private:
    T* allocate();
};

template<class T, int PageSize = 127, int SID = 2>
class ListAllocLH_POD : public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};

namespace Render {

class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
    };
    RenderQueueItem(Interface* i, void* data) : pImpl(i), Data(data) { }
    RenderQueueItem(const RenderQueueItem& other) : pImpl(other.pImpl), Data(other.Data) { }
    Interface* pImpl;
    void*      Data;
};

extern RenderQueueItem::Interface Scaleform_Render_HALBeginDisplayItem_Instance;

enum { HS_InFrame = 0x2, HS_InScene = 0x4 };

class HAL
{
public:
    virtual ~HAL();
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
    virtual void beginDisplay(BeginDisplayData* data);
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
    virtual void Draw(const RenderQueueItem& item);
    inline void Draw(RenderQueueItem::Interface* i, void* data = 0)
    {
        Draw(RenderQueueItem(i, data));
    }

    void BeginDisplay(Color backgroundColor, const Viewport& vpin);

    char pad0[8];
    unsigned int HALState;
    char pad1[0x2b0 - 0x14];
    ListAllocLH_POD<BeginDisplayData, 127, 2> BeginDisplayDataList;
};

void HAL::BeginDisplay(Color backgroundColor, const Viewport& vpin)
{
    if (!(HALState & HS_InFrame))
        return;

    BeginDisplayData entry(backgroundColor, vpin);
    BeginDisplayData* data = BeginDisplayDataList.Alloc(entry);

    if ( !(HALState & HS_InScene) )
        beginDisplay(data);
    else
        Draw(&Scaleform_Render_HALBeginDisplayItem_Instance, data);
}

}}
}   // namespace ns_Scaleform_Render_HAL_BeginDisplay

// @f4 0x142331810  Scaleform/render/Render_HAL.cpp:389
struct ProfileScope
{
    uint64_t unk00;
};

struct SubObject
{
    void** vtable;
};

struct RenderObject
{
    void** vtable;
    uint64_t unk08;
    uint32_t flags;
};

void* Scaleform_String_ctor_char_SF_String_2(ProfileScope* scope, const char* name);
void Scaleform_Render_RenderQueueProcessor_BeginFrame(void* target);

bool Scaleform_Render_HAL_BeginFrame(RenderObject* object)
{
    uint32_t flags = object->flags;
    if ((flags & 1) == 0)
        return false;
    if ((flags & 0x2000) != 0)
        return false;

    SubObject* frame = ((SubObject* (*)(RenderObject*, int))object->vtable[0x1e0 / 8])(object, 1);
    void** frameVtable = frame->vtable;

    ProfileScope scope;
    void* marker = Scaleform_String_ctor_char_SF_String_2(&scope, "Scaleform::Render::HAL::BeginFrame");
    ((void (*)(SubObject*, void*))frameVtable[0x10 / 8])(frame, marker);

    object->flags |= 2;

    SubObject* display = ((SubObject* (*)(RenderObject*))object->vtable[0x208 / 8])(object);
    if (display != 0)
    {
        SubObject* next = ((SubObject* (*)(RenderObject*))object->vtable[0x208 / 8])(object);
        ((void (*)(SubObject*))next->vtable[8 / 8])(next);
    }

    void* handle = ((void* (*)(RenderObject*))object->vtable[0x200 / 8])(object);
    Scaleform_Render_RenderQueueProcessor_BeginFrame(handle);

    SubObject* stage = ((SubObject* (*)(RenderObject*))object->vtable[0x1f0 / 8])(object);
    ((void (*)(SubObject*))stage->vtable[0x18 / 8])(stage);

    SubObject* context = ((SubObject* (*)(RenderObject*))object->vtable[0x1e8 / 8])(object);
    ((void (*)(SubObject*))context->vtable[0x48 / 8])(context);

    SubObject* tail = ((SubObject* (*)(RenderObject*))object->vtable[0x98 / 8])(object);
    ((void (*)(SubObject*))tail->vtable[0x18 / 8])(tail);

    return true;
}

// @f4 0x142331900  Scaleform/render/Render_HAL.cpp:602
#pragma push_macro("VPAD10")
namespace ns_Scaleform_Render_HAL_BeginScene {
// src: PC_PDB_2019 0x142331900

namespace Scaleform {

class String {
public:
    String(const char* pdata);
    void* pData;
};

namespace Render {

enum BlendMode {};

class RenderEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void Begin(const String& name); // +0x10 (2)
};

class Events {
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
    virtual void v10();
    virtual void BeginFrame(); // +0x58 (11)
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()

class HAL {
public:
    virtual ~HAL();
    VPAD10(a); VPAD10(b); VPAD10(c); VPAD10(d);
    virtual void v_148(bool); // +0x148 (41)
    VPAD10(e);
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual RenderEvent* GetEvent(int id); // +0x1e0 (60)
    virtual Events* GetEvents();           // +0x1e8 (61)
    VPAD10(f);
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77();
    virtual void v_270(int, bool);         // +0x270 (78)
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v_2a0(int);               // +0x2a0 (84)

    uint64_t f08;                          // +0x08
    unsigned int HALState;                 // +0x10
    uint32_t pad14;                        // +0x14
    uint64_t f18[(0x220 - 0x18) / 8];
    uint32_t f220;                         // +0x220
    uint16_t pad224;
    uint8_t f226;                          // +0x226
    uint8_t pad227;
    uint32_t f228;                         // +0x228
    int32_t f22c;                          // +0x22c
    uint32_t f230;                         // +0x230
    int32_t NextSceneRasterMode;           // +0x234
    int32_t CurrentSceneRasterMode;        // +0x238
    int32_t AppliedSceneRasterMode;        // +0x23c

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
    bool BeginScene();
};

// src: PC_PDB_2019 0x142331900
bool HAL::BeginScene()
{
    if (!(HALState & 2)) {
        return false;
    }
    GetEvent(2)->Begin(String("Scaleform::Render::HAL::BeginScene"));
    if (GetEvents()) {
        GetEvents()->BeginFrame();
    }
    f220 = 0x14;
    f226 = 0;
    applyBlendMode(static_cast<BlendMode>(0), false, false);
    v_148(true);
    f228 = 0;
    f22c = -1;
    v_270(1, false);
    int32_t mode = NextSceneRasterMode;
    CurrentSceneRasterMode = mode;
    AppliedSceneRasterMode = 3;
    if (mode != 3) {
        v_2a0(mode);
        AppliedSceneRasterMode = mode;
    }
    HALState |= 4;
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_BeginScene
#pragma pop_macro("VPAD10")

// @f4 0x142331a10  Scaleform/render/Render_HAL.cpp:566
namespace ns_Scaleform_Render_HAL_CalcHWViewMatrix {
namespace Scaleform {
namespace Render {

template<class T>
struct Rect {
    T x1, y1, x2, y2;
};

template<class T>
struct Matrix2x4 {
    T M[2][4];

    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

class MatrixState {
public:
    void CalcViewportMatrix(unsigned int flags, Matrix2x4<float>* pm, const Rect<int>& viewRect, int dx, int dy);
};

void MatrixState::CalcViewportMatrix(unsigned int vpFlags, Matrix2x4<float>* pmatrix, const Rect<int>& viewRect, int dx, int dy) {
    int w = viewRect.x2 - viewRect.x1;
    int h = viewRect.y2 - viewRect.y1;
    float fw = static_cast<float>(w);
    float fh = static_cast<float>(h);
    float halfX = 0.0f;
    float halfY = 0.0f;
    if (vpFlags & 0x100) {
        halfX = (w > 0) ? (1.0f / fw) : 0.0f;
        halfY = (h > 0) ? (1.0f / fh) : 0.0f;
    }
    pmatrix->SetIdentity();
    if (vpFlags & 1) {
        pmatrix->M[0][0] = 2.0f / fw;
        pmatrix->M[1][1] = 2.0f / fh;
        pmatrix->M[0][3] = -1.0f - static_cast<float>(dx) * pmatrix->M[0][0] - halfX;
        pmatrix->M[1][3] = -1.0f - static_cast<float>(dy) * pmatrix->M[1][1] - halfY;
    } else {
        pmatrix->M[0][0] = 2.0f / fw;
        pmatrix->M[1][1] = -2.0f / fh;
        pmatrix->M[0][3] = -1.0f - static_cast<float>(dx) * pmatrix->M[0][0] - halfX;
        pmatrix->M[1][3] = 1.0f - static_cast<float>(dy) * pmatrix->M[1][1] + halfY;
    }
}

}
}
}   // namespace ns_Scaleform_Render_HAL_CalcHWViewMatrix

// @f4 0x142331b40  Scaleform/render/render_types2d.h:435
struct Scaleform_Render_Rect_int_Center_Point
{
    int32_t x;
    int32_t y;
};

// Reasoned: the centre of the rectangle.
struct Scaleform_Render_Rect_int_Center_Rect
{
    Scaleform_Render_Rect_int_Center_Point Scaleform_Render_Rect_int_Center() const;

    int32_t left;   // 0x00
    int32_t top;    // 0x04
    int32_t right;  // 0x08
    int32_t bottom; // 0x0c
};

Scaleform_Render_Rect_int_Center_Point Scaleform_Render_Rect_int_Center_Rect::Scaleform_Render_Rect_int_Center() const
{
    Scaleform_Render_Rect_int_Center_Point p;
    p.x = (left + right) / 2;
    p.y = (top + bottom) / 2;
    return p;
}

// @f4 0x142331b70  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_MaskStackEntry {
void Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry(void*, void*, int);

void Scaleform_ArrayBase_Clear_MaskStackEntry(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry(apArg1, apArg1, 0);
}
}   // namespace ns_Scaleform_ArrayBase_Clear_MaskStackEntry

// @f4 0x142331b80  Scaleform/kernel/sf_array.h:457
void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(void*, void*, int);

void Scaleform_ArrayBase_Clear_RenderTargetEntry(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(apArg1, apArg1, 0);
}

// @f4 0x142331b90  Scaleform/render/Render_HAL.h:264
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields10And8And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
}

// @f4 0x142331ba0  Scaleform/kernel/sf_allocator.h:321
// Does nothing (an empty override or callback).
void Scaleform_ConstructorMov_Scaleform_Render_UserDataState_Data_Construct_Render_HAL()
{
}

// @f4 0x142331bb0  Scaleform/kernel/sf_allocator.h:326
// Reasoned: constructs a pointer in place (the storage may be NULL).
void Scaleform_ConstructorMov_Scaleform_Render_UserDataState_Data_Construct_Render_HAL_2(void** storage, void* const* value)
{
    if (storage)
        *storage = *value;
}

// @f4 0x142331bc0  Scaleform/kernel/sf_allocator.h:321

// Default-constructs a pointer pair in place at the given storage (placement new; nothing for null storage).
void Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Construct(void* a_where)
{
	new (a_where) PointerPair();
}

// @f4 0x142331bd0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Construct_2 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct FilterStackEntry {
    void* ptr00;
    void* ptr08;
};

extern "C" void Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Construct_2(FilterStackEntry* self, FilterStackEntry* source)
{
    if (self == nullptr) {
        return;
    }
    void* p = source->ptr00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    self->ptr00 = source->ptr00;
    void* q = source->ptr08;
    if (q != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
    }
    self->ptr08 = source->ptr08;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Construct_2

// @f4 0x142331c40  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_MaskStackEntry_Construct {
// src: PDB 1.10.155
struct MaskPrimitive;

// src: PDB 1.10.155 - Scaleform::Render::HAL::MaskStackEntry
struct MaskStackEntry {
    MaskPrimitive* pPrimitiveObject;  // Scaleform::Ptr<MaskPrimitive>::pObject
    bool OldViewportValid;
    int OldViewRect_x1;  // Scaleform::Render::Rect<int>::x1
    int OldViewRect_y1;
    int OldViewRect_x2;
    int OldViewRect_y2;
};

// src: PDB 1.10.155 - Scaleform::RefCountImpl::AddRef
void Scaleform_RefCountImpl_AddRef(MaskPrimitive* pObject);

// src: PDB 1.10.155 - Scaleform::ConstructorMov<MaskStackEntry>::Construct
void Scaleform_ConstructorMov_Scaleform_Render_HAL_MaskStackEntry_Construct(MaskStackEntry* p, const MaskStackEntry* source)
{
    if (p != nullptr)
    {
        if (source->pPrimitiveObject != nullptr)
            Scaleform_RefCountImpl_AddRef(source->pPrimitiveObject);
        p->pPrimitiveObject = source->pPrimitiveObject;
        p->OldViewportValid = source->OldViewportValid;
        int y2 = source->OldViewRect_y2;
        int x2 = source->OldViewRect_x2;
        int y1 = source->OldViewRect_y1;
        p->OldViewRect_x1 = source->OldViewRect_x1;
        p->OldViewRect_y1 = y1;
        p->OldViewRect_x2 = x2;
        p->OldViewRect_y2 = y2;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_MaskStackEntry_Construct

// @f4 0x142331ca0  Scaleform/kernel/sf_allocator.h:321
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Matrix3x4_float_Construct {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" void Scaleform_ConstructorMov_Scaleform_Render_Matrix3x4_float_Construct(void* p)
{
    if (p == nullptr)
        return;
    memset_2(p, 0, 0x30);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x00) = 0x3F800000U;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14) = 0x3F800000U;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x28) = 0x3F800000U;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Matrix3x4_float_Construct

// @f4 0x142331d30  Scaleform/kernel/sf_allocator.h:321
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_Construct {
extern "C" void* memset_2(void* dest, int value, size_t count);

struct Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_Construct_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_Construct(Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_Construct_Struct* p)
{
    if (p == nullptr) {
        return;
    }
    memset_2(p, 0, 0x40);
    p->unk00 = 0x3F800000U;
    p->unk14 = 0x3F800000U;
    p->unk28 = 0x3F800000U;
    p->unk3c = 0x3F800000U;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_Construct

// @f4 0x142331ea0  Scaleform/kernel/sf_allocator.h:338
// Constructs a_count 3x4 matrices in place, each set to identity.

struct Matrix34
{
	float m[3][4];  // 00
};

void Scaleform_ConstructorMov_Scaleform_Render_Matrix3x4_float_ConstructArray(Matrix34* a_matrices, size_t a_count)
{
	for (; a_count; --a_count, ++a_matrices) {
		if (a_matrices) {
			memset(a_matrices, 0, sizeof(Matrix34));
			a_matrices->m[0][0] = 1.0f;
			a_matrices->m[1][1] = 1.0f;
			a_matrices->m[2][2] = 1.0f;
		}
	}
}

// @f4 0x142331f00  Scaleform/kernel/sf_allocator.h:338
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" void Scaleform_ConstructorMov_Scaleform_Render_Matrix4x4_float_ConstructArray(void* ptr, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        if (ptr != nullptr) {
            memset_2(ptr, 0, 0x40);
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x00) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x14) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x28) = 0x3f800000U;
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(ptr) + 0x3c) = 0x3f800000U;
        }
        ptr = static_cast<uint8_t*>(ptr) + 0x40;
        --count;
    } while (count != 0);
}

// @f4 0x142331f60  Scaleform/render/Render_HAL.cpp:156
namespace ns_Scaleform_Render_MatrixState_Copy {
struct StereoImplBase {
    virtual ~StereoImplBase();
    virtual void Apply(void* value);
    virtual void* GetValue();
};

void Scaleform_RefCountImpl_AddRef(StereoImplBase* object);
void Scaleform_RefCountImpl_Release(StereoImplBase* object);

struct Quad {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
    {
        unk00 = a;
        unk04 = b;
        unk08 = c;
        unk0c = d;
    }
};

struct RefHandle {
    StereoImplBase* object;
    RefHandle& operator=(const RefHandle& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        if (object)
            Scaleform_RefCountImpl_Release(object);
        object = other.object;
        return *this;
    }
};

struct MatrixState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint32_t unke0;
    uint32_t unke4;
    uint32_t unke8;
    uint32_t unkec;
    uint32_t unkf0;
    uint32_t unkf4;
    uint32_t unkf8;
    uint32_t unkfc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    Quad unk1c0;
    Quad unk1d0;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint8_t unk280;
    uint8_t unk281;
    uint32_t unk284;
    RefHandle unk288;
    uint64_t unk290;
};

// Copies the settings block of source into target, marks target as changed and shares
// source's attached object with it.
void Scaleform_Render_MatrixState_Copy(void* owner, MatrixState* outmat, const MatrixState* inmat)
{
    outmat->unk10 = inmat->unk10;
    outmat->unk14 = inmat->unk14;
    outmat->unk18 = inmat->unk18;
    outmat->unk1c = inmat->unk1c;
    outmat->unk20 = inmat->unk20;
    outmat->unk24 = inmat->unk24;
    outmat->unk28 = inmat->unk28;
    outmat->unk2c = inmat->unk2c;
    outmat->unk30 = inmat->unk30;
    outmat->unk34 = inmat->unk34;
    outmat->unk38 = inmat->unk38;
    outmat->unk3c = inmat->unk3c;
    outmat->unk40 = inmat->unk40;
    outmat->unk44 = inmat->unk44;
    outmat->unk48 = inmat->unk48;
    outmat->unk4c = inmat->unk4c;
    outmat->unk50 = inmat->unk50;
    outmat->unk54 = inmat->unk54;
    outmat->unk58 = inmat->unk58;
    outmat->unk5c = inmat->unk5c;
    outmat->unk60 = inmat->unk60;
    outmat->unk64 = inmat->unk64;
    outmat->unk68 = inmat->unk68;
    outmat->unk6c = inmat->unk6c;
    outmat->unk70 = inmat->unk70;
    outmat->unk74 = inmat->unk74;
    outmat->unk78 = inmat->unk78;
    outmat->unk7c = inmat->unk7c;
    outmat->unk80 = inmat->unk80;
    outmat->unk84 = inmat->unk84;
    outmat->unk88 = inmat->unk88;
    outmat->unk8c = inmat->unk8c;
    outmat->unk90 = inmat->unk90;
    outmat->unk94 = inmat->unk94;
    outmat->unk98 = inmat->unk98;
    outmat->unk9c = inmat->unk9c;
    outmat->unka0 = inmat->unka0;
    outmat->unka4 = inmat->unka4;
    outmat->unka8 = inmat->unka8;
    outmat->unkac = inmat->unkac;
    outmat->unkb0 = inmat->unkb0;
    outmat->unkb4 = inmat->unkb4;
    outmat->unkb8 = inmat->unkb8;
    outmat->unkbc = inmat->unkbc;
    outmat->unkc0 = inmat->unkc0;
    outmat->unkc4 = inmat->unkc4;
    outmat->unkc8 = inmat->unkc8;
    outmat->unkcc = inmat->unkcc;
    outmat->unkd0 = inmat->unkd0;
    outmat->unkd4 = inmat->unkd4;
    outmat->unkd8 = inmat->unkd8;
    outmat->unkdc = inmat->unkdc;
    outmat->unke0 = inmat->unke0;
    outmat->unke4 = inmat->unke4;
    outmat->unke8 = inmat->unke8;
    outmat->unkec = inmat->unkec;
    outmat->unkf0 = inmat->unkf0;
    outmat->unkf4 = inmat->unkf4;
    outmat->unkf8 = inmat->unkf8;
    outmat->unkfc = inmat->unkfc;
    outmat->unk100 = inmat->unk100;
    outmat->unk104 = inmat->unk104;
    outmat->unk108 = inmat->unk108;
    outmat->unk10c = inmat->unk10c;
    outmat->unk110 = inmat->unk110;
    outmat->unk114 = inmat->unk114;
    outmat->unk118 = inmat->unk118;
    outmat->unk11c = inmat->unk11c;
    outmat->unk120 = inmat->unk120;
    outmat->unk124 = inmat->unk124;
    outmat->unk128 = inmat->unk128;
    outmat->unk12c = inmat->unk12c;
    outmat->unk130 = inmat->unk130;
    outmat->unk134 = inmat->unk134;
    outmat->unk138 = inmat->unk138;
    outmat->unk13c = inmat->unk13c;
    outmat->unk140 = inmat->unk140;
    outmat->unk144 = inmat->unk144;
    outmat->unk148 = inmat->unk148;
    outmat->unk14c = inmat->unk14c;
    outmat->unk150 = inmat->unk150;
    outmat->unk154 = inmat->unk154;
    outmat->unk158 = inmat->unk158;
    outmat->unk15c = inmat->unk15c;
    outmat->unk160 = inmat->unk160;
    outmat->unk164 = inmat->unk164;
    outmat->unk168 = inmat->unk168;
    outmat->unk16c = inmat->unk16c;
    outmat->unk170 = inmat->unk170;
    outmat->unk174 = inmat->unk174;
    outmat->unk178 = inmat->unk178;
    outmat->unk17c = inmat->unk17c;
    outmat->unk180 = inmat->unk180;
    outmat->unk184 = inmat->unk184;
    outmat->unk188 = inmat->unk188;
    outmat->unk18c = inmat->unk18c;
    outmat->unk190 = inmat->unk190;
    outmat->unk194 = inmat->unk194;
    outmat->unk198 = inmat->unk198;
    outmat->unk19c = inmat->unk19c;
    outmat->unk1a0 = inmat->unk1a0;
    outmat->unk1a4 = inmat->unk1a4;
    outmat->unk1a8 = inmat->unk1a8;
    outmat->unk1ac = inmat->unk1ac;
    outmat->unk1b0 = inmat->unk1b0;
    outmat->unk1b4 = inmat->unk1b4;
    outmat->unk1b8 = inmat->unk1b8;
    outmat->unk1bc = inmat->unk1bc;
    outmat->unk1c0.Set(inmat->unk1c0.unk00, inmat->unk1c0.unk04, inmat->unk1c0.unk08, inmat->unk1c0.unk0c);
    outmat->unk1d0.Set(inmat->unk1d0.unk00, inmat->unk1d0.unk04, inmat->unk1d0.unk08, inmat->unk1d0.unk0c);
    outmat->unk1e0 = inmat->unk1e0;
    outmat->unk1e4 = inmat->unk1e4;
    outmat->unk1e8 = inmat->unk1e8;
    outmat->unk1ec = inmat->unk1ec;
    outmat->unk1f0 = inmat->unk1f0;
    outmat->unk1f4 = inmat->unk1f4;
    outmat->unk1f8 = inmat->unk1f8;
    outmat->unk1fc = inmat->unk1fc;
    outmat->unk200 = inmat->unk200;
    outmat->unk204 = inmat->unk204;
    outmat->unk208 = inmat->unk208;
    outmat->unk20c = inmat->unk20c;
    outmat->unk210 = inmat->unk210;
    outmat->unk214 = inmat->unk214;
    outmat->unk218 = inmat->unk218;
    outmat->unk21c = inmat->unk21c;
    outmat->unk220 = inmat->unk220;
    outmat->unk224 = inmat->unk224;
    outmat->unk228 = inmat->unk228;
    outmat->unk22c = inmat->unk22c;
    outmat->unk230 = inmat->unk230;
    outmat->unk234 = inmat->unk234;
    outmat->unk238 = inmat->unk238;
    outmat->unk23c = inmat->unk23c;
    outmat->unk240 = inmat->unk240;
    outmat->unk244 = inmat->unk244;
    outmat->unk248 = inmat->unk248;
    outmat->unk24c = inmat->unk24c;
    outmat->unk250 = inmat->unk250;
    outmat->unk254 = inmat->unk254;
    outmat->unk258 = inmat->unk258;
    outmat->unk25c = inmat->unk25c;
    outmat->unk260 = inmat->unk260;
    outmat->unk264 = inmat->unk264;
    outmat->unk268 = inmat->unk268;
    outmat->unk26c = inmat->unk26c;
    outmat->unk270 = inmat->unk270;
    outmat->unk274 = inmat->unk274;
    outmat->unk278 = inmat->unk278;
    outmat->unk27c = inmat->unk27c;
    outmat->unk280 = 1;
    outmat->unk281 = inmat->unk281;
    const RefHandle& sourceHandle = inmat->unk288;
    if (sourceHandle.object) {
        outmat->unk288 = inmat->unk288;
        StereoImplBase* object = outmat->unk288.object;
        object->Apply(sourceHandle.object->GetValue());
    }
    outmat->unk284 = inmat->unk284;
    outmat->unk290 = inmat->unk290;
}
}   // namespace ns_Scaleform_Render_MatrixState_Copy

// @f4 0x142332730  Scaleform/render/Render_HAL.cpp:195
namespace ns_Scaleform_Render_MatrixState_CopyFrom {
class MatrixState;

class MatrixState
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(MatrixState*, unsigned __int64);
};

void Scaleform_Render_MatrixState_CopyFrom(MatrixState* apThis, unsigned __int64 state)
{
	apThis->V8(apThis, state);
}
}   // namespace ns_Scaleform_Render_MatrixState_CopyFrom

// @f4 0x142332740  Scaleform/render/Render_HAL.cpp:200
namespace ns_Scaleform_Render_MatrixState_CopyTo {
class MatrixState;

class MatrixState
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, MatrixState*);
};

void Scaleform_Render_MatrixState_CopyTo(MatrixState* apThis, unsigned __int64 state)
{
	apThis->V8(state, apThis);
}
}   // namespace ns_Scaleform_Render_MatrixState_CopyTo

// @f4 0x142332750  Scaleform/render/Render_HAL.cpp:667
namespace ns_Scaleform_Render_HAL_CreatePrimitiveFill {
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};
uint64_t Scaleform_Render_PrimitiveFillData_ctor_Render_HAL(uint64_t, uint64_t);

extern unsigned char Scaleform_Render_PrimitiveFill_vftable[];

uint64_t Scaleform_Render_HAL_CreatePrimitiveFill(uint64_t self, uint64_t data)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x70);
    const uint64_t callResult1 = reinterpret_cast<MemoryHeap*>(value1)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = 1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_Render_PrimitiveFill_vftable);
        Scaleform_Render_PrimitiveFillData_ctor_Render_HAL(callResult1 + 0x10, data);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x38) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_Scaleform_Render_HAL_CreatePrimitiveFill

// @f4 0x1423327d0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Destruct {
struct FilterStackEntry;
class RenderBuffer;

struct FilterStackEntry
{
	unsigned __int64 u0;
	RenderBuffer* p8;
};

class RenderBuffer
{

public:
	virtual void V0();
	virtual void AddRef();
	virtual void Release();
};

void Scaleform_RefCountImpl_Release(unsigned __int64);

void Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Destruct(FilterStackEntry* p)
{
	RenderBuffer* v0 = p->p8;
	if (v0)
	{
	v0->Release();
	}
	unsigned __int64 v1 = p->u0;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	return;
	}
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_FilterStackEntry_Destruct

// @f4 0x142332840  Scaleform/render/Render_HAL.h:409
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Scaleform_Render_HAL_Draw(uint64_t self, uint64_t i, uint64_t data)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value1 = i;
    localState1.value2 = data;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(self)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x142332870  Scaleform/render/Render_HAL.cpp:744
namespace ns_Scaleform_Render_HAL_Draw {
extern char Scaleform_Render_HALBeginDisplayItem_Instance;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 Scaleform::Render::RenderQueueItem
class RenderQueueItem
{
public:
    void* pImpl;
    void* Data;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueue
class RenderQueue
{
public:
    // src: PC_PDB_2019 0x14232fb80
    RenderQueueItem* ReserveHead();

    void AdvanceHead()
    {
        HeadReserved = false;
        ++QueueHead;
        if (QueueHead == QueueSize)
            QueueHead = 0;
    }

    unsigned int QueueSize;
    RenderQueueItem* pQueue;
    unsigned int QueueHead;
    unsigned int QueueTail;
    bool HeadReserved;
};

// src: PC_PDB_2019 Scaleform::Render::RenderQueueProcessor
class RenderQueueProcessor
{
public:
    enum QueueProcessMode
    {
        Mode0,
        Mode1
    };

    // src: PC_PDB_2019 0x14232fa60
    void ProcessQueue(QueueProcessMode mode);
};

// src: PC_PDB_2019 Scaleform::Render::HAL
class HAL
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual RenderQueueProcessor& v64();
    virtual void Draw(RenderQueueItem const& item);

    char pad08[8];
    unsigned int HALState;
    char pad14[0x6C];
    RenderQueue Queue;
};

// src: PC_PDB_2019 0x142332870
void HAL::Draw(RenderQueueItem const& item)
{
    if (item.pImpl == &Scaleform_Render_HALBeginDisplayItem_Instance || (HALState & 8))
    {
        RenderQueueProcessor& processor = v64();
        RenderQueueItem* queueItem = Queue.ReserveHead();
        if (!queueItem)
        {
            processor.ProcessQueue(RenderQueueProcessor::Mode1);
            queueItem = Queue.ReserveHead();
        }
        *queueItem = item;
        Queue.AdvanceHead();
        processor.ProcessQueue(RenderQueueProcessor::Mode0);
    }
}

}
}
}   // namespace ns_Scaleform_Render_HAL_Draw

// @f4 0x142332910  Scaleform/render/Render_HAL.cpp:709
namespace ns_Scaleform_Render_HAL_DrawBundleEntries {
// src: PC_PDB_2019 0x142332910
// Scaleform::Render::HAL::DrawBundleEntries: draws a run of bundle entries; when the HAL needs a prepass and the
// current pass is "all", the run is drawn once for the prepass and once for the final pass.

namespace Scaleform
{
namespace Render
{

enum DisplayPass
{
    Display_Prepass = 1,
    Display_Final = 2,
    Display_All = Display_Prepass | Display_Final
};

class Renderer2DImpl;
struct BundleEntry;

class Bundle
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Draw(void* drawKey, BundleEntry* entry, Renderer2DImpl* r2d);
};

struct BundleEntry
{
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned int ChainHeight;
    Bundle* pBundle;
    void* pDrawKey;
};

class BundleIterator
{
public:
    BundleIterator(const BundleIterator& other) : pFirst(other.pFirst), pLast(other.pLast) {}
    operator bool() const { return pFirst != 0; }
    BundleEntry* operator->() const { return pFirst; }
    void operator++()
    {
        if (pFirst == pLast)
            pFirst = pLast = 0;
        else
            pFirst = pFirst->pNextPattern;
    }

    BundleEntry* pFirst;
    BundleEntry* pLast;
};

struct RenderQueueProcessor
{
    void* processorFields[5];
    unsigned int QueueState;         // +0x28
    unsigned int QueueEmitFilter;    // +0x2c
    unsigned int QueuePrepareFilter; // +0x30
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class HAL : public RefCountImplCore
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool IsPrepassRequired();
    virtual void SetDisplayPass(DisplayPass pass);
    virtual void Slot31();
    virtual void DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual RenderQueueProcessor* GetRQProcessor();

    unsigned int HALState;
    DisplayPass CurrentPass;
};

void HAL::DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d)
{
    if (CurrentPass == Display_All && IsPrepassRequired())
    {
        SetDisplayPass(Display_Prepass);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_Final);
        DrawBundleEntries(ibundles, r2d);
        SetDisplayPass(Display_All);
        return;
    }

    switch (CurrentPass)
    {
    case Display_Prepass:
        GetRQProcessor()->QueuePrepareFilter = 1;
        GetRQProcessor()->QueueEmitFilter = 1;
        break;
    case Display_Final:
    case Display_All:
        GetRQProcessor()->QueuePrepareFilter = 0;
        GetRQProcessor()->QueueEmitFilter = 0;
        break;
    }

    while (ibundles)
    {
        ibundles->pBundle->Draw(ibundles->pDrawKey, ibundles.pFirst, r2d);
        ++ibundles;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_DrawBundleEntries

// @f4 0x142332ad0  Scaleform/render/Render_HAL.cpp:1406
// Scaleform::Render::HAL::DrawableCommandGetFlags  // src: PDB 1.10.155

struct DICommand;  // src: PDB 1.10.155

struct DICommandVTable  // src: PDB 1.10.155
{
    void* firstSlot;
    int (*GetType)(DICommand* command);
};

struct DICommand  // src: PDB 1.10.155
{
    DICommandVTable* vtable;
};

int Scaleform_Render_HAL_DrawableCommandGetFlags(void*, DICommand* command)
{
    if (command == nullptr)
        return 0;

    switch (command->vtable->GetType(command))
    {
    case 0:  return 10;
    case 1:  return 10;
    case 2:  return 10;
    case 3:  return 6;
    case 4:  return 6;
    case 5:  return 6;
    case 6:  return 6;
    case 7:  return 6;
    case 8:  return 6;
    case 9:  return 6;
    case 10: return 6;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    case 14: return 0;
    case 15: return 0;
    case 16: return 0;
    case 17: return 6;
    case 18: return 0;
    case 19: return 6;
    case 20: return 0;
    case 21: return 0;
    case 22: return 0;
    case 23: return 0;
    case 24: return 6;
    case 25: return 2;
    default: return 0;
    }
}

// @f4 0x142332b90  Scaleform/render/Render_HAL.h:587
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableCompare()
{
}

// @f4 0x142332ba0  Scaleform/render/Render_HAL.h:589
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableCopyChannel()
{
}

// @f4 0x142332bb0  Scaleform/render/Render_HAL.h:594
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableCopyPixels()
{
}

// @f4 0x142332bc0  Scaleform/render/Render_HAL.h:599
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableCopyback()
{
}

// @f4 0x142332bd0  Scaleform/render/Render_HAL.h:585
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableCxform()
{
}

// @f4 0x142332be0  Scaleform/render/Render_HAL.h:591
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawableMerge()
{
}

// @f4 0x142332bf0  Scaleform/render/Render_HAL.h:597
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_DrawablePaletteMap()
{
}

// @f4 0x142332c00  Scaleform/render/Render_HAL.cpp:448
namespace ns_Scaleform_Render_HALBeginDisplayItem_EmitToHAL {
struct Arg2;
struct Arg1;
class HAL;

struct Arg2
{
	HAL* p0;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class HAL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

void Scaleform_Render_HALBeginDisplayItem_EmitToHAL(void*, Arg1* item, Arg2* qp)
{
	qp->p0->V11(item->u8);
}
}   // namespace ns_Scaleform_Render_HALBeginDisplayItem_EmitToHAL

// @f4 0x142332c10  Scaleform/render/Render_HAL.cpp:458
namespace ns_Scaleform_Render_HALEndDisplayItem_EmitToHAL {
struct Arg2;
class HAL;

struct Arg2
{
	HAL* p0;
};

class HAL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
};

void Scaleform_Render_HALEndDisplayItem_EmitToHAL(void*, void*, Arg2* qp)
{
	qp->p0->V12();
}
}   // namespace ns_Scaleform_Render_HALEndDisplayItem_EmitToHAL

// @f4 0x142332c20  Scaleform/render/render_events.h:74
// Does nothing (an empty override or callback).
void Scaleform_Render_RenderEvent_End()
{
}

// @f4 0x142332c30  Scaleform/render/Render_HAL.cpp:486
namespace ns_Scaleform_Render_HAL_EndDisplay {
extern "C" void* Scaleform_Render_HALEndDisplayItem_Instance;

struct HAL {
    void** vtable;
    uint8_t unk08[8];
    uint32_t flags;
};

extern "C" void Scaleform_Render_HAL_EndDisplay(HAL* self)
{
    if ((self->flags & 0x400) == 0) {
        struct {
            void* a;
            void* b;
        } arg;
        arg.a = &Scaleform_Render_HALEndDisplayItem_Instance;
        arg.b = nullptr;
        void** vt = self->vtable;
        typedef void (*Fn)(HAL*, void*);
        Fn fn = reinterpret_cast<Fn>(vt[0x108 / 8]);
        fn(self, &arg);
        return;
    }
    void** vt = self->vtable;
    typedef void (*Fn0)(HAL*);
    Fn0 fn0 = reinterpret_cast<Fn0>(vt[0x40 / 8]);
    fn0(self);
    void** vt2 = self->vtable;
    typedef void (*Fn1)(HAL*);
    Fn1 fn1 = reinterpret_cast<Fn1>(vt2[0x60 / 8]);
    fn1(self);
}
}   // namespace ns_Scaleform_Render_HAL_EndDisplay

// @f4 0x142332f10  Scaleform/render/Render_HAL.cpp:439
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_FinishFrame()
{
}

// @f4 0x142332f20  Scaleform/render/Render_HAL.cpp:597
namespace ns_Scaleform_Render_HAL_Flush {
class HAL;

class HAL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual unsigned __int64 V64();
};

void Scaleform_Render_RenderQueueProcessor_Flush(unsigned __int64);

void Scaleform_Render_HAL_Flush(HAL* apThis)
{
	unsigned __int64 r0 = apThis->V64();
	Scaleform_Render_RenderQueueProcessor_Flush(r0);
}
}   // namespace ns_Scaleform_Render_HAL_Flush

// @f4 0x142332fb0  Scaleform/render/Render_HAL.cpp:655
struct Scaleform_Render_HAL_GetDefaultRenderTarget_Struct
{
    uint8_t unk00[0x278];
    uint64_t unk278;
    uint64_t unk280;
};

extern "C" void* Scaleform_Render_HAL_GetDefaultRenderTarget(Scaleform_Render_HAL_GetDefaultRenderTarget_Struct* self)
{
    if (self->unk280 == 0)
    {
        return nullptr;
    }

    void** ptr = (void**)self->unk278;
    return *ptr;
}

// @f4 0x142332fd0  Scaleform/render/Render_HAL.cpp:1328
namespace ns_Scaleform_Render_HAL_GetEvent {
struct RenderEvent
{
    const void* dispatch;
};

extern RenderEvent defaultEvent;
extern uint32_t S2_Render_HAL;
extern const void* const Scaleform_Render_RenderEvent_vftable[];
void atexit_Scaleform_Render_HAL_GetEvent_defaultEvent();
int atexit_atonexit(void (*cleanup)());

RenderEvent* Scaleform_Render_HAL_GetEvent()
{
    const uint32_t initialized = 1;
    if (!(S2_Render_HAL & initialized))
    {
        S2_Render_HAL |= initialized;
        defaultEvent.dispatch = Scaleform_Render_RenderEvent_vftable;
        atexit_atonexit(atexit_Scaleform_Render_HAL_GetEvent_defaultEvent);
    }
    return &defaultEvent;
}
}   // namespace ns_Scaleform_Render_HAL_GetEvent

// @f4 0x142333010  Scaleform/render/Render_HAL.cpp:288
struct Obj { char m_pad[1]; };
Obj* Scaleform_Render_MatrixState_GetFullViewportMatrix(Obj* self) { return (Obj*)(self + 0x2a0); }

// @f4 0x142333020  Scaleform/render/Render_Primitive.h:889
namespace ns_Scaleform_Render_RenderQueueItem_GetInterface {
struct RenderQueueItem
{
    uint64_t pImpl; // 0x00
    uint64_t GetInterface() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t RenderQueueItem::GetInterface() const
{
    return pImpl;
}
}   // namespace ns_Scaleform_Render_RenderQueueItem_GetInterface

// @f4 0x142333030  Scaleform/render/render_events.h:72
// Always false (a trivial override).
bool Scaleform_Render_RenderEvent_GetListenerStatus()
{
    return false;
}

// @f4 0x142333040  Scaleform/render/Render_Primitive.h:1245
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNode
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
};

void* Scaleform_Render_MaskPrimitive_GetMaskAreaMatrices(LinkedNode* node)
{
    return node->unk18;
}

// @f4 0x142333050  Scaleform/render/Render_Primitive.h:1244
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeC
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
    void* unk20;  // 0x20
};

void* Scaleform_Render_MaskPrimitive_GetMaskCount(LinkedNodeC* node)
{
    return node->unk20;
}

// @f4 0x142333060  Scaleform/render/Render_HAL.h:110
namespace ns_Scaleform_Render_StereoImplBase_GetParams {
struct StereoImplBase {
    void* f00;
    void* f08;
    char value10;
};

void* Scaleform_Render_StereoImplBase_GetParams(StereoImplBase* self) {
    return &self->value10;
}
}   // namespace ns_Scaleform_Render_StereoImplBase_GetParams

// @f4 0x142333070  Scaleform/render/Render_HAL.h:610
namespace ns_Scaleform_Render_HAL_GetProfiler {
struct HAL {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char value30;
    void* GetProfiler();
};

void* HAL::GetProfiler() {
    return &value30;
}
}   // namespace ns_Scaleform_Render_HAL_GetProfiler

// @f4 0x142333080  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_FilterStackEntry {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize_FilterStackEntry(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_FilterStackEntry

// @f4 0x142333090  Scaleform/kernel/sf_array.h:451
// Node of the singly linked list this getter walks.
struct LinkedNodeF {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* Scaleform_ArrayBase_GetSize_MaskStackEntry(LinkedNodeF* node)
{
    return node->next;
}

// @f4 0x1423330a0  Scaleform/kernel/sf_array.h:451
// Node of the singly linked list this getter walks.
struct LinkedNodeG {
    uint64_t unk00;  // 0x00
    void*    next;   // 0x08
};

void* Scaleform_ArrayBase_GetSize_Matrix3x4(LinkedNodeG* node)
{
    return node->next;
}

// @f4 0x1423330b0  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_Matrix4x4 {
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize_Matrix4x4(Getter* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Matrix4x4

// @f4 0x1423330c0  Scaleform/kernel/sf_array.h:451
// src: reasoned from layout — trivial getter returning the 8-byte field at offset 8
// (an object's link/owner pointer); neighbouring trivial getters share this shape.
struct Link8 {
    uint64_t reserved;
    void*    link;   // offset 8
};

void* getLink8(Link8* self) {
    return self->link;
}

// @f4 0x1423330d0  Scaleform/render/Render_HAL.cpp:1317
struct Scaleform_Render_HAL_GetStats_Struct {
    uint64_t unk00[9];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void Scaleform_Render_HAL_GetStats(Scaleform_Render_HAL_GetStats_Struct* self, uint32_t* out, uint8_t clear)
{
    out[0] = self->unk48;
    out[1] = self->unk4c;
    out[2] = self->unk50;
    out[3] = self->unk54;
    out[4] = self->unk58;
    out[5] = self->unk5c;
    if (clear != 0) {
        *reinterpret_cast<uint64_t*>(&self->unk58) = 0;
        *reinterpret_cast<uint64_t*>(&self->unk50) = 0;
        *reinterpret_cast<uint64_t*>(&self->unk48) = 0;
    }
}

// @f4 0x142333400  Scaleform/render/Render_HAL.cpp:300
namespace ns_Scaleform_Render_MatrixState_GetUVP_Rect {
struct MatrixState {
    void** vtable;
    uint8_t unk08[0x1c8];
    uint32_t field1d0;
    uint32_t field1d4;
    uint32_t field1d8;
    uint32_t field1dc;
    uint8_t unk1e0[0xa0];
    uint8_t field280;
};

struct Arg {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" MatrixState* Scaleform_Render_MatrixState_GetUVP_Rect(MatrixState* self, Arg* viewRect)
{
    uint32_t r9d = viewRect->a;
    if (r9d != self->field1d0
        || viewRect->c != self->field1d8
        || viewRect->b != self->field1d4
        || viewRect->d != self->field1dc) {
        uint32_t dd = viewRect->d;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t cc = viewRect->c;
        uint32_t bb = viewRect->b;
        self->field1d0 = r9d;
        self->field1d4 = bb;
        self->field1d8 = cc;
        self->field1dc = dd;
        self->field280 = 1;
    }
    void** vt = self->vtable;
    typedef void (*Fn)(MatrixState*);
    Fn fn = reinterpret_cast<Fn>(vt[9]);
    fn(self);
    return reinterpret_cast<MatrixState*>(reinterpret_cast<uint8_t*>(self) + 0x200);
}
}   // namespace ns_Scaleform_Render_MatrixState_GetUVP_Rect

// @f4 0x142333480  Scaleform/render/Render_HAL.cpp:294
namespace ns_Scaleform_Render_MatrixState_GetUVP_Render_HAL {
class MatrixState;

struct Member200_Object
{
	char data[0x8];
};

class MatrixState
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	char pad08[0x1f8];
	Member200_Object k200;
public:
    void* GetUVP();
};

void* MatrixState::GetUVP()
{
	V9();
	return &k200;
}
}   // namespace ns_Scaleform_Render_MatrixState_GetUVP_Render_HAL

// @f4 0x142333520  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_UserDataState {
uint64_t Scaleform_ArrayData_Resize_UserDataState(uint64_t, uint64_t);

uint64_t Scaleform_ArrayBase_Pop_UserDataState(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (value1 * 8) - 0x8);
    Scaleform_ArrayData_Resize_UserDataState(self, (value1 - 1));
    return value3;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_UserDataState

// @f4 0x142333550  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_HAL {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(void* self, void* a, uint64_t b);

struct Entry {
    void* unk00;
    void* unk08;
};

struct EntryArray {
    Entry* data;
    uint64_t size;
};

extern "C" Entry* Scaleform_ArrayBase_Pop_HAL(EntryArray* self, Entry* out)
{
    Entry* slot = reinterpret_cast<Entry*>(
        reinterpret_cast<uint8_t*>(self->data) + (self->size << 4)) - 1;

    if (slot->unk00 != nullptr) {
        Scaleform_RefCountImpl_AddRef(slot->unk00);
    }
    out->unk00 = slot->unk00;

    if (slot->unk08 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(slot->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(slot->unk08);
    }
    out->unk08 = slot->unk08;

    uint64_t oldSize = self->size;
    uint64_t newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(self, self, newSize);

    if (newSize > oldSize) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (oldSize << 4);
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<void**>(p) = nullptr;
                    *reinterpret_cast<void**>(p + 8) = nullptr;
                }
                p += 0x10;
                --count;
            } while (count != 0);
        }
    }

    return out;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_HAL

// @f4 0x142333610  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_FilterStackEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(void* a, void* b, uint64_t count);

struct Cls {
    uint64_t* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_PopBack_FilterStackEntry(Cls* self, uint64_t index)
{
    uint64_t oldSize = self->size;
    uint64_t count = oldSize - index;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(self, self, count);
    if (count > oldSize) {
        uint64_t* p = self->data + oldSize * 2;
        count -= oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--count);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_FilterStackEntry

// @f4 0x142333af0  Scaleform/render/Render_HAL.cpp:1399
namespace ns_Scaleform_Render_HAL_PopProj3D {
namespace Scaleform
{

template <int SID, int Granularity, int NeverShrink>
struct ArrayConstPolicy
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void Resize(size_t newSize);
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }
};

template <class T>
class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

namespace Render
{

template <class T>
class Matrix4x4
{
public:
    T M[4][4];

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                M[i][j] = other.M[i][j];
            }
        }
        return *this;
    }
};

struct MatrixState
{
    uint8_t unk00[0x60];
    Matrix4x4<float> Proj3D;
    uint8_t unkA0[0x1e0];
    bool Proj3DChanged;

    void SetProj3D(const Matrix4x4<float>& m)
    {
        Proj3D = m;
    }
};

}
}

extern Scaleform::Render::Matrix4x4<float> Scaleform_Render_Matrix4x4_float_Identity;

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    void PopProj3D();

    uint8_t unk00[0x28];
    Ptr<MatrixState> Matrices;
    uint8_t unk30[0x1d8];
    ArrayLH<Matrix4x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ProjectionMatrix3DStack;
};

// src: PC_PDB_2019 0x142333af0
void HAL::PopProj3D()
{
    ProjectionMatrix3DStack.PopBack();
    Matrices->SetProj3D(ProjectionMatrix3DStack.GetSize()
        ? ProjectionMatrix3DStack.Back()
        : Scaleform_Render_Matrix4x4_float_Identity);
    Matrices->Proj3DChanged = true;
}

}
}
}   // namespace ns_Scaleform_Render_HAL_PopProj3D

// @f4 0x142333be0  Scaleform/render/Render_HAL.cpp:1441
// The list at 0x2d8 (count at +0x08).
struct Scaleform_Render_HAL_PopUserData_List
{
    void Scaleform_ArrayData_Resize_UserDataState(uint64_t index); // removes an entry
    uint64_t unk00;
    uint64_t count; // 0x08
};

// Reasoned: removes the last entry of the list at 0x2d8.
struct Scaleform_Render_HAL_PopUserData_Owner
{
    void Scaleform_Render_HAL_PopUserData();

    uint8_t            unk000[0x2d8];
    Scaleform_Render_HAL_PopUserData_List list; // 0x2d8
};

void Scaleform_Render_HAL_PopUserData_Owner::Scaleform_Render_HAL_PopUserData()
{
    Scaleform_Render_HAL_PopUserData_List& l = list;
    l.Scaleform_ArrayData_Resize_UserDataState(l.count - 1);
}

// @f4 0x142333c00  Scaleform/render/Render_HAL.cpp:1392
namespace ns_Scaleform_Render_HAL_PopView3D {
namespace Scaleform
{

template <int SID, int Size, int Shrink>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <typename T, int SID>
struct AllocatorLH
{
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData
{
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Resize(size_t newSize);
};

template <typename T, int SID, typename SizePolicy>
class ArrayLH
{
public:
    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;

    size_t GetSize() const { return Data.Size; }
    void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }
    const T& Back() const { return Data.Data[Data.Size - 1]; }
};

namespace Render
{

template <typename T>
class Matrix3x4
{
public:
    T M[3][4];
};

extern const Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

class MatrixState
{
public:
    uint8_t unk00[0x30];
    Matrix3x4<float> View3D;
    uint8_t unk60[0x280 - 0x60];
    bool UVPOChanged;

    void SetView3D(const Matrix3x4<float>& m) { View3D = m; }
};

class HAL
{
public:
    uint8_t unk00[0x28];
    MatrixState* Matrices;
    uint8_t unk30[0x1f0 - 0x30];
    ArrayLH<Matrix3x4<float>, 2, ArrayConstPolicy<0, 8, 1> > ViewMatrix3DStack;

    void PopView3D();
};

// src: PC_PDB_2019 0x142333c00
void HAL::PopView3D()
{
    ViewMatrix3DStack.PopBack();
    const Matrix3x4<float>& mat = ViewMatrix3DStack.GetSize()
        ? ViewMatrix3DStack.Back()
        : Scaleform_Render_Matrix3x4_float_Identity;
    Matrices->SetView3D(mat);
    Matrices->UVPOChanged = true;
}

}
}
}   // namespace ns_Scaleform_Render_HAL_PopView3D

// @f4 0x142333cc0  Scaleform/render/Render_HAL.cpp:1161
namespace ns_Scaleform_Render_HAL_PrepareCacheable {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp, HAL::PrepareCacheable
// src: PC_PDB_2019 0x142333cc0

namespace Scaleform { namespace Render {

typedef size_t UPInt;

struct RenderTargetData {
    char pad[0x18];
    UPInt CacheID;
};

enum RenderTargetStatus { RTS_Available, RTS_InUse, RTS_Unresolved, RTS_Lost };
enum RenderTargetUse { RTUse_Unused, RTUse_InUse };

class RenderTarget {
public:
    virtual ~RenderTarget() {}
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual RenderTargetStatus GetStatus() const;
    virtual void SetInUse(RenderTargetUse inUse);
    char pad[0x20 - 8];
    RenderTargetData* pRenderTargetData;
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
};

class CacheablePrimitive {
public:
    enum CacheState { Cache_Uncached, Cache_PreTarget, Cache_Target, Cache_Count };
    static const unsigned MaximumCachedResults = 2;
    char pad[0x18];
    CacheState Caching;
    CacheState GetCacheState() const { return Caching; }
    void GetCacheResults(RenderTarget** presults, unsigned resultCount);
    void SetCacheResults(CacheState state, RenderTarget** presults, unsigned resultCount);
};

class RenderQueueProcessor {
public:
    enum QueuePrepareFilter { QPF_All, QPF_CacheableOnly };
    char pad[0x2c];
    QueuePrepareFilter PrepareFilter;
    void SetQueuePrepareFilter(QueuePrepareFilter f) { PrepareFilter = f; }
};

class HALBase {
public:
    virtual ~HALBase();
    virtual void hv1();
    virtual void hv2();
    virtual void hv3();
    virtual void hv4();
    virtual void hv5();
    virtual void hv6();
    virtual void hv7();
    virtual void hv8();
    virtual void hv9();
    virtual void hv10();
    virtual void hv11();
    virtual void hv12();
    virtual void hv13();
    virtual void hv14();
    virtual void hv15();
    virtual void hv16();
    virtual void hv17();
    virtual void hv18();
    virtual void hv19();
    virtual void hv20();
    virtual void hv21();
    virtual void hv22();
    virtual void hv23();
    virtual void hv24();
    virtual void hv25();
    virtual void hv26();
    virtual void hv27();
    virtual void hv28();
    virtual void hv29();
    virtual void hv30();
    virtual void hv31();
    virtual void hv32();
    virtual void hv33();
    virtual void hv34();
    virtual void hv35();
    virtual void hv36();
    virtual void hv37();
    virtual void hv38();
    virtual void hv39();
    virtual void hv40();
    virtual void hv41();
    virtual void hv42();
    virtual void hv43();
    virtual void hv44();
    virtual void hv45();
    virtual void hv46();
    virtual void hv47();
    virtual void hv48();
    virtual void hv49();
    virtual void hv50();
    virtual void hv51();
    virtual void hv52();
    virtual void hv53();
    virtual void hv54();
    virtual void hv55();
    virtual void hv56();
    virtual void hv57();
    virtual void hv58();
    virtual void hv59();
    virtual void hv60();
    virtual void hv61();
    virtual void hv62();
    virtual void hv63();
    virtual RenderQueueProcessor& GetRQProcessor();
};

class HAL : public HALBase {
public:
    enum HALStateFlags { HS_InDisplay = 0x00008 };
    enum DisplayPass { Display_All, Display_Prepass, Display_Final };
    long long RefCountBase;
    unsigned    HALState;
    DisplayPass CurrentPass;
    char pad[0x2ac - 0x18 - 0];
    int CacheablePrepIndex;

    virtual void PrepareCacheable(CacheablePrimitive* prim, bool unprepare);
};

void HAL::PrepareCacheable(CacheablePrimitive* prim, bool unprepare)
{
    if ((HALState & HS_InDisplay) != HS_InDisplay)
        return;

    if ( prim->GetCacheState() != CacheablePrimitive::Cache_Uncached || unprepare)
    {
        if ( !unprepare )
        {
            RenderTarget* results[CacheablePrimitive::MaximumCachedResults];
            prim->GetCacheResults(results, CacheablePrimitive::MaximumCachedResults);

            bool validCache = true;
            for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
            {
                if ( !results[cr] )
                {
                    validCache = (cr != 0);
                    break;
                }

                if ( results[cr]->GetStatus() == RTS_Lost || results[cr]->GetStatus() == RTS_Unresolved ||
                    results[cr]->GetRenderTargetData()->CacheID != reinterpret_cast<UPInt>(prim) )
                {
                    validCache = false;
                    break;
                }
            }

            CacheablePrepIndex++;

            if (!validCache)
            {
                prim->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);
                return;
            }

            if (CacheablePrepIndex == 0)
            {
                for ( unsigned cr = 0; cr < CacheablePrimitive::MaximumCachedResults; ++cr )
                {
                    if ( results[cr] )
                        results[cr]->SetInUse(RTUse_InUse);
                }
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);
            }
        }
        else if ( CacheablePrepIndex >= 0 )
        {
            if (CacheablePrepIndex == 0 && CurrentPass != Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
            else if (CacheablePrepIndex == 0 && CurrentPass == Display_Prepass)
                GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_CacheableOnly);

            --CacheablePrepIndex;
        }
    }
    else if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached)
    {
        if (CurrentPass == Display_Prepass)
        {
            GetRQProcessor().SetQueuePrepareFilter(RenderQueueProcessor::QPF_All);
        }

        if (!unprepare && CacheablePrepIndex >= 0)
            CacheablePrepIndex++;
    }
}

}}
}   // namespace ns_Scaleform_Render_HAL_PrepareCacheable

// @f4 0x142333ea0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_FilterStackEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(void* self, void* array, uint64_t count);
extern "C" void Scaleform_RefCountImpl_AddRef(void* pointer);

// A reference counted object whose AddRef is the second virtual function.
// src: reasoned name
struct RenderBuffer {
    virtual void Destroy(uint32_t flags);  // slot 0
    virtual void AddRef();                 // slot 1
};

// One element: a plain pointer and a counted pointer.
// src: reasoned name
struct Item {
    void* first;      // +0x00
    RenderBuffer* second;  // +0x08
};

// A counted array of items.
// src: reasoned name
struct Container {
    Item* data;      // +0x00
    uint64_t count;  // +0x08
};

// Grows the array by one element and fills it from the source pair.
// src: reasoned name
void AppendItem(Container* self, const Item* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(self, self, self->count + 1);
    Item* slot = &self->data[self->count - 1];
    if (slot != NULL) {
        if (val->first)
            Scaleform_RefCountImpl_AddRef(val->first);
        slot->first = val->first;
        if (val->second)
            val->second->AddRef();
        slot->second = val->second;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_FilterStackEntry

// @f4 0x142333f30  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_UserDataState {
void Scaleform_ArrayDataBase_Reserve_UserDataState(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_UserDataState(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_UserDataState(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack_UserDataState(GrowableArray* array, void** val)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_UserDataState

// @f4 0x142333fb0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_FilterStackEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(void* self, void* a, uint64_t b);
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
};

struct FilterStackEntry {
    void* ptr00;
    void* ptr08;
};

extern "C" void Scaleform_ArrayData_PushBack_FilterStackEntry(Cls* self, FilterStackEntry* val)
{
    uint64_t r8 = self->unk08 + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(self, self, r8);
    uint64_t count = self->unk08;
    uint8_t* base = static_cast<uint8_t*>(reinterpret_cast<void*>(self->unk00));
    FilterStackEntry* dst = reinterpret_cast<FilterStackEntry*>(base - 0x10 + (count << 4));
    if (dst != nullptr) {
        void* p0 = val->ptr00;
        if (p0 != nullptr) {
            Scaleform_RefCountImpl_AddRef(p0);
        }
        dst->ptr00 = val->ptr00;
        void* p1 = val->ptr08;
        if (p1 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p1);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p1);
        }
        dst->ptr08 = val->ptr08;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_FilterStackEntry

// @f4 0x142334020  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Matrix3x4 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334020
template <>
void ArrayData<Scaleform::Render::Matrix3x4<float>, AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::PushBack(Scaleform::Render::Matrix3x4<float> const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Matrix3x4

// @f4 0x1423340e0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Matrix4x4 {
// src: reasoned name unknown; kept as the placeholder.

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4 {
public:
    Matrix4x4(const Matrix4x4& m)
    {
        M[0] = m.M[0];
        M[1] = m.M[1];
        M[2] = m.M[2];
        M[3] = m.M[3];
        M[4] = m.M[4];
        M[5] = m.M[5];
        M[6] = m.M[6];
        M[7] = m.M[7];
        M[8] = m.M[8];
        M[9] = m.M[9];
        M[10] = m.M[10];
        M[11] = m.M[11];
        M[12] = m.M[12];
        M[13] = m.M[13];
        M[14] = m.M[14];
        M[15] = m.M[15];
    }
    T M[16];
};

}

template <class T, int SID>
struct AllocatorLH {};

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void Reserve(const void* pheapAddr, size_t newCapacity);

    // Grows or shrinks the element count without constructing anything.
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

typedef Render::Matrix4x4<float> Matrix;
typedef ArrayDataBase<Matrix, AllocatorLH<Matrix, 2>, ArrayConstPolicy<0, 8, true> > MatrixArrayBase;

// A Scaleform array of 4x4 matrices.
class MatrixArray : public MatrixArrayBase {
public:
    void Scaleform_ArrayData_PushBack_Matrix4x4(const Matrix& val);
};

// Appends a copy of the matrix, growing the storage by a quarter when it is full.
void MatrixArray::Scaleform_ArrayData_PushBack_Matrix4x4(const Matrix& val)
{
    ResizeNoConstruct(this, Size + 1);
    ::new (Data + Size - 1) Matrix(val);
}

}
}   // namespace ns_Scaleform_ArrayData_PushBack_Matrix4x4

// @f4 0x1423348a0  Scaleform/render/Render_HAL.cpp:1385
uint64_t Scaleform_ArrayData_PushBack_Matrix4x4(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_HAL_PushProj3D(uint64_t self, uint64_t m)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(m);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x60) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(m + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x64) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(m + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x68) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(m + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x6c) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(m + 0x10);
    *reinterpret_cast<uint32_t*>(value2 + 0x70) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(m + 0x14);
    *reinterpret_cast<uint32_t*>(value2 + 0x74) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(m + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x78) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(m + 0x1c);
    *reinterpret_cast<uint32_t*>(value2 + 0x7c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(m + 0x20);
    *reinterpret_cast<uint32_t*>(value2 + 0x80) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(m + 0x24);
    *reinterpret_cast<uint32_t*>(value2 + 0x84) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(m + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x88) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(m + 0x2c);
    *reinterpret_cast<uint32_t*>(value2 + 0x8c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(m + 0x30);
    *reinterpret_cast<uint32_t*>(value2 + 0x90) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(m + 0x34);
    *reinterpret_cast<uint32_t*>(value2 + 0x94) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(m + 0x38);
    *reinterpret_cast<uint32_t*>(value2 + 0x98) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(m + 0x3c);
    *reinterpret_cast<uint32_t*>(value2 + 0x9c) = value32;
    const uint64_t value34 = *reinterpret_cast<const uint64_t*>((self + 0x208) - 0x1e0);
    *reinterpret_cast<uint8_t*>(value34 + 0x280) = 1;
    return Scaleform_ArrayData_PushBack_Matrix4x4((self + 0x208), m, value2);
}

// @f4 0x142334950  Scaleform/render/Render_HAL.cpp:1436
namespace ns_Scaleform_Render_HAL_PushUserData {
struct PtrBuffer
{
    void** data;                // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Scaleform_ArrayDataBase_Reserve_UserDataState(void* arg, uint64_t newCapacity);
    void Resize(uint64_t newSize);
};

void PtrBuffer::Resize(uint64_t newSize)
{
    if (newSize < size)
    {
        if (newSize >= (capacity >> 1))
            return;
        Scaleform_ArrayDataBase_Reserve_UserDataState(this, newSize);
    }
    else
    {
        if (newSize <= capacity)
            return;
        Scaleform_ArrayDataBase_Reserve_UserDataState(this, newSize + (newSize >> 2));
    }
}

struct HAL
{
    char pad00[0x2d8];
    PtrBuffer items;  // 0x2d8
};

void Scaleform_Render_HAL_PushUserData(HAL* self, void* value)
{
    PtrBuffer* buffer = &self->items;
    uint64_t newSize = buffer->size + 1;
    buffer->Resize(newSize);
    buffer->size = newSize;
    void** slot = buffer->data + (newSize - 1);
    if (slot)
        *slot = value;
}
}   // namespace ns_Scaleform_Render_HAL_PushUserData

// @f4 0x1423349d0  Scaleform/render/Render_HAL.cpp:1377
namespace ns_Scaleform_Render_HAL_PushView3D {
struct SourceData
{
    uint32_t values[12];
};

struct MatrixState
{
    uint8_t unk00[0x30];
    uint32_t values[12];
    uint8_t unk60[0x220];
    uint8_t flag280;
};

struct HAL
{
    uint8_t unk000[0x28];
    MatrixState* target;
    uint8_t unk030[0x1c0];
    void* unk1f0;
    void PushView3D(SourceData* source);
};

void Scaleform_ArrayData_PushBack_Matrix3x4(void* arg);

void HAL::PushView3D(SourceData* m)
{
    MatrixState* target = this->target;
    target->values[0] = m->values[0];
    target->values[1] = m->values[1];
    target->values[2] = m->values[2];
    target->values[3] = m->values[3];
    target->values[4] = m->values[4];
    target->values[5] = m->values[5];
    target->values[6] = m->values[6];
    target->values[7] = m->values[7];
    target->values[8] = m->values[8];
    target->values[9] = m->values[9];
    target->values[10] = m->values[10];
    target->values[11] = m->values[11];

    void* other = *(void**)((char*)this + 0x28);
    ((MatrixState*)other)->flag280 = 1;

    Scaleform_ArrayData_PushBack_Matrix3x4(&unk1f0);
}
}   // namespace ns_Scaleform_Render_HAL_PushView3D

// @f4 0x142334a50  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_UserDataState {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class UserDataState
{
public:
    struct Data;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334a50
template <>
void ArrayDataBase<const Scaleform::Render::UserDataState::Data*, AllocatorLH<const Scaleform::Render::UserDataState::Data*, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<const Scaleform::Render::UserDataState::Data*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (const Scaleform::Render::UserDataState::Data**)Allocator::Realloc(Data, sizeof(const Scaleform::Render::UserDataState::Data*) * newCapacity);
        } else {
            Data = (const Scaleform::Render::UserDataState::Data**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::Render::UserDataState::Data*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_UserDataState

// @f4 0x142334b00  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FilterStackEntry {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class FilterPrimitive;

class RenderTarget;

class HAL
{
public:
    struct FilterStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::FilterPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334b00
template <>
void ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::HAL::FilterStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::FilterStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::FilterStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::FilterStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FilterStackEntry

// @f4 0x142334bb0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_MaskStackEntry {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace Render { namespace HAL { struct MaskStackEntry { char data[32]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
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

	// src: PC_PDB_2019 0x142334bb0
	template <>
	void ArrayDataBase<Render::HAL::MaskStackEntry, AllocatorLH<Render::HAL::MaskStackEntry, 2>, ArrayConstPolicy<0, 8, 1> >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::HAL::MaskStackEntry, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::HAL::MaskStackEntry*)Alloc::Realloc(Data, sizeof(Render::HAL::MaskStackEntry) * capacity);
			else
				Data = (Render::HAL::MaskStackEntry*)Alloc::Alloc(pheapAddr, sizeof(Render::HAL::MaskStackEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_MaskStackEntry

// @f4 0x142334c60  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix3x4 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334c60
template <>
void ArrayDataBase<Scaleform::Render::Matrix3x4<float>, AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Matrix3x4<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Matrix3x4<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Matrix3x4<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Matrix3x4<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix3x4

// @f4 0x142334d10  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix4x4 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334d10
template <>
void ArrayDataBase<Scaleform::Render::Matrix4x4<float>, AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Matrix4x4<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Matrix4x4<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Matrix4x4<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Matrix4x4<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix4x4

// @f4 0x142334dd0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_UserDataState {
extern "C" void Scaleform_ArrayDataBase_Reserve_UserDataState(void* self, void* param_rdx, uint64_t param_r8);

struct Scaleform_ArrayData_Resize_UserDataState_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_UserDataState(Scaleform_ArrayData_Resize_UserDataState_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_UserDataState(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve_UserDataState(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_UserDataState

// @f4 0x142334e50  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_FilterStackEntry {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(void* self, void* param_rdx, void* param_r8);

struct Scaleform_ArrayData_Resize_FontDesc_Struct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void Scaleform_ArrayData_Resize_FilterStackEntry(Scaleform_ArrayData_Resize_FontDesc_Struct* self, uint64_t newSize)
{
    uint64_t oldSize = self->unk08;
    Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry(self, self, (void*)newSize);
    if (newSize > oldSize)
    {
        uint64_t* p = (uint64_t*)(self->unk00 + (oldSize << 4));
        uint64_t n = newSize - oldSize;
        if (n != 0)
        {
            do
            {
                if (p != nullptr)
                {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--n);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_FilterStackEntry

// @f4 0x142334ec0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_MaskStackEntry {
// Scaleform array storage (SF_Array.h): resizing an array; new elements are default-constructed.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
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

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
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
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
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
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.Resize(0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class HAL
{
public:
    struct MaskStackEntryPart
    {
        MaskStackEntryPart() : a(0), b(0), c(0), d(0) {}

        unsigned a;   // field names not known
        unsigned b;
        unsigned c;
        unsigned d;
    };

    struct MaskStackEntry
    {
        MaskStackEntry() {}

        Ptr<RefCountNTSImpl> pPrimitive;
        unsigned Unk08;
        MaskStackEntryPart Part;
        unsigned Unk1C;
    };
};
}

// src: PC_PDB_2019 0x142334ec0
template void ArrayData<Render::HAL::MaskStackEntry, AllocatorLH<Render::HAL::MaskStackEntry, 2>, ArrayConstPolicy<0, 8, 1> >::Resize(UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayData_Resize_MaskStackEntry

// @f4 0x142334f30  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Matrix3x4 {
namespace Scaleform
{
    namespace Render
    {
        struct Matrix3x4
        {
            float m[12];
        };
    }

    template<class T, unsigned int N>
    struct AllocatorLH;

    template<unsigned int A, unsigned int B, unsigned int C>
    struct ArrayConstPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* heap, unsigned __int64 capacity);
        T* m_data;
        unsigned __int64 m_size;
        unsigned __int64 m_capacity;
    };

    template<class T, class A, class P>
    class ArrayData : public ArrayDataBase<T, A, P>
    {
    public:
        void Resize(unsigned __int64 newSize);
    };
}

typedef Scaleform::Render::Matrix3x4 Matrix3x4_f;
typedef Scaleform::AllocatorLH<Matrix3x4_f, 2> AllocatorLH_Matrix3x4_2;
typedef Scaleform::ArrayConstPolicy<0, 8, 1> ArrayConstPolicy_0_8_1;
typedef Scaleform::ArrayData<Matrix3x4_f, AllocatorLH_Matrix3x4_2, ArrayConstPolicy_0_8_1> ArrayData_Matrix3x4;

extern "C" void* memset(void* dest, int value, size_t count);

void Scaleform_ArrayDataBase_Reserve_Matrix3x4(ArrayData_Matrix3x4* obj, const void* heap, unsigned __int64 capacity);

// src: PC_PDB_2019 0x142334f30
void ArrayData_Matrix3x4::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = m_size;
    if (newSize < oldSize)
    {
        unsigned __int64 halfCapacity = m_capacity >> 1;
        if (newSize < halfCapacity)
            Scaleform_ArrayDataBase_Reserve_Matrix3x4(this, this, newSize);
    }
    else
    {
        if (newSize > m_capacity)
            Scaleform_ArrayDataBase_Reserve_Matrix3x4(this, this, newSize + (newSize >> 2));
    }
    m_size = newSize;
    if (newSize > oldSize)
    {
        Matrix3x4_f* dest = m_data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    memset(dest, 0, 0x30);
                    dest->m[0] = 1.0f;
                    dest->m[5] = 1.0f;
                    dest->m[10] = 1.0f;
                }
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Matrix3x4

// @f4 0x142334fe0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Matrix4x4 {
// A 4x4 float matrix that starts out as the identity.
struct Matrix44
{
    float m[4][4];

    Matrix44()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
    }
};

// A growable array of matrices: data, element count, capacity.
struct Matrix44Array
{
    Matrix44* data;
    size_t size;
    size_t capacity;
};

void Scaleform_ArrayDataBase_Reserve_Matrix4x4(Matrix44Array* allocator, Matrix44Array* array, size_t newCapacity);

// Sets the element count, shrinking the storage when it drops below half and growing it by a quarter more than
// needed; new elements start as identity matrices.
void Scaleform_ArrayData_Resize_Matrix4x4(Matrix44Array* array, size_t newSize)
{
    size_t oldSize = array->size;
    if (newSize < oldSize)
    {
        if (newSize < array->capacity >> 1)
            Scaleform_ArrayDataBase_Reserve_Matrix4x4(array, array, newSize);
    }
    else if (newSize > array->capacity)
    {
        Scaleform_ArrayDataBase_Reserve_Matrix4x4(array, array, newSize + (newSize >> 2));
    }
    array->size = newSize;
    if (newSize > oldSize)
    {
        Matrix44* element = array->data + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count)
        {
            new (element) Matrix44();
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Matrix4x4

// @f4 0x142335090  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_UserDataState {
extern "C" void Scaleform_ArrayDataBase_Reserve_UserDataState(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_UserDataState(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_UserDataState(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_UserDataState(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_UserDataState(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_UserDataState

// @f4 0x1423350f0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry {
struct RenderBuffer {
    virtual void Vfunc0();
    virtual void AddRef();
    virtual void Release();
};

struct FilterStackEntry {
    void* pPrimitive;
    RenderBuffer* pRenderTarget;
};

struct EntryArray {
    FilterStackEntry* data;
    uint64_t size;
    uint64_t capacity;

    void Resize(void* allocator, uint64_t newSize);
};

void Scaleform_RefCountImpl_Release(void* buffer);
void Scaleform_ArrayDataBase_Reserve_FilterStackEntry(EntryArray* array, void* allocator, uint64_t newCapacity);

void EntryArray::Resize(void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = size;
    if (newSize < oldSize) {
        uint64_t count = oldSize - newSize;
        FilterStackEntry* entry = data + (count + newSize) - 1;
        for (; count != 0; count--, entry--) {
            if (entry->pRenderTarget != 0)
                entry->pRenderTarget->Release();
            if (entry->pPrimitive != 0)
                Scaleform_RefCountImpl_Release(entry->pPrimitive);
        }
        if (newSize < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_FilterStackEntry(this, pheapAddr, newSize);
        size = newSize;
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_FilterStackEntry(this, pheapAddr, newSize + (newSize >> 2));
        size = newSize;
    } else {
        size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FilterStackEntry

// @f4 0x1423351c0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry {
class RefCounted;
void Scaleform_RefCountImpl_Release(RefCounted* object);

// A 32-byte array element whose first member is a counted reference.
struct MaskStackEntry {
    RefCounted* pPrimitive;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    ~MaskStackEntry() {
        if (pPrimitive) {
            Scaleform_RefCountImpl_Release(pPrimitive);
        }
    }
};

struct CountedEntryArray {
    MaskStackEntry* data;
    size_t size;
    size_t capacity;
};

void Scaleform_ArrayDataBase_Reserve_MaskStackEntry(CountedEntryArray* array, const void* heap, size_t capacity);

// Destroys count entries starting at first, last one first.
inline void DestructArray(MaskStackEntry* first, size_t count) {
    first += count - 1;
    for (size_t i = 0; i < count; ++i, --first) {
        first->~MaskStackEntry();
    }
}

// Resizes the array without constructing new entries: shrinking destroys the tail (and gives memory back
// when less than half is used), growing past the capacity reserves a quarter extra.
void Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry(CountedEntryArray* array, const void* pheapAddr, size_t newSize) {
    size_t oldSize = array->size;
    if (newSize < oldSize) {
        DestructArray(array->data + newSize, oldSize - newSize);
        if (newSize < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_MaskStackEntry(array, pheapAddr, newSize);
        }
    } else if (newSize > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_MaskStackEntry(array, pheapAddr, newSize + (newSize >> 2));
    }
    array->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry

// @f4 0x142335280  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix3x4 {
// Array header layout.  src: PDB 1.10.155
struct ArrayConstPolicy
{
    unsigned __int64 Capacity;
};

struct ScaleformArrayDataBase
{
    void* Data;
    unsigned __int64 Size;
    ArrayConstPolicy Policy;
};

// src: PDB 1.10.155
// Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>,
//   Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>,2>,
//   Scaleform::ArrayConstPolicy<0,8,1> >::ResizeNoConstruct
void Scaleform_ArrayDataBase_Reserve_Matrix3x4(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize);

// Resizes the array without constructing the new elements. When the backing
// block must change, grow the request by a quarter before reserving it.
void Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix3x4(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = newSize;
    if (newSize < array->Size)
    {
        if (oldSize < array->Policy.Capacity >> 1)
        {
            ScaleformArrayDataBase* self = array;
            Scaleform_ArrayDataBase_Reserve_Matrix3x4(array, pheapAddr, newSize);
            self->Size = oldSize;
            return;
        }
        array->Size = oldSize;
        return;
    }
    if (oldSize <= array->Policy.Capacity)
    {
        array->Size = oldSize;
        return;
    }
    newSize += newSize >> 2;
    ScaleformArrayDataBase* self = array;
    Scaleform_ArrayDataBase_Reserve_Matrix3x4(array, pheapAddr, newSize);
    self->Size = oldSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix3x4

// @f4 0x1423352e0  Scaleform/kernel/sf_array.h:176
struct BufferAllocator;

struct ResizableBuffer {
    void* data;
    size_t size;
    size_t capacity;

    void Scaleform_ArrayDataBase_Reserve_Matrix4x4(BufferAllocator* allocator, size_t newCapacity);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix4x4(BufferAllocator* allocator, size_t newSize);
};

void ResizableBuffer::Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix4x4(BufferAllocator* allocator, size_t newSize) {
    if (newSize < size) {
        if (newSize < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_Matrix4x4(allocator, newSize);
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_Matrix4x4(allocator, newSize + newSize / 4);
    }
    size = newSize;
}

// @f4 0x142335340  Scaleform/render/Render_Matrix4x4.h:994
namespace ns_Scaleform_Render_Matrix4x4_float_Scaling {
extern "C" void* memset_2(void* dest, int value, size_t count);

struct Cls {
    float f00;
    uint8_t unk04[0x10];
    float f14;
    uint8_t unk18[0x10];
    float f28;
    uint8_t unk2c[0x10];
    float f3c;
};

extern "C" Cls* Scaleform_Render_Matrix4x4_float_Scaling(Cls* self, float sX, float sY, float sZ)
{
    memset_2(self, 0, 0x40);
    self->f00 = sX;
    self->f14 = sY;
    self->f28 = sZ;
    self->f3c = 1.0f;
    return self;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_Scaling

// @f4 0x1423353c0  Scaleform/render/Render_HAL.cpp:74
namespace ns_Scaleform_Render_MatrixState_SetOrientation {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423353c0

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
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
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
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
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
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
     void     SetIdentity();
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = 0;
    M[0][3] = v2_Tx;
    M[1][0] = v3_Shy;
    M[1][1] = v4_Sy;
    M[1][2] = 0;
    M[1][3] = v5_Ty;
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
    };
    typedef Matrix3x4<float> Matrix3F;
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
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
};
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    bool                OrientationSet;
    virtual Viewport    SetOrientation(const Viewport& vp);
};
}}
namespace Scaleform { namespace Render {
Viewport MatrixState::SetOrientation(const Viewport& vp)
{
    OrientationSet = 0;
    UVPOChanged = 1;
    switch (vp.Flags & Viewport::View_Orientation_Mask)
    {
    case Viewport::View_Orientation_Normal:
        Orient2D.SetIdentity();
        Orient3D.SetIdentity();
        break;
    case Viewport::View_Orientation_R90:
    case Viewport::View_Orientation_L90:
        {
            OrientationSet = 1;
            float flipm = ((vp.Flags & Viewport::View_Orientation_Mask) == Viewport::View_Orientation_L90 ? -1.0f : 1.0f);
            Orient2D.SetMatrix(0, -flipm, flipm < 0 ? 0 : (float)vp.BufferWidth,
                               flipm, 0,  flipm < 0 ? (float)vp.BufferHeight : 0);
            Orient3D.M[0][0] = 0;
            Orient3D.M[0][1] = flipm;
            Orient3D.M[1][1] = 0;
            Orient3D.M[1][0] = -flipm;
        }
        break;
    }
    UserView = View2D * (User * Orient2D);
    Viewport viewport;
    PointF tl = Orient2D.Transform(PointF((float)vp.Left, (float)vp.Top));
    PointF br = Orient2D.Transform(PointF(float(vp.Left+vp.Width), float(vp.Top+vp.Height)));
    viewport.Flags = vp.Flags;
    viewport.Left = (int)ceilf(Alg::Min(tl.x, br.x));
    viewport.Top = (int)ceilf(Alg::Min(tl.y, br.y));
    viewport.Width = (int)ceilf(fabsf(tl.x - br.x));
    viewport.Height = (int)ceilf(fabsf(tl.y - br.y));
    if (viewport.Flags & Viewport::View_UseScissorRect)
    {
        PointF sctl = Orient2D.Transform(PointF((float)vp.ScissorLeft, (float)vp.ScissorTop));
        PointF scbr = Orient2D.Transform(PointF(float(vp.ScissorLeft+vp.ScissorWidth),
                                                float(vp.ScissorTop+vp.ScissorHeight)));
        viewport.Flags = vp.Flags;
        viewport.ScissorLeft = (int)ceilf(Alg::Min(sctl.x, scbr.x));
        viewport.ScissorTop = (int)ceilf(Alg::Min(sctl.y, scbr.y));
        viewport.ScissorWidth = (int)ceilf(fabsf(sctl.x - scbr.x));
        viewport.ScissorHeight = (int)ceilf(fabsf(sctl.y - scbr.y));
    }
    viewport.BufferWidth = vp.BufferWidth;
    viewport.BufferHeight = vp.BufferHeight;
    return viewport;
}
}}
}   // namespace ns_Scaleform_Render_MatrixState_SetOrientation

// @f4 0x142335870  Scaleform/render/Render_HAL.h:109
namespace ns_Scaleform_Render_StereoImplBase_SetParams {
struct StereoParams
{
    uint32_t v[5];
};

struct StereoImplBase
{
    void Scaleform_Render_StereoImplBase_SetParams(const StereoParams* source);

    char pad00[0x10];
    uint32_t S3DParams_DisplayWidthCm;     // 0x10
    uint32_t S3DParams_Distortion;     // 0x14
    uint32_t S3DParams_DisplayDiagInches;     // 0x18
    uint32_t S3DParams_DisplayAspectRatio;     // 0x1c
    uint32_t S3DParams_EyeSeparationCm;     // 0x20
};

void StereoImplBase::Scaleform_Render_StereoImplBase_SetParams(const StereoParams* p)
{
    S3DParams_DisplayWidthCm = p->v[0];
    S3DParams_Distortion = p->v[1];
    S3DParams_DisplayDiagInches = p->v[2];
    S3DParams_DisplayAspectRatio = p->v[3];
    S3DParams_EyeSeparationCm = p->v[4];
}
}   // namespace ns_Scaleform_Render_StereoImplBase_SetParams

// @f4 0x142335890  Scaleform/render/Render_Queue.h:214
namespace ns_Scaleform_Render_RenderQueueProcessor_SetQueuePrepareFilter {
// Record that stores a 32-bit state word at 0x2c.
struct RenderQueueProcessor
{
    void*    pHAL;   // 0x00
    void*    unk08;   // 0x08
    void*    unk10;   // 0x10
    void*    unk18;   // 0x18
    void*    Queue;   // 0x20
    uint32_t QueueMode;   // 0x28
    uint32_t QueuePrepareFilter;   // 0x2c
    void SetQueuePrepareFilter(uint32_t value);
};

// Stores the given state word.
void RenderQueueProcessor::SetQueuePrepareFilter(uint32_t qf)
{
    QueuePrepareFilter = qf;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_SetQueuePrepareFilter

// @f4 0x1423358a0  Scaleform/render/Render_HAL.cpp:224
namespace ns_Scaleform_Render_Viewport_SetStereoViewport {
struct Viewport
{
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    uint8_t unknown018[0x10];
    uint32_t Flags;
    void SetStereoViewport(uint32_t type);
};

void Viewport::SetStereoViewport(uint32_t display)
{
    switch (Flags & 0xc0)
    {
    case 0x40:
        Height >>= 1;
        Top >>= 1;
        if (display == 2)
        {
            int32_t half = BufferHeight >> 1;
            Top += half;
        }
        break;
    case 0x80:
        Width >>= 1;
        Left >>= 1;
        if (display == 2)
        {
            int32_t half = BufferWidth >> 1;
            Left += half;
        }
        break;
    }
}
}   // namespace ns_Scaleform_Render_Viewport_SetStereoViewport

// @f4 0x1423358e0  Scaleform/render/Render_HAL.cpp:39
namespace ns_Scaleform_Render_MatrixState_SetUserMatrix_Render_HAL {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423358e0

namespace Scaleform {
template<class T>
class AtomicValueBase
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
class MemoryHeap;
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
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
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
	}
    inline friend const PointF        operator * (const Matrix2x4 &m,  const PointF &pt)
	{
		return m.Transform(pt);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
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
    };
    typedef Matrix3x4<float> Matrix3F;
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
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D);
};
}}
namespace Scaleform { namespace Render {
void MatrixState::SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D)
{
    UVPOChanged = 1;
    User = user;
    UserView = View2D * (User * Orient2D);
    User3D = user3D;
    if (ViewRect.Width() > 0 && ViewRect.Height() > 0)
    {
        float w = (float)(ViewRect.Width());
        float h = (float)(ViewRect.Height());
        PointF center = PointF(w * 0.5f, h * 0.5f);
        PointF dc = User3D * center - center;
        User3D.M[0][3] = ( 2.0f * dc.x / w);
        User3D.M[1][3] = (-2.0f * dc.y / h);
    }
    else
    {
        User3D.M[0][3] = 0.0f;
        User3D.M[1][3] = 0.0f;
    }
}
}}
}   // namespace ns_Scaleform_Render_MatrixState_SetUserMatrix_Render_HAL

// @f4 0x142335af0  Scaleform/render/Render_HAL.cpp:63
namespace ns_Scaleform_Render_MatrixState_SetUserMatrix_Render_HAL_2 {
class MatrixState;

class MatrixState
{

public:
	virtual void V0();
	virtual void GetFullViewportMatrix();
	virtual void V2(unsigned __int64, unsigned __int64);
};

void Scaleform_Render_MatrixState_SetUserMatrix(MatrixState* apThis, unsigned __int64 user)
{
	apThis->V2(user, user);
}
}   // namespace ns_Scaleform_Render_MatrixState_SetUserMatrix_Render_HAL_2

// @f4 0x142335b00  Scaleform/render/Render_HAL.cpp:68
// An eight-float transform block.  src: reasoned name
struct Transform32
{
    float m_afValues[8];
};

// The transform product: fills the first block and returns it.  src: reasoned name
extern "C" Transform32& Scaleform_Render_operator_mul_Matrix2x4(Transform32& rOut, const Transform32& rA, const Transform32& rB);

// The object this initialiser fills in.  src: reasoned name
struct TransformHolder
{
    uint8_t m_uiUnk000[0x10];
    Transform32 m_kMat010;  // 0x10
    uint8_t m_uiUnk030[0x120 - 0x30];
    Transform32 m_kMat120;  // 0x120
    uint8_t m_uiUnk140[0x160 - 0x140];
    Transform32 m_kMat160;  // 0x160
    uint8_t m_uiUnk180[0x1e0 - 0x180];
    Transform32 m_kMat1E0;  // 0x1E0

    void Init(const Transform32* pMat);
};

// Copies the given transform in, then stores the product of the two later blocks
// into the 0x1E0 block.  src: reasoned name
void TransformHolder::Init(const Transform32* pMat)
{
    m_kMat010 = *pMat;

    Transform32 kFirst;
    Transform32 kSecond;
    const Transform32& rkProduct =
        Scaleform_Render_operator_mul_Matrix2x4(kSecond, m_kMat010, Scaleform_Render_operator_mul_Matrix2x4(kFirst, m_kMat120, m_kMat160));

    for (int i = 0; i < 8; ++i)
        m_kMat1E0.m_afValues[i] = rkProduct.m_afValues[i];
}

// @f4 0x142335bc0  Scaleform/render/Render_Matrix4x4.h:969
namespace ns_Scaleform_Render_Matrix4x4_float_Translation {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_Render_Matrix4x4_float_Translation(uint64_t arg1, float tX, float tY, float tZ)
{
    memset_2(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<float*>(arg1 + 0xc) = tX;
    *reinterpret_cast<float*>(arg1 + 0x1c) = tY;
    *reinterpret_cast<float*>(arg1 + 0x2c) = tZ;
    *reinterpret_cast<uint32_t*>(arg1) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0x3f800000;
    return arg1;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_Translation

// @f4 0x142335c50  Scaleform/kernel/sf_listalloc.h:156
namespace ns_Scaleform_ListAllocBase_allocate_BeginDisplayData {
class MemoryHeap {
public:
    virtual void v0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v9();
    virtual void v10();
    virtual void Realloc();
    virtual void Free();
    virtual void v13();
    virtual void* Alloc(void* poolId, uint32_t size, int* tag);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct FreeNode {
    FreeNode* next;
};

struct Block {
    uint8_t data[0x1fc0];
    Block* next;
};

struct Pool {
    Block* head;
    Block* tail;
    uint32_t curIdx;
    uint32_t unk14;
    FreeNode* freeList;
    void* poolId;
};

void* Scaleform_ListAllocBase_allocate_BeginDisplayData(Pool* self) {
    FreeNode* n = self->freeList;
    if (n) {
        self->freeList = n->next;
        return n;
    }
    if (self->curIdx < 0x7F) {
        return self->tail->data + ((uint64_t)self->curIdx++ << 6);
    }
    int tag = 2;
    Block* blk = (Block*)Scaleform_Memory_pGlobalHeap->Alloc(self->poolId, 0x1FC8, &tag);
    blk->next = 0;
    if (self->tail) {
        self->tail->next = blk;
    } else {
        self->head = blk;
    }
    self->tail = blk;
    self->curIdx = 1;
    return blk;
}
}   // namespace ns_Scaleform_ListAllocBase_allocate_BeginDisplayData

// @f4 0x142335cf0  Scaleform/render/Render_HAL.cpp:1076
namespace ns_Scaleform_Render_HAL_applyBlendMode_HALBlendState {
struct HALBlendState;

struct HALBlendState
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
};

void Scaleform_Render_HAL_applyBlendMode_BlendMode(unsigned __int64, unsigned int, unsigned int, unsigned int);

void Scaleform_Render_HAL_applyBlendMode_HALBlendState(unsigned __int64 auiArg0, HALBlendState* state)
{
	Scaleform_Render_HAL_applyBlendMode_BlendMode(auiArg0, state->u0, state->u4, state->u5);
}
}   // namespace ns_Scaleform_Render_HAL_applyBlendMode_HALBlendState

// @f4 0x142335d10  Scaleform/render/Render_HAL.cpp:1008
namespace ns_Scaleform_Render_HAL_applyBlendMode_BlendMode {
namespace Scaleform
{
namespace Render
{
enum BlendMode
{
    Blend_None = 0,
    Blend_Normal = 1,
    Blend_Layer = 2,
    Blend_Multiply = 3,
    Blend_Screen = 4,
    Blend_Lighten = 5,
    Blend_Darken = 6,
    Blend_Difference = 7,
    Blend_Add = 8,
    Blend_Subtract = 9,
    Blend_Invert = 10,
    Blend_Alpha = 11,
    Blend_Erase = 12,
    Blend_Overlay = 13,
    Blend_HardLight = 14,
    Blend_Count = 20
};

// reasoned names: the profiler views can override the blend mode for display
class ProfileViews
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BlendMode GetBlendMode(BlendMode mode);
};

class HAL
{
public:
    enum FillFlagsType
    {
        FF_Multiply = 0x01,
        FF_Invert = 0x02,
        FF_Blending = 0x20
    };

    struct HALBlendState
    {
        BlendMode Mode;
        bool SourceAc;
        bool ForceAc;
    };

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
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void applyBlendModeImpl(BlendMode mode, bool sourceAc, bool forceAc);

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);

private:
    ProfileViews& GetProfiler() { return *(ProfileViews*)((char*)this + 0x30); }
    unsigned& GetFillFlags() { return *(unsigned*)((char*)this + 0x64); }
    HALBlendState& GetCurrentBlendState() { return *(HALBlendState*)((char*)this + 0x220); }
};

// src: PC_PDB_2019 0x142335d10
void HAL::applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc)
{
    if (GetCurrentBlendState().Mode == mode && GetCurrentBlendState().SourceAc == sourceAc &&
        GetCurrentBlendState().ForceAc == forceAc)
        return;

    if ((unsigned)mode >= Blend_Count)
        mode = Blend_None;
    mode = GetProfiler().GetBlendMode(mode);

    unsigned& fillFlags = GetFillFlags();
    fillFlags &= ~(FF_Multiply | FF_Invert);
    if (mode == Blend_Multiply || mode == Blend_Screen)
        fillFlags |= FF_Multiply;
    else if (mode == Blend_Invert)
        fillFlags |= FF_Invert;

    if (mode > Blend_Normal)
        fillFlags |= FF_Blending;
    else
        fillFlags &= ~FF_Blending;

    GetCurrentBlendState().Mode = mode;
    GetCurrentBlendState().SourceAc = sourceAc;
    GetCurrentBlendState().ForceAc = forceAc;
    applyBlendModeImpl(mode, sourceAc, forceAc);
}
}
}
}   // namespace ns_Scaleform_Render_HAL_applyBlendMode_BlendMode

// @f4 0x142335dd0  Scaleform/render/Render_HAL.cpp:1081
struct Scaleform_Render_HAL_applyBlendModeEnable_Struct {
    void* vtable;
    uint8_t unk08[0x21E];
    uint8_t unk226;
};

extern "C" void Scaleform_Render_HAL_applyBlendModeEnable(Scaleform_Render_HAL_applyBlendModeEnable_Struct* self, uint8_t value)
{
    if (self->unk226 != value) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*VFunc)(Scaleform_Render_HAL_applyBlendModeEnable_Struct*);
        VFunc func = reinterpret_cast<VFunc>(vtable[0x158 / 8]);
        func(self);
        self->unk226 = value;
    }
}

// @f4 0x142335e10  Scaleform/render/Render_HAL.cpp:1152
struct Scaleform_Render_HAL_applyRasterMode_Struct {
    void* vtable;
    uint8_t unk08[0x234];
    uint32_t unk23c;
};

extern "C" void Scaleform_Render_HAL_applyRasterMode(Scaleform_Render_HAL_applyRasterMode_Struct* self, uint32_t value)
{
    if (value != self->unk23c) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*VFunc)(Scaleform_Render_HAL_applyRasterMode_Struct*, uint32_t);
        VFunc func = reinterpret_cast<VFunc>(vtable[0x2a0 / 8]);
        func(self, value);
        self->unk23c = value;
    }
}

// @f4 0x142336010  Scaleform/render/Render_HAL.cpp:1135
namespace ns_Scaleform_Render_HAL_beginMaskDisplay {
struct HAL;

struct HAL
{
	char pad00[0x10];
	unsigned int HALState;
	char pad14[0x21c];
	unsigned int u230;
};

void Scaleform_Render_HAL_beginMaskDisplay(HAL* apThis)
{
	apThis->HALState = apThis->HALState & 0xffffffbf;
	apThis->u230 = 0;
}
}   // namespace ns_Scaleform_Render_HAL_beginMaskDisplay

// @f4 0x142336020  Scaleform/render/Render_HAL.cpp:672
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_checkState_EmitWarnings()
{
}

// @f4 0x142336030  Scaleform/render/Render_HAL.cpp:662
namespace ns_Scaleform_Render_HAL_destroyRenderBuffers {
void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_Render_HAL_destroyRenderBuffers(unsigned __int64 auiArg0)
{
	Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(auiArg0 + 0x278, auiArg0 + 0x278, 0);
}
}   // namespace ns_Scaleform_Render_HAL_destroyRenderBuffers

// @f4 0x142336050  Scaleform/render/Render_HAL.h:575
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_drawCachedFilter()
{
}

// @f4 0x1423361b0  Scaleform/render/Render_HAL.h:574
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_drawUncachedFilter()
{
}

// @f4 0x142336260  Scaleform/render/Render_HAL.cpp:1145
namespace ns_Scaleform_Render_HAL_endMaskDisplay {
struct HAL;

struct Member258_Object
{
	char data[0x18];
};

struct HAL
{
	char pad00[0x258];
	Member258_Object k258;
	unsigned int u270;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry(void*, void*, unsigned int);

void Scaleform_Render_HAL_endMaskDisplay(HAL* apThis)
{
	apThis->u270 = 0;
	Scaleform_ArrayDataBase_ResizeNoConstruct_MaskStackEntry(&apThis->k258, &apThis->k258, 0);
}
}   // namespace ns_Scaleform_Render_HAL_endMaskDisplay

// @f4 0x142336280  Scaleform/render/Render_HAL.cpp:1090
namespace ns_Scaleform_Render_HAL_getLastBlendModeOrDefault {
struct Target
{
    uint8_t unk00[0x50];
    uint32_t value;
};

struct Object
{
    Target* object;
    uint8_t unk08[0x18];
};

struct HAL
{
    uint8_t unk00[0x240];
    Object* entries;
    uint64_t count;
    uint32_t getLastBlendModeOrDefault();
};

uint32_t HAL::getLastBlendModeOrDefault()
{
    const uint64_t* __restrict countPtr = &count;
    if (*countPtr >= 1)
        return ((Object*)((uint8_t*)(count << 5) + (uintptr_t)entries - 0x20))->object->value;
    return Scaleform::Render::Blend_Normal;
}
}   // namespace ns_Scaleform_Render_HAL_getLastBlendModeOrDefault

// @f4 0x1423362b0  Scaleform/render/Render_HAL.cpp:340
namespace ns_Scaleform_Render_HAL_initHAL {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423362b0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_StereoImplBase_vftable[];
bool Scaleform_Render_RenderQueue_Initialize(uint8_t*, uint64_t);
uint8_t* Scaleform_GetCurrentThreadId();
void Scaleform_RefCountImpl_Release(uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

bool Scaleform_Render_HAL_initHAL(uint8_t* self, uint8_t* params)
{
    uint8_t* v0;
    uint64_t v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* currentThreadId;
    uint32_t t7;
    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))();
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x28, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)Scaleform_RefCountImplCore_vftable;
        ((Vol_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)Scaleform_Render_StereoImplBase_vftable;
        ((uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = 0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x14) = 0x3f400000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0x42500000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x1c) = 0x3f100000;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x20) = 0x40cccccd;
        v0 = Scaleform_Render_StereoImplBase_vftable;
        v1 = r2;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)(self + 0x28);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288));
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x288) = v1;
    *(uint32_t*)(self + 0x60) = *(uint32_t*)(params + 0x8);
    t5 = *(uint64_t*)(params + 0x10);
    *(uint64_t*)(self + 0x68) = t5;
    if ((t5 == (uint64_t)0)) {
        currentThreadId = Scaleform_GetCurrentThreadId();
        *(uint64_t*)(self + 0x68) = (uint64_t)currentThreadId;
        v2 = currentThreadId;
    } else {
        v2 = (uint8_t*)t5;
    }
    t7 = *(uint32_t*)(params + 0x28);
    return Scaleform_Render_RenderQueue_Initialize((self + 0x80), (uint64_t)t7);
}
}   // namespace ns_Scaleform_Render_HAL_initHAL

// @f4 0x142336390  Scaleform/render/Render_HAL.cpp:365
namespace ns_Scaleform_Render_HAL_initMatrices {
struct Local8;
class MemoryHeap;
struct HAL;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free();
	virtual void V13();
	virtual unsigned __int64 V14(HAL*, unsigned int, void*);
};

struct HAL
{
	char pad00[0x28];
	unsigned __int64 Matrices;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
unsigned __int64 Scaleform_Render_MatrixState_ctor_HAL(unsigned __int64, HAL*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void Scaleform_Render_HAL_initMatrices(HAL* apThis)
{
	Local8 kLocal8;
	MemoryHeap* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x41;
	unsigned __int64 r0 = v0->V14(apThis, 0x2c0, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 hAL = Scaleform_Render_MatrixState_ctor_HAL(r0, apThis);
	v1 = hAL;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 u282 = apThis->Matrices;
	if (u282)
	{
	Scaleform_RefCountImpl_Release(u282);
	}
	apThis->Matrices = v1;
}
}   // namespace ns_Scaleform_Render_HAL_initMatrices

// @f4 0x142336400  Scaleform/render/Render_HAL.h:779
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_profilerApplyUniform()
{
}

// @f4 0x142336410  Scaleform/render/Render_HAL.h:780
// Does nothing (an empty override or callback).
void Scaleform_Render_HAL_profilerDrawCacheablePrimArea()
{
}

// @f4 0x142336850  Scaleform/render/Render_HAL.cpp:371
namespace ns_Scaleform_Render_HAL_shutdownHAL {
struct ListLink {
    ListLink* prev;
    struct HALNotify* next;
};

class ListNodeBase {
public:
    virtual void Unk00();
    virtual ~ListNodeBase();
};

struct HALNotify : public ListNodeBase, public ListLink {
};

struct Cleanup;
void Scaleform_Render_RenderQueue_Shutdown(Cleanup* cleanup);

struct HAL {
    bool Scaleform_Render_HAL_shutdownHAL();

    uint8_t unk00[0x10];
    uint32_t HALState;
    uint32_t CurrentPass;
    ListLink nodes;
    uint8_t unk28[0x58];
    uint8_t cleanup[8];
};

// Deletes every node and resets the owner.
bool HAL::Scaleform_Render_HAL_shutdownHAL() {
    if (HALState & 1) {
        HALNotify* node = nodes.next;
        ListLink* sentinel = &nodes;
        while (node != static_cast<HALNotify*>(sentinel)) {
            HALNotify* next = node->next;
            delete node;
            node = next;
        }
        Scaleform_Render_RenderQueue_Shutdown(reinterpret_cast<Cleanup*>(cleanup));
        HALState = 0;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_HAL_shutdownHAL

// @f4 0x1423368c0  Scaleform/render/Render_HAL.cpp:205
namespace ns_Scaleform_Render_MatrixState_updateStereoProjection {
struct Transform
{
    float elements[4][4];
};

struct StereoImplBase;
struct TransformEvaluatorMethods
{
    void (*precedingMethods[3])(StereoImplBase*);
    void (*Evaluate)(StereoImplBase*, const Transform*, float, Transform*, Transform*, float);
};

struct StereoImplBase
{
    TransformEvaluatorMethods* methods;
};

struct MatrixState
{
    uint8_t animationState[0x5c];
    float timeOffset;
    Transform Proj3D;
    Transform Proj3DLeft;
    Transform Proj3DRight;
    uint8_t interpolationState[0x164];
    uint32_t S3DDisplay;
    StereoImplBase* S3DImpl;
    Transform* updateStereoProjection(float time);
};

Transform* MatrixState::updateStereoProjection(float factor)
{
    if (S3DDisplay && S3DImpl)
    {
        StereoImplBase* evaluator = S3DImpl;
        float offset = -timeOffset;
        if (S3DDisplay == 1)
        {
            Transform* output = &Proj3DLeft;
            evaluator->methods->Evaluate(evaluator, &Proj3D, offset, output, 0, factor);
            return output;
        }
        if (S3DDisplay == 2)
        {
            Transform* output = &Proj3DRight;
            evaluator->methods->Evaluate(evaluator, &Proj3D, offset, 0, output, factor);
            return output;
        }
    }
    return &Proj3D;
}
}   // namespace ns_Scaleform_Render_MatrixState_updateStereoProjection

// @f4 0x142b249a0  Scaleform/render/render_types2d.h:365
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_HAL {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_HAL()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_HAL

// @f4 0x142b249e0  Scaleform/render/render_types2d.h:365
extern Matrix Scaleform_Render_Matrix4x4_float_Identity;

// Sets the global matrix at 0x1465819b0 to the identity (the same code as init_Scaleform_Render_Matrix4x4_float_Identity_Render_DrawableImage).
void init_Scaleform_Render_Matrix4x4_float_Identity_Render_HAL()
{
    memset(&Scaleform_Render_Matrix4x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix4x4_float_Identity));
    Scaleform_Render_Matrix4x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[2][2] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[3][3] = 1.0f;
}

// @f4 0x142b24a30  Scaleform/render/Render_HAL.cpp:462
namespace ns_init_Scaleform_Render_HALBeginDisplayItem_Instance {
void atexit_Scaleform_Render_HALBeginDisplayItem_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_HALBeginDisplayItem_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_HALBeginDisplayItem_Instance);
}
}   // namespace ns_init_Scaleform_Render_HALBeginDisplayItem_Instance

// @f4 0x142b24a40  Scaleform/render/Render_HAL.cpp:463
void atexit_Scaleform_Render_HALEndDisplayItem_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_HALEndDisplayItem_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_HALEndDisplayItem_Instance);
}

// @f4 0x142c01900
namespace ns_atexit_Scaleform_Render_HALBeginDisplayItem_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_RenderQueueItem_Interface_vftable;
extern void* Scaleform_Render_HALBeginDisplayItem_Instance;

void atexit_Scaleform_Render_HALBeginDisplayItem_Instance()
{
    Scaleform_Render_HALBeginDisplayItem_Instance = &Scaleform_Render_RenderQueueItem_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_HALBeginDisplayItem_Instance

// @f4 0x142c01910
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_RenderQueueItem_Interface_vftable;
extern void* Scaleform_Render_HALEndDisplayItem_Instance;

void atexit_Scaleform_Render_HALEndDisplayItem_Instance()
{
    Scaleform_Render_HALEndDisplayItem_Instance = &Scaleform_Render_RenderQueueItem_Interface_vftable;
}

// @f4 0x142c01920
namespace ns_atexit_Scaleform_Render_HAL_GetEvent_defaultEvent {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_RenderEvent_vftable;
extern void* defaultEvent;

void atexit_Scaleform_Render_HAL_GetEvent_defaultEvent()
{
    defaultEvent = &Scaleform_Render_RenderEvent_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_HAL_GetEvent_defaultEvent
