// Functions of Scaleform/render/Render_PrimitiveBundle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/Matrix3x4.h"
#include "shared/Member18_Object.h"
#include "shared/ItemList.h"
#include "shared/CreatedObject.h"
#include "shared/AllocInfo.h"
#include "shared/RefCounted.h"
#include "shared/MemoryHeap.h"
#include "shared/Resource.h"
#include "enums/Scaleform_Render.h"

// @f4 0x142397c10  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle

// @f4 0x142397c50  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_ctor_Render_PrimitiveBundle_2

// @f4 0x142397cd0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Render_PrimitiveBundle {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Render_PrimitiveBundle(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Render_PrimitiveBundle(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_Render_PrimitiveBundle

// @f4 0x142397e20  Scaleform/render/Render_PrimitiveBundle.cpp:246
namespace ns_Scaleform_Render_BlendModeBundle_ctor {
namespace Scaleform {
namespace Render {

enum BlendMode {
    Blend_None,
    Blend_Normal
};

class BundleEntry;

// The vtables of the bundle classes (unnamed in the symbol map).
extern const void* const Scaleform_Render_Bundle_vftable[];
extern const void* const Scaleform_Render_BlendModeBundle_vftable[];
extern const void* const Scaleform_Render_BlendPrimitive_vftable_RefCountBase[];
extern const void* const Scaleform_Render_BlendPrimitive_vftable_RenderQueueItem[];

// A growable array of entry pointers.
struct EntryArray {
    struct Policy {
        Policy() : Capacity(0) {}
        uint64_t Capacity;
    };
    EntryArray() : Data(0), Size(0) {}
    void* Data;
    uint64_t Size;
    Policy Pol;
};

// The reference count every bundle starts with.
class RefCountCore {
public:
    RefCountCore() : RefCount(1) {}

    const void* const* pVTable;
    int RefCount;
};

// Installs a class's vtable once its base part is built.
template <class D, class B>
class VTableInit : public B {
public:
    VTableInit() { this->pVTable = D::GetVTable(); }
};

// A run of render entries drawn together.
class Bundle : public VTableInit<Bundle, RefCountCore> {
public:
    Bundle(BundleEntry* entry)
        : NeedsUpdate(true), ChainHeight(0)
    {
        UpdateChain(entry);
        NeedsUpdate = true;
    }

    static const void* const* GetVTable() { return Scaleform_Render_Bundle_vftable; }

    void UpdateChain(BundleEntry* entry);

    EntryArray Entries;
    void* pTop;
    bool NeedsUpdate;
    int ChainHeight;
};

// Installs a derived bundle's vtable once the Bundle part is built.
template <class D>
class BundleVTable : public Bundle {
public:
    BundleVTable(BundleEntry* entry) : Bundle(entry) { pVTable = D::GetVTable(); }
};

// A primitive whose render data can be cached between frames.
class CacheablePrimitive {
public:
    CacheablePrimitive(bool maskPresent);

    const void* const* pVTable;
    char Data0[8];
    const void* const* pVTable2;
    char Data1[0x38];
};

// The primitive that pushes and pops a blend mode.
class BlendPrimitive : public CacheablePrimitive {
public:
    BlendPrimitive(BlendMode mode, bool maskPresent) : CacheablePrimitive(maskPresent), Mode(mode)
    {
        pVTable = Scaleform_Render_BlendPrimitive_vftable_RefCountBase;
        pVTable2 = Scaleform_Render_BlendPrimitive_vftable_RenderQueueItem;
    }

    BlendMode Mode;
};

class BlendModeBundle : public BundleVTable<BlendModeBundle> {
public:
    BlendModeBundle(BlendMode mode, bool maskPresent);

    static const void* const* GetVTable() { return Scaleform_Render_BlendModeBundle_vftable; }

    BlendPrimitive Prim;
};

// src: PC_PDB_2019 0x142397e20
BlendModeBundle::BlendModeBundle(BlendMode mode, bool maskPresent)
    : BundleVTable<BlendModeBundle>(0), Prim(mode, maskPresent)
{
}

}
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_ctor

// @f4 0x142397ec0  Scaleform/render/Render_Primitive.h:1346
namespace ns_Scaleform_Render_BlendPrimitive_ctor {
struct BlendPrimitive;

struct BlendPrimitive
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned int BlendModeValue;
};

extern char Scaleform_Render_BlendPrimitive_vftable_RefCountBase[];
extern char Scaleform_Render_BlendPrimitive_vftable_RenderQueueItem[];
void Scaleform_Render_CacheablePrimitive_ctor(BlendPrimitive*, unsigned int);

BlendPrimitive* Scaleform_Render_BlendPrimitive_ctor(BlendPrimitive* apThis, unsigned int mode, bool maskPresent)
{
	Scaleform_Render_CacheablePrimitive_ctor(apThis, (unsigned char)maskPresent);
	apThis->BlendModeValue = (unsigned int)mode;
	apThis->p0 = Scaleform_Render_BlendPrimitive_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_BlendPrimitive_vftable_RenderQueueItem;
	return apThis;
}
}   // namespace ns_Scaleform_Render_BlendPrimitive_ctor

// @f4 0x142397f00  Scaleform/render/Render_Bundle.h:546
namespace ns_Scaleform_Render_Bundle_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	char pad28[0x8];
	volatile unsigned char u30;
	char pad31[0x3];
	volatile unsigned int u34;
};
extern void* Scaleform_Render_Bundle_vftable[];
void Scaleform_Render_Bundle_UpdateChain(Object* apThis);

Object* Scaleform_Render_Bundle_ctor(Object* apThis)
{
	apThis->u8 = 1;
	apThis->pVtable = Scaleform_Render_Bundle_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u30 = 1;
	apThis->u34 = 0;
	Scaleform_Render_Bundle_UpdateChain(apThis);
	apThis->u30 = 1;
	return apThis;
}
}   // namespace ns_Scaleform_Render_Bundle_ctor

// @f4 0x142397f50  Scaleform/render/Render_PrimitiveBundle.cpp:91
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_ctor {
// The vtables of these classes have no names in the symbol map, so the vtable pointers are written as data.
extern const void* const Scaleform_Render_Bundle_vftable[];   // Scaleform::Render::Bundle
extern const void* const Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle[];   // Scaleform::Render::ComplexPrimitiveBundle
extern const void* const Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem[];   // ComplexPrimitiveBundle's RenderQueueItem::Interface

namespace Scaleform
{
    // src: Scaleform SDK (RefCountImplCore: vtable + reference count starting at 1)
    struct RefCountImplCore
    {
        RefCountImplCore() : RefCount(1) {}

        const void* const* vfptr;   // 00
        int RefCount;               // 08
    };

    // src: Scaleform SDK (ArrayLH: data, size, capacity)
    template <class T>
    struct ArrayLH
    {
        void Clear()
        {
            Data = 0;
            Size = 0;
            Capacity = 0;
        }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        // src: PC_PDB_2019 (Scaleform::Render::Bundle, reduced)
        class Bundle : public RefCountImplCore
        {
        public:
            Bundle(BundleEntry* pTop)
            {
                vfptr = Scaleform_Render_Bundle_vftable;
                Entries.Clear();
                NeedUpdate = true;
                ChainHeight = 0;
                UpdateChain(pTop);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pTop);

            ArrayLH<BundleEntry*> Entries;   // 10
            BundleEntry* pTopEntry;          // 28
            bool NeedUpdate;                 // 30
            unsigned ChainHeight;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::RenderQueueItem::Interface, reduced)
        struct RenderQueueItemInterface
        {
            const void* const* vfptr;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ComplexPrimitiveBundle)
        class ComplexPrimitiveBundle : public Bundle, public RenderQueueItemInterface
        {
        public:
            struct InstanceEntry;

            ComplexPrimitiveBundle();

            ArrayLH<InstanceEntry> Instances;   // 40
        };

        // src: PC_PDB_2019 0x142397f50
        ComplexPrimitiveBundle::ComplexPrimitiveBundle() : Bundle(0)
        {
            Bundle::vfptr = Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle;
            RenderQueueItemInterface::vfptr = Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem;
            Instances.Clear();
        }
    }
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_ctor

// @f4 0x142397fc0  Scaleform/render/Render_PrimitiveBundle.h:46
namespace ns_Scaleform_Render_DrawableBundle_ctor {
struct DrawableBundle;

struct DrawableBundle
{
    void* __restrict m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* __restrict m38; // +0x38
    void* __restrict m40; // +0x40
};

extern bool Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_DrawableBundle_vftable[];
void Scaleform_Render_Bundle_UpdateChain(DrawableBundle*, int, void*) throw();
DrawableBundle* Scaleform_Render_DrawableBundle_ctor(DrawableBundle* apArg1, void* proot, void* pr2d)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = Scaleform_Render_Bundle_vftable;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1u;
    apArg1->m34 = 0;
    Scaleform_Render_Bundle_UpdateChain(apArg1, 0, pr2d);
    apArg1->m0 = Scaleform_Render_DrawableBundle_vftable;
    apArg1->m38 = proot;
    apArg1->m30 = 1;
    apArg1->m40 = pr2d;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_ctor

// @f4 0x142398030  Scaleform/render/Render_PrimitiveBundle.cpp:223
namespace ns_Scaleform_Render_FilterBundle_ctor {
extern "C" {
extern const unsigned char Scaleform_Render_Bundle_vftable[];
extern const unsigned char Scaleform_Render_FilterBundle_vftable[];
extern const unsigned char Scaleform_Render_FilterPrimitive_vftable_RefCountBase[];
extern const unsigned char Scaleform_Render_FilterPrimitive_vftable_RenderQueueItem[];

void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_Render_Bundle_UpdateChain(void* bundle, void* entry);
void Scaleform_Render_CacheablePrimitive_ctor(void* prim, bool maskPresent);
}

namespace Scaleform {
namespace Render {

class FilterSet;
class BundleEntry;

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() {}
    void Init(T* obj) {
        if (obj)
            Scaleform_RefCountImpl_AddRef(obj);
        pObject = obj;
    }
};

struct ArrayData {
    void* Data;
    size_t Size;
    size_t Capacity;

    ArrayData() : Data(0), Size(0), Capacity(0) {}
};

class Bundle {
public:
    const void* vftable;
    uint32_t RefCount;
    uint32_t pad0c;
    ArrayData Entries;
    uint64_t pTop;
    bool NeedUpdate;
    uint32_t FrameId;

    Bundle(BundleEntry* top)
        : vftable(Scaleform_Render_Bundle_vftable), RefCount(1), Entries(), NeedUpdate(true), FrameId(0) {
        Scaleform_Render_Bundle_UpdateChain(this, top);
        NeedUpdate = true;
        vftable = Scaleform_Render_FilterBundle_vftable;
    }
};

class CacheablePrimitive {
public:
    const void* vftable;
    uint64_t refCountField;
    const void* interfaceVftable;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;

    CacheablePrimitive(bool maskPresent) {
        Scaleform_Render_CacheablePrimitive_ctor(this, maskPresent);
    }
};

class FilterPrimitive : public CacheablePrimitive {
public:
    Ptr<FilterSet> pFilters;

    FilterPrimitive(FilterSet* filters, bool maskPresent)
        : CacheablePrimitive(maskPresent) {
        vftable = Scaleform_Render_FilterPrimitive_vftable_RefCountBase;
        interfaceVftable = Scaleform_Render_FilterPrimitive_vftable_RenderQueueItem;
        pFilters.Init(filters);
    }
};

class FilterBundle : public Bundle {
public:
    FilterPrimitive Prim;

    // src: PC_PDB_2019 0x142398030
    FilterBundle(FilterSet* filters, bool maskPresent);
};

// src: PC_PDB_2019 0x142398030
FilterBundle::FilterBundle(FilterSet* filters, bool maskPresent)
    : Bundle(0), Prim(filters, maskPresent) {
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_FilterBundle_ctor

// @f4 0x1423980e0  Scaleform/render/Render_Primitive.h:1324
namespace ns_Scaleform_Render_FilterPrimitive_ctor {
struct FilterPrimitive;

struct FilterPrimitive
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned __int64 pFilters;
};

extern char Scaleform_Render_FilterPrimitive_vftable_RefCountBase[];
extern char Scaleform_Render_FilterPrimitive_vftable_RenderQueueItem[];
void Scaleform_Render_CacheablePrimitive_ctor(FilterPrimitive*, unsigned int);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

FilterPrimitive* Scaleform_Render_FilterPrimitive_ctor(FilterPrimitive* apThis, unsigned __int64 filters, bool maskPresent)
{
	Scaleform_Render_CacheablePrimitive_ctor(apThis, (unsigned char)maskPresent);
	apThis->p0 = Scaleform_Render_FilterPrimitive_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_FilterPrimitive_vftable_RenderQueueItem;
	if (filters)
	{
	Scaleform_RefCountImpl_AddRef(filters);
	}
	apThis->pFilters = filters;
	return apThis;
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_ctor

// @f4 0x142398130
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor {
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor(uint64_t self, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value101;
    if (!(value101 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value101);
        *reinterpret_cast<uint32_t*>(value341 + 0x8) = (*reinterpret_cast<const uint32_t*>(value341 + 0x8) + 1);
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value401 == 0)) {
        Scaleform_RefCountImpl_AddRef(value401);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value541;
    return self;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_ctor

// @f4 0x1423981a0  Scaleform/render/Render_PrimitiveBundle.cpp:199
namespace ns_Scaleform_Render_MaskBundle_ctor {
// The vtables this constructor installs (no RTTI names for the class's own ones in the symbol map).
extern const void* const Scaleform_Render_Bundle_vftable;
extern const void* const Scaleform_Render_MaskBundle_vftable;
extern const void* const Scaleform_RefCountImplCore_vftable;  // Scaleform::RefCountImplCore's vtable (??_7RefCountImplCore@Scaleform@@6B@)
extern const void* const Scaleform_Render_MaskPrimitive_vftable_RefCountBase;
extern const void* const Scaleform_Render_MaskPrimitive_vftable_RenderQueueItem;

// A Scaleform object with three vtables: its primary base (reference count at +8), a RefCountImpl base at +0x38 and
// a third interface at +0x48.
struct MaskBundle
{
	const void* volatile m_vtable;
	volatile int m_refCount;
	void* volatile m_unk10;
	void* volatile m_unk18;
	void* volatile m_unk20;
	void* pTop;
	bool NeedUpdate;
	int FrameId;
	const void* volatile m_refCountImplVtable;
	volatile int m_refCountImplCount;
	const void* volatile m_interfaceVtable;
	void* volatile m_unk50;
	void* volatile m_unk58;
	void* volatile m_unk60;

	MaskBundle* Scaleform_Render_MaskBundle_ctor();
};

void Scaleform_Render_Bundle_UpdateChain(MaskBundle* a_object, void* a_argument);

// Constructor: the primary base (count 1, empty fields, flag set), its initialisation through Scaleform_Render_Bundle_UpdateChain, then the
// class's own vtables and the RefCountImpl base (count 1) and the empty fields after it.
MaskBundle* MaskBundle::Scaleform_Render_MaskBundle_ctor()
{
	m_refCount = 1;
	m_vtable = &Scaleform_Render_Bundle_vftable;
	m_unk10 = 0;
	m_unk18 = 0;
	m_unk20 = 0;
	NeedUpdate = true;
	FrameId = 0;
	Scaleform_Render_Bundle_UpdateChain(this, 0);
	NeedUpdate = true;
	m_vtable = &Scaleform_Render_MaskBundle_vftable;
	m_refCountImplVtable = &Scaleform_RefCountImplCore_vftable;
	m_refCountImplCount = 1;
	m_refCountImplVtable = &Scaleform_Render_MaskPrimitive_vftable_RefCountBase;
	m_interfaceVtable = &Scaleform_Render_MaskPrimitive_vftable_RenderQueueItem;
	m_unk50 = 0;
	m_unk58 = 0;
	m_unk60 = 0;
	return this;
}
}   // namespace ns_Scaleform_Render_MaskBundle_ctor

// @f4 0x142398270  Scaleform/render/Render_PrimitiveBundle.cpp:36
namespace ns_Scaleform_Render_PrimitiveBundle_ctor {
// src: PDB 1.10.155 -- Scaleform::Render::PrimitiveBundle::PrimitiveBundle

extern const void *Scaleform_Render_PrimitiveBundle_vftable[];

struct TreeCacheRoot;

struct Primitive {
    char reserved[1];
};

struct Renderer2DImpl {
    char reserved[0x50];
    void *pObject;
};

struct SortKey {
    char reserved[8];
    void *Data;
};

void Scaleform_Render_DrawableBundle_ctor(void *pThis, void *proot, Renderer2DImpl *pr2d);
void Scaleform_Render_Primitive_ctor(Primitive *pPrim, void *pObject, void *pFill);

namespace Scaleform { namespace Render {

struct PrimitiveBundle {
    const void **vftable;
    char reserved[0x38];
    Renderer2DImpl *pRenderer2D;
    Primitive Prim;

    PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d); // src: PDB 1.10.155
};

PrimitiveBundle::PrimitiveBundle(TreeCacheRoot *proot, const SortKey *key, Renderer2DImpl *pr2d)
{
    Scaleform_Render_DrawableBundle_ctor(this, proot, pr2d);
    Renderer2DImpl *renderer = pRenderer2D;
    vftable = Scaleform_Render_PrimitiveBundle_vftable;
    void *pObject = renderer->pObject;
    void *pFill = key->Data;
    Scaleform_Render_Primitive_ctor(&Prim, pObject, pFill);
}

}}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_ctor

// @f4 0x142398490  Scaleform/render/Render_Primitive.h:1394
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_ctor {
extern void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase;
extern void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RenderQueueItem;

namespace Scaleform
{
    // src: RTTI
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render
    {
        // src: PC_PDB_2019 0x142398490
        class ProjectionMatrix3DPrimitive : public RefCountImplCore
        {
        public:
            ProjectionMatrix3DPrimitive();

            void* interfaceVtbl;
            char pad18[8];
            float ProjectionMatrix[4][4];
            bool bHasProjectionMatrix;
        };

        // src: PC_PDB_2019 0x142398490
        ProjectionMatrix3DPrimitive::ProjectionMatrix3DPrimitive()
        {
            *reinterpret_cast<void**>(this) = &Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase;
            interfaceVtbl = &Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RenderQueueItem;
            memset(ProjectionMatrix, 0, sizeof(ProjectionMatrix));
            ProjectionMatrix[0][0] = 1.0f;
            ProjectionMatrix[1][1] = 1.0f;
            ProjectionMatrix[2][2] = 1.0f;
            ProjectionMatrix[3][3] = 1.0f;
            bHasProjectionMatrix = false;
        }
    }
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_ctor

// @f4 0x142398630  Scaleform/render/Render_PrimitiveBundle.cpp:380
namespace ns_Scaleform_Render_SortKey_ctor_MeshProvider {
namespace Scaleform {
namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class SortKeyInterface
{
public:
    virtual ~SortKeyInterface();
    virtual void Init(void* data) = 0;
};

class SortKey
{
public:
    SortKey(MeshProvider* fill, bool is3D);

    SortKeyInterface* pImpl;
    void* Data;
};

}
}

extern char Scaleform_Render_SKI_ComplexPrimitive_Instance[];
extern char Scaleform_Render_SKI_ComplexPrimitive_Instance3D[];

// src: PC_PDB_2019 0x142398630
Scaleform::Render::SortKey::SortKey(Scaleform::Render::MeshProvider* fill, bool is3D)
{
    Data = fill;
    if (!is3D) {
        pImpl = (Scaleform::Render::SortKeyInterface*)Scaleform_Render_SKI_ComplexPrimitive_Instance;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)Scaleform_Render_SKI_ComplexPrimitive_Instance + 8))(pImpl, Data);
    }
    else {
        pImpl = (Scaleform::Render::SortKeyInterface*)Scaleform_Render_SKI_ComplexPrimitive_Instance3D;
        (*(void (**)(Scaleform::Render::SortKeyInterface*, void*))(*(uint8_t**)Scaleform_Render_SKI_ComplexPrimitive_Instance3D + 8))(pImpl, Data);
    }
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_MeshProvider

// @f4 0x142398680  Scaleform/render/Render_PrimitiveBundle.cpp:372
namespace ns_Scaleform_Render_SortKey_ctor_PrimitiveFill {
// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKeyInterface, only the vtable slots used)
struct SortKeyInterface {
    virtual void Slot0();     // src: reasoned
    virtual void Slot1(void* data);  // src: reasoned
};

struct LocalPrimitiveFill;

// src: PC_PDB_2019 0x142398680 (Scaleform::Render::SortKey)
struct SortKey {
    SortKeyInterface* pImpl;
    LocalPrimitiveFill* Data;
};

extern SortKeyInterface Scaleform_Render_SKI_Primitive_Instance;
extern SortKeyInterface Scaleform_Render_SKI_Primitive_Instance3D;

// src: PC_PDB_2019 0x142398680 (SortKey::SortKey(PrimitiveFill* fill, bool is3D))
SortKey* Scaleform_Render_SortKey_ctor_PrimitiveFill(SortKey* self, LocalPrimitiveFill* fill, bool is3D) {
    self->Data = fill;
    if (!is3D) {
        self->pImpl = &Scaleform_Render_SKI_Primitive_Instance;
        self->pImpl->Slot1(fill);
    } else {
        self->pImpl = &Scaleform_Render_SKI_Primitive_Instance3D;
        self->pImpl->Slot1(fill);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_PrimitiveFill

// @f4 0x1423986d0  Scaleform/render/Render_PrimitiveBundle.cpp:493
namespace ns_Scaleform_Render_SortKey_ctor_SortKeyMaskType {
class SortKeyInterface {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

extern unsigned char SortKeyMaskInterfaces[];

uint64_t Scaleform_Render_SortKey_ctor_SortKeyMaskType(uint64_t self, uint64_t maskType)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(SortKeyMaskInterfaces) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(maskType)))) * 8));
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(maskType))));
    *reinterpret_cast<uint64_t*>(self) = value1;
    reinterpret_cast<SortKeyInterface*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(maskType))));
    return self;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_SortKeyMaskType

// @f4 0x142398700  Scaleform/render/Render_PrimitiveBundle.cpp:842
namespace ns_Scaleform_Render_SortKey_ctor_UserDataState {
namespace Scaleform {
namespace Render {

enum class SortKeyType : int
{
    UserData = 14
};

namespace UserDataState
{
struct Data;
}

struct SortKeyInterface;

}
}

extern void* Scaleform_Render_SKI_UserData_Start_Instance;
extern void* Scaleform_Render_SKI_UserData_End_Instance;

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType keyType, UserDataState::Data* data);

private:
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398700
SortKey::SortKey(SortKeyType keyType, UserDataState::Data* data)
{
    if (keyType == SortKeyType::UserData)
    {
        pImpl = (SortKeyInterface*)&Scaleform_Render_SKI_UserData_Start_Instance;
        Data = data;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&Scaleform_Render_SKI_UserData_Start_Instance)[1])(pImpl, data);
    }
    else
    {
        pImpl = (SortKeyInterface*)&Scaleform_Render_SKI_UserData_End_Instance;
        Data = nullptr;
        ((void(__fastcall*)(SortKeyInterface*, void*))(*(void***)&Scaleform_Render_SKI_UserData_End_Instance)[1])(pImpl, nullptr);
    }
}

}
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_UserDataState

// @f4 0x142398760  Scaleform/render/Render_PrimitiveBundle.cpp:713
namespace ns_Scaleform_Render_SortKey_ctor_Matrix3x4Ref {
struct SortKeyInterface
{
    virtual void unknown000();
    virtual void AddRef(uint64_t value);
};

extern SortKeyInterface Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;
extern SortKeyInterface Scaleform_Render_SKI_ViewMatrix3D_End_Instance;

struct SortKey
{
    SortKeyInterface* target;
    uint64_t value;
};

SortKey* Scaleform_Render_SortKey_ctor_Matrix3x4Ref(SortKey* object, int vm3DKeyType, uint64_t viewMat)
{
    if (vm3DKeyType == Scaleform::Render::SortKey_ViewMatrix3DStart)
    {
        object->target = &Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;
        object->value = viewMat;
        object->target->AddRef(viewMat);
    }
    else
    {
        object->target = &Scaleform_Render_SKI_ViewMatrix3D_End_Instance;
        object->value = 0;
        object->target->AddRef(0);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Matrix3x4Ref

// @f4 0x1423987c0  Scaleform/render/Render_PrimitiveBundle.cpp:770
namespace ns_Scaleform_Render_SortKey_ctor_Matrix4x4Ref {
// An error category: a singleton object with virtual functions.
struct SortKeyInterface
{
    virtual void unk00();
    virtual void Notify(void* value); // slot 1
};

extern SortKeyInterface Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance; // the category used for code 12
extern SortKeyInterface Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance; // the default category

inline SortKeyInterface& SpecialCategory() { return Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance; }
inline SortKeyInterface& DefaultCategory() { return Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance; }

// A value paired with its category.
struct SortKey
{
    SortKey* Scaleform_Render_SortKey_ctor_Matrix4x4Ref(int32_t code, void* value);

    SortKeyInterface* category; // 0x00
    void*               value;    // 0x08
};

// Constructor: code 12 keeps the value under its own category, anything else becomes an empty default.
SortKey* SortKey::Scaleform_Render_SortKey_ctor_Matrix4x4Ref(int32_t pm3DKeyType, void* projMat)
{
    if (pm3DKeyType == Scaleform::Render::SortKey_ProjectionMatrix3DStart)
    {
        category = &SpecialCategory();
        this->value = projMat;
        category->Notify(projMat);
        return this;
    }
    category = &DefaultCategory();
    this->value = NULL;
    category->Notify(NULL);
    return this;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_Matrix4x4Ref

// @f4 0x142398820  Scaleform/render/Render_PrimitiveBundle.cpp:656
namespace ns_Scaleform_Render_SortKey_ctor_FilterSet {
struct SortKeyInterface
{
    virtual void unknown000();
    virtual void unknown008(void* value);
};

struct Object
{
    SortKeyInterface* target;
    void* value;
};

extern SortKeyInterface Scaleform_Render_SKI_Filter_Start_Instance;
extern SortKeyInterface Scaleform_Render_SKI_Filter_End_Instance;

Object* Scaleform_Render_SortKey_ctor_FilterSet(Object* object, int filterKeyType, void* filters)
{
    if (filterKeyType == Scaleform::Render::SortKey_FilterStart)
    {
        object->target = &Scaleform_Render_SKI_Filter_Start_Instance;
        object->value = filters;
        object->target->unknown008(filters);
    }
    else
    {
        object->target = &Scaleform_Render_SKI_Filter_End_Instance;
        object->value = 0;
        object->target->unknown008(0);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_FilterSet

// @f4 0x142398880  Scaleform/render/Render_PrimitiveBundle.cpp:588
namespace ns_Scaleform_Render_SortKey_ctor_BlendMode {
namespace Scaleform {
namespace Render {

enum SortKeyType { SortKey_Dummy };
enum BlendMode { Blend_None };

class SortKeyInterface
{
public:
    virtual void vfunc0();
    virtual void InitData(unsigned long long data);
};

}
}

extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_StartCacheable_Instance;
extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_Start_Instance;
extern Scaleform::Render::SortKeyInterface Scaleform_Render_SKI_BlendMode_End_Instance;

static Scaleform::Render::SortKeyInterface& GetBlendA() { return Scaleform_Render_SKI_BlendMode_StartCacheable_Instance; }
static Scaleform::Render::SortKeyInterface& GetBlendB() { return Scaleform_Render_SKI_BlendMode_Start_Instance; }
static Scaleform::Render::SortKeyInterface& GetOther() { return Scaleform_Render_SKI_BlendMode_End_Instance; }

bool IsInValueSet2_7_13_14(unsigned int mode);

namespace Scaleform {
namespace Render {

class SortKey
{
public:
    SortKey(SortKeyType blendKeyType, BlendMode mode);
    SortKeyInterface* pImpl;
    void* Data;
};

// src: PC_PDB_2019 0x142398880
SortKey::SortKey(SortKeyType blendKeyType, BlendMode mode)
{
    if ((int)blendKeyType == ::Scaleform::Render::SortKey_BlendModeStart)
    {
        bool alloc = IsInValueSet2_7_13_14(mode);
        Data = (void*)(long long)mode;
        if (alloc)
        {
            pImpl = &GetBlendA();
            GetBlendA().InitData((unsigned long long)Data);
        }
        else
        {
            pImpl = &GetBlendB();
            GetBlendB().InitData((unsigned long long)Data);
        }
    }
    else
    {
        pImpl = &GetOther();
        Data = (void*)(long long)mode;
        GetOther().InitData((unsigned long long)Data);
    }
}

}
}
}   // namespace ns_Scaleform_Render_SortKey_ctor_BlendMode

// @f4 0x142398a00  Scaleform/render/Render_Primitive.h:1421
namespace ns_Scaleform_Render_UserDataPrimitive_ctor {
extern const unsigned char Scaleform_RefCountImplCore_vftable[];
extern const unsigned char Scaleform_Render_UserDataPrimitive_vftable_RefCountBase[];
extern const unsigned char Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem[];

void Scaleform_RefCountImpl_AddRef(void* object);

struct RefCountImplCore
{
    const void* volatile vftable; // +0x00
    volatile int refCount;        // +0x08
};

struct UserDataPrimitive : RefCountImplCore
{
    const void* interfaceVftable; // +0x10
    void* pUserData;              // +0x18
};

// Scaleform::Render::UserDataPrimitive::UserDataPrimitive — src: PC_PDB_2019 0x142398a00
UserDataPrimitive* Scaleform_Render_UserDataPrimitive_ctor(UserDataPrimitive* self, void* data)
{
    self->vftable = Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->vftable = Scaleform_Render_UserDataPrimitive_vftable_RefCountBase;
    self->interfaceVftable = Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem;
    if (data != nullptr)
    {
        Scaleform_RefCountImpl_AddRef(data);
    }
    self->pUserData = data;
    return self;
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_ctor

// @f4 0x142398a70  Scaleform/render/Render_PrimitiveBundle.cpp:269
namespace ns_Scaleform_Render_ViewMatrix3DBundle_ctor {
extern "C" char Scaleform_Render_Bundle_vftable[];
extern "C" char Scaleform_Render_ViewMatrix3DBundle_vftable[];
extern "C" char Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase[];
extern "C" char Scaleform_Render_ViewMatrix3DPrimitive_vftable_RenderQueueItem[];
extern "C" char Scaleform_RefCountImplCore_vftable[];
extern "C" void Scaleform_Render_Bundle_UpdateChain(void* bundle, void* entry);

struct Mat4 { float M[3][4]; };
struct MatRef {
    void* vt;
    volatile int ref;
    char pad[4];
    Mat4 m;
};
struct ViewMatrix3DBundle {
    void* vt;
    volatile int ref;
    void* Entries_Data_Data;
    unsigned __int64 Entries_Data_Size;
    unsigned __int64 Entries_Data_Policy;
    void* pTop;
    bool NeedUpdate;
    volatile unsigned int frameId;
    char pad38[8];
    void* primVt;
    volatile int primRef;
    char primPad[4];
    void* primIvt;
    char primPad2[8];
    Mat4 Prim_ViewMatrix;
    bool Prim_bHasViewMatrix;
    char pad91[15];
};

// src: PC_PDB_2019 0x142398a70
ViewMatrix3DBundle* Scaleform_Render_ViewMatrix3DBundle_ctor(ViewMatrix3DBundle* self, MatRef* pvm)
{
    self->ref = 1;
    void** pvt0 = &self->vt;
    *pvt0 = Scaleform_Render_Bundle_vftable;
    self->Entries_Data_Data = 0;
    self->Entries_Data_Size = 0;
    self->Entries_Data_Policy = 0;
    bool* pNeed = &self->NeedUpdate;
    *pNeed = true;
    self->frameId = 0;
    Scaleform_Render_Bundle_UpdateChain(self, 0);
    self->NeedUpdate = true;
    void** pvt = &self->vt;
    *pvt = Scaleform_Render_ViewMatrix3DBundle_vftable;

    self->primVt = Scaleform_RefCountImplCore_vftable;
    self->primRef = 1;
    self->primVt = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase;
    self->primIvt = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RenderQueueItem;
    memset(&self->Prim_ViewMatrix, 0, sizeof(self->Prim_ViewMatrix));
    self->Prim_ViewMatrix.M[0][0] = 1.0f;
    self->Prim_ViewMatrix.M[1][1] = 1.0f;
    self->Prim_ViewMatrix.M[2][2] = 1.0f;
    self->Prim_bHasViewMatrix = false;
    if (pvm) {
        Mat4 tmp = pvm->m;
        self->Prim_ViewMatrix = tmp;
        self->Prim_bHasViewMatrix = true;
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_ctor

// @f4 0x142398bd0  Scaleform/render/Render_Primitive.h:1366
namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_ctor {
// Scaleform::Render::ViewMatrix3DPrimitive  // src: PDB 1.10.155
struct ViewMatrix3DPrimitive
{
    const void* coreVftable;      // +0x00
    volatile int RefCount;        // +0x08
    const void* interfaceVftable; // +0x10
    char pad_0x18[8];             // +0x18
    float ViewMatrix[3][4];       // +0x20
    bool bHasViewMatrix;          // +0x50
};

// RefCountImplCore::`vftable'  // src: PDB 1.10.155
extern const unsigned char Scaleform_RefCountImplCore_vftable[];
// ViewMatrix3DPrimitive::`vftable' (for RefCountBase)  // src: PDB 1.10.155
extern const unsigned char Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase[];
// RenderQueueItem::Interface::`vftable'  // src: PDB 1.10.155
extern const unsigned char Scaleform_Render_ViewMatrix3DPrimitive_vftable_RenderQueueItem[];

// memset  // src: PDB 1.10.155
void memset_2(__int64, int, int);

// Scaleform::Render::ViewMatrix3DPrimitive::ViewMatrix3DPrimitive  // src: PDB 1.10.155
ViewMatrix3DPrimitive* Scaleform_Render_ViewMatrix3DPrimitive_ctor(ViewMatrix3DPrimitive* this_)
{
    this_->coreVftable = Scaleform_RefCountImplCore_vftable;
    this_->RefCount = 1;
    this_->coreVftable = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase;
    this_->interfaceVftable = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RenderQueueItem;
    memset_2((__int64)this_->ViewMatrix, 0, 0x30);
    this_->ViewMatrix[0][0] = 1.0f;
    this_->ViewMatrix[1][1] = 1.0f;
    this_->ViewMatrix[2][2] = 1.0f;
    this_->bHasViewMatrix = false;
    return this_;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_ctor

// @f4 0x142398cc0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle {
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* ptr);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" uint8_t Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

struct Cls {
    void* begin;
    uint64_t count;
};

struct Elem {
    void* unk00;
    void* unk08;
};

extern "C" void Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle(Cls* self)
{
    Elem* cur = reinterpret_cast<Elem*>(
        reinterpret_cast<uint8_t*>(self->begin) + (self->count << 4) - 0x10);
    uint64_t n = self->count;
    if (n != 0) {
        void* sentinel = Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        do {
            void* p = cur->unk08;
            if (p != nullptr) {
                Scaleform_RefCountImpl_Release(p);
            }
            void* q = cur->unk00;
            if (q != sentinel) {
                Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
            }
            --cur;
            --n;
        } while (n != 0);
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* data = self->begin;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle

// @f4 0x142398e70
namespace ns_Scaleform_Render_BlendModeBundle_dtor {
// The object's virtual table.  src: reasoned name
extern "C" char Scaleform_Render_Bundle_vftable[];

// The global manager.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Initialises the base record.  src: reasoned name
extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* aField);

// Destroys the base object.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* aSelf);

// The manager's virtual table.  src: reasoned name
struct ManagerVtbl
{
    char pad000[0x60];
    void (*m_pfn60)(void* aSelf, void* aArg);  // 0x60
};

// The manager.  src: reasoned name
struct Manager
{
    ManagerVtbl* m_pVtbl;  // 0x00
};

// The object being destroyed.  src: reasoned name
struct BlendModeBundle
{
    void* m_pVtbl;       // 0x00
    char pad008[0x08];
    void* Entries_Data_Data;         // 0x10
    char pad018[0x20];
    char m_a38[0x08];    // 0x38
};

// Unregisters the object and destroys it.
// src: reasoned name
void Scaleform_Render_BlendModeBundle_dtor(BlendModeBundle* self)
{
    Scaleform_Render_CacheablePrimitive_dtor(self->m_a38);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = Scaleform_Render_Bundle_vftable;

    Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
    manager->m_pVtbl->m_pfn60(manager, self->Entries_Data_Data);

    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_dtor

// @f4 0x142398ec0  Scaleform/render/Render_Bundle.h:553
namespace ns_Scaleform_Render_Bundle_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

void Scaleform_Render_Bundle_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(self[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_Scaleform_Render_Bundle_dtor

// @f4 0x142398f00  Scaleform/render/Render_PrimitiveBundle.cpp:94
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_dtor {
struct ComplexPrimitiveBundle;
struct MemoryHeap;

struct ComplexPrimitiveBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    unsigned char m40; // +0x40
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
extern unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle[];
extern unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle(void*);

void Scaleform_Render_ComplexPrimitiveBundle_dtor(ComplexPrimitiveBundle* apArg1)
{
    apArg1->m0 = Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle;
    apArg1->m38 = Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem;
    Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle(&apArg1->m40);
    apArg1->m38 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_dtor

// @f4 0x142398f60
namespace ns_Scaleform_Render_DrawableBundle_dtor {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_Bundle_vftable[];

void Scaleform_RefCountNTSImplCore_dtor(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer
{
    ~Buffer() { Scaleform_Memory_pGlobalHeap->Free(data); }
    void* data;
};

struct DrawableBundle
{
    void Scaleform_Render_DrawableBundle_dtor(); // destructor

    void** vtable; // 0x00
    void*  unk08;
    Buffer buffer; // 0x10
};

// Frees the buffer, then runs the base destructor.
void DrawableBundle::Scaleform_Render_DrawableBundle_dtor()
{
    vtable = Scaleform_Render_Bundle_vftable;
    buffer.~Buffer();
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_DrawableBundle_dtor

// @f4 0x142398fa0
namespace ns_Scaleform_Render_FilterBundle_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* object);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* object);
extern "C" uint8_t Scaleform_Render_Bundle_vftable[];

// The allocator interface with the free slot at 0x60.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[12];                     // 0x00..0x5f
    void (*m_vfunc60)(void* self, void* ptr);  // 0x60
};

// src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// src: reasoned name — tears the object down.
struct FilterBundle
{
    void* m_pVtable;           // 0x00
    uint8_t m_auGap08[8];
    void* m_pField10;          // 0x10
    uint8_t m_auGap18[0x20];
    uint8_t m_kField38[0x50];  // 0x38
    void* m_pField88;          // 0x88
};

void Scaleform_Render_FilterBundle_dtor(FilterBundle* self)
{
    char* sub = (char*)self->m_kField38;
    if (self->m_pField88)
        Scaleform_RefCountImpl_Release(self->m_pField88);

    Scaleform_Render_CacheablePrimitive_dtor(sub);

    void** slot = &self->m_pVtable;
    *slot = Scaleform_Render_Bundle_vftable;

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    allocator->m_pVtable->m_vfunc60(allocator, self->m_pField10);

    Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_FilterBundle_dtor

// @f4 0x142399000
namespace ns_Scaleform_Render_FilterPrimitive_dtor {
struct FilterPrimitive;

struct FilterPrimitive
{
	char pad00[0x50];
	unsigned __int64 pFilters;
};

void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_CacheablePrimitive_dtor(FilterPrimitive*);

void Scaleform_Render_FilterPrimitive_dtor(FilterPrimitive* apThis)
{
	unsigned __int64 u502 = apThis->pFilters;
	if (u502)
	{
	Scaleform_RefCountImpl_Release(u502);
	}
	Scaleform_Render_CacheablePrimitive_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_dtor

// @f4 0x142399030
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_dtor {
// src: reasoned name from the vtable-style sentinel compare and the two call sites
extern "C" void Scaleform_RefCountImpl_Release(void* arg);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* arg);
extern "C" char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct TrackedHandle {
    void* handle;   // offset 0
    void* owner;    // offset 8
};

void ReleaseTrackedHandle(TrackedHandle* self)
{
    if (self->owner)
        Scaleform_RefCountImpl_Release(self->owner);
    if (self->handle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*(void**)self->handle);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_dtor

// @f4 0x142399070
namespace ns_Scaleform_Render_MaskBundle_dtor {
extern const unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[]; // RenderQueueItem::Interface vftable
extern const unsigned char Scaleform_Render_Bundle_vftable[]; // MaskBundle vftable
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // pGlobalHeap

void Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(void* p);
void Scaleform_RefCountImplCore_dtor(void* p);
void Scaleform_RefCountNTSImplCore_dtor(void* p);

struct GlobalHeap
{
    void* vtable;
};

struct MaskPrimitive
{
    void* vftable0;         // 0x38
    unsigned char pad40[8]; // 0x40
    void* vftable1;         // 0x48
    void* maskAreasData;    // 0x50

    void destroy()
    {
        Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(&maskAreasData);
        vftable1 = (void*)Scaleform_Render_RenderQueueItem_Interface_vftable;
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct MaskBundle
{
    void* volatile vftable;    // 0x00
    unsigned char pad08[8];    // 0x08
    void* volatile entriesData; // 0x10
    unsigned char pad18[0x20]; // 0x18
    MaskPrimitive prim;        // 0x38

    void Scaleform_Render_MaskBundle_dtor();
};

// Scaleform::Render::MaskBundle::~MaskBundle  // src: PDB 1.10.155
void MaskBundle::Scaleform_Render_MaskBundle_dtor()
{
    prim.destroy();
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_MaskBundle_dtor

// @f4 0x1423990d0
namespace ns_Scaleform_Render_MaskPrimitive_dtor {
struct Member18
{
	char data[0x8];
};

struct MaskPrimitive
{
	char pad00[0x10];
	void** pVtable10;
	Member18 MaskAreas;
};
void Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(void* apThis);
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void Scaleform_RefCountImplCore_dtor(MaskPrimitive* apThis);

void Scaleform_Render_MaskPrimitive_dtor(MaskPrimitive* apThis)
{
	Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(&apThis->MaskAreas);
	apThis->pVtable10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_dtor

// @f4 0x142399100
namespace ns_Scaleform_Render_PrimitiveBundle_dtor {
struct EntryOwner;
void DestroyLinkedEntryOwner(EntryOwner* owner);

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_Bundle_vftable[];

void Scaleform_RefCountNTSImplCore_dtor(void* object); // base destructor

// A block owned through the global allocator.
struct Buffer
{
    ~Buffer() { Scaleform_Memory_pGlobalHeap->Free(data); }
    void* data;
};

struct PrimitiveBundle
{
    void Scaleform_Render_PrimitiveBundle_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Buffer buffer; // 0x10
    uint8_t          unk18[0x30];
    uint8_t          owner[8]; // 0x48
};

void PrimitiveBundle::Scaleform_Render_PrimitiveBundle_dtor()
{
    DestroyLinkedEntryOwner((EntryOwner*)owner);
    vtable = Scaleform_Render_Bundle_vftable;
    buffer.~Buffer();
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_dtor

// @f4 0x142399140
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_dtor {
struct ProjectionMatrix3DBundle;
struct Object2;
struct MemoryHeap;

struct ProjectionMatrix3DBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* Entries_Data_Data; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*);
void Scaleform_RefCountNTSImplCore_dtor(void*);

void Scaleform_Render_ProjectionMatrix3DBundle_dtor(ProjectionMatrix3DBundle* apThis)
{
    Object2* sub = (Object2*)&apThis->m40;
    sub->m0 = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase;
    sub->m10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub);
    apThis->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apThis->Entries_Data_Data)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_dtor

// @f4 0x1423992f0  Scaleform/render/Render_Primitive.h:1422
namespace ns_Scaleform_Render_UserDataPrimitive_dtor {
struct UserDataPrimitive;

struct UserDataPrimitive
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 pUserData;
};

extern char Scaleform_Render_UserDataPrimitive_vftable_RefCountBase[];
extern char Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(UserDataPrimitive*);

void Scaleform_Render_UserDataPrimitive_dtor(UserDataPrimitive* apThis)
{
	apThis->p0 = Scaleform_Render_UserDataPrimitive_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem;
	unsigned __int64 u182 = apThis->pUserData;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_dtor

// @f4 0x142399340
namespace ns_Scaleform_Render_ViewMatrix3DBundle_dtor {
extern const void *const Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase[];
extern const void *const Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern const void *const Scaleform_Render_Bundle_vftable[];
extern void *Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountImplCore_dtor(void *component);
extern void Scaleform_RefCountNTSImplCore_dtor(void *object);

// src: reasoned destruction of the alternate interface and managed resource.
void DestroyAlternateManagedDisplayNode(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  uint8_t *component = data + 0x40;
  *reinterpret_cast<const void *const **>(component) = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase;
  *reinterpret_cast<const void *const **>(component + 0x10) = Scaleform_Render_RenderQueueItem_Interface_vftable;
  Scaleform_RefCountImplCore_dtor(component);
  *reinterpret_cast<const void *const **>(data) = Scaleform_Render_Bundle_vftable;
  void *manager = Scaleform_Memory_pGlobalHeap;
  void *&resource = *reinterpret_cast<void **>(data + 0x10);
  typedef void (*Release)(void *, void *);
  reinterpret_cast<Release>((*static_cast<void ***>(manager))[12])(manager, resource);
  Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_dtor

// @f4 0x1423993b0  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new {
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new(uint64_t sz, uint64_t adr)
{
    uint32_t code = 0x43;
    Scaleform_Memory_pGlobalHeap->unknown070(adr, sz, &code);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountNTSImpl_67_operator_new

// @f4 0x142399400  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Bundle_operator_assign

// @f4 0x142399450  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexMesh_operator_assign

// @f4 0x1423994b0  Scaleform/render/Render_Matrix2x4.h:314
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool Scaleform_Render_operator_ne(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result != 0);
}

// @f4 0x1423995e0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MaskPrimitive {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MaskPrimitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MaskPrimitive

// @f4 0x142399620
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ProjectionMatrix3DPrimitive {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ProjectionMatrix3DPrimitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ProjectionMatrix3DPrimitive

// @f4 0x142399660
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_UserDataPrimitive {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_UserDataPrimitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_UserDataPrimitive

// @f4 0x1423996a0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ViewMatrix3DPrimitive {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_ViewMatrix3DPrimitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ViewMatrix3DPrimitive

// @f4 0x1423996e0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Bundle {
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

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Bundle(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_Bundle

// @f4 0x142399720
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_67 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_67(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_67

// @f4 0x142399760
namespace ns_Scaleform_Render_BlendModeBundle_scalar_deleting_dtor {
struct BlendModeBundle {
    void* vtable;
    uint64_t unk08;
    void* Entries_Data_Data;
    uint64_t unk18[4];
};

extern "C" void Scaleform_Render_CacheablePrimitive_dtor(void* self);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);
extern "C" void* Scaleform_Render_Bundle_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" BlendModeBundle* Scaleform_Render_BlendModeBundle_scalar_deleting_dtor(BlendModeBundle* self, uint32_t flags)
{
    Scaleform_Render_CacheablePrimitive_dtor(static_cast<uint8_t*>(static_cast<void*>(self)) + 0x38);
    self->vtable = &Scaleform_Render_Bundle_vftable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* iface = Scaleform_Memory_pGlobalHeap;
    void* arg = self->Entries_Data_Data;
    void** vt = *static_cast<void***>(iface);
    reinterpret_cast<void(*)(void*, void*)>(vt[0xc])(iface, arg);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if (flags & 1) {
        void* iface2 = Scaleform_Memory_pGlobalHeap;
        void** vt2 = *static_cast<void***>(iface2);
        reinterpret_cast<void(*)(void*, void*)>(vt2[0xc])(iface2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_scalar_deleting_dtor

// @f4 0x1423997c0
namespace ns_Scaleform_Render_BlendPrimitive_scalar_deleting_dtor {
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
void Scaleform_Render_CacheablePrimitive_dtor(void* apThis);

void* Scaleform_Render_BlendPrimitive_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_CacheablePrimitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_BlendPrimitive_scalar_deleting_dtor

// @f4 0x142399800
namespace ns_Scaleform_Render_Bundle_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

uint64_t * Scaleform_Render_Bundle_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_Bundle_scalar_deleting_dtor

// @f4 0x142399860
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor {
extern const unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[]; // RenderQueueItem::Interface vftable
extern const unsigned char Scaleform_Render_Bundle_vftable[]; // Bundle vftable
extern const unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle[]; // ComplexPrimitiveBundle vftable (Bundle base)
extern const unsigned char Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem[]; // ComplexPrimitiveBundle vftable (Interface base)
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // Scaleform::Memory::pGlobalHeap

void Scaleform_RefCountNTSImplCore_dtor(void* self);      // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155
void Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle(void* instances); // Scaleform::ArrayDataBase<InstanceEntry>::~ArrayDataBase  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Instances
{
    void* data;
};

namespace Scaleform { namespace Render {

struct ComplexPrimitiveBundle
{
    void* volatile vftable;          // 0x00
    unsigned char pad08[8];          // 0x08
    void* volatile entriesData;      // 0x10
    unsigned char pad18[0x20];       // 0x18
    void* volatile interfaceVftable; // 0x38
    Instances instances;             // 0x40

    ComplexPrimitiveBundle* Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor(int flags);
};

// Scaleform::Render::ComplexPrimitiveBundle::`scalar deleting destructor'  // src: PC_PDB_2019 0x142399860
ComplexPrimitiveBundle* ComplexPrimitiveBundle::Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor(int flags)
{
    vftable = (void*)Scaleform_Render_ComplexPrimitiveBundle_vftable_Bundle;
    interfaceVftable = (void*)Scaleform_Render_ComplexPrimitiveBundle_vftable_RenderQueueItem;
    Scaleform_ArrayDataBase_dtor_ComplexPrimitiveBundle(&instances);
    interfaceVftable = (void*)Scaleform_Render_RenderQueueItem_Interface_vftable;
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}

}}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_scalar_deleting_dtor

// @f4 0x1423998e0
namespace ns_Scaleform_Render_DrawableBundle_scalar_deleting_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t Scaleform_Render_Bundle_vftable[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(uint64_t);

uint64_t * Scaleform_Render_DrawableBundle_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_Render_Bundle_vftable);
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1[2]));
  Scaleform_RefCountNTSImplCore_dtor((uint64_t)(argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_scalar_deleting_dtor

// @f4 0x1423999c0
namespace ns_Scaleform_Render_FilterPrimitive_scalar_deleting_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct FilterSet
{
    void Scaleform_RefCountImpl_Release();
};

struct FilterPrimitive
{
    const void* const* vtable;
    uint64_t unk08;
    const void* const* interfaceVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PrimitiveArea_Data_Data;
    uint64_t PrimitiveArea_Data_Size;
    uint64_t PrimitiveArea_Data_Policy;
    uint64_t unk48;
    FilterSet* resource;

    void Scaleform_Render_CacheablePrimitive_dtor();
    FilterPrimitive* Scaleform_Render_FilterPrimitive_scalar_deleting_dtor(uint32_t flags);
};

FilterPrimitive* FilterPrimitive::Scaleform_Render_FilterPrimitive_scalar_deleting_dtor(uint32_t flags)
{
    if (resource)
        resource->Scaleform_RefCountImpl_Release();
    Scaleform_Render_CacheablePrimitive_dtor();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_scalar_deleting_dtor

// @f4 0x142399a10
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor {
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_Render_MatrixPoolImpl_DataHeader_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value291 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value291);
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value441);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InstanceEntry_scalar_deleting_dtor

// @f4 0x142399a60
namespace ns_Scaleform_Render_MaskBundle_scalar_deleting_dtor {
struct MaskBundle;
struct Object2;
struct MemoryHeap;

struct MaskBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* Entries_Data_Data; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* Prim_MaskAreas_Data_Data; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(void*);

void* Scaleform_Render_MaskBundle_scalar_deleting_dtor(MaskBundle* apArg1, int apArg2)
{
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1 + 0x38);
    Scaleform_ArrayDataBase_dtor_MatrixPoolImpl((uint8_t*)apArg1 + 0x50);
    apArg1->m48 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub);
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->Entries_Data_Data)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MaskBundle_scalar_deleting_dtor

// @f4 0x142399ae0
namespace ns_Scaleform_Render_MaskPrimitive_scalar_deleting_dtor {
struct MaskPrimitive;
class MemoryHeap;

struct MaskPrimitive
{
	char pad00[0x10];
	char* p10;
	Member18_Object k18;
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
	virtual void Free(MaskPrimitive*);
};

extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(void*);
void Scaleform_RefCountImplCore_dtor(MaskPrimitive*);

MaskPrimitive* Scaleform_Render_MaskPrimitive_scalar_deleting_dtor(MaskPrimitive* apThis, unsigned int auiArg1)
{
	Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(&apThis->k18);
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->Free(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_scalar_deleting_dtor

// @f4 0x142399b30
namespace ns_Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor {
// Scaleform::Render::PrimitiveBundle::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char Scaleform_Render_Bundle_vftable[]; // Bundle vftable  // src: PDB 1.10.155
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;      // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

void Scaleform_Render_Primitive_dtor(void* prim);  // Scaleform::Render::Primitive::~Primitive  // src: PDB 1.10.155
void Scaleform_RefCountNTSImplCore_dtor(void* self);  // Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore  // src: PDB 1.10.155

struct GlobalHeap
{
    void* vtable;
};

struct Primitive
{
    void* vftable; // 0x00
};

struct PrimitiveBundle
{
    void* volatile vftable;      // 0x00
    unsigned char pad08[8];      // 0x08
    void* volatile entriesData;  // 0x10
    unsigned char pad18[0x30];   // 0x18
    Primitive prim;              // 0x48

    PrimitiveBundle* Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor(int flags);
};

PrimitiveBundle* PrimitiveBundle::Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor(int flags)
{
    Scaleform_Render_Primitive_dtor(&prim);
    vftable = (void*)Scaleform_Render_Bundle_vftable;
    GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
    ((void (**)(void*, void*))heap->vtable)[0x0c](heap, entriesData);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if ((flags & 1) != 0)
    {
        GlobalHeap* ownerHeap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (**)(void*, void*))ownerHeap->vtable)[0x0c](ownerHeap, this);
    }
    return this;
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_scalar_deleting_dtor

// @f4 0x142399b90
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor {
struct ProjectionMatrix3DBundle;
struct Object2;
struct MemoryHeap;

struct ProjectionMatrix3DBundle
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* Entries_Data_Data; // +0x10
    uint8_t pad18[0x28];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern unsigned char Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_Bundle_vftable[];
void Scaleform_RefCountImplCore_dtor(Object2*, int);
void Scaleform_RefCountNTSImplCore_dtor(void*);

void* Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor(ProjectionMatrix3DBundle* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m40;
    sub->m0 = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase;
    sub->m10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(sub, apArg2);
    apArg1->m0 = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->Entries_Data_Data)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_scalar_deleting_dtor

// @f4 0x142399c10
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor {
// Dispatch tables installed by this function on the two levels of the object.
extern "C" void* Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase[];
extern "C" void* Scaleform_Render_RenderQueueItem_Interface_vftable[];

// The Scaleform ref-count base constructor: installs its own vtable in the object.
void Scaleform_RefCountImplCore_dtor(void* object);

// Interface called on the global service when the caller asks for registration.
struct ServiceVtable {
    char unk00[0x60];
    void (*registerObject)(void* service, void* object);
};

struct Service {
    ServiceVtable* vtable;
};

extern "C" Service* Scaleform_Memory_pGlobalHeap;

// Object rebuilt in place: its own vtable, its nested table and, optionally,
// registration with the global service.
struct ProjectionMatrix3DPrimitive {
    void* vtable;
    uint64_t unk08;
    void* innerVtable;
};

ProjectionMatrix3DPrimitive* Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor(ProjectionMatrix3DPrimitive* self, uint32_t flags)
{
    self->vtable = Scaleform_Render_ProjectionMatrix3DPrimitive_vftable_RefCountBase;
    self->innerVtable = Scaleform_Render_RenderQueueItem_Interface_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->vtable->registerObject(Scaleform_Memory_pGlobalHeap, self);
    return self;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_scalar_deleting_dtor

// @f4 0x142399c60
namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor {
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_RenderQueueItem_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_RQII_EndMask_scalar_deleting_dtor

// @f4 0x142399c90
namespace ns_Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_scalar_deleting_dtor

// @f4 0x142399cc0
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_scalar_deleting_dtor

// @f4 0x142399cf0
namespace ns_Scaleform_Render_SKI_Filter_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_Filter_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_Filter_scalar_deleting_dtor

// @f4 0x142399d20
namespace ns_Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_scalar_deleting_dtor

// @f4 0x142399d50
namespace ns_Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_scalar_deleting_dtor

// @f4 0x142399d80
namespace ns_Scaleform_Render_SKI_Primitive_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_Primitive_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_Primitive_scalar_deleting_dtor

// @f4 0x142399db0
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_scalar_deleting_dtor

// @f4 0x142399de0
namespace ns_Scaleform_Render_SKI_UserData_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_UserData_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_UserData_scalar_deleting_dtor

// @f4 0x142399e10
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_scalar_deleting_dtor

// @f4 0x142399e40
namespace ns_Scaleform_Render_SortKeyInterface_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SortKeyInterface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_scalar_deleting_dtor

// @f4 0x142399e70
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor {
extern void* Scaleform_Render_SortKeyInterface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_SortKeyInterface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_scalar_deleting_dtor

// @f4 0x142399ea0
typedef void (*DeallocateFn)(void* allocator, void* block);

extern "C" {
void Scaleform_Render_UserDataBundle_dtor(void* self, uint32_t flags);
extern void* Scaleform_Memory_pGlobalHeap;
}

// src: modding community (the engine's global allocator exposes its free routine
// through vtable slot 12, the same slot used by the array allocator's Deallocate path).
void* Scaleform_Render_UserDataBundle_scalar_deleting_dtor(void* self, uint32_t flags)
{
    Scaleform_Render_UserDataBundle_dtor(self, flags);
    if (flags & 1u) {
        ((DeallocateFn*)*(void**)Scaleform_Memory_pGlobalHeap)[12](Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}

// @f4 0x142399ee0
namespace ns_Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor {
struct UserDataPrimitive;
class MemoryHeap;

struct UserDataPrimitive
{
	char* p0;
	char pad08[0x8];
	char* p10;
	unsigned __int64 pUserData;
};

class MemoryHeap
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
	virtual void V12(UserDataPrimitive*);
};

extern char Scaleform_Render_UserDataPrimitive_vftable_RefCountBase[];
extern char Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(UserDataPrimitive*);

UserDataPrimitive* Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor(UserDataPrimitive* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_UserDataPrimitive_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_UserDataPrimitive_vftable_RenderQueueItem;
	unsigned __int64 u182 = apThis->pUserData;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_UserDataPrimitive_scalar_deleting_dtor

// @f4 0x142399f50
namespace ns_Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor {
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void V00();
        virtual void V01();
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void V05();
        virtual void V06();
        virtual void V07();
        virtual void V08();
        virtual void V09();
        virtual void V10();
        virtual void V11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase[];
extern const void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern const void* Scaleform_Render_Bundle_vftable[];

// RefCountImplCore and RefCountNTSImplCore destructors.
void Scaleform_RefCountImplCore_dtor(void* apObject);
void Scaleform_RefCountNTSImplCore_dtor(void* apObject);

struct ViewMatrix3DPrimitive
{
    const void* const* vtable;
    int32_t iRefCount;
    const void* const* vtable10;
    void* unk18;
    void* unk20;
    void* unk28;
    void Destroy()
    {
        vtable = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase;
        vtable10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct EntryArray
{
    void* pData;
    uint64_t uiSize;
    uint64_t uiPolicy;

};

struct ViewMatrix3DBundle
{
    void* Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor(uint32_t auiFlags);

    const void* const* vtable;
    int32_t iRefCount;
    void* pEntries;
    void* Entries_Data_Size;
    void* Entries_Data_Policy_Capacity;
    void* pTop;
    void* unk30;
    void* unk38;
    ViewMatrix3DPrimitive Prim;
};

// Scalar deleting destructor: destroys the primitive, then the bundle, and frees the object when asked.
void* ViewMatrix3DBundle::Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor(uint32_t auiFlags)
{
    Prim.Destroy();
    const void* const** pSlot = &vtable;
    *pSlot = Scaleform_Render_Bundle_vftable;
    Scaleform_Memory_pGlobalHeap->Free(pEntries);
    Scaleform_RefCountNTSImplCore_dtor(this);
    if (auiFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_scalar_deleting_dtor

// @f4 0x142399fd0
namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor {
struct ViewMatrix3DPrimitive;
class MemoryHeap;

struct ViewMatrix3DPrimitive
{
	char* p0;
	char pad08[0x8];
	char* p10;
};

class MemoryHeap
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
	virtual void V12(ViewMatrix3DPrimitive*);
};

extern char Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase[];
extern char Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor();

ViewMatrix3DPrimitive* Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor(ViewMatrix3DPrimitive* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_ViewMatrix3DPrimitive_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_RenderQueueItem_Interface_vftable;
	Scaleform_RefCountImplCore_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DPrimitive_scalar_deleting_dtor

// @f4 0x14239a020  Scaleform/render/Render_PrimitiveBundle.cpp:822
struct Scaleform_Render_SKI_UserData_AcceptMatch_Item
{
    uint8_t unk00[0x1c];
    bool    active; // 0x1c
    uint8_t unk1d[3];
    uint8_t flags;  // 0x20
};

// Reasoned: whether two items are the same and not an active flagged one.
struct Scaleform_Render_SKI_UserData_AcceptMatch_Object
{
    bool Scaleform_Render_SKI_UserData_AcceptMatch(const Scaleform_Render_SKI_UserData_AcceptMatch_Item* a, const Scaleform_Render_SKI_UserData_AcceptMatch_Item* b) const;
};

bool Scaleform_Render_SKI_UserData_AcceptMatch_Object::Scaleform_Render_SKI_UserData_AcceptMatch(const Scaleform_Render_SKI_UserData_AcceptMatch_Item* a, const Scaleform_Render_SKI_UserData_AcceptMatch_Item* b) const
{
    if (a != b)
        return false;
    if (!a)
        return true;
    return !((a->flags & 4) && a->active);
}

// @f4 0x14239a050  Scaleform/render/Render_PrimitiveBundle.cpp:339
class Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x8 on the object, if any (the owner is not used).
struct Scaleform_Render_SKI_ComplexPrimitive_AddRef_Owner
{
    void Scaleform_Render_SKI_ComplexPrimitive_AddRef(Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object* object);
};

void Scaleform_Render_SKI_ComplexPrimitive_AddRef_Owner::Scaleform_Render_SKI_ComplexPrimitive_AddRef(Scaleform_Render_SKI_ComplexPrimitive_AddRef_Object* object)
{
    if (object)
        object->Unk01();
}

// @f4 0x14239a070  Scaleform/render/Render_Bundle.h:180
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_AddRef()
{
}

// @f4 0x14239a080  Scaleform/render/Render_Bundle.h:195
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef {
void Scaleform_RefCountImpl_AddRef(void*);

void Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef(void*, void* p)
{
    if (p != 0) {
        Scaleform_RefCountImpl_AddRef(p);
    }
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_AddRef

// @f4 0x14239a260  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_ComplexPrimitiveBundle {
struct DataHeader
{
    void* pHandle;
    uint32_t RefCount;
};

struct EntryHandle
{
    DataHeader* pHeader;
};


extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_RefCountImpl_AddRef(Resource* resource) throw();

struct HMatrix
{
    EntryHandle* handle;

    HMatrix(const HMatrix& source) throw() : handle(source.handle)
    {
        if (handle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ++handle->pHeader->RefCount;
    }
};

struct ResourceReference
{
    Resource* resource;

    ResourceReference(const ResourceReference& source) throw()
    {
        if (source.resource)
            Scaleform_RefCountImpl_AddRef(source.resource);
        resource = source.resource;
    }
};

struct InstanceEntry
{
    HMatrix name;
    ResourceReference resource;
};

void Scaleform_ConstructorMov_Construct_ComplexPrimitiveBundle(InstanceEntry* p, const InstanceEntry& source)
{
    new (p) InstanceEntry(source);
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_ComplexPrimitiveBundle

// @f4 0x14239a300  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_ComplexPrimitiveBundle {
uint64_t Scaleform_Render_MatrixPoolImpl_DataHeader_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_ConstructorMov_Destruct_ComplexPrimitiveBundle(uint64_t p)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(p + 0x8);
    if (value1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(p);
        if (value2 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
            return reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        return Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value3);
    }
    Scaleform_RefCountImpl_Release(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(p);
    if (value3 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
    return Scaleform_Render_MatrixPoolImpl_DataHeader_Release(value4);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_ComplexPrimitiveBundle

// @f4 0x14239a350  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct EntryHandle
{
	void* pHeader;
};

void Scaleform_RefCountImpl_Release(void* a_object);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* a_payload);

extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct InstanceEntry
{
	EntryHandle* m_data;
	void* m_object;

	~InstanceEntry()
	{
		if (m_object)
			Scaleform_RefCountImpl_Release(m_object);
		if (m_data != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
			Scaleform_Render_MatrixPoolImpl_DataHeader_Release(m_data->pHeader);
	}
};

void Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle(InstanceEntry* p, unsigned long long count)
{
	p += count - 1;
	for (unsigned long long i = 0; i < count; ++i, --p)
		p->~InstanceEntry();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle

// @f4 0x14239a3c0  Scaleform/render/Render_PrimitiveBundle.h:183
namespace ns_Scaleform_Render_BlendModeBundle_Draw {
struct Context
{
    void* object;
    void* extra;
};

class HAL
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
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
    virtual void Visit(Context* context);     // slot 33 (+0x108)
};

struct BlendPrimitive { uint8_t bytes[0x10]; };

class BlendModeBundle
{
public:
    void Scaleform_Render_BlendModeBundle_Draw(HAL* visitor);

    uint8_t pad00[0x38];
    BlendPrimitive Prim;          // 0x38
    BlendPrimitive part48;          // 0x48
};

void BlendModeBundle::Scaleform_Render_BlendModeBundle_Draw(HAL* hal)
{
    Context context;
    BlendPrimitive* p = &Prim;
    if (p)
        p = &part48;
    context.object = p;
    context.extra = 0;
    hal->Visit(&context);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_Draw

// @f4 0x14239a400  Scaleform/render/Render_PrimitiveBundle.cpp:98
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Draw {
// Scaleform::Render::ComplexPrimitiveBundle::Draw - queues each visible instance
// with the render HAL, skipping consecutive entries that share a mesh.  // src: PDB 1.10.155

struct ScaleformMesh;

struct MeshPtr {
    ScaleformMesh* pObject;
};

struct InstanceEntry {
    void* reserved;
    MeshPtr mesh;
};

struct InstanceArray {
    InstanceEntry* data;
    uint64_t size;
};

struct QueueItem {
    void* interfacePtr;
    uint64_t index;
};

struct HALVTable {
    char reserved[0x108];
    void (*draw)(void* hal, const QueueItem* item);
};

struct HAL {
    HALVTable* vtbl;
};

struct ComplexPrimitiveBundle {
    char reserved[0x38];
    void* interfacePtr;
    InstanceArray instances;
    void Draw(HAL* hal);
};

void ComplexPrimitiveBundle::Draw(HAL* hal)
{
    uint64_t size = instances.size;
    uint64_t index = 0;
    if (size != 0)
    {
        void* iface = &interfacePtr;

        do
        {
            QueueItem item;
            item.interfacePtr = iface;
            item.index = index;
            hal->vtbl->draw(hal, &item);

            ScaleformMesh* pObject = instances.data[index].mesh.pObject;
            uint64_t count = instances.size - 1;
            if (index < count)
            {
                MeshPtr* mesh = &instances.data[index + 1].mesh;
                do
                {
                    if (mesh->pObject != pObject)
                        break;
                    ++index;
                    mesh += 2;
                } while (index < count);
            }
            ++index;
        } while (index < size);
    }
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_Draw

// @f4 0x14239a4b0  Scaleform/render/Render_PrimitiveBundle.h:162
namespace ns_Scaleform_Render_FilterBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct FilterPrimitive : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct HAL
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct FilterBundle
{
    void Scaleform_Render_FilterBundle_Draw(HAL* visitor);

    uint8_t          unk00[0x38];
    FilterPrimitive member; // 0x38
};

void FilterBundle::Scaleform_Render_FilterBundle_Draw(HAL* hal)
{
    Arguments arguments(&member);
    hal->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_FilterBundle_Draw

// @f4 0x14239a4f0  Scaleform/render/Render_PrimitiveBundle.h:141
namespace ns_Scaleform_Render_MaskBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct MaskPrimitive : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct HAL
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct MaskBundle
{
    void Scaleform_Render_MaskBundle_Draw(HAL* visitor);

    uint8_t          unk00[0x38];
    MaskPrimitive Prim; // 0x38
};

void MaskBundle::Scaleform_Render_MaskBundle_Draw(HAL* hal)
{
    Arguments arguments(&Prim);
    hal->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_MaskBundle_Draw

// @f4 0x14239a530  Scaleform/render/Render_PrimitiveBundle.h:76
namespace ns_Scaleform_Render_PrimitiveBundle_Draw {
namespace Scaleform {
namespace Render {

struct RQCacheInterface {
    uint64_t cacheData;
};

struct PrimitiveBase {
    uint64_t vtableOrRef0;
    uint64_t ref1;
};

struct Primitive : public PrimitiveBase, public RQCacheInterface {
};

struct DrawableBundleArg {
    RQCacheInterface* item;
    uint64_t next;

    DrawableBundleArg(RQCacheInterface* pItem, void* pData = 0)
        : item(pItem)
        , next(reinterpret_cast<uint64_t>(pData))
    {
    }
};

struct HAL {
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Draw(const DrawableBundleArg& arg);
    void Draw(RQCacheInterface* pItem)
    {
        DrawableBundleArg arg(pItem);
        Draw(arg);
    }
};

struct TreeCacheRoot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    HAL* pHAL;
};

class DrawableBundle {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TreeCacheRoot* pRoot;
};

class PrimitiveBundle : public DrawableBundle {
public:
    Primitive Prim;

    void Draw();
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14239a530
void Scaleform::Render::PrimitiveBundle::Draw()
{
    pRoot->pHAL->Draw(&Prim);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_Draw

// @f4 0x14239a570  Scaleform/render/Render_PrimitiveBundle.h:216
namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_Draw {
struct ProjectionMatrix3DPrimitive {
    char data[0x10];
};

struct Pair {
    Pair(ProjectionMatrix3DPrimitive* p) : first(p), second(0) {}
    ProjectionMatrix3DPrimitive* first;
    void* second;
};

struct HAL {
    virtual void v0();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void v13();
    virtual void v14();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Visit(Pair* pair);
};

struct ProjectionMatrix3DBundle {
    char pad00[0x40];
    ProjectionMatrix3DPrimitive Prim;      // 0x40
    ProjectionMatrix3DPrimitive part50;      // 0x50

    void Scaleform_Render_ProjectionMatrix3DBundle_Draw(HAL* target);
};

void ProjectionMatrix3DBundle::Scaleform_Render_ProjectionMatrix3DBundle_Draw(HAL* hal)
{
    ProjectionMatrix3DPrimitive* p = &Prim;
    if (p)
        p = &part50;
    Pair pair(p);
    hal->Visit(&pair);
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DBundle_Draw

// @f4 0x14239a5b0  Scaleform/render/Render_PrimitiveBundle.h:227
namespace ns_Scaleform_Render_UserDataBundle_Draw {
struct Part { char pad[16]; };
struct Pair { void* a; void* b; };
struct HAL {     virtual void v0();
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Visit(Pair* p); };
    struct UserDataBundle { char pad[0x38]; Part part38; Part part48;
    void Draw(HAL* t);
};

void UserDataBundle::Draw(HAL* hal)
{
    Part* p = &part38;
    if (p) p = &part48;
    Pair pr;
    pr.a = p;
    pr.b = 0;
    hal->Visit(&pr);
}
}   // namespace ns_Scaleform_Render_UserDataBundle_Draw

// @f4 0x14239a5f0  Scaleform/render/Render_PrimitiveBundle.h:202
namespace ns_Scaleform_Render_ViewMatrix3DBundle_Draw {
// The member's two bases; the second sits at 0x10.
struct BaseA
{
    void* unk00;
    void* unk08;
};

struct BaseB
{
    void* unk00;
};

struct ViewMatrix3DPrimitive : BaseA, BaseB
{
};

// What the visitor is handed: the second base and a null.
struct Arguments
{
    Arguments(BaseB* b) : base(b), unk08(NULL) {}

    BaseB* base;
    void*            unk08;
};

struct HAL
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments* arguments); // slot 33
};

struct ViewMatrix3DBundle
{
    void Scaleform_Render_ViewMatrix3DBundle_Draw(HAL* visitor);

    uint8_t          unk00[0x40];
    ViewMatrix3DPrimitive Prim; // 0x40
};

void ViewMatrix3DBundle::Scaleform_Render_ViewMatrix3DBundle_Draw(HAL* hal)
{
    Arguments arguments(&Prim);
    hal->Visit(&arguments);
}
}   // namespace ns_Scaleform_Render_ViewMatrix3DBundle_Draw

// @f4 0x14239a630  Scaleform/render/Render_PrimitiveBundle.cpp:570
namespace ns_Scaleform_Render_SKI_BlendMode_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct BundleEntry {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class HAL {
public:
    virtual void Unknown00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Renderer2DImpl {
    char unknown000[0x50];
    HAL* pHal;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_BlendMode_DrawBundleEntry(void* unused1, void* unused2, BundleEntry* p, Renderer2DImpl* r2d)
{
    Owner* owner = p->owner;
    if (owner) {
        HAL* receiver = r2d->pHal;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_DrawBundleEntry

// @f4 0x14239a680  Scaleform/render/Render_PrimitiveBundle.cpp:356
void Scaleform_Render_ComplexPrimitiveBundle_Draw(void* target, void* value);

struct Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_A
{
    uint8_t unk00[0x28];
    void*   target; // 0x28
};

struct Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_B
{
    uint8_t unk00[0x50];
    void*   value; // 0x50
};

// Reasoned: a callback: hands B's value to A's target when there is one (the first arguments are not used).
void Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry(void*, void*, Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_A* a, Scaleform_Render_SKI_ComplexPrimitive_DrawBundleEntry_B* b)
{
    if (a->target)
        Scaleform_Render_ComplexPrimitiveBundle_Draw(a->target, b->value);
}

// @f4 0x14239a6a0  Scaleform/render/Render_PrimitiveBundle.cpp:639
namespace ns_Scaleform_Render_SKI_Filter_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct BundleEntry {
    char unknown000[0x28];
    Owner* pBundle;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class HAL {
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
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Renderer2DImpl {
    char unknown000[0x50];
    HAL* pHal;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_Filter_DrawBundleEntry(void* unused1, void* unused2, BundleEntry* p, Renderer2DImpl* r2d)
{
    Owner* owner = p->pBundle;
    if (owner) {
        HAL* receiver = r2d->pHal;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_Filter_DrawBundleEntry

// @f4 0x14239a6f0  Scaleform/render/Render_PrimitiveBundle.cpp:471
namespace ns_Scaleform_Render_SKI_MaskEnd_DrawBundleEntry {
class HAL {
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

extern unsigned char Scaleform_Render_SKI_MaskEnd_RQII_Instance[];

uint64_t Scaleform_Render_SKI_MaskEnd_DrawBundleEntry(uint64_t self, uint64_t data, uint64_t arg3, uint64_t r2d)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 rqi;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(r2d + 0x50);
    rqi.value2 = data;
    rqi.value1 = reinterpret_cast<uintptr_t>(Scaleform_Render_SKI_MaskEnd_RQII_Instance);
    const uint64_t callResult1 = reinterpret_cast<HAL*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&rqi));
    return callResult1;
}
}   // namespace ns_Scaleform_Render_SKI_MaskEnd_DrawBundleEntry

// @f4 0x14239a720  Scaleform/render/Render_PrimitiveBundle.cpp:421
namespace ns_Scaleform_Render_SKI_MaskStart_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct BundleEntry {
    char unknown000[0x28];
    Owner* pBundle;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class HAL {
public:
    virtual void Unknown00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Renderer2DImpl {
    char unknown000[0x50];
    HAL* pHal;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_MaskStart_DrawBundleEntry(void* unused1, void* unused2, BundleEntry* p, Renderer2DImpl* r)
{
    Owner* owner = p->pBundle;
    if (owner) {
        HAL* receiver = r->pHal;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_DrawBundleEntry

// @f4 0x14239a770  Scaleform/render/Render_PrimitiveBundle.cpp:320
namespace ns_Scaleform_Render_SKI_Primitive_DrawBundleEntry {
namespace Scaleform {
namespace Render {

struct Bundle;
struct BundleEntry;
struct Renderer2DImpl;
struct DrawTarget;

struct PtrBundle {
    Bundle* p;
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    unsigned int Reserved0;
    void* Key[2];
    PtrBundle pBundle;
};

struct Bundle {
    char Reserved0[0x40];
    void* RenderList;
    void* RenderData;
    void* Reserved50;
    void* ChainArg;
};

struct RenderList {
    char Reserved0[0x50];
    DrawTarget* Target;
};

struct RenderRequest {
    void* Source;
    void* Reserved;
};

struct DrawTarget {
    virtual void ReservedSlot00() = 0;
    virtual void ReservedSlot01() = 0;
    virtual void ReservedSlot02() = 0;
    virtual void ReservedSlot03() = 0;
    virtual void ReservedSlot04() = 0;
    virtual void ReservedSlot05() = 0;
    virtual void ReservedSlot06() = 0;
    virtual void ReservedSlot07() = 0;
    virtual void ReservedSlot08() = 0;
    virtual void ReservedSlot09() = 0;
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
    virtual void Draw(RenderRequest* request, BundleEntry* p, Renderer2DImpl* renderer) = 0;
};

struct SKI_Primitive {
    virtual void DrawBundleEntry(void*, BundleEntry*, Renderer2DImpl*);
};

// src: PC_PDB_2019 0x14239a770
void SKI_Primitive::DrawBundleEntry(void*, BundleEntry* p, Renderer2DImpl* renderer)
{
    Bundle* bundle = p->pBundle.p;
    if (!bundle)
        return;
    void* source = (&bundle->RenderData) ? (void*)&bundle->ChainArg : 0;
    RenderList* renderList = (RenderList*)bundle->RenderList;
    RenderRequest request;
    request.Source = source;
    RenderRequest* pRequest = &request;
    DrawTarget* target = renderList->Target;
    request.Reserved = 0;
    target->Draw(pRequest, p, renderer);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_SKI_Primitive_DrawBundleEntry

// @f4 0x14239a7c0  Scaleform/render/Render_PrimitiveBundle.cpp:753
struct EntryHeader {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryPayload {
    uint64_t unk00;
    uint64_t unk08;
};

struct ListenerEntry : EntryHeader, EntryPayload {
};

struct ListenerOwner {
    uint8_t unk00[0x40];
    ListenerEntry entry;
};

struct HandlerHolder {
    uint8_t unk00[0x28];
    ListenerOwner* owner;
};

struct HandlerMessage {
    EntryPayload* payload;
    uint64_t unk08;

    explicit HandlerMessage(EntryPayload* data) : payload(data), unk08(0) {}
};

class MessageSink {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Post(const HandlerMessage& message);
};

struct SinkHolder {
    uint8_t unk00[0x50];
    MessageSink* sink;
};

// Posts the owner's entry payload to the sink.
void Scaleform_Render_SKI_ProjectionMatrix3D_DrawBundleEntry(void* unused0, void* unused1, HandlerHolder* holder, SinkHolder* sinks) {
    ListenerOwner* owner = holder->owner;
    if (owner) {
        MessageSink* sink = sinks->sink;
        sink->Post(HandlerMessage(&owner->entry));
    }
}

// @f4 0x14239a810  Scaleform/render/Render_PrimitiveBundle.cpp:811
namespace ns_Scaleform_Render_SKI_UserData_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct BundleEntry {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class HAL {
public:
    virtual void Unknown00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Renderer2DImpl {
    char unknown000[0x50];
    HAL* pHal;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_UserData_DrawBundleEntry(void* unused1, void* unused2, BundleEntry* p, Renderer2DImpl* r2d)
{
    Owner* owner = p->owner;
    if (owner) {
        HAL* receiver = r2d->pHal;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_UserData_DrawBundleEntry

// @f4 0x14239a860  Scaleform/render/Render_PrimitiveBundle.cpp:696
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;
};

// src: reasoned name
struct BundleEntry {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class HAL {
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
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Renderer2DImpl {
    char unknown000[0x50];
    HAL* pHal;
};

// Hands the owner's member view to the context's receiver.
void Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry(void* unused1, void* unused2, BundleEntry* p, Renderer2DImpl* r2d)
{
    Owner* owner = p->owner;
    if (owner) {
        HAL* receiver = r2d->pHal;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_DrawBundleEntry

// @f4 0x14239a8b0  Scaleform/render/Render_Bundle.h:186
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_DrawBundleEntry()
{
}

// @f4 0x14239a8c0  Scaleform/render/Render_PrimitiveBundle.cpp:173
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_EmitToHAL {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveBundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239a8c0
namespace Scaleform {
typedef size_t              UPInt;
}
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
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    StrideArray(C* data, UPInt size, UPInt strideSize = sizeof(C))
        : pData(data), Size(size), StrideSize(strideSize)
    { }
};
}}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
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
class HAL;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    inline Color(UInt32 raw32)                                                ;
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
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
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
enum CacheType
{
    Cache_Mesh  = 0,
    Cache_Glyph = 1,
    Cache_Count
};
class RQCacheInterface
{
private:
    CacheBase*  pCaches[Cache_Count];
    unsigned    LockFlags;
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
    void*      GetData() const { return Data; }
protected:
    Interface* pImpl;
    void*      Data;
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
};
class ComplexMesh : public MeshBase
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
};
}}
namespace Scaleform { namespace Render {
class RenderQueue
{
public:
    class Iterator
    {
        RenderQueue *pQueue;
        unsigned    QueuePos;
    };
};
struct RQPrepareBuffer
{
    enum { BufferSize = sizeof(void*) * 24 };
    bool   IsProcessing(void* p) const { return p == pItem; }
private:
    void* pItem;
};
class RenderQueueProcessor
{
public:
    enum QueueProcessFilter
    {
        QPF_All,
        QPF_CacheableOnly,
    };
    HAL*               GetHAL() const       { return pHAL; }
	QueueProcessFilter GetQueueEmitFilter() const					{ return QueueEmitFilter; }
    RQPrepareBuffer*   GetPrepareItemBuffer() { return &PrepareItemBuffer; }
private:
    HAL*                    pHAL;
    RQCacheInterface        Caches;
    RenderQueue&            Queue;
    MeshCache::QueueMode    QueueMode;
	QueueProcessFilter      QueuePrepareFilter;
	QueueProcessFilter      QueueEmitFilter;
    RenderQueue::Iterator   CurrentItem;
    union {
        RQPrepareBuffer PrepareItemBuffer;
        UByte           PrepareItemBufferBytes[RQPrepareBuffer::BufferSize];
    };
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
};
}}
namespace Scaleform { namespace Render {
class ComplexPrimitiveBundle : public Bundle, public RenderQueueItem::Interface
{
public:
    virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
private:
    struct InstanceEntry
    {
        HMatrix          M;
        Ptr<ComplexMesh> pMesh;
    };
    UPInt   countConsecutiveMeshesAtIndex(UPInt i) const
    {
        UPInt        j = i, count = Instances.GetSize();
        ComplexMesh* mesh = Instances[i].pMesh;
        while((j < (count-1)) && (Instances[j+1].pMesh == mesh))
            j++;
        return j-i+1;
    }
    ArrayLH<InstanceEntry> Instances;
};
}}
namespace Scaleform { namespace Render {
void ComplexPrimitiveBundle::EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& qp)
{
    if ( qp.GetQueueEmitFilter() != RenderQueueProcessor::QPF_All )
        return;
    UPInt        index = (UPInt)item.GetData();
    ComplexMesh* mesh = Instances[index].pMesh;
    if (!qp.GetPrepareItemBuffer()->IsProcessing(&item) && mesh)
    {
        UPInt  instanceCount = countConsecutiveMeshesAtIndex(index);
        StrideArray<HMatrix> matrices(&Instances[index].M, instanceCount,
                                      sizeof(InstanceEntry));
        qp.GetHAL()->DrawProcessedComplexMeshes(mesh, matrices);
    }
}
}}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_EmitToHAL

// @f4 0x14239a970  Scaleform/render/Render_PrimitiveBundle.cpp:442
class DispatchInterface_24 {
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
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_15 {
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
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_SKI_MaskEnd_RQII_EndMask_EmitToHAL(uint64_t self, uint64_t item, uint64_t qp)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(qp + 0x30);
    if (!(value1 != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(item + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(qp);
        if (!(value2 != 1)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface_15*>(value3)->Invoke();
            return;
        }
        if (!(value2 != 2)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface_24*>(value3)->Invoke();
            return;
        }
        return;
    }
    return;
}

// @f4 0x14239a9a0  Scaleform/render/Render_CacheEffect.h:188
namespace ns_Scaleform_Render_BlendModeEffect_GetBoundsMatrix {
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_BlendModeEffect_GetBoundsMatrix(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace ns_Scaleform_Render_BlendModeEffect_GetBoundsMatrix

// @f4 0x14239a9c0  Scaleform/render/Render_CacheEffect.h:210
namespace ns_Scaleform_Render_FilterEffect_GetBoundsMatrix {
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_FilterEffect_GetBoundsMatrix(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace ns_Scaleform_Render_FilterEffect_GetBoundsMatrix

// @f4 0x14239a9e0  Scaleform/render/Render_CacheEffect.h:162
namespace ns_Scaleform_Render_MaskEffect_GetBoundsMatrix {
struct Reference {
  void *object;
  uint32_t count;
};

extern void *Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void **Scaleform_Render_MaskEffect_GetBoundsMatrix(void *object, void **output) {
  void *value = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xe0);
  *output = value;
  if (value != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
    Reference *reference = *static_cast<Reference **>(value);
    ++reference->count;
  }
  return output;
}
}   // namespace ns_Scaleform_Render_MaskEffect_GetBoundsMatrix

// @f4 0x14239aa00  Scaleform/render/Render_Primitive.h:798
// src: REASONED reads a 64-bit element at a signed index.
uint64_t ReadSignedIndexQword(const uint64_t* values, int32_t index) {
    return values[index];
}

// @f4 0x14239aa10  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_ComplexPrimitiveBundle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_ArrayDataBase_GetCapacity_ComplexPrimitiveBundle(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_ComplexPrimitiveBundle

// @f4 0x14239aa20  Scaleform/render/Render_PrimitiveBundle.cpp:26
namespace ns_Scaleform_Render_DrawableBundle_GetHAL {
struct Renderer2DImpl
{
    uint8_t unk00[0x50];
    void* pHal; // 0x50
};

struct DrawableBundle
{
    void* Scaleform_Render_DrawableBundle_GetHAL() const;

    uint8_t unk00[0x40];
    Renderer2DImpl* inner; // 0x40
};

// Returns the inner object's value.
void* DrawableBundle::Scaleform_Render_DrawableBundle_GetHAL() const
{
    return inner->pHal;
}
}   // namespace ns_Scaleform_Render_DrawableBundle_GetHAL

// @f4 0x14239aa30  Scaleform/render/Render_Primitive.h:952
// A 16-byte item.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};


// Scaleform_Render_Primitive_GetMatrix: returns the address of the item at an index in the list stored at offset 0x40.  src: reasoned name (placeholder kept)
Item* Scaleform_Render_Primitive_GetMatrix(char* self, uint32_t index)
{
    Item* items = *(Item**)(self + 0x40);
    return &items[index];
}

// @f4 0x14239aa40  Scaleform/render/Render_TreeCacheNode.h:583
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

int64_t Scaleform_Render_TreeCacheMeshBase_GetMatrixSafe(int64_t self)

{

  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x20);

  if (value1 == 0) {

    return reinterpret_cast<uintptr_t>(Scaleform_Render_Matrix2x4_float_Identity);

  }

  return (*(uint64_t *)

           (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +

           ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) &

         0xfffffffffffffffe) + 0x10;

}

// @f4 0x14239aaa0  Scaleform/render/Render_Queue.h:201
namespace ns_Scaleform_Render_RenderQueueProcessor_GetMeshCache {
struct RenderQueueProcessor {
    uint64_t pHAL;
    void* unk08;
    void* GetMeshCache();
};

void* RenderQueueProcessor::GetMeshCache() {
    return unk08;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetMeshCache

// @f4 0x14239aab0  Scaleform/render/Render_Queue.h:218
namespace ns_Scaleform_Render_RenderQueueProcessor_GetPrepareItemBuffer {
struct RenderQueueProcessor {
    uint64_t pHAL;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Queue;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t CurrentItem_pQueue;
    uint64_t unk40;
    uint8_t unk48;
    void* GetPrepareItemBuffer();
};

void* RenderQueueProcessor::GetPrepareItemBuffer() {
    return &unk48;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetPrepareItemBuffer

// @f4 0x14239aac0  Scaleform/render/Render_Bundle.h:245
namespace ns_Scaleform_Render_SortKey_GetPrimitiveFill {
struct SortKey {
    uint64_t unk00;
    void* unk08;
    void* GetPrimitiveFill();
};

void* SortKey::GetPrimitiveFill() {
    return unk08;
}
}   // namespace ns_Scaleform_Render_SortKey_GetPrimitiveFill

// @f4 0x14239aad0  Scaleform/render/Render_Queue.h:213
namespace ns_Scaleform_Render_RenderQueueProcessor_GetQueuePrepareFilter {
struct RenderQueueProcessor
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int Caches_LockFlags;
    int unk1c;
    int unk20;
    int unk24;
    int QueueMode;
    int QueuePrepareFilter;
    int GetQueuePrepareFilter() const;
};
int RenderQueueProcessor::GetQueuePrepareFilter() const
{
    return QueuePrepareFilter;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_GetQueuePrepareFilter

// @f4 0x14239aae0  Scaleform/render/Render_PrimitiveBundle.cpp:547
struct TypedEntry
{
    void* unk00;
    int kind;
};

int Scaleform_Render_SKI_BlendMode_GetRangeTransition(const TypedEntry* entry, void* context, TypedEntry* const* other)
{
    if ((*other)->kind == 7 && entry->kind == 6)
        return 2;
    return 0;
}

// @f4 0x14239ab00  Scaleform/render/Render_PrimitiveBundle.cpp:619
struct Scaleform_Render_SKI_Filter_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 8 and the other is type 9, else 0.
struct Scaleform_Render_SKI_Filter_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_Filter_GetRangeTransition(void* unused, Scaleform_Render_SKI_Filter_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_Filter_GetRangeTransition_Rule::Scaleform_Render_SKI_Filter_GetRangeTransition(void* unused, Scaleform_Render_SKI_Filter_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 9 && type == 8)
        return 2;
    return 0;
}

// @f4 0x14239ab20  Scaleform/render/Render_PrimitiveBundle.cpp:459
struct Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when the other object is of type 5, else 0 (the rule and the second argument are not used).
struct Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_MaskEnd_GetRangeTransition(void* unused, Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed* const* other) const;
};

int32_t Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Rule::Scaleform_Render_SKI_MaskEnd_GetRangeTransition(void* unused, Scaleform_Render_SKI_MaskEnd_GetRangeTransition_Typed* const* other) const
{
    int32_t result = 0;
    if ((*other)->type == 5)
        result = 2;
    return result;
}

// @f4 0x14239ab40  Scaleform/render/Render_PrimitiveBundle.cpp:411
struct StateObject {
    uint64_t unk00;
    uint32_t state;
};

// Scaleform_Render_SKI_MaskStart_GetRangeTransition: 1 when the object behind the pointer is in state 5.  src: reasoned name (placeholder kept)
int Scaleform_Render_SKI_MaskStart_GetRangeTransition(void* first, void* second, StateObject** object)
{
    return (*object)->state == 5;
}

// @f4 0x14239ab50  Scaleform/render/Render_PrimitiveBundle.cpp:735
struct Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 12 and the other is type 13, else 0.
struct Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Rule::Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ProjectionMatrix3D_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 13 && type == 12)
        return 2;
    return 0;
}

// @f4 0x14239ab70  Scaleform/render/Render_PrimitiveBundle.cpp:793
struct Scaleform_Render_SKI_UserData_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 14 and the other is type 15, else 0.
struct Scaleform_Render_SKI_UserData_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_UserData_GetRangeTransition(void* unused, Scaleform_Render_SKI_UserData_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_UserData_GetRangeTransition_Rule::Scaleform_Render_SKI_UserData_GetRangeTransition(void* unused, Scaleform_Render_SKI_UserData_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 15 && type == 14)
        return 2;
    return 0;
}

// @f4 0x14239ab90  Scaleform/render/Render_PrimitiveBundle.cpp:678
struct Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 10 and the other is type 11, else 0.
struct Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Rule
{
    int32_t Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Rule::Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition(void* unused, Scaleform_Render_SKI_ViewMatrix3D_GetRangeTransition_Typed* const* other) const
{
    if ((*other)->type == 11 && type == 10)
        return 2;
    return 0;
}

// @f4 0x14239abb0  Scaleform/render/Render_Bundle.h:182
// Returns zero.
int Scaleform_Render_SortKeyInterface_GetRangeTransition() { return 0; }

// @f4 0x14239abc0  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_ComplexPrimitiveBundle {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_ComplexPrimitiveBundle(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_ComplexPrimitiveBundle

// @f4 0x14239abd0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_ComplexPrimitiveBundle {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(void* self, void* a, uint64_t count);
extern "C" void memmove_2(void* dst, const void* src, uint64_t count);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" float Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct Cls {
    void* data;
    uint64_t size;
};

struct InstanceEntry {
    void* ptr;
    void* ref;
};

extern "C" void Scaleform_ArrayBase_InsertAt_ComplexPrimitiveBundle(Cls* self, uint64_t index, InstanceEntry* val)
{
    uint64_t oldSize = self->size;
    uint64_t newSize = oldSize + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(self, self, newSize);

    if (newSize > oldSize) {
        InstanceEntry* p = reinterpret_cast<InstanceEntry*>(reinterpret_cast<uint8_t*>(self->data) + (oldSize << 4));
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    p->ptr = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
                    p->ref = nullptr;
                }
                ++p;
                --count;
            } while (count != 0);
        }
    }

    uint64_t size = self->size;
    if (index < size - 1) {
        uint64_t n = size - index - 1;
        void* dst = reinterpret_cast<uint8_t*>(self->data) + (index << 4) + 0x10;
        void* srcp = reinterpret_cast<uint8_t*>(self->data) + (index << 4);
        memmove_2(dst, srcp, n << 4);
    }

    InstanceEntry* slot = reinterpret_cast<InstanceEntry*>(reinterpret_cast<uint8_t*>(self->data) + (index << 4));
    if (slot != nullptr) {
        void* p = val->ptr;
        slot->ptr = p;
        if (p != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
            void* v = *reinterpret_cast<void**>(p);
            ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
        }
        void* r = val->ref;
        if (r != nullptr) {
            Scaleform_RefCountImpl_AddRef(r);
        }
        slot->ref = val->ref;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_ComplexPrimitiveBundle

// @f4 0x14239ad50  Scaleform/render/Render_PrimitiveBundle.cpp:111
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InsertEntry {
struct DataHeader
{
    uint64_t pHandle;
    uint32_t RefCount;
};

struct EntryHandle
{
    DataHeader* pHeader;
};

struct TreeCacheMeshBase
{
    virtual void unk00();
    virtual void HandleChanges();
    virtual void UpdateChildSubtree();
    virtual void HandleRemoveNode();
    virtual void UpdateTransform();
    virtual void propagateMaskFlag();
    virtual void propagateScale9Flag();
    virtual void propagateEdgeAA();
    virtual void propagate3DFlag();
    virtual void UpdateBundlePattern();
    virtual void GetPatternChain();
    virtual void IsPatternChainValid();
    virtual void forceUpdateImages();
    virtual void ComputeFinalMatrix();
    virtual void* GetMesh();
    uint8_t padding[0xa8];
    EntryHandle* handle;
};

struct BundleEntry
{
    uint8_t unk00[0x38];
    TreeCacheMeshBase* worker;
};

struct ComplexPrimitiveBundle
{
    uint8_t unk00[0x40];
    uint64_t Instances_Data_Data;
};

struct InstanceEntry
{
    EntryHandle* handle;
    void* result;
};

extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_Render_Bundle_InsertEntry(void*, void*, void*);
void Scaleform_RefCountImpl_AddRef(void* result);
void Scaleform_ArrayBase_InsertAt_ComplexPrimitiveBundle(uint64_t* target, void* arg, InstanceEntry* pair);
void Scaleform_RefCountImpl_Release(void* result);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void*);

void Scaleform_Render_ComplexPrimitiveBundle_InsertEntry(ComplexPrimitiveBundle* source, void* index, BundleEntry* entry)
{
    Scaleform_Render_Bundle_InsertEntry(source, index, entry);

    TreeCacheMeshBase* worker = entry->worker;
    void* result = worker->GetMesh();

    InstanceEntry e;
    e.handle = worker->handle;

    if (e.handle != reinterpret_cast<EntryHandle*>(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))
        ++e.handle->pHeader->RefCount;

    if (result)
        Scaleform_RefCountImpl_AddRef(result);

    e.result = result;
    Scaleform_ArrayBase_InsertAt_ComplexPrimitiveBundle(&source->Instances_Data_Data, index, &e);

    if (e.result)
        Scaleform_RefCountImpl_Release(e.result);

    if (e.handle != reinterpret_cast<EntryHandle*>(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(e.handle->pHeader);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_InsertEntry

// @f4 0x14239aea0  Scaleform/render/Render_PrimitiveBundle.cpp:203
namespace ns_Scaleform_Render_MaskBundle_InsertEntry {
struct RefCounted {
    virtual void unk00();
    virtual int GetType();
    RefCounted* next;
    uint8_t unk10[0xd0];
    void* unkE0;
};

struct BundleEntry {
    uint8_t unk00[0x38];
    BundleEntry* unk38;
};

struct HMatrix {
    void* pHandle;
};

extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_Render_Bundle_InsertEntry(void* a, void* b, void* c);
void Scaleform_Render_MaskPrimitive_Insert(void* target, void* arg, HMatrix* wrapper);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* ptr);

void Scaleform_Render_MaskBundle_InsertEntry(void* self, void* index, BundleEntry* entry)
{
    Scaleform_Render_Bundle_InsertEntry(self, index, entry);

    BundleEntry* link = entry->unk38;
    link = link->unk38;
    RefCounted* item = (RefCounted*)link;
    while (item != 0)
    {
        if (item->GetType() == 4)
            break;
        item = item->next;
    }

    HMatrix wrapper;
    wrapper.pHandle = item->unkE0;
    if (wrapper.pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        ++*(int*)(*(uint8_t**)wrapper.pHandle + 8);

    Scaleform_Render_MaskPrimitive_Insert((uint8_t*)self + 0x38, index, &wrapper);

    void* p = wrapper.pHandle;
    if (p != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*(void**)p);
}
}   // namespace ns_Scaleform_Render_MaskBundle_InsertEntry

// @f4 0x14239af40  Scaleform/render/Render_PrimitiveBundle.cpp:63
namespace ns_Scaleform_Render_PrimitiveBundle_InsertEntry {
class Owner;

// The object whose state is recorded.
class TreeCacheMeshBase {
public:
    virtual void Unknown00();
    virtual void HandleChanges();
    virtual void UpdateChildSubtree();
    virtual void HandleRemoveNode();
    virtual void UpdateTransform();
    virtual void propagateMaskFlag();
    virtual void propagateScale9Flag();
    virtual void propagateEdgeAA();
    virtual void propagate3DFlag();
    virtual void UpdateBundlePattern();
    virtual void GetPatternChain();
    virtual void IsPatternChainValid();
    virtual void forceUpdateImages();
    virtual void ComputeFinalMatrix();
    virtual void* GetData();

    char unknown08[0xa8];
    char extraData[1];
};

struct Context {
    char unknown00[0x38];
    TreeCacheMeshBase* source;
};

void Scaleform_Render_Bundle_InsertEntry(Owner* owner, uint64_t id, Context* context);
void Scaleform_Render_Primitive_Insert(void* table, uint32_t id, void* data, void* extra);

class Owner {
public:
    void Record(uint64_t id, Context* context);

    char unknown00[0x48];
    char table[1];
};

// src: reasoned name (runs the base step, then records the source data and its extra data under the id)
void Owner::Record(uint64_t index, Context* entry)
{
    Scaleform_Render_Bundle_InsertEntry(this, index, entry);
    TreeCacheMeshBase* source = entry->source;
    Scaleform_Render_Primitive_Insert(table, static_cast<uint32_t>(index), source->GetData(), source->extraData);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_InsertEntry

// @f4 0x14239afb0  Scaleform/render/Render_PrimitiveBundle.cpp:142
uint64_t Scaleform_Render_MeshCache_PrepareComplexMesh(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t Scaleform_Render_ComplexPrimitiveBundle_Prepare(uint64_t self, uint64_t item, uint64_t qp, uint64_t waitForCache)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(qp + 0x2c);
    if (value101 != 0) {
        return 0;
    } else {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(item + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + ((value261 + value261) * 8) + 0x8);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(qp + 0x8);
        const uint64_t callResult501 = Scaleform_Render_MeshCache_PrepareComplexMesh(value461, value411, static_cast<uint32_t>(static_cast<uint8_t>(waitForCache)), waitForCache);
        if ((static_cast<uint8_t>(callResult501) != 0) || (item == (*reinterpret_cast<const uint64_t*>(qp + 0x48)))) {
            *reinterpret_cast<uint64_t*>(qp + 0x48) = 0;
            return 0;
        } else {
            *reinterpret_cast<uint64_t*>(qp + 0x48) = item;
            return 1;
        }
    }
}

// @f4 0x14239b020  Scaleform/render/Render_PrimitiveBundle.cpp:340
class Scaleform_Render_SKI_ComplexPrimitive_Release_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x10 on the object, if any (the owner is not used).
struct Scaleform_Render_SKI_ComplexPrimitive_Release_Owner
{
    void Scaleform_Render_SKI_ComplexPrimitive_Release(Scaleform_Render_SKI_ComplexPrimitive_Release_Object* object);
};

void Scaleform_Render_SKI_ComplexPrimitive_Release_Owner::Scaleform_Render_SKI_ComplexPrimitive_Release(Scaleform_Render_SKI_ComplexPrimitive_Release_Object* object)
{
    if (object)
        object->Unk02();
}

// @f4 0x14239b040  Scaleform/render/Render_Bundle.h:181
// Does nothing (an empty override or callback).
void Scaleform_Render_SortKeyInterface_Release()
{
}

// @f4 0x14239b050  Scaleform/render/Render_Bundle.h:196
namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_Release {
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_SortKeyInterface_RefCountImpl_Release(void*, void* p)
{
    if (p != 0) {
        Scaleform_RefCountImpl_Release(p);
    }
}
}   // namespace ns_Scaleform_Render_SortKeyInterface_RefCountImpl_Release

// @f4 0x14239b060  Scaleform/render/Render_PrimitiveBundle.cpp:258
namespace ns_Scaleform_Render_BlendModeBundle_RemoveEntries {
struct BlendModeBundle
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_CacheablePrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(BlendModeBundle* object, uint64_t value, void* target);

void Scaleform_Render_BlendModeBundle_RemoveEntries(BlendModeBundle* object, uint64_t index, void* count)
{
    Scaleform_Render_CacheablePrimitive_Remove(&object->child, (uint32_t)index, (uint32_t)(uintptr_t)count);
    Scaleform_Render_Bundle_RemoveEntries(object, index, count);
}
}   // namespace ns_Scaleform_Render_BlendModeBundle_RemoveEntries

// @f4 0x14239b0b0  Scaleform/render/Render_PrimitiveBundle.cpp:123
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries {
void Scaleform_ArrayBase_RemoveMultipleAt_ComplexPrimitiveBundle(unsigned __int64);
void Scaleform_Render_Bundle_RemoveEntries(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries(unsigned __int64 auiArg0, unsigned __int64 index, unsigned __int64 count)
{
	Scaleform_ArrayBase_RemoveMultipleAt_ComplexPrimitiveBundle(auiArg0 + 0x40);
	Scaleform_Render_Bundle_RemoveEntries(auiArg0, index, count);
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_RemoveEntries

// @f4 0x14239b0f0  Scaleform/render/Render_PrimitiveBundle.cpp:235
namespace ns_Scaleform_Render_FilterBundle_RemoveEntries {
struct FilterBundle
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_CacheablePrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(FilterBundle* object, uint64_t value, void* target);

void Scaleform_Render_FilterBundle_RemoveEntries(FilterBundle* object, uint64_t index, void* count)
{
    Scaleform_Render_CacheablePrimitive_Remove(&object->child, (uint32_t)index, (uint32_t)(uintptr_t)count);
    Scaleform_Render_Bundle_RemoveEntries(object, index, count);
}
}   // namespace ns_Scaleform_Render_FilterBundle_RemoveEntries

// @f4 0x14239b140  Scaleform/render/Render_PrimitiveBundle.cpp:212
namespace ns_Scaleform_Render_MaskBundle_RemoveEntries {
struct MaskBundle
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void Scaleform_Render_MaskPrimitive_Remove(void* field, uint64_t value, uint64_t index);
extern "C" void Scaleform_Render_Bundle_RemoveEntries(MaskBundle* object, uint64_t value, void* target);

void Scaleform_Render_MaskBundle_RemoveEntries(MaskBundle* object, uint64_t index, void* count)
{
    Scaleform_Render_MaskPrimitive_Remove(&object->child, (uint32_t)index, (uint32_t)(uintptr_t)count);
    Scaleform_Render_Bundle_RemoveEntries(object, index, count);
}
}   // namespace ns_Scaleform_Render_MaskBundle_RemoveEntries

// @f4 0x14239b190  Scaleform/render/Render_PrimitiveBundle.cpp:71
namespace ns_Scaleform_Render_PrimitiveBundle_RemoveEntries {
void Scaleform_Render_Primitive_Remove(unsigned __int64);
void Scaleform_Render_Bundle_RemoveEntries(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_Render_PrimitiveBundle_RemoveEntries(unsigned __int64 auiArg0, unsigned __int64 index, unsigned __int64 count)
{
	Scaleform_Render_Primitive_Remove(auiArg0 + 0x48);
	Scaleform_Render_Bundle_RemoveEntries(auiArg0, index, count);
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_RemoveEntries

// @f4 0x14239b1d0  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_ComplexPrimitiveBundle {
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long long size_t;

extern void Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(uint64_t, uint64_t, uint64_t);
extern "C" void * memmove(void *, const void *, size_t);

void Scaleform_ArrayBase_RemoveMultipleAt_ComplexPrimitiveBundle(int64_t *self,int64_t index,int64_t num)
{
  if (self[1] == num) {
    Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle((uint64_t)(self), (uint64_t)(self), (uint64_t)(0));
    return;
  }
  Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle((uint64_t)(*self + index * 0x10), (uint64_t)(num));
  memmove((void *)(*self + index * 0x10), (const void *)((index + num) * 0x10 + *self), (size_t)(((self[1] - index) - num) * 0x10));
  self[1] = self[1] - num;
  return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_ComplexPrimitiveBundle

// @f4 0x14239b270  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ComplexPrimitiveBundle {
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

	namespace Render { namespace ComplexPrimitiveBundle { struct InstanceEntry { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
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

	// src: PC_PDB_2019 0x14239b270
	template <>
	void ArrayDataBase<Render::ComplexPrimitiveBundle::InstanceEntry, AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2> Alloc;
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
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Realloc(Data, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			else
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Alloc(pheapAddr, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ComplexPrimitiveBundle

// @f4 0x14239b310  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ComplexPrimitiveBundle {
struct Entry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_ComplexPrimitiveBundle(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(object, object, newSize);
    if (newSize > oldCount)
    {
        Entry* entry = object->entries + oldCount;
        newSize -= oldCount;
        while (newSize != 0)
        {
            if (entry)
            {
                entry->unknown000 = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
                entry->unknown008 = 0;
            }
            ++entry;
            --newSize;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ComplexPrimitiveBundle

// @f4 0x14239b380  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle {
// A 16-byte entry.
struct InstanceEntry
{
    uint64_t M;
    uint64_t pMesh;
};

void Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle(InstanceEntry* entries, uint64_t count); // destroys entries, last to first

struct Allocator;

// A resizable array of 16-byte entries.
struct Array
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(Allocator* allocator, uint64_t newSize);
    void Scaleform_ArrayDataBase_Reserve_ComplexPrimitiveBundle(Allocator* allocator, uint64_t capacity); // reallocates the storage

    InstanceEntry* data;     // 0x00
    uint64_t         size;     // 0x08
    uint64_t         capacity; // 0x10
};

// Resizes the array, destroying removed entries and shrinking or growing the storage as needed.
void Array::Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle(Allocator* pheapAddr, uint64_t newSize)
{
    if (newSize < size)
    {
        Scaleform_ConstructorMov_DestructArray_ComplexPrimitiveBundle(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            Scaleform_ArrayDataBase_Reserve_ComplexPrimitiveBundle(pheapAddr, newSize);
        }
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_ComplexPrimitiveBundle(pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexPrimitiveBundle

// @f4 0x14239b420  Scaleform/render/Render_Bundle.h:590
namespace ns_Scaleform_Render_BundleEntry_SetBundle {
namespace Scaleform {
class RefCountNTSImpl;
namespace Render {
class Bundle;
class BundleEntry;
}
}
namespace Scaleform {
namespace Render {
class Bundle {
public:
    void RemoveEntry(Scaleform::Render::BundleEntry *);
};
class BundleEntry {
public:
    void SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint);
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

// src: PC_PDB_2019 0x14239b420
void Scaleform::Render::BundleEntry::SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)b;
    struct { uint8_t *v; } w_v1;

    w_v1.v = *(uint8_t **)(self + 0x28);
    if ((w_v1.v != (uint8_t *)0x0) && (w_v1.v != a1)) {
        *(int *)(w_v1.v + 8) = *(int *)(w_v1.v + 8) + 1;
        w_v1.v = *(uint8_t **)(self + 0x28);
        ((Scaleform::Render::Bundle *)(w_v1.v))->RemoveEntry((Scaleform::Render::BundleEntry *)(self));
        if (w_v1.v != (uint8_t *)0x0) {
            ((Scaleform::RefCountNTSImpl *)(w_v1.v))->Release();
        }
    }
    if (a1 != (uint8_t *)0x0) {
        *(int *)(a1 + 8) = *(int *)(a1 + 8) + 1;
    }
    if (*(uint8_t **)(self + 0x28) != (uint8_t *)0x0) {
        ((Scaleform::RefCountNTSImpl *)(*(uint8_t **)(self + 0x28)))->Release();
    }
    *(short *)(self + 0x12) = (short)indexHint;
    *(uint8_t **)(self + 0x28) = a1;
    return;
}
}   // namespace ns_Scaleform_Render_BundleEntry_SetBundle

// @f4 0x14239b570  Scaleform/render/Render_PrimitiveBundle.cpp:556
namespace ns_Scaleform_Render_SKI_BlendMode_UpdateBundleEntry {
struct BundleEntry;
struct MemoryHeap;

struct BundleEntry
{
    uint8_t pad0[0x28];
    void* m28;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, int, void*);
};

struct StackObj40
{
    int m0;
    StackObj40(int a) : m0(a) {}
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);
bool Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode(uint32_t);
void* Scaleform_Render_BlendModeBundle_ctor(void*, uint32_t, bool);
void Scaleform_Render_BundleEntry_SetBundle(void*, void*, uint64_t);
bool Scaleform_Render_isMaskPresentInsideRange(void*, int, int);

struct SKI_BlendMode
{
    virtual bool UpdateBundleEntry(void* d, BundleEntry* p, void* tr, void* r, void* ibundles);
};

bool SKI_BlendMode::UpdateBundleEntry(void* d, BundleEntry* p, void* tr, void* r, void* ibundles)
{
    if (!p->m28)
    {
        uint32_t mode = (uint32_t)(uintptr_t)d;
        StackObj40 tmp(0x43);
        void* mem = Scaleform_Memory_pGlobalHeap->vf14(tr, 0x90, &tmp);
        void* bundle;
        if (mem)
        {
            bundle = Scaleform_Render_BlendModeBundle_ctor(mem, mode, Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode(mode) ? Scaleform_Render_isMaskPresentInsideRange(ibundles, Scaleform::Render::SortKey_BlendModeStart, Scaleform::Render::SortKey_BlendModeEnd) : false);
        }
        else
        {
            bundle = 0;
        }
        Scaleform_Render_BundleEntry_SetBundle(p, bundle, 0);
        if (bundle)
        {
            Scaleform_RefCountNTSImpl_Release(bundle);
        }
    }
    return p->m28 != 0;
}
}   // namespace ns_Scaleform_Render_SKI_BlendMode_UpdateBundleEntry

// @f4 0x14239b640  Scaleform/render/Render_PrimitiveBundle.cpp:345
namespace ns_Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry {
extern "C" void* Scaleform_Render_ComplexPrimitiveBundle_ctor(void* self);
extern "C" void Scaleform_Render_BundleEntry_SetBundle(void* self, void* a, uint32_t b);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct BundleEntry {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" bool Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry(void* a, void* b, BundleEntry* self, void* tr)
{
    if (self->unk28 == nullptr) {
        void* vtblOwner = Scaleform_Memory_pGlobalHeap;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(vtblOwner);
        void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0xe])(vtblOwner, tr, 0x58, &local);
        void* rbx;
        if (rax != nullptr) {
            rbx = Scaleform_Render_ComplexPrimitiveBundle_ctor(rax);
        } else {
            rbx = nullptr;
        }
        Scaleform_Render_BundleEntry_SetBundle(self, rbx, 0);
        if (rbx != nullptr) {
            Scaleform_RefCountNTSImpl_Release(rbx);
        }
    }
    return self->unk28 != nullptr;
}
}   // namespace ns_Scaleform_Render_SKI_ComplexPrimitive_UpdateBundleEntry

// @f4 0x14239b6d0  Scaleform/render/Render_PrimitiveBundle.cpp:628
namespace ns_Scaleform_Render_SKI_Filter_UpdateBundleEntry {
namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace Render {

class TreeCacheRoot;
class Renderer2DImpl;
class FilterSet;

class SortKeyInterface {
public:
    uint8_t pad00[8];
    uint32_t Type;
};

class SortKey {
public:
    SortKeyInterface* pImpl;
    void* Data;
};

class Bundle : public RefCountNTSImpl {
};

class FilterBundle : public Bundle {
public:
    FilterBundle(FilterSet* pfilterSet, bool mask) throw();
    uint8_t pad00[0x90];
};

class BundleEntry {
public:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    Bundle* pBundle;
    bool Removed;
    void* pSourceNode;

    void SetBundle(Bundle* pbundle, size_t key);
};

class BundleIterator {
public:
    BundleEntry* pFirst;
    BundleEntry* pLast;
};

class SKI_Filter {
public:
    virtual ~SKI_Filter();
    virtual bool UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles);
    uint8_t pad08[8];
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x14239b6d0
bool SKI_Filter::UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles) {
    if (!p->pBundle) {
        AllocInfo info(0x43);
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(tr, sizeof(FilterBundle), &info);
        FilterBundle* b;
        if (mem) {
            bool mask = false;
            int depth = 0;
            BundleEntry* e = ibundles.pFirst;
            BundleEntry* last = ibundles.pLast;
            if (e) {
                do {
                    if (depth == 1) {
                        uint32_t t = e->Key.pImpl->Type;
                        if (t - 4 <= 1) {
                            mask = true;
                            break;
                        }
                    }
                    uint32_t t = e->Key.pImpl->Type;
                    if (t == 9) {
                        --depth;
                        if (depth <= 0) {
                            break;
                        }
                    } else if (t == 8) {
                        ++depth;
                    }
                    if (e == last) {
                        break;
                    }
                    e = e->pNextPattern;
                } while (e);
            }
            b = new (mem) FilterBundle(static_cast<FilterSet*>(d), mask);
        } else {
            b = nullptr;
        }
        p->SetBundle(b, 0);
        if (b) {
            b->Release();
        }
    }
    return p->pBundle != nullptr;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_SKI_Filter_UpdateBundleEntry

// @f4 0x14239b7c0  Scaleform/render/Render_PrimitiveBundle.cpp:401
namespace ns_Scaleform_Render_SKI_MaskStart_UpdateBundleEntry {
// Scaleform_Render_SKI_MaskStart_UpdateBundleEntry: when the target has no object at +0x28 yet, creates one (0x68 bytes, stat 0x43,
// allocated from the heap that owns a_owner), hands it to the target and drops the local
// reference. Returns whether the target now has its object.

struct AllocInfo
{
    uint32_t statId;
};

class MemoryHeap
{
public:
    virtual void Unk_00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Realloc();
    virtual void Free(); virtual void Unk_0d();
    virtual void* AllocAutoHeap(const void* a_owner, uint64_t a_size, AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


CreatedObject* Scaleform_Render_MaskBundle_ctor(void* a_memory) throw();
void Scaleform_RefCountNTSImpl_Release(CreatedObject* a_object) throw();

struct BundleEntry
{
    void Scaleform_Render_BundleEntry_SetBundle(CreatedObject* a_object, int a_unk) throw();

    unsigned char pad00[0x28];
    CreatedObject* pBundle;
};

bool Scaleform_Render_SKI_MaskStart_UpdateBundleEntry(void* a_unused1, void* a_unused2, BundleEntry* a_target, const void* tr)
{
    if (!a_target->pBundle) {
        AllocInfo info;
        info.statId = 0x43;
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(tr, 0x68, &info);
        CreatedObject* created = memory ? Scaleform_Render_MaskBundle_ctor(memory) : 0;
        a_target->Scaleform_Render_BundleEntry_SetBundle(created, 0);
        if (created) {
            Scaleform_RefCountNTSImpl_Release(created);
        }
    }
    return a_target->pBundle != 0;
}
}   // namespace ns_Scaleform_Render_SKI_MaskStart_UpdateBundleEntry

// @f4 0x14239b850  Scaleform/render/Render_PrimitiveBundle.cpp:309
namespace ns_Scaleform_Render_SKI_Primitive_UpdateBundleEntry {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(void*, Object*, void*);
    virtual void* vf2(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object5* m40; // +0x40
    unsigned char m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct StackObj50
{
    int m0; // +0x0
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_PrimitiveBundle_vftable[];
extern unsigned char Scaleform_Render_SKI_Primitive_Instance[];
void* Scaleform_RefCountNTSImpl_Release(Object4*);
void* Scaleform_Render_Primitive_ctor(void*, void*, void*);
void* Scaleform_Render_DrawableBundle_ctor(Object4*, void*, void*);
void* Scaleform_Render_BundleEntry_SetBundle(void*, Object4*, int);

struct SKI_Primitive
{
    bool UpdateBundleEntry(void* d, Object* p, void* tr, void* r);
};

// src: PC_PDB_2019 0x14239b850
bool SKI_Primitive::UpdateBundleEntry(void* d, Object* p, void* tr, void* r)
{
    StackObj50 tmp;
    if (p->m28 == 0)
    {
        ((Object2*)Scaleform_Render_SKI_Primitive_Instance)->vf1(d, p, tr);
        tmp.m0 = 0x43;
        Object4* result2 = (Object4*)(Scaleform_Memory_pGlobalHeap->vf14(tr, 0xa8, &tmp));
        Object4* value7;
        if (result2 != 0)
        {
            Scaleform_Render_DrawableBundle_ctor(result2, tr, r);
            Object5* value4 = result2->m40;
            result2->m0 = Scaleform_Render_PrimitiveBundle_vftable;
            Scaleform_Render_Primitive_ctor(&result2->m48, value4->m50, d);
            value7 = result2;
        }
        else
        {
            value7 = 0;
        }
        Scaleform_Render_BundleEntry_SetBundle(p, value7, 0);
        if (value7 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(value7);
        }
        ((Object2*)Scaleform_Render_SKI_Primitive_Instance)->vf2(d);
    }
    return (p->m28 != 0);
}
}
}
}   // namespace ns_Scaleform_Render_SKI_Primitive_UpdateBundleEntry

// @f4 0x14239b930  Scaleform/render/Render_PrimitiveBundle.cpp:743
namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_ProjectionMatrix3DBundle_ctor(void* self, void* a);
extern "C" void Scaleform_Render_BundleEntry_SetBundle(void* self, void* a, uint32_t b);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct BundleEntry {
    uint8_t unk00[0x28];
    void* pBundle;
};

extern "C" bool Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry(void* a, void* d, BundleEntry* self, void* tr)
{
    if (self->pBundle == nullptr) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        void* obj = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0x0e])(mgr, tr, 0xb0, &local);
        void* rbx;
        if (obj != nullptr) {
            rbx = Scaleform_Render_ProjectionMatrix3DBundle_ctor(obj, d);
        } else {
            rbx = nullptr;
        }
        Scaleform_Render_BundleEntry_SetBundle(self, rbx, 0);
        if (rbx != nullptr) {
            Scaleform_RefCountNTSImpl_Release(rbx);
        }
    }
    return self->pBundle != nullptr;
}
}   // namespace ns_Scaleform_Render_SKI_ProjectionMatrix3D_UpdateBundleEntry

// @f4 0x14239b9c0  Scaleform/render/Render_PrimitiveBundle.cpp:801
namespace ns_Scaleform_Render_SKI_UserData_UpdateBundleEntry {
// Makes sure the movie object has its 0x58-byte helper: when it has none, creates one on the given heap from the
// source, hands it over and drops the local reference.  Returns whether the object now has a helper.


class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Deallocate();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void GetHeapStats();
	virtual void ShouldTrySmallBlockPools();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Bundle
{
	void Scaleform_RefCountNTSImpl_Release();  // release
};

Bundle* Scaleform_Render_UserDataBundle_ctor(void* a_memory, void* a_source);  // constructs the helper in place

struct BundleEntry
{
	void Scaleform_Render_BundleEntry_SetBundle(Bundle* a_helper, uint32_t a_flags);  // set helper

	uint64_t pNextPattern;   // 00
	uint64_t pChain;   // 08
	uint64_t unk10;   // 10
	uint64_t Key_pImpl;   // 18
	uint64_t Key_Data;   // 20
	Bundle* pBundle;   // 28
};

struct SKI_UserData
{
	bool Scaleform_Render_SKI_UserData_UpdateBundleEntry(void* a_source, BundleEntry* a_object, const void* a_heapAddr);
};

bool SKI_UserData::Scaleform_Render_SKI_UserData_UpdateBundleEntry(void* d, BundleEntry* a_object, const void* tr)
{
	if (!a_object->pBundle) {
		AllocInfo info = { 0x43 };
		void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(tr, 0x58, &info);
		Bundle* helper = memory ? Scaleform_Render_UserDataBundle_ctor(memory, d) : 0;
		a_object->Scaleform_Render_BundleEntry_SetBundle(helper, 0);
		if (helper)
			helper->Scaleform_RefCountNTSImpl_Release();
	}
	return a_object->pBundle != 0;
}
}   // namespace ns_Scaleform_Render_SKI_UserData_UpdateBundleEntry

// @f4 0x14239ba50  Scaleform/render/Render_PrimitiveBundle.cpp:686
namespace ns_Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry {

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void PointerInHeap();
    virtual void TotalSize();
    virtual void GetHeapStats();
    virtual void ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Bundle
{
    Bundle* Scaleform_Render_ViewMatrix3DBundle_ctor(void* source);
    void Scaleform_RefCountNTSImpl_Release();
};

struct BundleEntry
{
    uint8_t unk00[0x28];
    Bundle* pBundle;

    void Scaleform_Render_BundleEntry_SetBundle(Bundle* value, bool notify);
};

struct SKI_ViewMatrix3D
{
    bool Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry(void* source, BundleEntry* parent, const void* heapOwner);
};

bool SKI_ViewMatrix3D::Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry(void* d, BundleEntry* parent, const void* tr)
{
    if (!parent->pBundle)
    {
        AllocInfo info = {0x43};
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(tr, 0xa0, &info);
        Bundle* created = memory ? static_cast<Bundle*>(memory)->Scaleform_Render_ViewMatrix3DBundle_ctor(d) : 0;
        parent->Scaleform_Render_BundleEntry_SetBundle(created, false);
        if (created)
            created->Scaleform_RefCountNTSImpl_Release();
    }
    return parent->pBundle != 0;
}
}   // namespace ns_Scaleform_Render_SKI_ViewMatrix3D_UpdateBundleEntry

// @f4 0x14239bae0  Scaleform/render/Render_Bundle.h:185
// Always false (a trivial override).
bool Scaleform_Render_SortKeyInterface_UpdateBundleEntry()
{
    return false;
}

// @f4 0x14239baf0  Scaleform/render/Render_PrimitiveBundle.cpp:129
namespace ns_Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh {
extern "C" bool Scaleform_Render_Bundle_findEntryIndex(void* self, uint64_t* out, void* arg);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct ComplexPrimitiveBundle {
    uint8_t unk00[0x40];
    uint8_t* Instances_Data_Data;
};

struct BundleEntry {
    uint8_t unk00[0x38];
    void* pSourceNode;
};

extern "C" void Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh(ComplexPrimitiveBundle* self, BundleEntry* entry)
{
    uint64_t index;
    if (!Scaleform_Render_Bundle_findEntryIndex(self, &index, entry)) {
        return;
    }
    void* rcx = entry->pSourceNode;
    uint8_t* rbx = self->Instances_Data_Data + (index << 4);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0xe])(rcx);
    void* rdi = rax;
    if (rax != nullptr) {
        Scaleform_RefCountImpl_AddRef(rax);
    }
    void* old = *reinterpret_cast<void**>(rbx + 8);
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    *reinterpret_cast<void**>(rbx + 8) = rdi;
}
}   // namespace ns_Scaleform_Render_ComplexPrimitiveBundle_UpdateMesh

// @f4 0x14239bb60  Scaleform/render/Render_PrimitiveBundle.cpp:77
namespace ns_Scaleform_Render_PrimitiveBundle_UpdateMesh {
uint64_t Scaleform_Render_Bundle_findEntryIndex(uint64_t, uint64_t, uint64_t);
class TreeCacheMeshBase {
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
    virtual uint64_t GetMesh() = 0;
};
uint64_t Scaleform_Render_Primitive_SetMesh(uint64_t, uint32_t, uint64_t);

uint64_t Scaleform_Render_PrimitiveBundle_UpdateMesh(uint64_t self, uint64_t entry)
{
    uint32_t index;
    const uint64_t callResult1 = Scaleform_Render_Bundle_findEntryIndex(self, reinterpret_cast<uintptr_t>(&index), entry);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(entry + 0x38);
    const uint64_t callResult2 = reinterpret_cast<TreeCacheMeshBase*>(value2)->GetMesh();
    const uint32_t value5 = index;
    const uint64_t callResult3 = Scaleform_Render_Primitive_SetMesh(self + 0x48, value5, callResult2);
    return callResult3;
}
}   // namespace ns_Scaleform_Render_PrimitiveBundle_UpdateMesh

// @f4 0x14239bc10  Scaleform/render/Render_PrimitiveBundle.cpp:504
namespace ns_Scaleform_Render_isMaskPresentInsideRange {
struct BundleEntry {
    BundleEntry* pNextPattern;
    uint64_t pChain;
    uint64_t unk10;
    void* Key_pImpl;
};

struct BundleIterator {
    BundleEntry* pFirst;
    BundleEntry* pLast;
};

struct Data {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;
};

bool Scaleform_Render_isMaskPresentInsideRange(BundleIterator* ibundles, uint32_t startKey, uint32_t endKey)
{
    BundleEntry* node = ibundles->pFirst;
    BundleEntry* tail = ibundles->pLast;
    int balance = 0;

    if (node == 0)
        return false;

    for (;;) {
        if (balance == 1) {
            Data* data = (Data*)node->Key_pImpl;
            uint32_t remaining = data->count - 4;
            if (remaining <= (uint32_t)balance)
                return true;
        }

        Data* data = (Data*)node->Key_pImpl;
        uint32_t count = data->count;
        if (count == endKey) {
            --balance;
            if (balance > 0)
                goto advance;
            return false;
        }
        if (count == startKey)
            ++balance;

    advance:
        if (node == tail)
            return false;
        node = node->pNextPattern;
        if (node == 0)
            return false;
    }
}
}   // namespace ns_Scaleform_Render_isMaskPresentInsideRange

// @f4 0x142b31890  Scaleform/render/Render_PrimitiveBundle.cpp:480
namespace ns_init_Scaleform_Render_SKI_MaskStart_Combinable_Instance {
void atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskStart_Combinable_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskStart_Combinable_Instance

// @f4 0x142b318a0  Scaleform/render/Render_PrimitiveBundle.cpp:584
void atexit_Scaleform_Render_SKI_BlendMode_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_End_Instance);
}

// @f4 0x142b318b0  Scaleform/render/Render_PrimitiveBundle.cpp:652
namespace ns_init_Scaleform_Render_SKI_Filter_End_Instance {
void atexit_Scaleform_Render_SKI_Filter_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Filter_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Filter_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Filter_End_Instance

// @f4 0x142b318c0  Scaleform/render/Render_PrimitiveBundle.cpp:766
namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance {
void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance

// @f4 0x142b318d0  Scaleform/render/Render_PrimitiveBundle.cpp:837
namespace ns_init_Scaleform_Render_SKI_UserData_End_Instance {
void atexit_Scaleform_Render_SKI_UserData_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_UserData_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_UserData_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_UserData_End_Instance

// @f4 0x142b318e0  Scaleform/render/Render_PrimitiveBundle.cpp:709
namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance {
void atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_End_Instance

// @f4 0x142b318f0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b31930  Scaleform/render/Render_PrimitiveBundle.cpp:369
namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D {
void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D);
}
}   // namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance3D

// @f4 0x142b31940  Scaleform/render/Render_PrimitiveBundle.cpp:367
namespace ns_init_Scaleform_Render_SKI_Primitive_Instance3D {
void atexit_Scaleform_Render_SKI_Primitive_Instance3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Primitive_Instance3D()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Primitive_Instance3D);
}
}   // namespace ns_init_Scaleform_Render_SKI_Primitive_Instance3D

// @f4 0x142b31950  Scaleform/render/Render_PrimitiveBundle.cpp:368
namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance {
void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ComplexPrimitive_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ComplexPrimitive_Instance

// @f4 0x142b31960  Scaleform/render/Render_PrimitiveBundle.cpp:481
namespace ns_init_Scaleform_Render_SKI_MaskEnd_Instance {
void atexit_Scaleform_Render_SKI_MaskEnd_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskEnd_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskEnd_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskEnd_Instance

// @f4 0x142b31970  Scaleform/render/Render_PrimitiveBundle.cpp:366
namespace ns_init_Scaleform_Render_SKI_Primitive_Instance {
void atexit_Scaleform_Render_SKI_Primitive_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Primitive_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Primitive_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Primitive_Instance

// @f4 0x142b31980  Scaleform/render/Render_PrimitiveBundle.cpp:483
namespace ns_init_Scaleform_Render_SKI_MaskEnd_RQII_Instance {
void atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_MaskEnd_RQII_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_MaskEnd_RQII_Instance

// @f4 0x142b31990  Scaleform/render/Render_PrimitiveBundle.cpp:583
namespace ns_init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance {
void atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance

// @f4 0x142b319a0  Scaleform/render/Render_PrimitiveBundle.cpp:582
namespace ns_init_Scaleform_Render_SKI_BlendMode_Start_Instance {
void atexit_Scaleform_Render_SKI_BlendMode_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_BlendMode_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_BlendMode_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_BlendMode_Start_Instance

// @f4 0x142b319b0  Scaleform/render/Render_PrimitiveBundle.cpp:651
namespace ns_init_Scaleform_Render_SKI_Filter_Start_Instance {
void atexit_Scaleform_Render_SKI_Filter_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_Filter_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_Filter_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_Filter_Start_Instance

// @f4 0x142b319c0  Scaleform/render/Render_PrimitiveBundle.cpp:765
namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance {
void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance

// @f4 0x142b319d0  Scaleform/render/Render_PrimitiveBundle.cpp:836
void atexit_Scaleform_Render_SKI_UserData_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_UserData_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_UserData_Start_Instance);
}

// @f4 0x142b319e0  Scaleform/render/Render_PrimitiveBundle.cpp:708
namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance {
void atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance);
}
}   // namespace ns_init_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance

// @f4 0x142c01a50
namespace ns_atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_MaskStart_Combinable_Instance;

void atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance()
{
    Scaleform_Render_SKI_MaskStart_Combinable_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskStart_Combinable_Instance

// @f4 0x142c01a60
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_End_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_End_Instance()
{
    Scaleform_Render_SKI_BlendMode_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_End_Instance

// @f4 0x142c01a70
namespace ns_atexit_Scaleform_Render_SKI_Filter_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Filter_End_Instance;

void atexit_Scaleform_Render_SKI_Filter_End_Instance()
{
    Scaleform_Render_SKI_Filter_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Filter_End_Instance

// @f4 0x142c01a80
namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance;

void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance()
{
    Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_End_Instance

// @f4 0x142c01a90
namespace ns_atexit_Scaleform_Render_SKI_UserData_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_UserData_End_Instance;

void atexit_Scaleform_Render_SKI_UserData_End_Instance()
{
    Scaleform_Render_SKI_UserData_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_UserData_End_Instance

// @f4 0x142c01aa0
namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ViewMatrix3D_End_Instance;

void atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance()
{
    Scaleform_Render_SKI_ViewMatrix3D_End_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_End_Instance

// @f4 0x142c01ab0
namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ComplexPrimitive_Instance3D;

void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D()
{
    Scaleform_Render_SKI_ComplexPrimitive_Instance3D = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance3D

// @f4 0x142c01ac0
namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance3D {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Primitive_Instance3D;

void atexit_Scaleform_Render_SKI_Primitive_Instance3D()
{
    Scaleform_Render_SKI_Primitive_Instance3D = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance3D

// @f4 0x142c01ad0
namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ComplexPrimitive_Instance;

void atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance()
{
    Scaleform_Render_SKI_ComplexPrimitive_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ComplexPrimitive_Instance

// @f4 0x142c01ae0
namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_MaskEnd_Instance;

void atexit_Scaleform_Render_SKI_MaskEnd_Instance()
{
    Scaleform_Render_SKI_MaskEnd_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_Instance

// @f4 0x142c01af0
namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Primitive_Instance;

void atexit_Scaleform_Render_SKI_Primitive_Instance()
{
    Scaleform_Render_SKI_Primitive_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_Primitive_Instance

// @f4 0x142c01b00
namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_RenderQueueItem_Interface_vftable;
extern void* Scaleform_Render_SKI_MaskEnd_RQII_Instance;

void atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance()
{
    Scaleform_Render_SKI_MaskEnd_RQII_Instance = &Scaleform_Render_RenderQueueItem_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_MaskEnd_RQII_Instance

// @f4 0x142c01b10
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_StartCacheable_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance()
{
    Scaleform_Render_SKI_BlendMode_StartCacheable_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_StartCacheable_Instance

// @f4 0x142c01b20
namespace ns_atexit_Scaleform_Render_SKI_BlendMode_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_BlendMode_Start_Instance;

void atexit_Scaleform_Render_SKI_BlendMode_Start_Instance()
{
    Scaleform_Render_SKI_BlendMode_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_BlendMode_Start_Instance

// @f4 0x142c01b30
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_Filter_Start_Instance;

void atexit_Scaleform_Render_SKI_Filter_Start_Instance()
{
    Scaleform_Render_SKI_Filter_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}

// @f4 0x142c01b40
namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance;

void atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance()
{
    Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ProjectionMatrix3D_Start_Instance

// @f4 0x142c01b50
namespace ns_atexit_Scaleform_Render_SKI_UserData_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_UserData_Start_Instance;

void atexit_Scaleform_Render_SKI_UserData_Start_Instance()
{
    Scaleform_Render_SKI_UserData_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_UserData_Start_Instance

// @f4 0x142c01b60
namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SKI_ViewMatrix3D_Start_Instance;

void atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance()
{
    Scaleform_Render_SKI_ViewMatrix3D_Start_Instance = &Scaleform_Render_SortKeyInterface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_SKI_ViewMatrix3D_Start_Instance
