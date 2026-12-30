// Functions of Havok/cloth/cloth/simcloth/hclSimClothData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec2100  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:138
namespace ns_hclSimClothData_addAction {
// src: reasoned hclSimClothData::addAction
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
class hkArrayUtil { public: static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
struct hclAction { void* vt; union { unsigned int flagsAndSize; struct { unsigned short memSize; short refCount; }; }; };
struct hkPtrArr { hclAction** m_data; int m_size; int m_capAndFlags; };
struct hclSimClothData { char pad[0xe8]; hkPtrArr m_actions; void addAction(hclAction const* action); };
void hclSimClothData::addAction(hclAction const* action)
{
  hclAction* a = const_cast<hclAction*>(action);
  if (a->refCount != 0) {
    long old, nw;
    do {
      old = *(long*)&a->flagsAndSize;
      nw = (((old + 1) ^ old) & 0xffff) ^ old;
    } while (_InterlockedCompareExchange((long*)&a->flagsAndSize, nw, old) != old);
  }
  hkPtrArr* arr = &m_actions;
  if (arr->m_size == (arr->m_capAndFlags & 0x3fffffff))
    hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, arr, 8);
  arr->m_data[arr->m_size] = a;
  arr->m_size++;
}
}   // namespace ns_hclSimClothData_addAction

// @f4 0x141ec26d0  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:58
namespace ns_hclSimClothData_LandscapeCollisionData_ctor {
// src: PC_PDB_2019 0x141ec26d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

namespace hclSimClothData {
class LandscapeCollisionData
{
public:
    LandscapeCollisionData();

    float m_landscapeRadius;   // 00
    hkBool m_enableStuckParticleDetection;   // 04 hkBool
    float m_stuckParticlesStretchFactorSq;   // 08
    hkBool_0C m_pinchDetectionEnabled;   // 0C hkBool
    char m_pinchDetectionPriority;   // 0D
    float m_pinchDetectionRadius;   // 10
};
}


hclSimClothData::LandscapeCollisionData::LandscapeCollisionData()
    : m_landscapeRadius(0.0500000007f), m_enableStuckParticleDetection(), m_stuckParticlesStretchFactorSq(9.0f), m_pinchDetectionEnabled(), m_pinchDetectionPriority(0), m_pinchDetectionRadius(0.0f)
{
}
}   // namespace ns_hclSimClothData_LandscapeCollisionData_ctor

// @f4 0x141ec29a0  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:104
namespace ns_hclSimClothData_createInstance {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t blockAlloc(uint32_t) = 0;
};
uint64_t hclSimClothInstance_ctor(uint64_t, uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hclSimClothData_createInstance(uint64_t self, uint64_t initTransform)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<hkMemoryAllocator*>(value3)->blockAlloc(0x1e0);
    if (!(callResult2 == 0)) {
        return hclSimClothInstance_ctor(callResult2, self, initTransform);
    }
    return callResult2;
}
}   // namespace ns_hclSimClothData_createInstance

// @f4 0x141ec2a00  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:112
namespace ns_hclSimClothData_createPoseBuffer {
// src: PC_PDB_2019 0x141ec2a00 hclSimClothData::createPoseBuffer
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter {
public:
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};
extern hkMatrix4f g_vectorfConstants_29_m128_f32_0;

class hclBuffer {
public:
    hclBuffer() throw();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    char pad10[0x10 - 0x0];
    void* ptr10;
    int i18;
    unsigned char b1c;
    char pad1d[3];
    int i20;
    char pad24[4];
    void* ptr28;
    int i30;
    unsigned char b34;
    unsigned char b35;
    char pad36[2];
    void* ptr38;
    char pad40[0x40];
    hkMatrix4f m80;
    hkMatrix4f mc0;
    char pad100[0x10];
};
struct hclSimClothPose { char pad[0x18]; void* p18; int i20; };

class hclSimClothData {
public:
    hclBuffer* createPoseBuffer(unsigned int poseIndex) const throw();
    char pad[0x58];
    void* tri;
    int numTri;
    char pad2[0xd8 - 0x64];
    hclSimClothPose** poses;
};

hclBuffer* hclSimClothData::createPoseBuffer(unsigned int poseIndex) const throw()
{
    hclSimClothPose* pose = poses[(int)poseIndex];
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x110);
    hclBuffer* b = mem ? new (mem) hclBuffer() : 0;
    b->ptr10 = pose->p18;
    b->i18 = pose->i20;
    b->b1c = 0x10;
    b->i20 = 1;
    b->b35 = 0;
    b->ptr28 = tri;
    int third = numTri / 3;
    b->b34 = 0xc;
    b->ptr38 = 0;
    b->i30 = third;
    b->mc0 = g_vectorfConstants_29_m128_f32_0;
    b->m80 = g_vectorfConstants_29_m128_f32_0;
    return b;
}
}   // namespace ns_hclSimClothData_createPoseBuffer

// @f4 0x141ec2b20  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:30
extern __m128 xmm_00000000c11ccccd0000000000000000;

struct OverridableSimulationInfo
{
    __m128 m_gravity;
    float m_globalDampingPerSecond;
    float m_collisionTolerance;
    uint32_t m_subSteps;
    uint8_t m_pinchDetectionEnabled;
    uint8_t m_landscapeCollisionEnabled;
    uint8_t m_transferMotionEnabled;
};

OverridableSimulationInfo* hclSimClothData_OverridableSimulationInfo_ctor(OverridableSimulationInfo* apArg1)
{
    __m128 gravity = xmm_00000000c11ccccd0000000000000000;
    apArg1->m_globalDampingPerSecond = 0.2f;
    apArg1->m_collisionTolerance = 0.2f;
    apArg1->m_subSteps = 0;
    apArg1->m_pinchDetectionEnabled = 0;
    apArg1->m_landscapeCollisionEnabled = 0;
    apArg1->m_transferMotionEnabled = 0;
    OverridableSimulationInfo* result = apArg1;
    (&apArg1->m_gravity)[0] = gravity;
    return result;
}

// @f4 0x141ec2b50  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:43
namespace ns_hclSimClothData_ParticleData_ctor {
#pragma pack(push, 1)
struct ParticleData
{
	unsigned int m_mass;
	unsigned __int64 u4;
	unsigned int m_friction;
};
#pragma pack(pop)

ParticleData* hclSimClothData_ParticleData_ctor(ParticleData* apThis)
{
	apThis->m_mass = 0x3f800000;
	apThis->u4 = 0x3f800000;
	apThis->m_friction = 0x3f000000;
	return apThis;
}
}   // namespace ns_hclSimClothData_ParticleData_ctor

// @f4 0x141ec2ba0  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:54
struct CollidableTransformMap
{
	volatile unsigned int u0;
	char pad04[0x4];
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned __int64 u18;
	volatile unsigned int u20;
	volatile unsigned int u24;
};


CollidableTransformMap* hclSimClothData_CollidableTransformMap_ctor(CollidableTransformMap* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u14 = 0x80000000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0x80000000;
	return apThis;
}

// @f4 0x141ec2bd0  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:64
// Fills the record with its defaults (two scales of 1, everything else cleared) and returns it.
char* hclSimClothData_TransferMotionData_ctor(char* record)
{
    *reinterpret_cast<void**>(record) = 0;
    record[8] = 0;
    *reinterpret_cast<uint32_t*>(record + 0xC) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x14) = 0;
    *reinterpret_cast<float*>(record + 0x18) = 1.0f;
    record[0x1C] = 0;
    *reinterpret_cast<void**>(record + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(record + 0x28) = 0;
    *reinterpret_cast<float*>(record + 0x2C) = 1.0f;
    return record;
}

// @f4 0x141ec2c10  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:319
struct CopyData
{
	int a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11;
};

struct Target
{
	char pad0[0x2e];
	bool flag;
	char pad1[0x150 - 0x2f];
	CopyData data;
};

void hclSimClothData_enableTransferMotion(Target* self, const CopyData* src)
{
	self->flag = true;
	self->data = *src;
}

// @f4 0x141ec2c90  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:325
namespace ns_hclSimClothData_disableTransferMotion {
// An object with a flag at +0x2e.  src: reasoned name
struct hclSimClothData {
    char unknown000[0x2e];
    bool m_simulationInfo_m_transferMotionEnabled;

    void hclSimClothData_disableTransferMotion();
};

// Clears the flag if it is set.
void hclSimClothData::hclSimClothData_disableTransferMotion()
{
    if (m_simulationInfo_m_transferMotionEnabled)
        m_simulationInfo_m_transferMotionEnabled = false;
}
}   // namespace ns_hclSimClothData_disableTransferMotion

// @f4 0x141ec2ca0  Havok/common/base/container/array/hkArrayUtil.inl:15
void hclSimClothData_ParticleData_ctor(uint64_t);

void hkArrayUtil_construct_hclSimClothData_ParticleData(int64_t t,uint32_t n)

{

  uint64_t value1;

  if (0 < (int)n) {

    value1 = (uint64_t)n;

    do {

      if (t != 0) {

        hclSimClothData_ParticleData_ctor((uint64_t)(t));

      }

      t = t + 0x10;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}

// @f4 0x141ec2e20  Havok/cloth/cloth/simcloth/hclSimClothInstance.h:34
namespace ns_hclSimClothInstance_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclSimClothInstance_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclSimClothInstance_operator_new

// @f4 0x141ec2e80  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct CollidablePinchingData { int a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 CollidablePinchingData* data; int count; int capacity;
 void hkArrayBase_hclSimClothData_CollidablePinchingData_pushBack(Allocator& allocator, const CollidablePinchingData& value);
};
void Array::hkArrayBase_hclSimClothData_CollidablePinchingData_pushBack(Allocator& alloc, const CollidablePinchingData& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(CollidablePinchingData));
 new (data+count) CollidablePinchingData(t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_pushBack

// @f4 0x141ec2ee0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hclSimClothData_ParticleData_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hclSimClothData_ParticleData_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hclSimClothData_ParticleData_reserve

// @f4 0x141ec2fd0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hclSimClothData {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void hkArray_pushBack_hclSimClothData(Cls* self, void** e)
{
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (self->size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 8);
    }
    int32_t index = static_cast<int32_t>(self->size);
    void** slot = &self->data[index];
    if (slot != nullptr) {
        *slot = *e;
    }
    self->size++;
}
}   // namespace ns_hkArray_pushBack_hclSimClothData

// @f4 0x141ec3030  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize {
struct ParticleData
{
    char pad[0x10];
};

struct Array
{
    ParticleData* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize(int newSize);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, Array* self, int newCapacity, int elemSize);
void hclSimClothData_ParticleData_ctor(ParticleData* e);

void Array::hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize(int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int wanted = newSize;
        if (newSize < grown)
            wanted = grown;
        bool result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, wanted, 0x10);
    }
    int count = newSize - size;
    ParticleData* e = &data[size];
    for (int i = 0; i < count; ++i)
    {
        if (e)
            hclSimClothData_ParticleData_ctor(e);
        ++e;
    }
    size = newSize;
}
}   // namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize
