// Functions of shared/misc/BGSPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "shared/NiColorA.h"
#include "shared/SavedContext.h"
#include "NiRefObject.h"
#include "shared/RefCounted.h"
#include "types/BGSPrimitiveSphere.h"
#include "types/NiRTTI.h"
#include "types/BSMultiBoundSphere.h"
#include "types/BSFadeNode.h"

// @f4 0x1401bbb90  shared/misc/BGSPrimitive.cpp:85
namespace ns_BGSPrimitive_Copy {
struct BGSPrimitive;
struct Localm18;
struct Localm28;

struct BGSPrimitive
{
	char pad00[0x8];
	unsigned int eType;
	float Radii_x;
	float Radii_y;
	float Radii_z;
};

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Localm28
{
	float f0;
	float f4;
	float f8;
};

extern unsigned int NiColorA_BLACK;
extern unsigned int NiColorA_BLACK_g;
extern unsigned int NiColorA_BLACK_b;
extern unsigned int NiColorA_BLACK_a;
void BGSPrimitive_CreateAbstract(unsigned int, void*, void*);

void BGSPrimitive_Copy(const BGSPrimitive* apCopy)
{
	Localm28 rad;
	Localm18 color;
	float v0 = apCopy->Radii_x;
	float f102 = apCopy->Radii_y;
	color.u0 = NiColorA_BLACK;
	unsigned int v2 = NiColorA_BLACK_g;
	rad.f0 = v0;
	float f142 = apCopy->Radii_z;
	rad.f4 = f102;
	unsigned int v4 = apCopy->eType;
	color.u4 = v2;
	unsigned int v5 = NiColorA_BLACK_b;
	rad.f8 = f142;
	color.u8 = v5;
	color.uc = NiColorA_BLACK_a;
	BGSPrimitive_CreateAbstract(v4, &rad, &color);
}
}   // namespace ns_BGSPrimitive_Copy

// @f4 0x1401bbc00  shared/misc/BGSPrimitive.cpp:98
namespace ns_BGSPrimitive_CreateAbstract {
// src: PC_PDB_2019 0x1401bbc00




extern "C" {
void* BGSPrimitive_CreateBox(const NiPoint3& extents, const NiColorA& color);
void* BGSPrimitive_CreateSphere(float radius, const NiColorA& color);
void* BGSPrimitive_CreatePlane(const NiPoint2& extents, const NiColorA& color);
void* BGSPrimitive_CreateLine(float radius, const NiColorA& color);
void* BGSPrimitive_CreateEllipsoid(const NiPoint3& extents, const NiColorA& color);
}


extern "C" void* BGSPrimitive_CreateAbstract(int eType, const NiPoint3& aRadii, const NiColorA& aColor)
{
    void* result = 0;
    switch (eType) {
    case BGSPrimitive::PRIMITIVE_BOX: {
        NiPoint3 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = BGSPrimitive_CreateBox(extents, aColor); break;
    }
    case BGSPrimitive::PRIMITIVE_SPHERE:
        result = BGSPrimitive_CreateSphere(aRadii.x, aColor); break;
    case BGSPrimitive::PRIMITIVE_PLANE: {
        NiPoint2 initial;
        initial.x = aRadii.x;
        initial.y = aRadii.z;
        NiPoint2 extents = initial;
        extents.x = extents.x * 2.0f;
        extents.y = extents.y * 2.0f;
        result = BGSPrimitive_CreatePlane(extents, aColor); break;
    }
    case BGSPrimitive::PRIMITIVE_LINE:
        result = BGSPrimitive_CreateLine(aRadii.x, aColor); break;
    case BGSPrimitive::PRIMITIVE_ELLIPSOID: {
        NiPoint3 extents;
        extents.x = aRadii.x * 2.0f;
        extents.y = aRadii.y * 2.0f;
        extents.z = aRadii.z * 2.0f;
        result = BGSPrimitive_CreateEllipsoid(extents, aColor); break;
    }
    default:
        break;
    }
    return result;
}
}   // namespace ns_BGSPrimitive_CreateAbstract

// @f4 0x1401bbd40  shared/misc/BGSPrimitive.cpp:134
namespace ns_BGSPrimitive_CreatePlane {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apState);

// Thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;


class BGSPrimitivePlane;

class BGSPrimitive {
public:
    enum PRIMITIVE_TYPE {
        NONE = 0,
        PLANE = 3
    };

    BGSPrimitive() : spNode(0) {}

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA& aColor);

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    static BGSPrimitivePlane* CreatePlane(const NiPoint2& aSize, const NiColorA& aColor);

    PRIMITIVE_TYPE eType;  // 08
    NiPoint3 Radii;        // 0C
    BSFadeNode* spNode;    // 18
};

class BGSPrimitivePlane : public BGSPrimitive {
public:
    BGSPrimitivePlane() { eType = PLANE; }

    virtual ~BGSPrimitivePlane();
};

// Creates a plane primitive of the given size (half extents in x and z) and colour.
// src: PC_PDB_2019 0x1401bbd40
BGSPrimitivePlane* BGSPrimitive::CreatePlane(const NiPoint2& aSize, const NiColorA& aColor)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x1d;
    BGSPrimitivePlane* pPlane = new BGSPrimitivePlane();
    pPlane->Radii.x = aSize.x * 0.5f;
    pPlane->Radii.y = 1.0f;
    pPlane->Radii.z = aSize.y * 0.5f;
    pPlane->SetColor(aColor);
    pPlane->eType = PLANE;
    etMemContextS = saved.value;
    return pPlane;
}
}   // namespace ns_BGSPrimitive_CreatePlane

// @f4 0x1401bc2a0  shared/misc/BGSPrimitive.cpp:55
void BGSPrimitive_ClearGeometryData()
{
}

// @f4 0x1401bc2f0  shared/misc/BGSPrimitive.cpp:46
namespace ns_BGSPrimitive_ctor {
struct BGSPrimitive
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned __int64 u18;
};
extern void* BGSPrimitive_vftable[];

BGSPrimitive* BGSPrimitive_ctor(BGSPrimitive* apThis)
{
	apThis->pVtable = BGSPrimitive_vftable;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BGSPrimitive_ctor

// @f4 0x1401bc310  shared/misc/BGSPrimitive.cpp:226
namespace ns_BGSPrimitivePlane_ctor {
struct BGSPrimitivePlane
{
	void** pVtable;
	unsigned int eType;
	char pad0c[0xc];
	unsigned __int64 spNode;
};
extern void* BGSPrimitivePlane_vftable[];

BGSPrimitivePlane* BGSPrimitivePlane_ctor(BGSPrimitivePlane* apThis)
{
	apThis->spNode = 0;
	apThis->eType = BGSPrimitive::PRIMITIVE_PLANE;
	apThis->pVtable = BGSPrimitivePlane_vftable;
	return apThis;
}
}   // namespace ns_BGSPrimitivePlane_ctor

// @f4 0x1401bc340  shared/misc/BGSPrimitive.cpp:278
namespace ns_BGSPrimitivePlane_SetColor {

extern NiColorA BGSPrimitive_Color;

class BGSPrimitiveSphere
{
public:
    void BGSPrimitivePlane_SetColor(const NiColorA& color);
};

void BGSPrimitiveSphere::BGSPrimitivePlane_SetColor(const NiColorA& aColor)
{
    BGSPrimitive_Color = aColor;
}
}   // namespace ns_BGSPrimitivePlane_SetColor

// @f4 0x1401bc420  shared/misc/BGSPrimitive.cpp:315
namespace ns_BGSPrimitivePlane_MakeOcclusionPlane {
struct MemoryManager;
struct OcclusionPlane;
struct SceneNode;
struct OcclusionSettings;

struct BGSPrimitivePlane
{
    float centerX;
    float centerY;
    float eType;
    float width;
    float Radii_y;
    float height;
};

struct PlaneDimensions
{
    float width;
    float height;
};

extern __declspec(thread) int32_t etMemContextS;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern SceneNode NiPoint3_ZERO;
extern OcclusionSettings NiMatrix3_IDENTITY;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
OcclusionPlane* BSOcclusionPlane_ctor_NiPoint3(void* storage, SceneNode* node, const PlaneDimensions* dimensions,
                              OcclusionSettings* settings);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

OcclusionPlane* BGSPrimitivePlane_MakeOcclusionPlane(const BGSPrimitivePlane* description)
{
    AllocationContextScope scope;
    scope.Enter(0x1d);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x130, 16, true);
    OcclusionPlane* plane = static_cast<OcclusionPlane*>(storage);
    if (storage)
    {
        PlaneDimensions dimensions = { description->width, description->height };
        plane = BSOcclusionPlane_ctor_NiPoint3(storage, &NiPoint3_ZERO, &dimensions, &NiMatrix3_IDENTITY);
    }
    scope.Leave();
    return plane;
}
}   // namespace ns_BGSPrimitivePlane_MakeOcclusionPlane

// @f4 0x1401bc630  shared/misc/BGSPrimitive.cpp:381
namespace ns_BGSPrimitiveBox_SetColor {

extern NiColorA BGSPrimitive_Color;

class BGSPrimitiveSphere
{
public:
    void BGSPrimitiveBox_SetColor(const NiColorA& color);
};

void BGSPrimitiveSphere::BGSPrimitiveBox_SetColor(const NiColorA& aColor)
{
    BGSPrimitive_Color = aColor;
}
}   // namespace ns_BGSPrimitiveBox_SetColor

// @f4 0x1401bc9d0  shared/misc/BGSPrimitive.cpp:434
namespace ns_BGSPrimitiveBox_MakeOcclusionBox {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

extern char     MemoryManager_Instance_cbuffer[];  // MemoryManager instance
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init state

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

#if defined(__clang__) && defined(_WIN32)
static_assert(sizeof(::NiMatrix3) == 48 && alignof(::NiMatrix3) == 16, "occlusion rotation");
#endif

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

class BSOcclusionBox
{
public:
	BSOcclusionBox(const NiPoint3& center, const NiPoint3& extents, const NiMatrix3& rotation) throw();
};

class BGSPrimitiveBox
{
public:
	virtual BSOcclusionBox* MakeOcclusionBox(const NiPoint3& akAngle) const;

	uint32_t eType;    // 08
	NiPoint3 extents;  // 0C
};

// src: PC_PDB_2019 0x1401bc9d0
BSOcclusionBox* BGSPrimitiveBox::MakeOcclusionBox(const NiPoint3& akAngle) const
{
	AllocContext context(29);
	NiMatrix3 mat;
	mat.FromEulerAnglesXYZ(akAngle.x, akAngle.y, akAngle.z);
	void* mem = MemoryManager::GetSingleton().Allocate(0x220, 0x10, true);
	BSOcclusionBox* box = mem ? new (mem) BSOcclusionBox(NiPoint3_ZERO, extents, mat) : 0;
	context.Restore();
	return box;
}
}   // namespace ns_BGSPrimitiveBox_MakeOcclusionBox

// @f4 0x1401bcb10  shared/misc/BGSPrimitive.cpp:563
namespace ns_BGSPrimitiveSphere_ctor {
struct BGSPrimitiveSphere
{
	void** pVtable;
	unsigned int eType;
	char pad0c[0xc];
	unsigned __int64 spNode;
};
extern void* BGSPrimitiveSphere_vftable[];

BGSPrimitiveSphere* BGSPrimitiveSphere_ctor(BGSPrimitiveSphere* apThis)
{
	apThis->spNode = 0;
	apThis->eType = BGSPrimitive::PRIMITIVE_SPHERE;
	apThis->pVtable = BGSPrimitiveSphere_vftable;
	return apThis;
}
}   // namespace ns_BGSPrimitiveSphere_ctor

// @f4 0x1401bcb40  shared/misc/BGSPrimitive.cpp:659

extern NiColorA BGSPrimitive_Color;


void BGSPrimitiveSphere::SetColor(const NiColorA& color)
{
    BGSPrimitive_Color = color;
}

// @f4 0x1401bcb90  shared/misc/BGSPrimitive.cpp:568
namespace ns_BGSPrimitiveSphere_IsInside {
// A point in the primitive's local space.
struct NiPoint3
{
    float x;
    float y;
    float z;

    float SquaredLength() const { return x * x + y * y + z * z; }
};

// Sphere-shaped primitive of a placed object.  src: RTTI
class BGSPrimitiveSphere
{
public:
    virtual ~BGSPrimitiveSphere();

    uint32_t type;   // 0x08
    float radius;    // 0x0c

    bool IsInside(const NiPoint3& point) const;
};

// True when the local point lies strictly inside the sphere.
bool BGSPrimitiveSphere::IsInside(const NiPoint3& aPoint) const
{
    return radius * radius > aPoint.SquaredLength();
}
}   // namespace ns_BGSPrimitiveSphere_IsInside

// @f4 0x1401bcbd0  shared/misc/BGSPrimitive.cpp:679
namespace ns_BGSPrimitiveSphere_MakeMultiBoundShape {
struct BGSPrimitiveSphere
{
    char pad0[0xc];
    float Radii_x;
};

struct Object2
{
    uint8_t pad8[0x10];
    void* vtable;
    void* m18;
    unsigned int m20;
    float m24;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char BSMultiBoundSphere_vftable[];
extern __declspec(thread) int etMemContextS;
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, int, int, int) throw();
void* BSMultiBoundShape_ctor(Object2*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

Object2* BGSPrimitiveSphere_MakeMultiBoundShape(BGSPrimitiveSphere* apThis)
{
    ContextGuard guard(0x1d);
    if (2 != MemoryManager_Instance_uiinitFence)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* result;
    result = (Object2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (result != nullptr)
    {
        float radius = apThis->Radii_x;
        BSMultiBoundShape_ctor(result);
        auto t1 = (void**)result;
        (t1)[0] = (void*)BSMultiBoundSphere_vftable;
        result->m18 = 0;
        (&result->m20)[0] = 0;
        result->m24 = radius;
    }
    return result;
}
}   // namespace ns_BGSPrimitiveSphere_MakeMultiBoundShape

// @f4 0x1401bcd10  gamebryo/corelibs/nimain/nismartpointer.h:36
void* NiPointer_BSFadeNode_ctor(void** self) { *self = NULL; return self; }

// @f4 0x1401bcd20  gamebryo/corelibs/nimain/nismartpointer.h:36
void* NiPointer_BSPortalSharedNode_ctor(void** self) { *self = NULL; return self; }

// @f4 0x1401bcd30  bsmain/BSMultiBoundSphere.h:49
namespace ns_BSMultiBoundSphere_ctor_NiPoint3 {
class BSMultiBoundShape
{
public:
	BSMultiBoundShape();
	virtual ~BSMultiBoundShape();

	uint64_t unk08;  // 08
	uint32_t kCullResult;  // 10
	uint32_t unk14;  // 14
};

class BSMultiBoundSphere : public BSMultiBoundShape
{
public:
	BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius);
	virtual ~BSMultiBoundSphere();

	struct Radius
	{
		Radius(float af) : f(af) {}
		float f;
	};

	NiPoint3 kCenter;  // 18
	Radius fRadius;    // 24
};

// src: PC_PDB_2019 0x1401bcd30
BSMultiBoundSphere::BSMultiBoundSphere(const NiPoint3& arCenter, float afRadius)
 :
	kCenter(arCenter),
	fRadius(afRadius)
{
}
}   // namespace ns_BSMultiBoundSphere_ctor_NiPoint3

// @f4 0x1401bcd80  bsmain/BSPortal.h:114
namespace ns_BSPortal_ctor_NiPoint3 {
// src: RTTI (BSPortal). Constructor: base part (BSOcclusionPlane_ctor_NiPoint3), then the portal's fields cleared, the flag at +0x54
// set and its node pointer reset.


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object) throw()
    {
        T* old = m_pObject;
        if (old != object) {
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSOcclusionShape;
void BSOcclusionPlane_ctor_NiPoint3(BSOcclusionShape* shape) throw();

// src: RTTI (BSOcclusionShape)
class __declspec(novtable) BSOcclusionShape
{
public:
    BSOcclusionShape() { BSOcclusionPlane_ctor_NiPoint3(this); }
    virtual ~BSOcclusionShape() throw();

    char unk08[0x50 - 0x08];
    uint32_t kCullResult;          // 50
    bool enabled;            // 54
    char unk55[0x130 - 0x55];
};

// src: RTTI (BSPortal)
class BSPortal : public BSOcclusionShape
{
public:
    BSPortal();
    virtual ~BSPortal() throw();

    void* unk130;                    // 130
    void* unk138;                    // 138
    NiPointer<NiRefObject> node;     // 140
};

BSPortal::BSPortal()
{
    enabled = true;
    kCullResult = 0;
    unk138 = 0;
    unk130 = 0;
    node = 0;
}
}   // namespace ns_BSPortal_ctor_NiPoint3

// @f4 0x1401bcf50
namespace ns_BSPortal_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;


struct BSPortal {
    void* vtable;
    uint8_t unk08[0x138];
    RefCounted* spSharedGeometry;
};

extern "C" void BSPortal_dtor(BSPortal* self)
{
    RefCounted* ref = self->spSharedGeometry;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(ref);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSPortal_dtor

// @f4 0x1401bcf90  bsmain/BSOcclusionShape.h:54
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSOcclusionShape_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}

// @f4 0x1401bcfe0  bsmain/BSOcclusionShape.h:54
namespace ns_BSOcclusionShape_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSOcclusionShape_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BSOcclusionShape_operator_delete

// @f4 0x1401bd020  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSPortalSharedNode_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1401bd090
namespace ns_BGSPrimitive_scalar_deleting_dtor {
extern const unsigned char BGSPrimitive_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

// BSFadeNode reference-counted base from the PDB type layout. // src: PDB 1.10.155
struct BSFadeNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// BGSPrimitive from the PDB class layout. // src: PDB 1.10.155
struct BGSPrimitive
{
    const unsigned char* vftable; // +0x00
    int eType;                    // +0x08
    float Radii[3];               // +0x0C
    BSFadeNode* spNode;           // +0x18
};

// BGSPrimitive::`scalar deleting destructor' // src: PDB 1.10.155
BGSPrimitive* BGSPrimitive_scalar_deleting_dtor(BGSPrimitive* thisObj, int flags)
{
    thisObj->vftable = BGSPrimitive_vftable;

    BSFadeNode* node = thisObj->spNode;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisObj, false);
    }

    return thisObj;
}
}   // namespace ns_BGSPrimitive_scalar_deleting_dtor

// @f4 0x1401bd100
namespace ns_BGSPrimitiveBox_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
extern const void* const BGSPrimitive_vftable[];

struct BSFadeNode
{
    virtual ~BSFadeNode();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BGSPrimitiveBox
{
    const void* const* dispatch;
    float halfExtents[3];
    uint32_t Radii_z;
    BSFadeNode* spNode;
};

BGSPrimitiveBox* BGSPrimitiveBox_scalar_deleting_dtor(BGSPrimitiveBox* primitive, uint32_t deleteFlags)
{
    primitive->dispatch = BGSPrimitive_vftable;
    BSFadeNode* geometry = primitive->spNode;
    if (geometry && !_InterlockedDecrement(&geometry->m_uiRefCount))
        geometry->DeleteThis();

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, primitive, false);
    }
    return primitive;
}
}   // namespace ns_BGSPrimitiveBox_scalar_deleting_dtor

// @f4 0x1401bd170
namespace ns_BGSPrimitiveEllipsoid_scalar_deleting_dtor {
extern "C" void* BGSPrimitive_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSFadeNode {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSFadeNode* refObj;
};

extern "C" BGSPrimitive* BGSPrimitiveEllipsoid_scalar_deleting_dtor(BGSPrimitive* self, int flags)
{
    self->vtable = &BGSPrimitive_vftable;
    BSFadeNode* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSPrimitiveEllipsoid_scalar_deleting_dtor

// @f4 0x1401bd1e0
namespace ns_BGSPrimitiveLine_scalar_deleting_dtor {
extern "C" void* BGSPrimitive_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSFadeNode {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSFadeNode* refObj;
};

extern "C" BGSPrimitive* BGSPrimitiveLine_scalar_deleting_dtor(BGSPrimitive* self, int flags)
{
    self->vtable = &BGSPrimitive_vftable;
    BSFadeNode* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSPrimitiveLine_scalar_deleting_dtor

// @f4 0x1401bd250
namespace ns_BGSPrimitivePlane_scalar_deleting_dtor {
extern "C" void* BGSPrimitive_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSFadeNode {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSFadeNode* refObj;
};

extern "C" BGSPrimitive* BGSPrimitivePlane_scalar_deleting_dtor(BGSPrimitive* self, int flags)
{
    self->vtable = &BGSPrimitive_vftable;
    BSFadeNode* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSPrimitivePlane_scalar_deleting_dtor

// @f4 0x1401bd2c0
namespace ns_BGSPrimitiveSphere_scalar_deleting_dtor {
extern "C" void* BGSPrimitive_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSFadeNode {
    void** vtable;
    volatile long refCount;
};

struct BGSPrimitive {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSFadeNode* refObj;
};

extern "C" BGSPrimitive* BGSPrimitiveSphere_scalar_deleting_dtor(BGSPrimitive* self, int flags)
{
    self->vtable = &BGSPrimitive_vftable;
    BSFadeNode* refObj = self->refObj;
    if (refObj != nullptr) {
        if (_InterlockedDecrement(&refObj->refCount) == 0) {
            typedef void (*Dtor)(void*);
            ((Dtor)refObj->vtable[1])(refObj);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSPrimitiveSphere_scalar_deleting_dtor

// @f4 0x1401bd330
namespace ns_BSMultiBoundSphere_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class BSMultiBoundSphere {
public:
    void* vtbl;         // +0x00

    BSMultiBoundSphere* BSMultiBoundSphere_scalar_deleting_dtor(int flags);
};

BSMultiBoundSphere* BSMultiBoundSphere::BSMultiBoundSphere_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSMultiBoundSphere_scalar_deleting_dtor

// @f4 0x1401bd390
namespace ns_BSPortal_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, true);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer
{
    ~NiPointer() throw()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    NiRefObject* object;
};

// src: RTTI (BSPortal, virtual slot 0: deleting destructor)
class BSPortal : public NiRefObject
{
public:
    void* BSPortal_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x140 - 0x10];
    NiPointer shared;   // 0x140
};

void* BSPortal::BSPortal_scalar_deleting_dtor(uint32_t flags)
{
    this->BSPortal::~BSPortal();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSPortal_scalar_deleting_dtor

// @f4 0x1401bd420  bsmain/BSMultiBoundSphere.h:41
extern const NiRTTI BSMultiBoundSphere_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundSphere::GetRTTI() const
{
    return &BSMultiBoundSphere_ms_RTTI;
}

// @f4 0x1401bd430  bsmain/BSPortal.h:100
extern const NiRTTI BSPortal_ms_RTTI;

class BSPortal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPortal::GetRTTI() const
{
    return &BSPortal_ms_RTTI;
}

// @f4 0x1401bd440  shared/misc/BGSPrimitive.h:93
class BGSPrimitive;

int BGSPrimitive_MakeMultiBoundShape(const BGSPrimitive*)
{
    return 0;
}

// @f4 0x1401bd450  bsmain/BSMultiBoundSphere.h:78
// Owner of a float at 0x24; the class is not identified yet.
class Unknown {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    float unk24;

    float BSMultiBoundSphere_QMultiBoundRadius() const;
};

// Returns the float stored at 0x24.
float Unknown::BSMultiBoundSphere_QMultiBoundRadius() const
{
    return unk24;
}

// @f4 0x1401bd460  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_BSPortalSharedNode_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSPortalSharedNode {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSPortalSharedNode_Release(BSPortalSharedNode* a_object);
};

void Object::NiPointer_BSPortalSharedNode_Release(BSPortalSharedNode* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis();
    }
}

// @f4 0x1429af450  shared/misc/BGSPrimitive.cpp:37
namespace ns_init_BGSPrimitive_Color {
extern int NiColorA_WHITE;
extern int NiColorA_WHITE_g;
extern int NiColorA_WHITE_b;
extern int NiColorA_WHITE_a;
extern int BGSPrimitive_Color;
extern int BGSPrimitive_Color_g;
extern int BGSPrimitive_Color_b;
extern int BGSPrimitive_Color_a;

int init_BGSPrimitive_Color()
{
    BGSPrimitive_Color = NiColorA_WHITE;
    BGSPrimitive_Color_g = NiColorA_WHITE_g;
    BGSPrimitive_Color_b = NiColorA_WHITE_b;
    BGSPrimitive_Color_a = NiColorA_WHITE_a;
    return NiColorA_WHITE_a;
}
}   // namespace ns_init_BGSPrimitive_Color
