// Functions of gamebryo/corelibs/nicollision/NiSphereBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/NiBoundingVolume.h"
#include "BSTArray_inst.h"
#include "NiPoint4.h"
#include "MemoryManager.h"
#include "types/NiStream.h"
#include "NiPoint3.h"
#include "types/Sphere.h"

// @f4 0x141bf0770  gamebryo/corelibs/nicollision/NiSphereBV.cpp:414
namespace ns_NiSphereBV_CreateFromStream {
// src: PC_PDB_2019 0x141bf0770
// NiSphereBV::CreateFromStream: stream factory for sphere bounding volumes; builds a unit sphere at the origin and
// lets it load itself from the stream.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};


// src: PC_PDB_2019 (Gamebryo NiPoint3)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: PC_PDB_2019 (Gamebryo NiSphere)
class NiSphere {
public:
    NiSphere() : m_kCenter(NiPoint3_ZERO), m_fRadius(0.0f) {}

    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019
class NiBoundingVolume {
public:
    static void* operator new(unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete(void*) {}

    virtual void LoadBinary(NiStream& kStream);
};

// src: PC_PDB_2019
class NiSphereBV : public NiBoundingVolume {
public:
    NiSphereBV()
    {
        m_kSphere.m_kCenter = NiPoint3_ZERO;
        m_kSphere.m_fRadius = 1.0f;
    }

    virtual void LoadBinary(NiStream& kStream);

    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiSphere m_kSphere;
};

NiBoundingVolume* NiSphereBV::CreateFromStream(NiStream& kStream)
{
    NiSphereBV* pkSphereBV = new NiSphereBV;
    pkSphereBV->LoadBinary(kStream);
    return pkSphereBV;
}
}   // namespace ns_NiSphereBV_CreateFromStream

// @f4 0x141bf0850  gamebryo/corelibs/nicollision/NiSphereBV.cpp:422
extern "C" {
    void NiBoundingVolume_LoadBinary(void* param);
    void NiSphere_LoadBinary(void* param1, void* param2);
}

void NiSphereBV_LoadBinary(void* param, void* kStream) {
    NiBoundingVolume_LoadBinary(param);
    NiSphere_LoadBinary((uint8_t*)param + 8, kStream);
}

// @f4 0x141bf0890  gamebryo/corelibs/nicollision/NiSphereBV.cpp:428
extern "C" {
    void NiBoundingVolume_SaveBinary(void* param);
    void NiSphere_SaveBinary(void* param1, void* param2);
}

void NiSphereBV_SaveBinary(void* param, void* kStream) {
    NiBoundingVolume_SaveBinary(param);
    NiSphere_SaveBinary((uint8_t*)param + 8, kStream);
}

// @f4 0x141bf08d0  gamebryo/corelibs/nicollision/NiSphereBV.cpp:39
namespace ns_NiSphereBV_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 NiPoint3_ZERO;

// A sphere: a center and a radius.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiBound {
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}

    NiPoint3 center;
    float radius;
};

// A bounding sphere.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiSphereBV {
public:
    NiSphereBV(float radius, NiPoint3& center);

    virtual ~NiSphereBV();
    NiBound sphere;
};

// src: modding community (Buffout 4 PDB)
NiSphereBV::NiSphereBV(float fRadius, NiPoint3& kCenter)
{
    sphere.center = kCenter;
    sphere.radius = fRadius;
}
}   // namespace ns_NiSphereBV_ctor

// @f4 0x141bf0930  gamebryo/corelibs/nicollision/NiSphereBV.cpp:398
namespace ns_NiSphereBV_ConvertLozengeToSphereBoundingVolume {
class MemoryManager;
class NiSphereBV;
class MemoryManager {
    friend class NiSphereBV;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiSphereBV {
public:
    static NiBoundingVolume * ConvertLozengeToSphereBoundingVolume(NiStream & kStream);
};

extern uint8_t NiSphereBV_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct SphereBV {
    void *vt;
    float c[3];
    float r;
};

// src: PC_PDB_2019 0x141bf0930
NiBoundingVolume * NiSphereBV::ConvertLozengeToSphereBoundingVolume(NiStream & kStream)
{
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    SphereBV *v3;
    float fRadius;
    uint64_t fExtent0;
    uint64_t fExtent1;
    float kCenter[3];
    uint8_t kAxis0[16];
    uint8_t kAxis1[16];

    ((NiPoint3 *)(kCenter))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(kAxis0))->LoadBinary(*(NiStream *)(a1));
    ((NiPoint3 *)(kAxis1))->LoadBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&fExtent0),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x28))(v1,(uint8_t *)(&fExtent1),4));
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x398);
    v2 = (int64_t)((*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x28))(v1,(uint32_t *)(&fRadius),4));
    v1[1] = v1[1] + v2;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v3 = (SphereBV *)((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
    if (v3) {
        float r = fRadius;
        v3->vt = &NiSphereBV_vftable;
        v3->c[0] = NiPoint3_ZERO;
        v3->c[1] = NiPoint3_ZERO_y;
        v3->c[2] = NiPoint3_ZERO_z;
        v3->r = 0;
        v3->c[0] = kCenter[0];
        v3->c[1] = kCenter[1];
        v3->c[2] = kCenter[2];
        v3->r = r;
        return (NiBoundingVolume *)(v3);
    }
    return (NiBoundingVolume *)(0);
}
}   // namespace ns_NiSphereBV_ConvertLozengeToSphereBoundingVolume

// @f4 0x141bf0a80  gamebryo/corelibs/nicollision/NiSphereBV.cpp:64
namespace ns_NiSphereBV_UpdateWorldData {
// src: PC_PDB_2019 0x141bf0a80 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiStream;

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;  // 00
    float m_fRadius;     // 0C
};


// src: PDB 1.10.155 (member, UpdateWorldData)
class NiSphereBV : public NiBoundingVolume
{
public:
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);

    NiSphere m_kSphere;  // 08
};

// The world sphere of a model sphere: its centre taken through the world transform, its radius scaled.
void NiSphereBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    const NiSphereBV& modelSphere = static_cast<const NiSphereBV&>(kModelABV);
    m_kSphere.m_kCenter = kWorld * modelSphere.m_kSphere.m_kCenter;
    m_kSphere.m_fRadius = modelSphere.m_kSphere.m_fRadius * kWorld.m_fScale;
}
}   // namespace ns_NiSphereBV_UpdateWorldData

// @f4 0x141bf0b80  gamebryo/corelibs/nicollision/NiSphereBV.cpp:45
// src: REASONED copies the observed fields in order.
void CopyDword8To8AndCToCAnd10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[2] = src[2];
    dest[3] = src[3];
    dest[4] = src[4];
    dest[5] = src[5];
}

// @f4 0x141bf0ba0  gamebryo/corelibs/nicollision/NiSphereBV.cpp:386
namespace ns_NiSphereBV_Clone {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// src: modding community (NiPoint3)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: modding community (Gamebryo NiSphere: center and radius)
struct NiSphere {
    NiPoint3 center;  // 00
    float radius;         // 0C

    NiSphere() : center(NiPoint3_ZERO), radius(0.0f) {}
};

// src: RTTI (.?AVNiSphereBV@@); its sphere at +8 (modding community: Gamebryo NiSphereBV)
class NiSphereBV {
public:
    // src: modding community (NiMemObject::operator new: the engine heap, null when it fails)
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    NiSphereBV() {}
    virtual ~NiSphereBV();

    NiSphere sphere;  // 08
};

// src: modding community (NiBoundingVolume::Clone, slot 7, here NiSphereBV's) and RTTI. A new sphere volume on the
// engine heap with this volume's sphere.
NiSphereBV* Clone(const NiSphereBV* volume)
{
    NiSphereBV* clone = new NiSphereBV;
    if (clone) {
        clone->sphere.center = volume->sphere.center;
        clone->sphere.radius = volume->sphere.radius;
    }
    return clone;
}
}   // namespace ns_NiSphereBV_Clone

// @f4 0x141bf0c50  gamebryo/corelibs/nicollision/NiSphereBV.cpp:52
// NiBound::operator==
bool NiSphere_operator_eq(const Sphere* a, const Sphere* b);

// NiBoundingVolume; slot 3 is the volume type (0 = sphere).
struct BoundingVolume {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int32_t Type();
    Sphere sphere;  // 08

    bool NiSphereBV_operator_eq(BoundingVolume* other);
};

// src: RTTI - NiSphereBV, virtual function slot 9: equal to `other` when it is a sphere with the same bound.
bool BoundingVolume::NiSphereBV_operator_eq(BoundingVolume* other)
{
    return other->Type() == 0 && NiSphere_operator_eq(&other->sphere, &sphere);
}

// @f4 0x141bf0ca0  gamebryo/corelibs/nicollision/NiSphereBV.cpp:58
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual bool Check();
};

bool NiSphereBV_operator_ne(VirtualObject *object) { return !object->Check(); }

// @f4 0x141bf0cc0  gamebryo/corelibs/nicollision/NiSphereBV.cpp:77
namespace ns_NiSphereBV_SphereSphereTestIntersect {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float Dot(const NiPoint3& point) const
    {
        return x * point.x + y * point.y + z * point.z;
    }

    float SqrLength() const { return Dot(*this); }
};

class NiSphereBV : public NiBoundingVolume
{
public:
    static bool SphereSphereTestIntersect(float time, const NiBoundingVolume& first,
        const NiPoint3& firstVelocity, const NiBoundingVolume& second,
        const NiPoint3& secondVelocity);

private:
    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x141bf0cc0
bool NiSphereBV::SphereSphereTestIntersect(float fTime, const NiBoundingVolume& kABV0,
    const NiPoint3& kV0, const NiBoundingVolume& kABV1,
    const NiPoint3& kV1)
{
    const NiSphereBV& firstSphere = static_cast<const NiSphereBV&>(kABV0);
    const NiSphereBV& secondSphere = static_cast<const NiSphereBV&>(kABV1);
    const NiPoint3 velocity = kV1 - kV0;
    const float speedSquared = velocity.SqrLength();
    const NiPoint3 separation = secondSphere.center - firstSphere.center;
    const float distanceSquared = separation.SqrLength();
    const float radiusSum = firstSphere.radius + secondSphere.radius;
    const float radiusSquared = radiusSum * radiusSum;
    if (speedSquared > 0.0f) {
        const float projection = separation.Dot(velocity);
        if (!(projection > 0.0f)) {
            const float scaledTime = speedSquared * fTime;
            if (!(-scaledTime > projection)) {
                return distanceSquared * speedSquared - projection * projection <=
                    radiusSquared * speedSquared;
            }
            return (projection * 2.0f + scaledTime) * fTime + distanceSquared <= radiusSquared;
        }
    }
    return radiusSquared >= distanceSquared;
}
}   // namespace ns_NiSphereBV_SphereSphereTestIntersect

// @f4 0x141bf1d50
namespace ns_NiSphereBV_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiSphereBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiSphereBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiSphereBV_scalar_deleting_dtor

// @f4 0x141bf1da0  gamebryo/corelibs/nicollision/NiSphereBV.inl:28
namespace ns_NiSphereBV_Create {
extern const void* const NiSphereBV_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern float NiPoint3_ZERO[3];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct NiSphere {
    float center[3];
    float radius;
};

class NiSphereBV : public NiBoundingVolume {
public:
    NiSphere m_kSphere;
    virtual NiBoundingVolume* Create() const;
};

// src: PC_PDB_2019 0x141bf1da0
NiBoundingVolume* NiSphereBV::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NiSphereBV* sphereBV = static_cast<NiSphereBV*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false));
    if (sphereBV) {
        *reinterpret_cast<const void* const**>(sphereBV) = NiSphereBV_vftable;
        sphereBV->m_kSphere.center[0] = NiPoint3_ZERO[0];
        sphereBV->m_kSphere.center[1] = NiPoint3_ZERO[1];
        sphereBV->m_kSphere.center[2] = NiPoint3_ZERO[2];
        sphereBV->m_kSphere.radius = 0.0f;
        sphereBV->m_kSphere.center[0] = NiPoint3_ZERO[0];
        sphereBV->m_kSphere.center[1] = NiPoint3_ZERO[1];
        sphereBV->m_kSphere.center[2] = NiPoint3_ZERO[2];
        sphereBV->m_kSphere.radius = 1.0f;
        return sphereBV;
    }
    return 0;
}
}   // namespace ns_NiSphereBV_Create

// @f4 0x141bf1e80  gamebryo/corelibs/nicollision/NiSphereBV.inl:17
class NiSphereBV;

int NiSphereBV_Type(const NiSphereBV*)
{
    return 0;
}
