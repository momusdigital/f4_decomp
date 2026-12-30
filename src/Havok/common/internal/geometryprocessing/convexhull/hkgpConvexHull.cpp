// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ItemList.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkFixedArray.h"
#include "shared/hkStridedVertices.h"
#include "shared/Edge.h"
#include "hkbGeneratorOutput.h"
#include "shared/Less.h"
#include "shared/hkArr.h"
#include "fields/hkgpConvexHull.h"
#include "types/hkgpConvexHull.h"

// @f4 0x141811850  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:38
namespace ns_hkgpConvexHull_BuildConfig_ctor {
// src: PC_PDB_2019 0x141811850 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_01
{
    hkBool_01() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

struct hkBool_08
{
    hkBool_08() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_09
{
    hkBool_09() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0A
{
    hkBool_0A() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0B
{
    hkBool_0B() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0D
{
    hkBool_0D() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0E
{
    hkBool_0E() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkgpConvexHull {
class BuildConfig
{
public:
    BuildConfig();

    hkBool m_allowLowerDimensions;   // 00 hkBool
    hkBool_01 m_alwaysComputeProjectionPlane;   // 01 hkBool
    float m_minCosAngle;   // 04
    hkBool_08 m_setSourceIndices;   // 08 hkBool
    hkBool_09 m_buildIndices;   // 09 hkBool
    hkBool_0A m_buildMassProperties;   // 0A hkBool
    hkBool_0B m_sortInputs;   // 0B hkBool
    hkBool_0C m_internalInputs;   // 0C hkBool
    hkBool_0D m_checkForDegeneratedMassProperties;   // 0D hkBool
    hkBool_0E m_ensurePlaneEnclosing;   // 0E hkBool
};
}


hkgpConvexHull::BuildConfig::BuildConfig()
    : m_allowLowerDimensions(), m_alwaysComputeProjectionPlane(), m_minCosAngle(0.999989986f), m_setSourceIndices(), m_buildIndices(), m_buildMassProperties(), m_sortInputs(), m_internalInputs(), m_checkForDegeneratedMassProperties(), m_ensurePlaneEnclosing()
{
}
}   // namespace ns_hkgpConvexHull_BuildConfig_ctor

// @f4 0x141811880  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:48
struct SimplifyConfig;

struct SimplifyConfig
{
    unsigned int m_maxVertices; // +0x0
    unsigned char m_ensureContainment; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
    unsigned short m10; // +0x10
};


SimplifyConfig* hkgpConvexHull_SimplifyConfig_ctor(SimplifyConfig* apArg1)
{
    apArg1->m_maxVertices = 0xffffffff;
    apArg1->m_ensureContainment = 1;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}

// @f4 0x1418118a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:55
namespace ns_hkgpConvexHull_AbsoluteScaleConfig_ctor {
// src: PC_PDB_2019 0x1418118a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkgpConvexHull {
class AbsoluteScaleConfig
{
public:
    AbsoluteScaleConfig();

    struct { uint32_t unk00; } m_method;   // 00 hkgpConvexHull::AbsoluteScaleConfig::Method
    float m_minComDistance;   // 04
    float m_featurePreservationFactor;   // 08
};
}


hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig()
{
    m_method.unk00 = (uint32_t)0x1;
    m_minComDistance = 9.99999975e-06f;
    m_featurePreservationFactor = 0.0f;
}
}   // namespace ns_hkgpConvexHull_AbsoluteScaleConfig_ctor

// @f4 0x1418118c0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:63
namespace ns_hkgpConvexHull_ctor {
// src: PC_PDB_2019 0x1418118c0 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkgpConvexHull_vftable[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint8_t* hkgpConvexHullImpl_ctor(uint8_t*);

uint64_t hkgpConvexHull_ctor(uint8_t* self)
{
    uint8_t* v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    ((fields::hkgpConvexHull *)self)->m_memSizeAndRefCount = 0xffff0001u;
    *(uint64_t*)(self) = (uint64_t)hkgpConvexHull_vftable;
    t0 = hkMemoryRouter_s_memoryRouter;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x1f0);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        r6 = hkgpConvexHullImpl_ctor((uint8_t*)r4);
        v0 = r6;
    } else {
        v0 = 0;
    }
    *(uint64_t *)&((fields::hkgpConvexHull *)self)->m_data = (uint64_t)v0;
    *(uint64_t*)(v0 + 0x10) = (uint64_t)self;
    *(uint64_t *)&((fields::hkgpConvexHull *)self)->m_userData = (uint64_t)0;
    *(uint64_t *)&((fields::hkgpConvexHull *)self)->m_userObject = (uint64_t)0;
    return (uint64_t)self;
}
}   // namespace ns_hkgpConvexHull_ctor

// @f4 0x141811930  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:71
namespace ns_hkgpConvexHull_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkgpConvexHull_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpConvexHull_deleteUserObject(uint64_t);
extern void hkgpConvexHullImpl_dtor(uint64_t);

void hkgpConvexHull_dtor(uint64_t *self)
{
  int64_t value1;
  int64_t value2;

  value1 = self[2];
  *self = reinterpret_cast<uint64_t>(hkgpConvexHull_vftable);
  if (value1 != 0) {
    hkgpConvexHullImpl_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x1f0));
  }
  hkgpConvexHull_deleteUserObject((uint64_t)(self));
  *self = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkgpConvexHull_dtor

// @f4 0x1418119e0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:77
namespace ns_hkgpConvexHull_reset {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void reset();
};

void hkgpConvexHull_deleteUserObject(void*);
void hkgpConvexHullImpl_reset(void*, int);

void hkgpConvexHull::reset()
{
    hkgpConvexHullImpl_reset(m_data, 0);
    hkgpConvexHull_deleteUserObject(this);
}
}   // namespace ns_hkgpConvexHull_reset

// @f4 0x141811a10  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:83
namespace ns_hkgpConvexHull_clone {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct hkMemoryAllocator;
struct Object3;
struct hkgpConvexHull;
struct Object5;
struct IUserObject;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
    virtual void* blockFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    Object3* clone() const;
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void* m_userData; // +0x18
    IUserObject* m_userObject; // +0x20
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct IUserObject
{
    virtual void vf0();
    virtual void* clone();
};

extern int hkMemoryRouter_s_memoryRouter;
Object3* hkgpConvexHull_ctor(void*);
void* hkgpConvexHullImpl_dtor(void*);
Object5* hkgpConvexHullImpl_clone(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141811a10
Object3* hkgpConvexHull::clone() const
{
    Object* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->blockAlloc(0x28);
    Object3* value5;
    if (result2 != 0)
    {
        Object3* result3 = hkgpConvexHull_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* value10 = value5->m10;
    if (value5->m10 != 0)
    {
        void* value6 = value5->m10;
        hkgpConvexHullImpl_dtor(value5->m10);
        Object* result5 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->blockFree(value6, 0x1f0);
        value10 = value6;
    }
    value5->m10 = 0;
    Object5* result7 = hkgpConvexHullImpl_clone(this->m_data);
    value5->m10 = result7;
    result7->m10 = value5;
    value5->m18 = this->m_userData;
    if (this->m_userObject != 0)
    {
        void* result8 = this->m_userObject->clone();
        value5->m20 = result8;
        return value5;
    }
    value5->m20 = 0;
    return value5;
}
}   // namespace ns_hkgpConvexHull_clone

// @f4 0x141811b10  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:105
namespace ns_hkgpConvexHull_deleteUserObject {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkgpConvexHull_deleteUserObject(int64_t self)
{
  uint64_t *userObject;

  userObject = *(uint64_t * *)&((fields::hkgpConvexHull *)self)->m_userObject;
  if (userObject != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*userObject))((uint64_t)(userObject), (uint64_t)(1));
  }
  *(uint64_t *)&((fields::hkgpConvexHull *)self)->m_userObject = 0;
  return;
}
}   // namespace ns_hkgpConvexHull_deleteUserObject

// @f4 0x141811b40  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:126
extern void hkgpConvexHullImpl_build(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkgpConvexHull_build_hkVector4f(int64_t self,uint64_t points,uint64_t numPoints,uint32_t *config)
{
  uint32_t *value1;

  value1 = *(uint32_t * *)&((fields::hkgpConvexHull *)self)->m_data;
  *value1 = *config;
  value1[1] = config[1];
  value1[2] = config[2];
  value1[3] = config[3];
  hkgpConvexHullImpl_build((uint64_t)(*(uint64_t *)&((fields::hkgpConvexHull *)self)->m_data), (uint64_t)(points), (uint64_t)(numPoints), (uint64_t)(0), (uint64_t)(0));
  return;
}

// @f4 0x141811b90  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:132
namespace ns_hkgpConvexHull_build_hkStridedVertices {

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;
    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
};

// src: PC_PDB_2019 0x141811b90
int hkgpConvexHull::build(const hkStridedVertices& points, const BuildConfig& config)
{
    if (points.m_striding == sizeof(hkVector4f) && (reinterpret_cast<hkUlong>(points.m_vertices) & 15) == 0) {
        return build(reinterpret_cast<const hkVector4f*>(points.m_vertices), points.m_numVertices, config);
    } else {
        const hkReal* vertex = points.m_vertices;
        hkArrayBase<hkVector4f> set;
        set._setSize(hkContainerHeapAllocator::s_alloc, points.m_numVertices);
        for (int i = 0; i < points.m_numVertices; ++i) {
            set[i].load<3, HK_IO_BYTE_ALIGNED>(vertex);
            set[i].zeroComponent<3>();
            vertex = reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + points.m_striding);
        }
        const int result = build(set.getSize() ? set.begin() : 0, set.getSize(), config);
        set._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        return result;
    }
}
}   // namespace ns_hkgpConvexHull_build_hkStridedVertices

// @f4 0x141811cf0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:164
namespace ns_hkgpConvexHull_buildPlanar_int {
class hkVector4f;
struct BuildConfig
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkgpConvexHullImpl
{
    BuildConfig m_config;
    uint8_t unk10[0xf0];
    __m128 vec100;
};

struct hkgpConvexHull
{
    uint64_t unk00;
    uint64_t unk08;
    hkgpConvexHullImpl* m_data;
    void buildPlanar(void* points, void* numPoints, __m128* plane, BuildConfig* config);
};

void hkgpConvexHullImpl_build(hkgpConvexHullImpl* target, void* arg2, void* arg3, bool flag, void* extra);

void hkgpConvexHull::buildPlanar(void* points, void* numPoints,
                   __m128* plane, BuildConfig* config)
{
    m_data->m_config = *config;
    m_data->vec100 = *plane;
    hkgpConvexHullImpl_build(m_data, points, numPoints, true, 0);
}
}   // namespace ns_hkgpConvexHull_buildPlanar_int

// @f4 0x141812e00  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:467
namespace ns_hkgpConvexHull_simplify {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void* simplify(void* apArg2);
};

void hkgpConvexHullImpl_simplify(void*, void*);

void* hkgpConvexHull::simplify(void* apArg2)
{
    hkgpConvexHullImpl_simplify(m_data, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_simplify

// @f4 0x141812e30  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:472
namespace ns_hkgpConvexHull_ensureContainment {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void* ensureContainment(void* apArg2);
};

void hkgpConvexHullImpl_ensureContainment(void*, void*);

void* hkgpConvexHull::ensureContainment(void* apArg2)
{
    hkgpConvexHullImpl_ensureContainment(m_data, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_ensureContainment

// @f4 0x141812e60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:477
namespace ns_hkgpConvexHull_decimateVertices {
class hkgpConvexHullImpl
{
public:
    bool decimateVertices(int maxVertices, bool ensureContainment, bool optimizeGeometry);
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: PC_PDB_2019 0x141812e60
hkBool hkgpConvexHull::decimateVertices(int numVerticesToKeep, hkBool bEnsureContainment, hkBool useCgo)
{
    return m_impl->decimateVertices(numVerticesToKeep, bEnsureContainment, useCgo);
}
}   // namespace ns_hkgpConvexHull_decimateVertices

// @f4 0x141818be0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1877
namespace ns_hkgpConvexHull_buildIndices {
struct Tag {};

struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void buildIndices(float apArg2, unsigned char apArg3, Tag);
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x4];
    float m_config_m_minCosAngle; // +0x4
    uint8_t pad8[0x1e6];
    unsigned char m_hasIndexing; // +0x1ee
};

void hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform(void*, float, unsigned char);

void hkgpConvexHull::buildIndices(float minCosAngle, unsigned char forceRebuild, Tag)
{
    if (forceRebuild != 0)
    {
        m_data->m_hasIndexing = 0;
    }
    m_data->m_config_m_minCosAngle = minCosAngle;
    hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform(m_data, minCosAngle, forceRebuild);
}
}   // namespace ns_hkgpConvexHull_buildIndices

// @f4 0x141818c40  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1889
namespace ns_hkgpConvexHull_buildMassProperties {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_buildMassProperties_PositionAsTransform(void*, void*);

void* hkgpConvexHull_buildMassProperties(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties_PositionAsTransform(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_buildMassProperties

// @f4 0x141818c70  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1894
namespace ns_hkgpConvexHull_hasMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* hkgpConvexHull_hasMassProperties(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m10->m1ec;
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_hasMassProperties

// @f4 0x141818c90  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1899
namespace ns_hkgpConvexHull_hasValidMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
    unsigned char m1ed; // +0x1ed
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkgpConvexHull_hasValidMassProperties(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m10->m1ec != 0)
    {
        if (apArg1->m10->m1ed == 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_hasValidMassProperties

// @f4 0x141818cc0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1904
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_isVertexUsed {
// src: PC_PDB_2019 0x141818cc0 (hkgpConvexHull::isVertexUsed, hkgpconvexhull.cpp:1904-1911 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:260
// 0.5 splat constant bound as g_vectorfConstants_18_m128_f32_0 (shared game constant); int conversion is hkIntVector::setConvertF32toS32 (2014 SDK hkSseIntVector.inl:1289-1299)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkVector4f g_vectorfConstants_18_m128_f32_0;
struct hkgpConvexHullImpl
{
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    char m_pad0[0x30];
    Vertex* m_first;
    char m_pad1[0x110 - 0x38];
    hkVector4f m_origin;
    hkVector4f m_scale;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool isVertexUsed(const hkVector4f& point) const;
    hkgpConvexHullImpl* m_data;
};

hkBool hkgpConvexHull::isVertexUsed(const hkVector4f& point) const
{
    hkgpConvexHullImpl::Vertex x;
    const hkgpConvexHullImpl* h = m_data;
    hkVector4f t;
    t.setSub(point, h->m_origin);
    t.mul(h->m_scale);
    hkVector4f hi; hi.setAll(8191.0f);
    hkVector4f lo; lo.setAll(-8192.0f);
    t.setSelect(t.less(hi), t, hi);
    t.setMax(lo, t);
    hkVector4f zero; zero.setZero();
    hkVector4fComparison neg = t.less(zero);
    hkVector4f up = t;
    t.sub(g_vectorfConstants_18_m128_f32_0);
    up.add(g_vectorfConstants_18_m128_f32_0);
    t.setSelect(neg, t, up);
    hkIntVector iv;
    iv.setConvertF32toS32(t);
    iv.store<3>(x.m_x);
    for (const hkgpConvexHullImpl::Vertex* v = h->m_first; v; v = v->m_next)
    {
        if (x.m_x[0] == v->m_x[0] && x.m_x[1] == v->m_x[1])
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkgpConvexHull_isVertexUsed
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141818d90  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1914
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

bool hkgpConvexHullImpl_isPointInside(void* inner, void* arg, bool flag, float value);

bool* hkgpConvexHull_isPointInside(Holder* holder, bool* result, void* arg, bool flag, float value)
{
    bool r = hkgpConvexHullImpl_isPointInside(holder->inner, arg, flag != 0, value);
    *result = r;
    return result;
}

// @f4 0x141818dd0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1919


class hkgpConvexHullImpl
{
public:
    bool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
};



// src: PC_PDB_2019 0x141818dd0
hkBool hkgpConvexHull::clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const
{
    return m_data->clipLine(a, b, t0, t1, epsilon);
}

// @f4 0x141818f50  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1967
uint64_t hkgpConvexHull_getConfiguration(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x141818f60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1972
namespace ns_hkgpConvexHull_getDimensions {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    int getDimensions() const;
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x1e0];
    int m_dimensions; // +0x1e0
};


int hkgpConvexHull::getDimensions() const
{
    return m_data->m_dimensions;
}
}   // namespace ns_hkgpConvexHull_getDimensions

// @f4 0x141819230  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2037
namespace ns_hkgpConvexHull_getOrientedBoundingBox {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void getOrientedBoundingBox();
};

void hkgpConvexHullImpl_getOrientedBoundingBox(void*);

void hkgpConvexHull::getOrientedBoundingBox()
{
    hkgpConvexHullImpl_getOrientedBoundingBox(m_data);
}
}   // namespace ns_hkgpConvexHull_getOrientedBoundingBox

// @f4 0x141819240  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2042
namespace ns_hkgpConvexHull_getOrientedRectangle {


struct hkgpConvexHullImpl;
void hkgpConvexHullImpl_getOrientedRectangle(hkgpConvexHullImpl* a_impl, hkVector4f* a_result, hkVector4f const* a_projection, hkVector4f* a_halfExtents, hkTransformf* a_transform);

// src: PC_PDB_2019 0x141819240
struct hkgpConvexHull {
  void* unk00;
  void* unk08;
  hkgpConvexHullImpl* m_data;  // 10

  void getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const;
};

void hkgpConvexHull::getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const
{
  hkVector4f result[1];
  hkgpConvexHullImpl_getOrientedRectangle(m_data, result, &projectionPlane, &halfExtents, &worldTransform);
}
}   // namespace ns_hkgpConvexHull_getOrientedRectangle

// @f4 0x141819290  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2052
namespace ns_hkgpConvexHull_getProjectionPlane {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void* getProjectionPlane();
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* hkgpConvexHull::getProjectionPlane()
{
    return &m_data->m100;
}
}   // namespace ns_hkgpConvexHull_getProjectionPlane

// @f4 0x1418192b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2057
namespace ns_hkgpConvexHull_getNumPlanes {
extern "C" {
    extern const char str_hkgpConvexHull_buildIndices_need_to_be_c[];
    extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
}

struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data;
    int getNumPlanes();
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x70];
    int m_planes_m_size;
    uint8_t pad74[0x174];
    int m_uid;
    uint8_t pad1ec[0x2];
    uint8_t m_hasIndexing;
};


void hkErrStream_ctor(void* stream, void* buffer, int size);
int hkError_messageError(int id, void* buffer, const char* file, int line);
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, unsigned int value);
void hkErrStream_dtor(void* stream);

int hkgpConvexHull::getNumPlanes()
{
    uint8_t buffer[0x200];
    uint8_t streamStorage[0x20];

    if (m_data->m_hasIndexing == 0)
    {
        hkgpConvexHullImpl* value = m_data;
        hkErrStream_ctor(streamStorage, buffer, 0x200);
        void* stream = hkOstream_operator_shl_char_2(streamStorage, "No index available (");
        stream = hkOstream_operator_shl_uint(stream, value->m_uid);
        hkOstream_operator_shl_char_2(stream, str_hkgpConvexHull_buildIndices_need_to_be_c);
        int result = hkError_messageError(0x79f9d886, buffer, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166);
        if (result != 0)
            __debugbreak();
        hkErrStream_dtor(streamStorage);
    }

    return m_data->m_planes_m_size;
}
}   // namespace ns_hkgpConvexHull_getNumPlanes

// @f4 0x141819380  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2063
namespace ns_hkgpConvexHull_getPlane {
struct hkVector4f
{
    uint64_t unk00;
    uint64_t unk08;
};

struct hkgpConvexHullImpl
{
    uint8_t unk000[0x68];
    hkVector4f* m_planes_m_data;
    uint8_t unk070[0x178];
    uint32_t m_uid;
    uint8_t unk1ec[2];
    uint8_t m_hasIndexing;
};

struct hkgpConvexHull
{
    uint8_t unk000[0x10];
    hkgpConvexHullImpl* m_data;
    hkVector4f* getPlane(int index) const;
};

struct StringBuilder
{
    uint8_t unk000[0x20];
};

extern const char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_char_2(void*, const char*);
void* hkOstream_operator_shl_uint(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void*);

hkVector4f*hkgpConvexHull::getPlane(int index) const
{
    hkgpConvexHullImpl* inner = m_data;
    if (!inner->m_hasIndexing)
    {
        StringBuilder builder;
        char buffer[0x200];
        hkErrStream_ctor(&builder, buffer, 0x200);
        StringBuilder* result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_char_2(&builder, "No index available ("));
        result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_uint(result, inner->m_uid));
        result = reinterpret_cast<StringBuilder*>(hkOstream_operator_shl_char_2(result, str_hkgpConvexHull_buildIndices_need_to_be_c));
        if (hkError_messageError(0x79f9d886, buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    return &m_data->m_planes_m_data[index];
}
}   // namespace ns_hkgpConvexHull_getPlane

// @f4 0x141819440  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2069
namespace ns_hkgpConvexHull_getNumVertices {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    int getNumVertices();
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x38];
    int m_mesh_m_vertices_m_numUsed; // +0x38
};


int hkgpConvexHull::getNumVertices()
{
    return m_data->m_mesh_m_vertices_m_numUsed;
}
}   // namespace ns_hkgpConvexHull_getNumVertices

// @f4 0x141819450  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2074
namespace ns_hkgpConvexHull_getFirstVertex {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void* getFirstVertex();
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x30];
    void* m_mesh_m_vertices_m_used; // +0x30
};


void* hkgpConvexHull::getFirstVertex()
{
    return m_data->m_mesh_m_vertices_m_used;
}
}   // namespace ns_hkgpConvexHull_getFirstVertex

// @f4 0x141819460  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2079
namespace ns_hkgpConvexHull_getIndex_Vertex {
extern char str_No_index_available[];
extern char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

struct hkErrStream {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_writer_m_pntr;
    uint64_t unk18;
};

struct hkgpConvexHullImpl {
    uint64_t unk000[0x1e8 / 8];
    int32_t index;
    uint8_t pad1ec[2];
    uint8_t hasIndex;
};

struct hkgpConvexHullResult {
    uint64_t unk00[6];
    uint32_t unk30;
    int32_t result;
};

class hkReferencedObject {};

class hkgpConvexHull {
public:
    struct Vertex {};

private:
    hkReferencedObject base00;
    uint64_t pad08[1];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

public:
    int getIndex(Vertex const* vertex) const;
};

extern "C" void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
extern "C" hkErrStream* hkOstream_operator_shl_char_2(hkErrStream* stream, const char* text);
extern "C" hkErrStream* hkOstream_operator_shl_uint(hkErrStream* stream, uint32_t value);
extern "C" int hkError_messageError(uint32_t id, const char* message, const char* source, int line);
extern "C" void hkErrStream_dtor(hkErrStream* stream);

// src: PC_PDB_2019 0x141819460
int hkgpConvexHull::getIndex(Vertex const* vertex) const
{
    hkgpConvexHullImpl* data = m_data;
    hkgpConvexHullResult* result = (hkgpConvexHullResult*)vertex;
    if (data->hasIndex == 0) {
        hkErrStream stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream* out = hkOstream_operator_shl_char_2(&stream, str_No_index_available);
        out = hkOstream_operator_shl_uint(out, (uint32_t)data->index);
        hkOstream_operator_shl_char_2(out, str_hkgpConvexHull_buildIndices_need_to_be_c);
        if (hkError_messageError(0x79f9d886, buffer, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166))
            __debugbreak();
        hkErrStream_dtor(&stream);
        return result->result;
    }
    return result->result;
}
}   // namespace ns_hkgpConvexHull_getIndex_Vertex

// @f4 0x141819520  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2085
// src: PC_PDB_2019 0x141819520  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext_Vertex(void* self, void* vertex)
{
    return *(void**)vertex;
}

// @f4 0x141819530  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2090
namespace ns_hkgpConvexHull_getPosition {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct Vertex;
    class IUserObject;

    hkVector4f getPosition(const Vertex* vertex) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x141819530
hkVector4f hkgpConvexHull::getPosition(const Vertex* vertex) const
{
    const unsigned char* impl = reinterpret_cast<const unsigned char*>(m_data);
    const hkVector4f& offset = *reinterpret_cast<const hkVector4f*>(impl + 0x110);
    const hkVector4f& scale = *reinterpret_cast<const hkVector4f*>(impl + 0x130);
    const unsigned char* storage = reinterpret_cast<const unsigned char*>(vertex);
    const int* quantized = reinterpret_cast<const int*>(storage + 0x20);
    hkIntVector coordinates;
    coordinates.set(quantized[0], quantized[1], quantized[2], 0);
    hkVector4f position;
    coordinates.convertS32ToF32(position);
    hkVector4f xyz;
    xyz.setXYZ_0(position);
    position.setAddMul(offset, xyz, scale);
    return position;
}
}   // namespace ns_hkgpConvexHull_getPosition

// @f4 0x141819590  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2095
namespace ns_hkgpConvexHull_getSourcePosition {
struct LocalV { char pad[16]; float v[4]; };
struct hkgpConvexHull { const float* hkgpConvexHull_getSourcePosition(const LocalV* v) const; };
const float* hkgpConvexHull::hkgpConvexHull_getSourcePosition(const LocalV* vertex) const { return vertex->v; }
}   // namespace ns_hkgpConvexHull_getSourcePosition

// @f4 0x1418195a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2100
namespace ns_hkgpConvexHull_getNumTriangles {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    int getNumTriangles();
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x50];
    int m_mesh_m_triangles_m_numUsed; // +0x50
};


int hkgpConvexHull::getNumTriangles()
{
    return m_data->m_mesh_m_triangles_m_numUsed;
}
}   // namespace ns_hkgpConvexHull_getNumTriangles

// @f4 0x1418195b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2105
namespace ns_hkgpConvexHull_getFirstTriangle {
class hkgpConvexHullImpl;

// Havok convex hull builder; only the members this file touches are named.
class hkgpConvexHull
{
public:
    struct Triangle;

    Triangle* getFirstTriangle() const;

    void* m_vtable;              // hkReferencedObject base
    unsigned int m_memSizeAndRefCount;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

// Implementation data: the triangle list head sits at +0x48.
class hkgpConvexHullImpl
{
public:
    char m_pad[0x48];
    hkgpConvexHull::Triangle* m_firstTriangle;
};

// src: PC_PDB_2019 0x1418195b0
// Returns the first triangle of the hull's triangle list.
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_firstTriangle;
}
}   // namespace ns_hkgpConvexHull_getFirstTriangle

// @f4 0x1418195c0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2110
namespace ns_hkgpConvexHull_getIndex_Triangle {
struct hkgpConvexHullImpl {
    uint8_t data[0x1e8];
    uint32_t index;
    uint16_t field1ec;
    uint8_t hasError;
};

struct hkgpConvexHull {
    uint8_t base[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    struct Triangle {
        uint8_t data;
    };

    int getIndex(const Triangle* triangle) const;
};

struct hkErrStream {
    uint8_t data[0x20];
};

extern char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
void hkErrStream_dtor(hkErrStream* stream);
hkErrStream& hkOstream_operator_shl_char_2(hkErrStream& stream, const char* text);
hkErrStream& hkOstream_operator_shl_uint(hkErrStream& stream, uint32_t value);
int hkError_messageError(uint32_t code, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x1418195c0
int hkgpConvexHull::getIndex(const Triangle* triangle) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (impl->hasError == 0) {
        hkErrStream stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream& out = hkOstream_operator_shl_char_2(stream, "No index available (");
        hkErrStream& out2 = hkOstream_operator_shl_uint(out, impl->index);
        hkOstream_operator_shl_char_2(out2, str_hkgpConvexHull_buildIndices_need_to_be_c);
        if (hkError_messageError(0x79f9d886, buffer, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&stream);
    }
    return *(const int*)(triangle + 0x64);
}
}   // namespace ns_hkgpConvexHull_getIndex_Triangle

// @f4 0x141819680  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2116
// src: PC_PDB_2019 0x141819680  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext_Triangle(void* self, void* triangle)
{
    return *(void**)triangle;
}

// @f4 0x141819690  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2121
namespace ns_hkgpConvexHull_getPlaneIndex {
struct hkgpConvexHull;
struct hkgpConvexHullImpl;
struct Object3;

struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data;
    int getPlaneIndex(Object3* apArg2) const;
};

struct hkgpConvexHullImpl
{
    uint8_t pad0[0x1e8];
    int m_uid;
    uint8_t pad1ec[0x2];
    uint8_t m_hasIndexing;
};

struct Object3
{
    uint8_t pad0[0x58];
    int m58;
};

extern "C" char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern "C" char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
extern "C" int hkError_messageError(int, void*, const char*, int);
extern "C" void hkErrStream_ctor(void*, void*, int);
extern "C" void hkErrStream_dtor(void*);
extern "C" void* hkOstream_operator_shl_char_2(void*, const char*);
extern "C" void* hkOstream_operator_shl_uint(void*, int);

int hkgpConvexHull::getPlaneIndex(Object3* triangle) const
{
    unsigned char tmp[512];
    unsigned char tmp2[32];

    if (m_data->m_hasIndexing == 0)
    {
        hkgpConvexHullImpl* value = m_data;
        hkErrStream_ctor(tmp2, tmp, 0x200);
        void* result2 = hkOstream_operator_shl_char_2(tmp2, "No index available (");
        void* result3 = hkOstream_operator_shl_uint(result2, value->m_uid);
        hkOstream_operator_shl_char_2(result3, str_hkgpConvexHull_buildIndices_need_to_be_c);
        int result5 = hkError_messageError(0x79f9d886, tmp, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166);
        if (result5 != 0)
            __debugbreak();
        hkErrStream_dtor(tmp2);
    }

    return triangle->m58;
}
}   // namespace ns_hkgpConvexHull_getPlaneIndex

// @f4 0x141819750  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2127
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHull_getPlaneEquation {
// Use the Havok constants referenced by this translation unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;

    Vertex* getVertex(const Triangle* triangle, int corner) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
};

// src: PC_PDB_2019 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
    hkVector4f origin = getSourcePosition(getVertex(triangle, 0));
    hkVector4f edgeA;
    edgeA.setSub(getSourcePosition(getVertex(triangle, 1)), origin);
    hkVector4f edgeB;
    edgeB.setSub(getSourcePosition(getVertex(triangle, 2)), origin);

    const int yzxw = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 a = edgeA.m_quad;
    const __m128 b = edgeB.m_quad;
    const __m128 forward = _mm_mul_ps(_mm_shuffle_ps(b, b, yzxw), a);
    const __m128 reverse = _mm_mul_ps(_mm_shuffle_ps(a, a, yzxw), b);
    const __m128 cross = _mm_sub_ps(forward, reverse);
    hkVector4f plane;
    plane.m_quad = _mm_shuffle_ps(cross, cross, yzxw);
    plane.normalize<3>();

    origin.mul(plane);
    const hkSimdFloat32 offset = -origin.horizontalAdd<3>();
    plane.setXYZ_W(plane, offset);
    return plane;
}
}   // namespace ns_hkgpConvexHull_getPlaneEquation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418198a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2138
namespace ns_hkgpConvexHull_getVertex {
class hkgpConvexHull
{
public:
    struct Triangle;
    struct Vertex;

    Vertex* getVertex(const Triangle* triangle, int index) const;
};

// The implementation's triangle behind the public handle: list links, then its three corner vertices.
struct hkgpConvexHullTriangle
{
    hkgpConvexHullTriangle* m_prev;
    hkgpConvexHullTriangle* m_next;
    hkgpConvexHull::Vertex* m_vertices[3];
};

// src: PC_PDB_2019 0x1418198a0
// Corner `index` (0-2) of a hull triangle.
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return reinterpret_cast<const hkgpConvexHullTriangle*>(triangle)->m_vertices[index];
}
}   // namespace ns_hkgpConvexHull_getVertex

// @f4 0x1418198b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2144
struct UnkObject {
    uint8_t unk00[0x28];
    uint64_t entries[1];
};

uint64_t hkgpConvexHull_getNeighbour(UnkObject* unused, UnkObject* obj, int index)
{
    return obj->entries[index] & 0xfffffffffffffffcULL;
}

// @f4 0x1418198d0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2151
namespace ns_hkgpConvexHull_getWidth {
class hkVector4f
{
public:
    template <int I> void zeroComponent();
    __m128 m_quad;
};

template <>
inline void hkVector4f::zeroComponent<3>()
{
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
}


class hkgpConvexHull : public hkReferencedObject
{
public:
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getWidth(const hkVector4f& direction) const;
};

// src: PC_PDB_2019 0x1418198d0
hkSimdFloat32 hkgpConvexHull::getWidth(const hkVector4f& direction) const
{
    hkVector4f plane = direction;
    plane.zeroComponent<3>();
    return getMaximumDistanceFromPlane(plane) - getMinimumDistanceFromPlane(plane);
}
}   // namespace ns_hkgpConvexHull_getWidth

// @f4 0x141819940  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2157
namespace ns_hkgpConvexHull_getMinWidth {
// src: PC_PDB_2019 0x141819940


class hkgpConvexHull
{
public:
    void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;
    hkSimdFloat32 getMaxWidth() const;
};

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    hkSimdFloat32 widths[2];
    getWidthBounds(widths[0], widths[1]);
    return widths[0];
}
}   // namespace ns_hkgpConvexHull_getMinWidth

// @f4 0x141819970  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2163
namespace ns_hkgpConvexHull_getMaxWidth {
// src: PC_PDB_2019 0x141819970
struct hkSimdFloat32
{
    __m128 v;
};

class hkgpConvexHullImpl;
class hkgpConvexHull
{
public:
    hkSimdFloat32 getMaxWidth() const;

private:
    void* f00;
    void* f08;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

extern "C" void hkgpConvexHull_getWidthBounds(const hkgpConvexHull* self, hkSimdFloat32* out1, hkSimdFloat32* out2);

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    struct Both { hkSimdFloat32 a; hkSimdFloat32 b; } widths;
    hkgpConvexHull_getWidthBounds(this, &widths.a, &widths.b);
    hkSimdFloat32 result;
    __m128 f = _mm_load_ps((const float*)&widths.b.v);
    _mm_store_si128((__m128i*)&result.v, _mm_castps_si128(f));
    return result;
}
}   // namespace ns_hkgpConvexHull_getMaxWidth

// @f4 0x1418199a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2169
struct Obj;

void hkgpConvexHull_getOrientedBoundingBox(Obj* obj, __m128* out, __m128* scratch);
int hkgpConvexHull_getDimensions(Obj* obj);

extern float hkVector4fComparison_maskToComparison_hkgpConvexHull[];

static inline __m128 ReduceFirst(__m128 value, __m128 mask)
{
    __m128 masked = _mm_and_ps(value, mask);
    return _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
}

static inline __m128 ReduceTail(__m128 value)
{
    return _mm_or_ps(_mm_shuffle_ps(value, value, 0xb1), value);
}

void hkgpConvexHull_getWidthBounds(Obj* obj, __m128* minOut, __m128* maxOut)
{
    __m128 local = _mm_setzero_ps();
    __m128 scratch[4];
    hkgpConvexHull_getOrientedBoundingBox(obj, &local, scratch);
    __m128 mask = local;

    __m128 initial = _mm_shuffle_ps(mask, mask, 0);
    *minOut = initial;
    *maxOut = initial;

    for (int i = 1; i < hkgpConvexHull_getDimensions(obj); ++i)
    {
        int index = (1 << i) * 4;

        __m128 t = ReduceFirst(_mm_load_ps(&hkVector4fComparison_maskToComparison_hkgpConvexHull[index]), mask);
        __m128 currentMin = *minOut;
        __m128 h = ReduceTail(t);
        *minOut = _mm_min_ps(currentMin, h);

        __m128 t2 = ReduceFirst(_mm_load_ps(&hkVector4fComparison_maskToComparison_hkgpConvexHull[index]), mask);
        __m128 h2 = ReduceTail(t2);
        __m128 currentMax = *maxOut;
        *maxOut = _mm_max_ps(currentMax, h2);
    }
}

// @f4 0x141819ab0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2183
namespace ns_hkgpConvexHull_getMinimumDistanceFromPlane {


class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    void getSupportingVertex(hkVector4f const& direction, hkVector4f& vertexOut) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(hkVector4f const& plane) const;
};

// src: PC_PDB_2019 0x141819ab0
hkSimdFloat32 hkgpConvexHull::getMinimumDistanceFromPlane(hkVector4f const& plane) const
{
    hkVector4f sv;
    sv.m_quad = _mm_setzero_ps();

    hkVector4f dir;
    dir.m_quad = _mm_xor_ps(plane.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));

    getSupportingVertex(dir, sv);

    __m128 prod = _mm_mul_ps(sv.m_quad, plane.m_quad);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55),
                                                  _mm_shuffle_ps(prod, prod, 0x00)),
                                       _mm_shuffle_ps(prod, prod, 0xaa)),
                            _mm_shuffle_ps(plane.m_quad, plane.m_quad, 0xff));

    hkSimdFloat32 distance;
    distance.m_real = sum;
    return distance;
}
}   // namespace ns_hkgpConvexHull_getMinimumDistanceFromPlane

// @f4 0x141819b40  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2190
namespace ns_hkgpConvexHull_getMaximumDistanceFromPlane {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkVector4f
{
public:
    __m128 unknown000;
};

class hkSimdFloat32
{
public:
    __m128 unknown000;
};

class hkgpConvexHull
{
public:
    void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertex) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
};

hkSimdFloat32 hkgpConvexHull::getMaximumDistanceFromPlane(const hkVector4f& plane) const
{
    hkVector4f sv;
    sv.unknown000 = _mm_setzero_ps();
    getSupportingVertex(plane, sv);
    __m128 product = _mm_mul_ps(plane.unknown000, sv.unknown000);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    __m128 w = _mm_shuffle_ps(plane.unknown000, plane.unknown000, 0xff);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    hkSimdFloat32 result;
    result.unknown000 = sum;
    return result;
}
}   // namespace ns_hkgpConvexHull_getMaximumDistanceFromPlane

// @f4 0x141819cc0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getNearestVertex {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct BuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut, hkSimdFloat32& best) const
    {
        best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertexOut = point;
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist < best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    BuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819cc0 (hkgpConvexHull::getNearestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 best;
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut, best);
    }
    else
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut, best);
    }
}
}   // namespace ns_hkgpConvexHull_getNearestVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141819df0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2210
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getFarthestVertex {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct BuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const
    {
        vertexOut = point;
        hkSimdFloat32 best;
        best.setZero();
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist > best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    BuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819df0 (hkgpConvexHull::getFarthestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut);
    }
    else
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut);
    }
}
}   // namespace ns_hkgpConvexHull_getFarthestVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141819f20  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2218
namespace ns_hkgpConvexHull_getCentroid {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void getCentroid();
};

void hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource(void*);

void hkgpConvexHull::getCentroid()
{
    hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource(m_data);
}
}   // namespace ns_hkgpConvexHull_getCentroid

// @f4 0x141819f30  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2235
namespace ns_hkgpConvexHull_getEdgeLengths {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getEdgeLengths(void*, void*);

void* hkgpConvexHull_getEdgeLengths(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_getEdgeLengths(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_getEdgeLengths

// @f4 0x141819f60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2240
namespace ns_hkgpConvexHull_getSphericity {
// src: PC_PDB_2019 0x141819f60
extern float real_3f2aaaab;
extern float real_409ac050;


class hkgpConvexHull
{
public:
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    hkSimdFloat32 getSphericity() const;
};

__forceinline __m128 splat(float value)
{
    __m128 v = _mm_load_ss(&value);
    return _mm_shuffle_ps(v, v, 0);
}

hkSimdFloat32 hkgpConvexHull::getSphericity() const
{
    float power = powf(getVolume().m_real.m128_f32[0], real_3f2aaaab);
    hkSimdFloat32 result;
    result.m_real = _mm_mul_ps(splat(real_409ac050), splat(power));
    result.m_real = _mm_div_ps(result.m_real, getSurfaceArea().m_real);
    return result;
}
}   // namespace ns_hkgpConvexHull_getSphericity

// @f4 0x141819ff0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2223
namespace ns_hkgpConvexHull_getVolume {
extern "C" const char str_No_mass_properties_available[];
extern char str_hkgpConvexHull_buildMassProperties_need;
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_char_2(void*, const char*);
void* hkOstream_operator_shl_uint(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

struct MassState
{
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
    float mass[4];
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint32_t unk1e8;
    bool valid;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    MassState* state;
};

struct Vector4
{
    __m128i value;
};

struct LogLocals
{
    char builder[0x20];
    char message[0x200];
};

Vector4* hkgpConvexHull_getVolume(SourceObject* object, Vector4* out)
{
    MassState* state = object->state;
    if (!state->valid)
    {
        LogLocals locals;
        hkErrStream_ctor(locals.builder, locals.message, 0x200);
        char* text = reinterpret_cast<char*>(hkOstream_operator_shl_char_2(locals.builder, str_No_mass_properties_available));
        text = reinterpret_cast<char*>(hkOstream_operator_shl_uint(text, state->unk1e8));
        (hkOstream_operator_shl_char_2(text, &str_hkgpConvexHull_buildMassProperties_need));
        if (hkError_messageError(0x79f9d887, locals.message, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(locals.builder);
    }
    out->value = _mm_castps_si128(_mm_load_ps(object->state->mass));
    return out;
}
}   // namespace ns_hkgpConvexHull_getVolume

// @f4 0x14181a0b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2229
namespace ns_hkgpConvexHull_getSurfaceArea {
extern "C" char str_No_mass_properties_available;
extern "C" char str_hkgpConvexHull_buildMassProperties_need;
extern "C" char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void hkErrStream_ctor(MessageBuilder* builder, char* buffer, uint32_t size);
extern "C" MessageBuilder* hkOstream_operator_shl_char_2(MessageBuilder* builder, const char* text);
extern "C" MessageBuilder* hkOstream_operator_shl_uint(MessageBuilder* builder, uint32_t value);
extern "C" int hkError_messageError(uint32_t code, char* buffer, const char* source, uint32_t line);
extern "C" void hkErrStream_dtor(MessageBuilder* builder);

struct Vector
{
    __m128i data;
};

struct Inner
{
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
    __m128 velocity;
    uint64_t unk1e0;
    uint32_t massValue;
    uint8_t hasMass;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
};

Vector* hkgpConvexHull_getSurfaceArea(Outer* object, Vector* out)
{
    Inner* inner = object->inner;
    if (!inner->hasMass)
    {
        char buffer[0x200];
        MessageBuilder builder;
        hkErrStream_ctor(&builder, buffer, 0x200);
        MessageBuilder* part = hkOstream_operator_shl_char_2(&builder, &str_No_mass_properties_available);
        part = hkOstream_operator_shl_uint(part, inner->massValue);
        hkOstream_operator_shl_char_2(part, &str_hkgpConvexHull_buildMassProperties_need);
        if (hkError_messageError(0x79f9d887, buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    __m128 loaded = _mm_load_ps(reinterpret_cast<const float*>(&object->inner->velocity));
    out->data = _mm_castps_si128(loaded);
    return out;
}
}   // namespace ns_hkgpConvexHull_getSurfaceArea

// @f4 0x14181a270  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2257
namespace ns_hkgpConvexHull_getWorldInertia {
extern char str_hkgpConvexHull_buildMassProperties_need;
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;

void hkErrStream_ctor(void* builder, void* buffer, uint32_t size);
void* hkOstream_operator_shl_char_2(void* builder, const char* text);
void* hkOstream_operator_shl_uint(void* builder, uint32_t value);
uint32_t hkError_messageError(uint32_t id, void* buffer, const void* data, uint32_t length);
void hkErrStream_dtor(void* builder);

struct hkgpConvexHullImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_hull;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t m_mesh_m_vertices_m_allocator;
    uint64_t m_mesh_m_vertices_m_used;
    uint64_t unk38;
    uint64_t m_mesh_m_triangles_m_allocator;
    uint64_t m_mesh_m_triangles_m_used;
    uint64_t unk50;
    uint64_t m_pendings_m_data;
    uint64_t unk60;
    uint64_t m_planes_m_data;
    uint64_t unk70;
    uint64_t m_supportCache_m_data;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint32_t m_uid;
    uint8_t m_hasMassProperties;
};

struct hkgpConvexHull
{
    uint64_t unk00;
    uint64_t unk08;
    hkgpConvexHullImpl* m_data;
    void* getWorldInertia();
};

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct MessageFrame
{
    MessageBuilder builder;
    uint8_t buffer[0x200];
};

void* hkgpConvexHull::getWorldInertia()
{
    hkgpConvexHullImpl* massData = m_data;
    if (massData->m_hasMassProperties == 0)
    {
        MessageFrame frame;
        hkErrStream_ctor(&frame.builder, &frame.buffer, 0x200);
        void* result = hkOstream_operator_shl_char_2(&frame.builder, "No mass properties available (");
        result = hkOstream_operator_shl_uint(result, massData->m_uid);
        hkOstream_operator_shl_char_2(result, &str_hkgpConvexHull_buildMassProperties_need);
        if (hkError_messageError(0x79f9d887, &frame.buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e))
            __debugbreak();
        hkErrStream_dtor(&frame.builder);
    }
    return &m_data->unk190;
}
}   // namespace ns_hkgpConvexHull_getWorldInertia

// @f4 0x14181a320  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2263
namespace ns_hkgpConvexHull_getCenterOfMass {
struct hkgpConvexHullImpl
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_hull;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t m_mesh_m_vertices_m_allocator;
    uint64_t m_mesh_m_vertices_m_used;
    uint64_t unk038;
    uint64_t m_mesh_m_triangles_m_allocator;
    uint64_t m_mesh_m_triangles_m_used;
    uint64_t unk050;
    uint64_t m_pendings_m_data;
    uint64_t unk060;
    uint64_t m_planes_m_data;
    uint64_t unk070;
    uint64_t m_supportCache_m_data;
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
    uint64_t result;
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
    int m_uid;
    uint8_t m_hasMassProperties;
};

struct hkgpConvexHull
{
    uint64_t unk00;
    uint64_t unk08;
    hkgpConvexHullImpl* m_data;
    void* getCenterOfMass();
};

struct MessageBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Locals
{
    MessageBuilder builder;
    char buffer[512];
};

extern char str_hkgpConvexHull_buildMassProperties_need;
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_operator_shl_char_2(void*, const char*);
void* hkOstream_operator_shl_uint(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

void* hkgpConvexHull::getCenterOfMass()
{
    hkgpConvexHullImpl* physics = m_data;
    if (!physics->m_hasMassProperties)
    {
        Locals locals;
        hkErrStream_ctor(&locals.builder, locals.buffer, 0x200);
        MessageBuilder* builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_char_2(&locals.builder, "No mass properties available ("));
        builder = reinterpret_cast<MessageBuilder*>(hkOstream_operator_shl_uint(builder, physics->m_uid));
        (hkOstream_operator_shl_char_2(builder, &str_hkgpConvexHull_buildMassProperties_need));
        if (hkError_messageError(0x79f9d887, locals.buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16E) != 0)
            __debugbreak();
        hkErrStream_dtor(&locals.builder);
    }
    return &m_data->result;
}
}   // namespace ns_hkgpConvexHull_getCenterOfMass

// @f4 0x14181a7a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2281
namespace ns_hkgpConvexHull_getBestProjectionPlane {
extern unsigned char lambda_1472f570_operator_call_helper[];
extern const __m128 hkVector4fComparison_maskToComparison_28_hkgpConvexHull;
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

// hkgpConvexHullImpl: layout from PC_PDB_2019 (fields used by this function only)
struct hkgpConvexHullImpl
{
    unsigned char reserved[0xf0];
    __m128i m_projectionAxis;
    hkQuadFloat32 m_projectionPlane;
    unsigned char reserved2[0xd0];
    unsigned int m_dimensions;
};

// src: PC_PDB_2019 0x14181a7a0
class hkgpConvexHull
{
public:
    unsigned char reserved[0x10];
    hkgpConvexHullImpl* m_data;

    hkVector4f getBestProjectionPlane() const;
};

void hkgpConvexHull_getOrientedBoundingBox(const hkgpConvexHull* hull, hkVector4f* extents, hkTransformf* transform);

hkVector4f hkgpConvexHull::getBestProjectionPlane() const
{
    const hkgpConvexHull* hull = this;
    hkVector4f ret;
    __m128i* result = reinterpret_cast<__m128i*>(&ret);
    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(reinterpret_cast<float*>(result), zero);

    hkgpConvexHullImpl* data = hull->m_data;
    unsigned int mode = data->m_dimensions;

    switch (mode)
    {
    case 1:
    {
        __m128i v = data->m_projectionAxis;
        __m128 squared = _mm_castsi128_ps(v);
        __m128 x = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(v, 4), 4));
        squared = _mm_mul_ps(squared, squared);
        __m128 sqA = _mm_shuffle_ps(squared, squared, 0x55);
        __m128 sqB = _mm_shuffle_ps(squared, squared, 0x00);
        __m128 sumA = _mm_add_ps(sqA, sqB);

        __m128 other = _mm_shuffle_ps(x, x, 0xce);
        __m128 signVec = _mm_shuffle_ps(x, x, 0xf1);

        __m128 otherSq = _mm_mul_ps(other, other);
        __m128 t1 = _mm_shuffle_ps(otherSq, otherSq, 0x4e);
        __m128 t2 = _mm_add_ps(t1, otherSq);
        __m128 t3 = _mm_shuffle_ps(t2, t2, 0xb1);
        __m128 sumB = _mm_add_ps(t3, t2);

        __m128 cmp = _mm_cmplt_ps(sumA, sumB);
        __m128 signBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        __m128 selected = _mm_or_ps(
            _mm_andnot_ps(cmp, _mm_xor_ps(signVec, signBit)),
            _mm_and_ps(_mm_xor_ps(signBit, other), cmp));

        __m128 selSq = _mm_mul_ps(selected, selected);
        __m128 s0 = _mm_shuffle_ps(selSq, selSq, 0x00);
        __m128 s1 = _mm_shuffle_ps(selSq, selSq, 0x55);
        __m128 s2 = _mm_shuffle_ps(selSq, selSq, 0xaa);
        __m128 lenSq = _mm_add_ps(_mm_add_ps(s1, s0), s2);

        __m128 negative = _mm_sub_ps(zero, lenSq);
        __m128 inv = _mm_rsqrt_ps(lenSq);
        __m128 nonPositive = _mm_cmple_ps(lenSq, zero);
        __m128 positive = _mm_cmplt_ps(negative, zero);

        __m128 prod = _mm_mul_ps(_mm_mul_ps(inv, lenSq), inv);
        __m128 halfInv = _mm_mul_ps(inv, hkMath_hkSse_floatHalf);
        __m128 refined = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, prod), halfInv);

        __m128 normalized = _mm_andnot_ps(nonPositive, refined);
        normalized = _mm_mul_ps(normalized, selected);
        normalized = _mm_and_ps(normalized, positive);
        __m128 unchanged = _mm_andnot_ps(positive, selected);
        _mm_store_ps(reinterpret_cast<float*>(result), _mm_or_ps(normalized, unchanged));
    }
        break;
    case 2:
    {
        _mm_store_ps(reinterpret_cast<float*>(result), data->m_projectionPlane);
        break;
    }
    case 3:
    {
        hkVector4f extents;
        hkTransformf transform;
        extents.m_quad = zero;
        hkgpConvexHull_getOrientedBoundingBox(hull, &extents, &transform);

        __m128 e = extents.m_quad;
        __m128 e1 = _mm_shuffle_ps(e, e, 0x55);
        __m128 e0 = _mm_shuffle_ps(e, e, 0x00);
        __m128 e2 = _mm_shuffle_ps(e, e, 0xaa);
        __m128 minA = _mm_min_ps(e1, e0);
        __m128 minB = _mm_min_ps(e2, minA);
        __m128 cmpe = _mm_and_ps(_mm_cmple_ps(e, minB), hkVector4fComparison_maskToComparison_28_hkgpConvexHull);
        int planeIndex = _mm_movemask_ps(cmpe);
        planeIndex = lambda_1472f570_operator_call_helper[0x2dcab80 + planeIndex];
        planeIndex += planeIndex;
        __m128 planeVec = *reinterpret_cast<const __m128*>(lambda_1472f570_operator_call_helper + 0x3828620 + planeIndex * 8);

        __m128 p1 = _mm_shuffle_ps(planeVec, planeVec, 0x55);
        __m128 p0 = _mm_shuffle_ps(planeVec, planeVec, 0x00);
        __m128 p2 = _mm_shuffle_ps(planeVec, planeVec, 0xaa);
        __m128 projected = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(p1, transform.getRotation().getColumn(1).m_quad),
                       _mm_mul_ps(p0, transform.getRotation().getColumn(0).m_quad)),
            _mm_mul_ps(p2, transform.getRotation().getColumn(2).m_quad));
        _mm_store_ps(reinterpret_cast<float*>(result), projected);
        break;
    }
    }

    __m128i out = _mm_load_si128(result);
    out = _mm_srli_si128(_mm_slli_si128(out, 4), 4);
    _mm_store_ps(reinterpret_cast<float*>(result), _mm_castsi128_ps(out));
    return ret;
}
}   // namespace ns_hkgpConvexHull_getBestProjectionPlane

// @f4 0x14181a990  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2308
namespace ns_hkgpConvexHull_computeLocalTransform {


class hkgpConvexHullImpl {
public:
    char m_pad0[0x140];
    hkTransformf m_localTransform;
    char m_pad1[0x1e8 - 0x180];
    unsigned int m_massPropertyCount;
    char m_hasMassProperties;
};

class hkgpConvexHull {
public:
    void computeLocalTransform(hkTransformf& localTransform) const;

    char m_pad0[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

void hkErrStream_ctor(void* self, void* buffer, int size);
void* hkOstream_operator_shl_char_2(void* self, char const* text);
void* hkOstream_operator_shl_uint(void* self, unsigned int value);
int hkError_messageError(int id, char const* message, char const* file, int line);
void hkErrStream_dtor(void* self);

extern char str_hkgpConvexHull_buildMassProperties_need;
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;

// src: PC_PDB_2019 0x14181a990
void hkgpConvexHull::computeLocalTransform(hkTransformf& localTransform) const
{
    hkgpConvexHullImpl* data = m_data;
    if (data->m_hasMassProperties == 0) {
        char buffer[0x200];
        char stream[0x20];
        hkErrStream_ctor(stream, buffer, 0x200);
        void* os = hkOstream_operator_shl_char_2(stream, "No mass properties available (");
        os = hkOstream_operator_shl_uint(os, data->m_massPropertyCount);
        os = hkOstream_operator_shl_char_2(os, &str_hkgpConvexHull_buildMassProperties_need);
        if (hkError_messageError(0x79f9d887, buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e))
            __debugbreak();
        hkErrStream_dtor(stream);
    }
    localTransform = m_data->m_localTransform;
}
}   // namespace ns_hkgpConvexHull_computeLocalTransform

// @f4 0x14181ad80  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2426
namespace ns_hkgpConvexHull_classify {
class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    enum Side { COPLANAR, POSITIVE, NEGATIVE, CROSSING };
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    class IUserObject* m_userObject;
    Side classify(const hkVector4f& plane, float thickness, float* boundsR) const;
};
class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        HullVertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct List { void* m_allocator; HullVertex* m_first; int m_size; };
    struct Mesh : hkReferencedObject { List m_vertices, m_triangles; };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
};
// src: PC_PDB_2019 0x14181ad80
hkgpConvexHull::Side hkgpConvexHull::classify(const hkVector4f& plane, float thickness, float* boundsR) const {
    Side side;
    int negative = 0, positive = 0;
    hkSimdFloat32 tolerance; tolerance.setFromFloat(thickness);
    hkSimdFloat32 minimum, maximum;
    minimum.setZero(); maximum.setZero();
hkgpConvexHullImpl::HullVertex* vertex = m_data->m_mesh.m_vertices.m_first;
    if (vertex) {
        do {
            hkSimdFloat32 distance = plane.dot4xyz1(vertex->m_source);
            if (!vertex->m_prev) { minimum = distance; maximum = distance; }
            else { minimum.setMin(distance, minimum); maximum.setMax(distance, maximum); }
            hkSimdFloat32 magnitude; magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) vertex->m_scratch = 0;
            else {
                vertex->m_scratch = distance.getReal();
                if (distance.isGreaterZero()) ++positive; else ++negative;
            }
            vertex = vertex->m_next;
        } while (vertex);
    }
    if (positive && negative) side = CROSSING;
    else if (negative > positive) side = NEGATIVE;
    else if (positive) side = POSITIVE;
    else side = COPLANAR;
    minimum.store<1>(boundsR); maximum.store<1>(boundsR + 1);
    return side;
}
}   // namespace ns_hkgpConvexHull_classify

// @f4 0x14181ae80  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2436
namespace ns_hkgpConvexHull_splitByPlane {
struct hkgpConvexHull;

class hkgpConvexHullImpl;
struct hkgpConvexHull
{
    uint8_t pad0[0x10];
    hkgpConvexHullImpl* m_data; // +0x10
    void splitByPlane();
};

void hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource(void*);

void hkgpConvexHull::splitByPlane()
{
    hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource(m_data);
}
}   // namespace ns_hkgpConvexHull_splitByPlane

// @f4 0x14181ae90  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2441
namespace ns_hkgpConvexHull_subdivide {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    class IUserObject;

    enum Side
    {
        CROSSING = 3
    };

    virtual ~hkgpConvexHull();
    hkgpConvexHull* clone() const;
    hkResult buildMassProperties();
    hkVector4f getMajorPlane() const;
    Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** front, hkgpConvexHull** back, float thickness) const;
    void subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output, float thickness) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x14181ae90
void hkgpConvexHull::subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output,
                              float thickness) const
{
    output.clear();
    output.pushBack(clone());
    for (int pass = 0; pass < recursions; ++pass) {
        const int count = output.getSize();
        for (int i = 0; i < count; ++i) {
            hkgpConvexHull* hull = output[i];
            hkgpConvexHull* pieces[2];
            hull->buildMassProperties();
            if (hull->splitByPlane(hull->getMajorPlane(), &pieces[0], &pieces[1], thickness) == CROSSING) {
                hkgpConvexHull* front = pieces[0];
                hkgpConvexHull* back = pieces[1];
                if (front && back) {
                    output.pushBack(front);
                    output.pushBack(back);
                    output.removeAt(i);
                    delete hull;
                } else {
                    delete front;
                    delete back;
                }
            }
        }
    }
}
}   // namespace ns_hkgpConvexHull_subdivide

// @f4 0x14181b090  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2471
namespace ns_hkgpConvexHull_fetchPositions {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" int hkArrayUtil_reserve(void* result, void* allocator, void* data, int needed, int itemSize);

// Vertex in the hull's used-vertex list. // src: reasoned
struct Vertex
{
    Vertex* m_next;      // 0x00
    char m_pad08[8];         // 0x08
    __m128 m_source;         // 0x10
    int m_coord[3];          // 0x20
};

// Private hull implementation. // src: reasoned
struct hkgpConvexHullImpl
{
    char m_pad00[0x30];
    Vertex* m_mesh_m_vertices_m_used;      // 0x30
    int m_mesh_m_vertices_m_numUsed;           // 0x38
    char m_pad3c[0xd4];
    __m128 m_origin;         // 0x110
    char m_pad120[0x10];
    __m128 m_scaleInv;       // 0x130
};

struct hkgpConvexHull
{
    char m_pad00[0x10];
    hkgpConvexHullImpl* m_data;        // 0x10
};

struct PositionArray
{
    __m128* m_data;          // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

// src: PC_PDB_2019 0x14181b090
void hkgpConvexHull_fetchPositions(const hkgpConvexHull* hull, int inputs, PositionArray* positions)
{
    hkgpConvexHullImpl* data = hull->m_data;
    int numUsed = data->m_mesh_m_vertices_m_numUsed;
    int oldSize = positions->m_size;
    int capacity = positions->m_capacityAndFlags & 0x3fffffff;
    int required = oldSize + numUsed;
    int result;

    if (inputs == ::hkgpConvexHull::SOURCE_VERTICES)
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        Vertex* vertex = data->m_mesh_m_vertices_m_used;
        __m128* out = positions->m_data + oldSize;
        while (vertex != nullptr)
        {
            __m128* target = out;
            ++out;
            *target = vertex->m_source;
            vertex = vertex->m_next;
        }
    }
    else
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        Vertex* vertex = data->m_mesh_m_vertices_m_used;
        __m128* out = positions->m_data + oldSize;
        int zero = 0;
        while (vertex != nullptr)
        {
            __m128i coords = _mm_set_epi32(zero, vertex->m_coord[2], vertex->m_coord[1], vertex->m_coord[0]);
            __m128* target = out;
            ++out;
            __m128 value = _mm_cvtepi32_ps(coords);
            value = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(value), 4), 4));
            value = _mm_add_ps(_mm_mul_ps(value, data->m_scaleInv), data->m_origin);
            *target = value;
            vertex = vertex->m_next;
        }
    }
}
}   // namespace ns_hkgpConvexHull_fetchPositions

// @f4 0x14181b1e0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2479
namespace ns_hkgpConvexHull_fetchPlanes {
// Heap allocator instance the arrays grow from. // src: PDB 1.10.155 (hkContainerHeapAllocator::s_alloc)
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x14181b1e0
class hkgpConvexHull
{
public:
    int getNumPlanes() const;
    const hkVector4f& getPlane(int index) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const;
};

// Appends a copy of every plane of the hull to the given array.
// src: PDB 1.10.155 hkgpConvexHull::fetchPlanes
void hkgpConvexHull::fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const
{
    hkVector4f* dst = planes._expandBy(hkContainerHeapAllocator_s_alloc, getNumPlanes());
    for (int i = 0, numPlanes = getNumPlanes(); i < numPlanes; ++i)
    {
        *dst++ = getPlane(i);
    }
}
}   // namespace ns_hkgpConvexHull_fetchPlanes

// @f4 0x14181b2b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2493
namespace ns_hkgpConvexHull_generateIndexedFaces_uchar {
// src: PC_PDB_2019 0x14181b2b0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBool {
	char m_bool;
};

class hkgpConvexHullImpl;
struct hkgpConvexHull {
	char pad[0x10];
	hkgpConvexHullImpl* m_data;
    int generateIndexedFaces(int inputs, void *verticesPerFace, void *indices, hkBool maximizeArea) const;
};

int hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull::generateIndexedFaces(int inputs, void *verticesPerFace, void *indices, hkBool maximizeArea) const
{
	return hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short(m_data, verticesPerFace, indices, inputs == ::hkgpConvexHull::SOURCE_VERTICES, maximizeArea.m_bool != 0);
}
}   // namespace ns_hkgpConvexHull_generateIndexedFaces_uchar

// @f4 0x14181b2f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2498
namespace ns_hkgpConvexHull_generateIndexedFaces_int {
// src: PC_PDB_2019 0x14181b2f0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBool {
	char m_bool;
};

class hkgpConvexHullImpl;
struct hkgpConvexHull {
	char pad[0x10];
	hkgpConvexHullImpl* m_data;
    int generateIndexedFaces(int inputs, void *verticesPerFace, void *indices, hkBool maximizeArea) const;
};

int hkgpConvexHullImpl_generateIndexedFaces_int_int(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull::generateIndexedFaces(int inputs, void *verticesPerFace, void *indices, hkBool maximizeArea) const
{
	return hkgpConvexHullImpl_generateIndexedFaces_int_int(m_data, verticesPerFace, indices, inputs == ::hkgpConvexHull::SOURCE_VERTICES, maximizeArea.m_bool != 0);
}
}   // namespace ns_hkgpConvexHull_generateIndexedFaces_int

// @f4 0x14181b820  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:197
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_intersectLineSphere {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatThree


namespace {

// src: PC_PDB_2019 0x14181b820
bool _intersectLineSphere(const hkVector4& dirOfLine, const hkVector4& pointOnLine,
                          const hkVector4& sphere, hkSimdReal& tMinOut, hkSimdReal& tMaxOut)
{
    hkVector4 offset;
    offset.setSub(pointOnLine, sphere);
    const hkSimdReal radius = sphere.getComponent<3>();
    const hkSimdReal center = -dirOfLine.dot<3>(offset);
    hkVector4 closest;
    closest.setAddMul(offset, dirOfLine, center);
    const hkSimdReal discriminant = radius * radius - closest.dot<3>(closest);
    if (!discriminant.isGreaterEqualZero())
        return false;

    hkSimdReal extent = discriminant;
    extent.mul(hkSimdReal::convert(hkMath::quadReciprocalSquareRoot(discriminant.m_real)));
    extent.zeroIfTrue(discriminant.lessEqualZero());

    tMinOut = center - extent;
    tMaxOut = center + extent;
    return true;
}
}
}   // namespace ns_intersectLineSphere
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181b900  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:228
static __forceinline bool clipLineToSphere(const hkVector4f& sphere, const hkVector4f& origin,
                                         const hkVector4f& direction,
                                         hkSimdFloat32& lo, hkSimdFloat32& hi) {
  hkSimdFloat32 zero;
  zero.setZero();
  hkVector4f offset;
  offset.setSub(origin, sphere);
  const hkSimdFloat32 t = zero - offset.dot<3>(direction);
  hkVector4f projected;
  projected.setAddMul(offset, direction, t);
  const hkSimdFloat32 radius = sphere.getComponent<3>();
  hkSimdFloat32 disc;
  disc.setSub(radius * radius, projected.lengthSquared<3>());
  if (disc.isGreaterEqual(zero)) {
    const hkSimdFloat32 halfWidth = disc.sqrt();
    lo = t - halfWidth;
    hi = t + halfWidth;
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x14181b900
bool _intersectDiscDisc(const hkVector4f& sphereA, const hkVector4f& normalA,
                        const hkVector4f& sphereB, const hkVector4f& normalB) {
  hkSimdFloat32 zero;
  zero.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
  const hkSimdFloat32 det = one - cosAngle * cosAngle;
  if (!det.isGreater(zero))
    return false;

  hkSimdFloat32 invDet;
  invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
  const hkSimdFloat32 planeA = sphereA.dot<3>(normalA);
  const hkSimdFloat32 planeB = sphereB.dot<3>(normalB);
  hkVector4f origin;
  origin.setMul(normalA, planeA + cosAngle * planeB);
  origin.addMul(normalB, planeB + cosAngle * planeA);

  hkVector4f direction;
  direction.setCross(normalA, normalB);
  direction.mul(invDet.sqrt());
  origin.mul(invDet);

  hkSimdFloat32 loA, hiA, loB, hiB;
  if (clipLineToSphere(sphereA, origin, direction, loA, hiA) &&
      clipLineToSphere(sphereB, origin, direction, loB, hiB)) {
    return !(loA > hiB || loB > hiA);
  }
  return false;
}

// @f4 0x14181be60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:485
namespace ns_addUniqueEdge_0 {
struct hkgpConvexHull;
struct hkgpConvexHull_Triangle;
struct hkgpConvexHull_Vertex;

struct hkgpConvexHull_TriangleData {
    uint64_t pad00[2];
    hkgpConvexHull_Vertex* vertices[2];
    uint64_t pad20;
    uint64_t pad28;
};

struct hkgpConvexHull_EdgeList {
    uint32_t* data;
    int32_t count;
};

extern "C" int32_t hkgpConvexHull_getPlaneIndex(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle);
extern "C" int32_t hkgpConvexHull_getIndex(hkgpConvexHull* hull, const hkgpConvexHull_Vertex* vertex);

// src: PC_PDB_2019 0x14181be60
void addUniqueEdge_0(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle, hkgpConvexHull_EdgeList* edgesOut)
{
    const hkgpConvexHull_TriangleData* tri = (const hkgpConvexHull_TriangleData*)triangle;
    int32_t planeA = hkgpConvexHull_getPlaneIndex(hull, (const hkgpConvexHull_Triangle*)((uint64_t)tri->pad28 & 0xfffffffffffffffcULL));
    int32_t planeB = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (planeB == planeA)
        return;

    int32_t indexA = hkgpConvexHull_getIndex(hull, tri->vertices[0]);
    int32_t indexB = hkgpConvexHull_getIndex(hull, tri->vertices[1]);
    uint32_t edge;
    if ((uint32_t)indexA < (uint32_t)indexB)
        edge = ((uint32_t)indexA << 16) | (uint16_t)indexB;
    else
        edge = ((uint32_t)indexB << 16) | (uint16_t)indexA;

    int32_t count = edgesOut->count;
    int32_t seen = 0;
    int64_t index = 0;
    if (count > 0) {
        uint32_t* item = edgesOut->data;
        while (index < count) {
            if (*item == edge) {
                if (seen != -1)
                    return;
                break;
            }
            ++index;
            ++seen;
            ++item;
        }
    }
    edgesOut->data[count] = edge;
    ++edgesOut->count;
}
}   // namespace ns_addUniqueEdge_0

// @f4 0x14181bf20  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:485
namespace ns_addUniqueEdge_1 {
class hkgpConvexHull {
public:
    struct Vertex;
    struct Triangle {
        uintptr_t bookkeeping[3];
        Vertex* vertices[3];
        uintptr_t adjacent[3];
    };
    int getIndex(const Vertex*) const;
    int getPlaneIndex(const Triangle*) const;
};

void addUniqueEdge_1(const hkgpConvexHull* hull, const hkgpConvexHull::Triangle* triangle, hkArray<uint32_t>* edgesOut) {
    typedef hkgpConvexHull::Triangle Triangle;
    const Triangle* adjacent = reinterpret_cast<const Triangle*>(triangle->adjacent[0] & ~uintptr_t(3));
    const int otherPlane = hull->getPlaneIndex(adjacent);
    if (hull->getPlaneIndex(triangle) == otherPlane)
        return;
    uint32_t a = hull->getIndex(triangle->vertices[0]);
    uint32_t b = hull->getIndex(triangle->vertices[1]);
    uint32_t key = a < b ? (a << 16) | uint16_t(b) : (b << 16) | uint16_t(a);
    if (edgesOut->indexOf(key) == -1)
        edgesOut->pushBackUnchecked(key);
}
}   // namespace ns_addUniqueEdge_1

// @f4 0x14181bfe0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:485
namespace ns_addUniqueEdge_2 {
struct Hull;
struct Vertex;

struct Triangle {
    void* unk00;
    void* unk08;
    Vertex* vertexA;
    void* unk18;
    Vertex* vertexB;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct EdgeList {
    int* edges;
    int count;
    int indexOf(const int& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0) endIdx = count;
        for (int i = startIdx; i < endIdx; ++i)
            if (edges[i] == t) return i;
        return -1;
    }
    void pushBackUnchecked(const int& e) { edges[count] = e; count++; }
};

int hkgpConvexHull_getPlaneIndex(const Hull* hull, const Triangle* triangle);
int hkgpConvexHull_getIndex(const Hull* hull, const Vertex* vertex);

// src: PC_PDB_2019 0x14181bfe0
void addUniqueEdge_2(const Hull* hull, const Triangle* triangle, EdgeList* edgesOut)
{
    const Triangle* linkedTriangle = (const Triangle*)((uintptr_t)triangle->unk38 & ~(uintptr_t)3);
    int linkedPlane = hkgpConvexHull_getPlaneIndex(hull, linkedTriangle);
    int ownPlane = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (ownPlane == linkedPlane)
        return;

    int firstIndex = hkgpConvexHull_getIndex(hull, triangle->vertexB);
    int secondIndex = hkgpConvexHull_getIndex(hull, triangle->vertexA);
    int edge = (unsigned)firstIndex < (unsigned)secondIndex ? ((firstIndex << 16) | (secondIndex & 0xffff)) : ((secondIndex << 16) | (firstIndex & 0xffff));

    if (edgesOut->indexOf(edge) == -1)
        edgesOut->pushBackUnchecked(edge);
}
}   // namespace ns_addUniqueEdge_2

// @f4 0x14181c0a0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:881
namespace ns_insertUniqueFaceEdge_0 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_0(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* triangle,
    const hkVector4f* vertices,
    const VertRef* faceVertices,
    const int* faceVerticesOffset,
    hkArray<hkUint32>& edgesOut,
    hkArray<PairMetric, hkContainerTempAllocator>& edgeDataOut)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(triangle->m_links[0] & ~((hkUlong)3));
    if (hull->getPlaneIndex(triangle) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(triangle);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (edgesOut.indexOf(key) == -1) {
            edgesOut.pushBackUnchecked(key);
            PairMetric& m = edgeDataOut.expandOne();
            for (int i = faceVerticesOffset[p0]; i < faceVerticesOffset[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(vertices[faceVertices[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_0

// @f4 0x14181c260  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:881
namespace ns_insertUniqueFaceEdge_1 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_1(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* triangle,
    const hkVector4f* vertices,
    const VertRef* faceVertices,
    const int* faceVerticesOffset,
    hkArray<hkUint32>& edgesOut,
    hkArray<PairMetric, hkContainerTempAllocator>& edgeDataOut)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(triangle->m_links[1] & ~((hkUlong)3));
    if (hull->getPlaneIndex(triangle) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(triangle);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (edgesOut.indexOf(key) == -1) {
            edgesOut.pushBackUnchecked(key);
            PairMetric& m = edgeDataOut.expandOne();
            for (int i = faceVerticesOffset[p0]; i < faceVerticesOffset[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(vertices[faceVertices[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_1

// @f4 0x14181c420  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:881
namespace ns_insertUniqueFaceEdge_2 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_2(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* triangle,
    const hkVector4f* vertices,
    const VertRef* faceVertices,
    const int* faceVerticesOffset,
    hkArray<hkUint32>& edgesOut,
    hkArray<PairMetric, hkContainerTempAllocator>& edgeDataOut)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(triangle->m_links[2] & ~((hkUlong)3));
    if (hull->getPlaneIndex(triangle) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(triangle);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (edgesOut.indexOf(key) == -1) {
            edgesOut.pushBackUnchecked(key);
            PairMetric& m = edgeDataOut.expandOne();
            for (int i = faceVerticesOffset[p0]; i < faceVerticesOffset[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(vertices[faceVertices[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_2

// @f4 0x14181d1a0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_EdgeCollapseData {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_EdgeCollapseData(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_EdgeCollapseData

// @f4 0x14181d1e0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkArray_hkVector4f_hkContainerHeapAllocator {
struct hkVector4f { float v[4]; };
struct hkContainerHeapAllocator;
template <class T, class A> class hkArray { public: T* m_data; int m_size; int m_capacityAndFlags; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class TYPE> TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x14181d1e0
template <>
hkArray<hkVector4f, hkContainerHeapAllocator>* hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator> >(int& reqNumInOut)
{
	const int SIZE_ELEM = sizeof(hkArray<hkVector4f, hkContainerHeapAllocator>);
	int n = reqNumInOut * SIZE_ELEM;
	void* p = bufAlloc(n);
	reqNumInOut = n / SIZE_ELEM;
	return static_cast<hkArray<hkVector4f, hkContainerHeapAllocator>*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x14181d220  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkSphere {
// src: PC_PDB_2019 0x14181d220
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_hkSphere(hkMemoryAllocator& alloc, int& reqNumInOut)
{
    int bytes = reqNumInOut * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    reqNumInOut = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkSphere

// @f4 0x14181d260  Havok/common/base/algorithm/sort/hkSort.inl:155
// src: PC_PDB_2019 0x14181d260

void __cdecl LocalF4(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}

// @f4 0x14181d650  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
namespace ns_hkgpTopology_Edge_applyFan_FanVolume {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
  static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b,
                                                        const hkVector4f &c, const hkVector4f &d) {
    hkMatrix3f m;
    m.getColumn<0>().setSub(b, a);
    m.getColumn<1>().setSub(c, a);
    m.getColumn<2>().setSub(d, a);
    return m.getDeterminant();
  }
};

namespace hkgpTopology {
template <class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
  Triangle *m_triangle;
  unsigned m_index;
  int index() const { return static_cast<int>(m_index); }
  static unsigned nextIndex(unsigned i) { return (9 >> (2 * i)) & 3; }
  static unsigned prevIndex(unsigned i) { return (18 >> (2 * i)) & 3; }
  VertexRef start() const { return m_triangle->vertex(index()); }
  VertexRef end() const { return m_triangle->vertex(nextIndex(m_index)); }
  VertexRef apex() const { return m_triangle->vertex(prevIndex(m_index)); }
  Derived previous() const { return Derived(m_triangle, prevIndex(m_index)); }
  Derived next() const { return Derived(m_triangle, nextIndex(m_index)); }
  hkUlong packedLink() const { return m_triangle->m_links[index()]; }
  Derived across() const { return Derived(packedLink()); }
  Derived self() const { return Derived(m_triangle, m_index); }
  hkUlong id() const { return hkUlong(m_triangle) + m_index; }
  template <class Action> bool applyFan(Action &action) const;
};
} // namespace hkgpTopology

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    Vertex *vertex(int i) const { return m_vertices[i]; }
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *face, unsigned corner) {
      m_triangle = face;
      m_index = corner;
    }
    explicit Edge(hkUlong packed) {
      m_index = unsigned(packed & 3);
      m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    }
  };
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
        m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

template <class Transform> struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl *m_hull;
  float m_volume;

  __forceinline bool operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume =
        hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
  }
};

typedef hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex,
                           hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>
    HullEdge;
typedef hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform> HullFanVolume;

// src: PC_PDB_2019 0x14181d650
template <> template <> bool HullEdge::applyFan<HullFanVolume>(HullFanVolume &action) const {
  const auto start = self();
  auto edge = start;
  do {
    if (!action(edge))
      return false;
    const hkUlong link = edge.previous().packedLink();
    const unsigned corner = unsigned(link) & 3;
    const auto face = reinterpret_cast<hkgpConvexHullImpl::Triangle *>(link & ~hkUlong(3));
    edge = hkgpConvexHullImpl::Edge(face, corner);
    if (!face)
      break;
    if (hkUlong(face) + corner == start.id())
      return true;
  } while (true);

  // At a boundary, visit the remaining triangles from the other direction.
  edge = start.across().next();
  while (edge.m_triangle) {
    if (!action(edge))
      return false;
    edge = edge.across().next();
  }
  return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_FanVolume

// @f4 0x14181da80  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
namespace ns_hkgpTopology_Edge_applyFan_FanIncrementAndCheck {
// src: Havok 2014.1.0 SDK
class hkgpTopology {
public:
    typedef uintptr_t Uid;
    template<class T> static void unpackUid(Uid id, T*& triangle, unsigned& index) {
        index = unsigned(id & 3);
        triangle = reinterpret_cast<T*>(id & ~Uid(3));
    }
    template<class EDGE, class VERTEX, class TRIANGLE, class VERTEX_MEMBER>
    struct Edge {
        TRIANGLE* m_triangle;
        unsigned m_index;

        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        static unsigned ip1mod3(unsigned i) { return (9 >> (i << 1)) & 3; }
        static unsigned ip2mod3(unsigned i) { return (18 >> (i << 1)) & 3; }
        EDGE self() const { return EDGE(m_triangle, m_index); }
        EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        EDGE turnCw() const { return prev().link(); }
        EDGE turnCcw() const { return link().next(); }
        VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        bool isValid() const { return m_triangle != 0; }
        bool operator!=(const EDGE& e) const { return uid() != e.uid(); }
        template<class FNC> bool applyFan(FNC& fnc) const;
    };
};

class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        float m_position[4];
    };

    // src: Havok 2014.1.0 SDK
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };

    struct Edge;
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> EdgeBase;
    struct Edge : EdgeBase {
        Edge(Triangle* t, unsigned i) : EdgeBase(t, i) {}
        Edge(const hkgpTopology::Uid& id) : EdgeBase(id) {}
    };

    struct FanIncrementAndCheck {
        bool m_visited;
        bool operator()(const Edge& edge) {
            float& count = edge.end()->m_position[3];
            count += 1.0f;
            if (count > 1.0f)
                m_visited = true;
            return true;
        }
    };
};

// src: PC_PDB_2019 0x14181da80
// src: Havok 2014.1.0 SDK
template<> template<>
bool hkgpConvexHullImpl::EdgeBase::applyFan(hkgpConvexHullImpl::FanIncrementAndCheck& fnc) const {
    hkgpConvexHullImpl::Edge base(self());
    hkgpConvexHullImpl::Edge curr(base);
    do {
        if (!fnc(curr))
            return false;
        curr = curr.turnCw();
    } while (curr.isValid() && curr != base);
    if (!curr.isValid()) {
        curr = base.turnCcw();
        while (curr.isValid()) {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        }
    }
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_FanIncrementAndCheck

// @f4 0x14181fae0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2257
namespace ns_hkgpConvexHullImpl_classify_hkgpConvexHullImpl_PositionAsSource {
// src: PC_PDB_2019 0x14181fae0

typedef float hkReal;

class hkSimdFloat32
{
public:
    void setZero() { m_real = _mm_setzero_ps(); }
    void store1(hkReal* p) const { _mm_store_ss(p, m_real); }

    void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }

    void setMin(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_min_ps(a.m_real, b.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    void setAbs(const hkSimdFloat32& a)
    {
        m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a.m_real), 1), 1));
    }

    hkReal getReal() const { hkReal r; _mm_store_ss(&r, m_real); return r; }

    int operator<(const hkSimdFloat32& r) const { return _mm_ucomilt_ss(m_real, r.m_real); }
    int operator>(const hkSimdFloat32& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

class hkVector4f
{
public:
    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    void setXYZ_W(const hkVector4f& xyz, const hkVector4f& w)
    {
        m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }

    hkSimdFloat32 horizontalAdd4() const
    {
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1)), sum0);
        return r;
    }

    // plane . (p.x, p.y, p.z, 1)
    hkSimdFloat32 dot4xyz1(const hkVector4f& p) const
    {
        hkVector4f t;
        t.setMul(p, *this);
        t.setXYZ_W(t, *this);
        return t.horizontalAdd4();
    }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    // Names reasoned from the classification logic below.
    enum Side
    {
        INPLANE  = 0,
        ABOVE    = 1,
        BELOW    = 2,
        CROSSING = 3
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* next() const { return m_next; }
        Vertex* prev() const { return m_prev; }

        Vertex*        m_next;      // 0x00
        Vertex*        m_prev;      // 0x08
        hkVector4f     m_source;    // 0x10
        int            iUnknown20;  // 0x20
        int            iUnknown24;  // 0x24
        int            iUnknown28;  // 0x28
        mutable hkReal m_scratch;   // 0x2C
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const Vertex* v) { return v->m_source; }
    };

    template <typename POSITION>
    hkgpConvexHull::Side classify(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const;

    void*   pConfig00;      // 0x00
    void*   pConfig08;      // 0x08
    hkgpConvexHull*   m_hull;         // 0x10
    void*   pMesh18;        // 0x18
    void*   pMesh20;        // 0x20
    void*   pMesh28;        // 0x28
    Vertex* m_firstVertex;  // 0x30 (m_mesh vertex list head)
};

template <>
hkgpConvexHull::Side hkgpConvexHullImpl::classify<hkgpConvexHullImpl::PositionAsSource>(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const
{
    hkSimdFloat32 tmpbounds[2];
    if (!bounds)
        bounds = tmpbounds;
    counts[0] = counts[1] = 0;
    bounds[0].setZero();
    bounds[1].setZero();

    for (const Vertex* v = m_firstVertex; v; v = v->next())
    {
        const hkSimdFloat32 d = plane.dot4xyz1(PositionAsSource::get(v));
        if (!v->prev())
        {
            bounds[0] = d;
            bounds[1] = d;
        }
        else
        {
            bounds[0].setMin(d, bounds[0]);
            bounds[1].setMax(d, bounds[1]);
        }

        hkSimdFloat32 absD;
        absD.setAbs(d);
        if (absD < thickness)
        {
            v->m_scratch = 0.0f;
        }
        else
        {
            d.store1(&v->m_scratch);
            hkSimdFloat32 zero;
            zero.setZero();
            if (d > zero)
                counts[0]++;
            else
                counts[1]++;
        }
    }

    if (counts[0] && counts[1])
        return hkgpConvexHull::CROSSING;
    if (counts[1] > counts[0])
        return hkgpConvexHull::BELOW;
    return counts[0] ? hkgpConvexHull::ABOVE : hkgpConvexHull::INPLANE;
}
}   // namespace ns_hkgpConvexHullImpl_classify_hkgpConvexHullImpl_PositionAsSource

// @f4 0x14181fe90  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkArray_int_hkContainerHeapAllocator {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181fe90
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_int_hkContainerHeapAllocator

// @f4 0x14181ff10  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkArray_hkVector4f_hkContainerHeapAllocator {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181ff10
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator> >(
	hkArray<hkVector4f, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x14181ffc0  Havok/common/base/algorithm/sort/hkSort.inl:244
namespace ns_hkAlgorithm_explicitStackQuickSort_uint_less_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x14181ffc0

void __cdecl LocalF4(uint32_t* base, int numMem) {
    if (numMem <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = base;
    hiStack[0] = base + (numMem - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_uint_less_hkgpConvexHull_2

// @f4 0x1418200f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1021
namespace ns_hkgpConvexHullImpl_fetchWorldPositions_PositionAsSource {
class hkgpConvexHullImpl // src: PC_PDB_2019 0x1418200f0
{
public:
    struct PositionAsSource {}; // src: PC_PDB_2019 0x1418200f0

    struct HullVertex // src: PDB 1.10.155
    {
        HullVertex* m_next; // src: PDB 1.10.155
        void* m_pad08;
        hkVector4f m_source; // src: PDB 1.10.155
    };

    struct VertexList
    {
        void* m_allocator;
        HullVertex* m_used; // src: PDB 1.10.155
        int m_numUsed; // src: PDB 1.10.155
        unsigned int m_uid;
    };

    struct AbstractMesh
    {
        char m_pad00[0x10];
        VertexList m_vertices; // src: PDB 1.10.155
    };

    char m_pad00[0x18];
    AbstractMesh m_mesh; // src: PDB 1.10.155

    template <typename T>
    void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

// src: PC_PDB_2019 0x1418200f0
template <>
void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>(
    hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    int count = m_mesh.m_vertices.m_numUsed;
    hkVector4f* dest = positions.expandBy(count);
    for (const HullVertex* vertex = m_mesh.m_vertices.m_used; vertex != 0; vertex = vertex->m_next)
    {
        *dest++ = vertex->m_source;
    }
}
}   // namespace ns_hkgpConvexHullImpl_fetchWorldPositions_PositionAsSource

// @f4 0x141820190  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1021
namespace ns_hkgpConvexHullImpl_fetchWorldPositions_PositionAsTransform {
// hkgpConvexHullImpl::fetchWorldPositions<PositionAsTransform>: appends every hull vertex, transformed back to world space.
// src: PC_PDB_2019 0x141820190

struct hkgpConvexHullImpl
{
    struct HullVertex
    {
        HullVertex* m_next;                 // 00
        char m_pad08[0x18];
        int m_pos[3];                   // 20
    };
    struct PositionAsTransform {};

    template <typename T> __forceinline void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;

    char m_pad00[0x18];
    char m_pad18[0x18];
    HullVertex* m_vertexList;               // 30 (mesh vertex list)
    int m_numVertices;                  // 38
    char m_pad3c[0xd4];
    hkVector4f m_origin;                // 110
    hkVector4f m_scale;                 // 120
    hkVector4f m_scaleInv;              // 130
};

template <>
__forceinline void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* out = positions.expandBy(m_numVertices);
    for (const HullVertex* v = m_vertexList; v; v = v->m_next)
    {
        hkIntVector iv;
        iv.set(v->m_pos[0], v->m_pos[1], v->m_pos[2], 0);
        hkVector4f p;
        iv.convertS32ToF32(p);
        p.zeroComponent<3>();
        p.mul(m_scaleInv);
        p.add(m_origin);
        *out++ = p;
    }
}

void hkgpConvexHullImpl_fetchWorldPositions(const hkgpConvexHullImpl* self, hkArray<hkVector4f, hkContainerHeapAllocator>& positions)
{
    self->fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(positions);
}
}   // namespace ns_hkgpConvexHullImpl_fetchWorldPositions_PositionAsTransform

// @f4 0x141820270  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2065
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820270, hkgpConvexHullImpl::generateIndexedFaces<unsigned char,unsigned short>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl;
extern hkgpConvexHullImpl::Edge hkgpTopology_Edge_e_hkgpConvexHullImpl;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl |= 1;
        hkgpTopology_Edge_e_hkgpConvexHullImpl.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpConvexHullImpl.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpConvexHullImpl;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<unsigned char, unsigned short>(hkArray<unsigned char>& vpf, hkArray<unsigned short>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace ns_hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141820b20  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2065
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_generateIndexedFaces_int_int {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820b20, hkgpConvexHullImpl::generateIndexedFaces<int,int>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl;
extern hkgpConvexHullImpl::Edge hkgpTopology_Edge_e_hkgpConvexHullImpl;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpConvexHullImpl |= 1;
        hkgpTopology_Edge_e_hkgpConvexHullImpl.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpConvexHullImpl.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpConvexHullImpl;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<int, int>(hkArray<int>& vpf, hkArray<int>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace ns_hkgpConvexHullImpl_generateIndexedFaces_int_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418213f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1837
namespace ns_hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource {
// hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
// src: PC_PDB_2019 0x1418213f0 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its m_mesh and m_centroids, Vertex with m_source, PositionAsSource::get; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }
        __forceinline int getSize() const { return (m_numUsed); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

    private:
        VERTEX m_vertices[3];
        hkUlong m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const hkgpConvexHullImpl*, const Vertex* v) { return v->m_source; }
    };

    template <typename Source>
    const hkVector4f& getCentroid() const;

    hkUint8 m_gap00[0x18];
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkUint8 m_gap58[0x38];
    mutable hkVector4f m_centroids[2];
};

template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
{
    hkVector4f& c = m_centroids[0];
    if (c.getComponent<3>().isEqual(hkSimdReal::getConstant<HK_QUADREAL_MAX>()))
    {
        c.setZero();
        for (const Vertex* v = m_mesh.m_vertices.getFirst(); v; v = v->next())
        {
            c.add(PositionAsSource::get(this, v));
        }
        const int n = m_mesh.m_vertices.getSize();
        if (n)
        {
            hkSimdReal inv;
            inv.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(n));
            c.mul(inv);
        }
        c.zeroComponent<3>();
    }
    return c;
}
}   // namespace ns_hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsSource

// @f4 0x141821470  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1837
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        uint8_t pad08[0x18];
        int m_x;
        int m_y;
        int m_z;
    };

    struct PositionAsTransform {
        static const int INDEX = 1;
    };

    uint8_t pad00[0x30];
    HullVertex* m_vertices;
    int m_numVertices;
    uint8_t pad3c[0x54];
    mutable hkVector4f m_centroids[2];
    uint8_t padb0[0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;

    template <typename Source>
    const hkVector4f& getCentroid() const;
};

// src: PC_PDB_2019 0x141821470
template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsTransform>() const {
    hkVector4f& centroid = m_centroids[PositionAsTransform::INDEX];
    if (centroid.getComponent<3>().isEqual(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>())) {
        centroid.setZero();
        for (const HullVertex* v = m_vertices; v != 0; v = v->m_next) {
            hkIntVector iv;
            iv.set(v->m_x, v->m_y, v->m_z, 0);
            hkVector4f p;
            iv.convertS32ToF32(p);
            p.zeroComponent<3>();
            p.setAddMul(m_origin, p, m_scaleInv);
            centroid.add(p);
        }
        if (m_numVertices) {
            hkSimdFloat32 invCount;
            invCount.setFromInt32(m_numVertices);
            invCount.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(invCount);
            centroid.mul(invCount);
        }
        centroid.zeroComponent<3>();
    }
    return centroid;
}
}   // namespace ns_hkgpConvexHullImpl_getCentroid_hkgpConvexHullImpl_PositionAsTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141821520  Havok/common/base/math/vector/sse/hkssesimdreal.inl:20
extern __m128 g_vectorfConstants_22_m128_f32_0;

__m128* hkSimdFloat32_getConstant_22(__m128* result)
{
    *result = g_vectorfConstants_22_m128_f32_0;
    return result;
}

// @f4 0x141821530  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:893
namespace ns_hkgpConvexHullImpl_getFarthestVertex_hkgpConvexHullImpl_PositionAsSource {
struct Vertex
{
    Vertex* next;
    uint64_t unk08;
    __declspec(align(16)) float position[4];
};

struct hkgpConvexHullImpl
{
    uint8_t unk00[0x30];
    Vertex* m_mesh_m_vertices_m_used;
    void getFarthestVertex(const float* target, float* out);
};

void hkgpConvexHullImpl::getFarthestVertex(const float* point, float* vertexOut)
{
    __m128 targetVec = _mm_load_ps(point);
    _mm_store_ps(vertexOut, targetVec);

    __m128 best = _mm_setzero_ps();
    Vertex* node = m_mesh_m_vertices_m_used;
    while (node != 0)
    {
        __m128 nodePos = _mm_load_ps(node->position);
        __m128 diff = _mm_sub_ps(_mm_load_ps(point), nodePos);
        __m128 sq = _mm_mul_ps(diff, diff);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(sq, sq, 0xaa));
        if (_mm_ucomigt_ss(total, best))
        {
            best = total;
            _mm_store_ps(vertexOut, nodePos);
        }
        node = node->next;
    }
}
}   // namespace ns_hkgpConvexHullImpl_getFarthestVertex_hkgpConvexHullImpl_PositionAsSource

// @f4 0x141821590  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:893
namespace ns_hkgpConvexHullImpl_getFarthestVertex {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821590
template <>
void hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance;
    bestDistance.setZero();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance > bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace ns_hkgpConvexHullImpl_getFarthestVertex

// @f4 0x141821750  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:877
namespace ns_hkgpConvexHullImpl_getNearestVertex {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821750
template <>
void hkgpConvexHullImpl::getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace ns_hkgpConvexHullImpl_getNearestVertex

// @f4 0x141821860  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_VertexInfo {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    class Tree
    {
    public:
        struct Slot;
    };
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;

StackSlot* hkAllocateStack_VertexInfo(int count, char const* name);

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t m_slabSize;
    uint8_t unknown014[4];
    uint64_t m_cur;
    uint64_t m_end;

protected:
    void* allocateFromNewSlab(int size);

    friend StackSlot* hkAllocateStack_VertexInfo(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

StackSlot* hkAllocateStack_VertexInfo(int n, char const* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (n * 3) * 16;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->m_cur;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->m_slabSize) || (newPointer > allocator->m_end))
        return (StackSlot*)allocator->allocateFromNewSlab(size);
    allocator->m_cur = newPointer;
    return (StackSlot*)oldPointer;
}
}   // namespace ns_hkAllocateStack_VertexInfo

// @f4 0x1418218b0  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkMxVector_4 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkMxVector_4(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 64);
}
}   // namespace ns_hkAllocateStack_hkMxVector_4

// @f4 0x141821900  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_VertexInfo {
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x141821900
void hkDeallocateStack_VertexInfo(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 48 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}
}   // namespace ns_hkDeallocateStack_VertexInfo

// @f4 0x141821970  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkMxVector_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree


struct Element {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141821970 (hkDeallocateStack<hkMxVector<4> >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkMxVector_4(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkMxVector_4

// @f4 0x141821c80  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:466
namespace ns_hkgpConvexHullImpl_planeFromTriangle_PositionAsTransform {
class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  hkVector4f planeFromTriangle(const Triangle* triangle, bool normalize) const;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>((const unsigned *)v.m_x);
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

// src: PC_PDB_2019 0x141821c80
template <>
hkVector4f hkgpConvexHullImpl::planeFromTriangle<hkgpConvexHullImpl::PositionAsTransform>(
    const Triangle* triangle, bool normalize) const {
    hkVector4f c = worldPosition(*triangle->m_vertices[2]);
    hkVector4f b = worldPosition(*triangle->m_vertices[1]);
    hkVector4f a = worldPosition(*triangle->m_vertices[0]);
    hkVector4f ab, ac, plane;
    ab.setSub(b, a);
    ac.setSub(c, a);
    plane.setCross(ab, ac);
    if (normalize)
        plane.normalizeIfNotZero<3>();
    plane.setPlaneConstant(a);
    return plane;
}
}   // namespace ns_hkgpConvexHullImpl_planeFromTriangle_PositionAsTransform

// @f4 0x141821e30  Havok/common/base/algorithm/sort/hkSort.inl:143
// src: PC_PDB_2019 0x141821e30

// The element the sort orders.
struct SortData;


// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_hkgpConvexHullImpl(SortData* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_hkgpConvexHullImpl(SortData* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpConvexHullImpl(pArr, 0, iSize - 1, cmpLess);
}

// @f4 0x141821e70  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_SortedEdge {
// src: PC_PDB_2019 0x141821e70

namespace hkgpConvexHullImpl
{

struct SortedEdge
{
};

}   // namespace hkgpConvexHullImpl

namespace hkAlgorithm
{

template<class T>
class less
{
};

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<hkgpConvexHullImpl::SortedEdge, less<hkgpConvexHullImpl::SortedEdge> >(
    hkgpConvexHullImpl::SortedEdge *pArr, int iSize, less<hkgpConvexHullImpl::SortedEdge> cmpLess);

}   // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSort_SortedEdge

// @f4 0x141821eb0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_SortedTriangle {
// src: PC_PDB_2019 0x141821eb0
// hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpConvexHullImpl
{
public:
	struct SortedTriangle
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>(hkgpConvexHullImpl::SortedTriangle* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_SortedTriangle

// @f4 0x141821ed0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_SortByPlaneId {
// src: PDB 1.10.155

struct Triangle {
    uint8_t unk00[0x58];
    int32_t planeId;
};

struct SortByPlaneId {
    __forceinline bool operator()(const Triangle* a, const Triangle* b) const {
        return a->planeId < b->planeId;
    }
};

void quickSortRecursive(
    Triangle** pArr,
    int d,
    int h,
    SortByPlaneId cmpLess)
{
    int i, j;
    Triangle* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Triangle* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_SortByPlaneId

// @f4 0x141821fb0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_SortedEdge {
// src: PDB 1.10.155

struct SortedEdge {
    uint64_t a;
    uint64_t b;
    float score;
    uint32_t pad;
};
struct LessSE {
    __forceinline bool operator()(const SortedEdge& a, const SortedEdge& b) const {
        return ((a.score - b.score) * -1.0f) > 0.0f;
    }
};

void quickSortRecursive(
    SortedEdge* pArr,
    int d,
    int h,
    LessSE cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedEdge str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedEdge& a = pArr[i];
                SortedEdge& b = pArr[j];
                __declspec(align(16)) SortedEdge t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_SortedEdge

// @f4 0x141822140  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_SortedTriangle {
// src: PDB 1.10.155

struct SortedTriangle {
    void* tri;
    float score;
    uint32_t pad;
};
struct LessST {
    __forceinline bool operator()(const SortedTriangle& a, const SortedTriangle& b) const {
        return (a.score - b.score) > 0.0f;
    }
};

void quickSortRecursive(
    SortedTriangle* pArr,
    int d,
    int h,
    LessST cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedTriangle str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedTriangle& a = pArr[i];
                SortedTriangle& b = pArr[j];
                __declspec(align(16)) SortedTriangle t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_SortedTriangle

// @f4 0x1418232f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1332
namespace ns_VertexInfo_tryMaximizeDeterminant_1 {
// src: PC_PDB_2019 0x1418232f0


class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int planeIndex) const;
};

struct VertexInfo
{
    int m_vertex;                // 0x00
    int m_planeIndex[3];         // 0x04
    __m128 m_value;              // 0x10
    __m128 m_determinant;        // 0x20
    void tryMaximizeDeterminant(const hkgpConvexHull* hull, int planeIndex);
};

void VertexInfo::tryMaximizeDeterminant(const hkgpConvexHull* hull, int planeIndex)
{
    VertexInfo variantInfo = *this;

    const int index0 = variantInfo.m_planeIndex[0];
    const int index2 = variantInfo.m_planeIndex[2];

    const hkVector4f& planeNew = hull->getPlane(planeIndex);
    const hkVector4f& planeA = hull->getPlane(index0);

    const __m128 cross = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(planeNew.m_quad, planeNew.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), planeA.m_quad),
        _mm_mul_ps(planeNew.m_quad, _mm_shuffle_ps(planeA.m_quad, planeA.m_quad, _MM_SHUFFLE(3, 0, 2, 1))));

    const hkVector4f& planeB = hull->getPlane(index2);

    const __m128 product = _mm_mul_ps(
        _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(3, 0, 2, 1)), planeB.m_quad);
    const __m128 sum = _mm_add_ps(
        _mm_add_ps(_mm_shuffle_ps(product, product, _MM_SHUFFLE(0, 0, 0, 0)),
                   _mm_shuffle_ps(product, product, _MM_SHUFFLE(1, 1, 1, 1))),
        _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2)));
    const __m128 absSum = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(sum), 1), 1));

    if (_mm_ucomigt_ss(absSum, m_determinant))
    {
        m_vertex = variantInfo.m_vertex;
        m_planeIndex[0] = variantInfo.m_planeIndex[0];
        m_planeIndex[1] = planeIndex;
        m_planeIndex[2] = variantInfo.m_planeIndex[2];
        m_value = sum;
        m_determinant = absSum;
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_1

// @f4 0x141823400  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1332
namespace ns_VertexInfo_tryMaximizeDeterminant_2 {
__declspec(align(16)) struct Vector4
{
    float components[4];
};

struct VertexInfo
{
    uint32_t planes[4];
    __m128 determinant;
    __m128 best;
    void tryMaximizeDeterminant(void* hull, int planeIndex);
};

extern const Vector4* hkgpConvexHull_getPlane(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823400
void VertexInfo::tryMaximizeDeterminant(void* hull, int planeIndex)
{
    VertexInfo variantInfo = *this;

    __m128i planeBits = _mm_castps_si128(_mm_load_ps(reinterpret_cast<const float*>(variantInfo.planes)));
    __m128i shifted = _mm_srli_si128(planeBits, 8);
    int secondPlane = _mm_cvtsi128_si32(shifted);
    const Vector4* planeA = hkgpConvexHull_getPlane(hull, secondPlane);

    planeBits = _mm_srli_si128(planeBits, 4);
    int firstPlane = _mm_cvtsi128_si32(planeBits);
    const Vector4* planeB = hkgpConvexHull_getPlane(hull, firstPlane);

    __m128 a = _mm_load_ps(planeA->components);
    __m128 first = a;
    __m128 b = _mm_load_ps(planeB->components);
    first = _mm_shuffle_ps(first, a, 0xc9);
    first = _mm_mul_ps(first, b);
    b = _mm_shuffle_ps(b, b, 0xc9);
    b = _mm_mul_ps(b, a);
    __m128 cross = _mm_sub_ps(first, b);

    const Vector4* planeC = hkgpConvexHull_getPlane(hull, planeIndex);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    cross = _mm_mul_ps(cross, _mm_load_ps(planeC->components));

    __m128 lane0 = _mm_shuffle_ps(cross, cross, 0x00);
    __m128 lane1 = _mm_shuffle_ps(cross, cross, 0x55);
    __m128 lane2 = _mm_shuffle_ps(cross, cross, 0xaa);
    __m128 determinant = _mm_add_ps(_mm_add_ps(lane1, lane0), lane2);

    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(determinant), 1), 1));

    if (_mm_ucomigt_ss(absolute, best)) {
        ((uint32_t*)this)[0] = variantInfo.planes[0];
        (&planes[0])[1] = (uint32_t)firstPlane;
        (&planes[0])[2] = (uint32_t)secondPlane;
        (&planes[0])[3] = (uint32_t)planeIndex;
        _mm_store_ps((float *)(&this->determinant), determinant);
        _mm_store_ps((float *)(&best), absolute);
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_2

// @f4 0x141823500  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1332
namespace ns_VertexInfo_tryMaximizeDeterminant_0 {
struct VertexInfo
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    __m128 accumulated;
    __m128 checked;
    void tryMaximizeDeterminant(void* hull, int planeIndex);
};

extern "C" __m128* hkgpConvexHull_getPlane(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823500
void VertexInfo::tryMaximizeDeterminant(void* hull, int planeIndex)
{
    VertexInfo variantInfo = *this;
    __m128 initial = _mm_load_ps((const float*)&variantInfo);
    uint32_t third = variantInfo.third;
    __m128* firstPlane = hkgpConvexHull_getPlane(hull, (int)third);
    __m128* secondPlane = hkgpConvexHull_getPlane(hull, planeIndex);
    hkVector4f cross;
    cross.setCross(*(const hkVector4f*)secondPlane, *(const hkVector4f*)firstPlane);
    uint32_t fourth = (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(initial), 12));
    __m128* thirdPlane = hkgpConvexHull_getPlane(hull, (int)fourth);
    __m128 summed = cross.dot<3>(*(const hkVector4f*)thirdPlane).m_real;
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(summed), 1), 1));
    if (_mm_ucomigt_ss(absolute, checked))
    {
        (&first)[0] = variantInfo.first;
        second = (uint32_t)planeIndex;
        this->third = third;
        (&this->fourth)[0] = fourth;
        accumulated = summed;
        checked = absolute;
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_0

// @f4 0x141823730  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_int_hkContainerTempAllocator_ctor_hkgpConvexHull {
// The heap every buffer's block comes from.
class Allocator;

extern void* hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_int_hkContainerTempAllocator_ctor(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_ctor_hkgpConvexHull

// @f4 0x1418238e0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct EdgeCollapseData {
    char bytes[0x20];
};

struct Array {
    EdgeCollapseData* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418238e0 (hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    EdgeCollapseData* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(EdgeCollapseData);
        data = (EdgeCollapseData*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(EdgeCollapseData);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor

// @f4 0x141823a20  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_ctor_hkVector4f {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};


template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n default-constructed elements.
    // src: PC_PDB_2019 0x141823a20
    explicit hkArray(int n)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::construct(p, size);
    }
};

template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int n);
}   // namespace ns_hkArray_ctor_hkVector4f

// @f4 0x141823ad0  Havok/common/base/container/array/hkarray.inl:552
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_hkgpConvexHull {

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

struct hkArrayUtil
{
	template <class T> static void construct(T* t, int n, const T& tcopy)
	{
		for (int i = 0; i < n; ++i)
			::new (t + i) T(tcopy);
	}
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n, const T& t);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141823ad0
template <>
hkArray<hkAabb, hkContainerTempAllocator>::hkArray(int n, const hkAabb& t)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	hkAabb* p = 0;
	if (n)
		p = hkContainerTempAllocator::get()._bufAlloc<hkAabb>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
	hkArrayUtil::construct(m_data, size, t);
}
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_hkgpConvexHull

// @f4 0x141823ba0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct hkSphere {
    char bytes[0x10];
};

struct Array {
    hkSphere* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141823ba0 (hkArray<hkSphere,hkContainerTempAllocator>::hkArray<hkSphere,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkSphere_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    hkSphere* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(hkSphere);
        data = (hkSphere*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(hkSphere);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_ctor

// @f4 0x141823e10  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_VertexInfo_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray* hkLocalArray_VertexInfo_ctor(int n);
};

hkLocalArray* hkLocalArray::hkLocalArray_VertexInfo_ctor(int capacity)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = capacity;
    data = 0;
    size = 0;
    void* mem = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace ns_hkLocalArray_VertexInfo_ctor

// @f4 0x141823e90  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkMxVector_4_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};


template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141823e90
template <>
hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMxVector<4>*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMxVector<4>))));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkMxVector_4_ctor

// @f4 0x141824060  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:192
namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpConvexHullImpl {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t m_coords[3];
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t unk00;
    uint64_t unk08;
    Vertex* m_vertices[3];
    uint64_t m_links[3];
};

struct hkgpConvexHullImpl::Edge
{
    Triangle* m_triangle;
    int32_t m_index;
    uint32_t m_pad;

    bool isValid() const { return m_triangle != 0; }
    bool isBound() const { return (m_triangle->m_links[m_index] & ~3ULL) != 0; }

    bool isMaster() const
    {
        const Vertex* v0 = m_triangle->m_vertices[m_index];
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (m_index + m_index)) & 3);
        const Vertex* v1 = m_triangle->m_vertices[nextIdx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return true;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                return !isBound();
            }
        }
        return true;
    }
};

template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
struct hkgpAbstractMesh
{
    struct EdgeIterator
    {
    private:
        EDGE m_edge;

        EdgeIterator(EDGE first);
        void next();
    };
};

// src: PC_PDB_2019 0x141824060
template <>
hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::EdgeIterator(hkgpConvexHullImpl::Edge first)
    : m_edge(first)
{
    if (m_edge.isValid())
    {
        const hkgpConvexHullImpl::Triangle* tri = m_edge.m_triangle;
        const int32_t idx = m_edge.m_index;
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (idx + idx)) & 3);
        const hkgpConvexHullImpl::Vertex* v1 = tri->m_vertices[nextIdx];
        const hkgpConvexHullImpl::Vertex* v0 = tri->m_vertices[idx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                if ((tri->m_links[idx] & ~3ULL) != 0)
                {
                    next();
                }
                return;
            }
        }
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpConvexHullImpl

// @f4 0x1418242d0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHullImpl_Triangle_hkgpConvexHull {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHullImpl_Triangle_hkgpConvexHull(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHullImpl_Triangle_hkgpConvexHull

// @f4 0x1418242f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHullImpl(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(apArg1);
}

// @f4 0x141824310  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkgpConvexHullImpl
{
    struct Triangle { char data[0x80]; };
};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0x1008];
        Pool* m_prev;       // 0x1008
        Pool* m_next;       // 0x1010
        char pad[8];
    };

    ~PoolAllocator();
    Pool* m_firstPool;
};

struct hkContainerHeapAllocator {};

}

using namespace hkGeometryProcessing;

// src: PC_PDB_2019 0x141824310
template <>
PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator()
{
    while (m_firstPool)
    {
        Pool* pool = m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(Pool));
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle

// @f4 0x141824380  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex {
// src: PC_PDB_2019 0x141824380
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2();
};

PoolD2::~PoolD2()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex

// @f4 0x1418243f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418243f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141824450  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824450)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor

// @f4 0x1418244b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418244b0

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkgpConvexHullImpl
{
public:
    struct Edge
    {
        int m_vertexA;
        int m_vertexB;
        int m_triangleA;
        int m_triangleB;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141824510  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824510)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_dtor

// @f4 0x141824570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824570)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_dtor

// @f4 0x1418245d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418245d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_dtor

// @f4 0x141824630  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_SortedTriangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824630)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedTriangle_hkContainerHeapAllocator_dtor

// @f4 0x141824690  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824690)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_2

// @f4 0x1418246f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418246f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_dtor

// @f4 0x141824750  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_int_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x141572400 (twin 0x141824750)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_int_hkContainerHeapAllocator

// @f4 0x141824810  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkVector4f {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkVector4f(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkVector4f

// @f4 0x1418248d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418248d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_dtor

// @f4 0x141824930  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824930)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_dtor

// @f4 0x141824a60  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_short_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141824a60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkInplaceArray_unsigned_short_32_hkContainerHeapAllocator_dtor

// @f4 0x141824ac0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_VertexInfo_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_VertexInfo_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_VertexInfo_dtor

// @f4 0x141824b80  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkMxVector_4_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};


// src: PC_PDB_2019 0x141824b80
template <>
hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMxVector<4>)) + 127) & ~127;
    hkMxVector<4>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hkMxVector_4_dtor

// @f4 0x141824bf0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkgpConvexHullImpl_Triangle {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkgpConvexHullImpl_Triangle(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpConvexHullImpl_Triangle

// @f4 0x141824c20  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkgpConvexHullImpl_Vertex_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141824c50  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkgpConvexHullImpl_Vertex {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkgpConvexHullImpl_Vertex(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpConvexHullImpl_Vertex

// @f4 0x141824c80  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:118
namespace ns_hkgpAbstractMesh_dtor_hkgpConvexHullImpl {
extern void* hkgpAbstractMesh_vftable_hkgpConvexHullImpl;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpConvexHullImpl(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_hkgpConvexHullImpl;
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpConvexHullImpl

// @f4 0x141824ce0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:241
namespace ns_hkgpConvexHullImpl_dtor {
// src: PC_PDB_2019 0x141824ce0

// The hull keeps its state in a small mesh of lists, three growable arrays and a
// cached build configuration; the destructor clears the hull and releases the arrays.

extern "C" void hkgpConvexHullImpl_reset(void* self, bool clear);   // hkgpConvexHullImpl::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(void* list);               // List<Triangle>::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(void* list);               // List<Vertex>::reset
extern "C" void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(void* allocator);          // ~PoolAllocator<Triangle>
extern "C" void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(void* allocator);          // ~PoolAllocator<Vertex>

extern "C" unsigned char hkgpAbstractMesh_vftable_hkgpConvexHullImpl[];   // hkgpAbstractMesh vftable
extern "C" unsigned char hkBaseObject_vftable[];   // hkBaseObject vftable

// The Havok heap allocator interface; the block release entry is vtable slot 4.
class hkMemoryAllocator
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void blockFree(void* memory, int numBytes);
};

// The heap allocator the hull arrays release their storage to.
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

// A growable Havok array: the top bit of the capacity word marks storage the array
// does not own and must not release.
template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() throw()
    {
        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& alloc = *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};


// Three transposed points held as three 16-byte vectors.
struct hkFourTransposedPointsf
{
    hkVector4f m_planes[3];
};

// A pool-backed list of the mesh: the pool allocator object sits at its start.
struct hkgpMeshList
{
    void* m_pool00;
    void* m_pool08;
    void* m_pool10;
};

// One vertex of the mesh.
struct hkgpMeshVertex
{
    unsigned char m_bytes[64];
};

// The working mesh of the hull: a referenced object of vertices and triangles.
struct hkgpConvexHullMesh
{
    void* m_vfptr;                          // 0x00
    unsigned int m_referenceCount;          // 0x08
    unsigned short m_memSize;               // 0x0c
    unsigned short m_memFlags;              // 0x0e
    hkgpMeshList m_vertices;                // 0x10
    hkgpMeshList m_triangles;               // 0x28

    ~hkgpConvexHullMesh() throw()
    {
        m_vfptr = hkgpAbstractMesh_vftable_hkgpConvexHullImpl;

        hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(&m_triangles);
        hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(&m_triangles);
        hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(&m_vertices);
        hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(&m_vertices);

        m_vfptr = hkBaseObject_vftable;
    }
};

// Cached settings the hull was built with.
struct BuildConfig
{
    unsigned char m_bytes[16];
};

class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    ~hkgpConvexHullImpl();

    BuildConfig m_config;             // 0x00
    hkgpConvexHull* m_hull;                                   // 0x10
    hkgpConvexHullMesh m_mesh;                      // 0x18
    hkArray<hkgpMeshVertex> m_pendings;             // 0x58
    hkArray<hkVector4f> m_planes;                   // 0x68
    hkArray<hkFourTransposedPointsf> m_supportCache; // 0x78
};

// src: PC_PDB_2019 0x141824ce0
hkgpConvexHullImpl::~hkgpConvexHullImpl()
{
    hkgpConvexHullImpl_reset(this, false);
}
}   // namespace ns_hkgpConvexHullImpl_dtor

// @f4 0x141824e30  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.h:154
namespace ns_hkgpConvexHull_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkgpConvexHull_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkgpConvexHull_operator_new

// @f4 0x141824e60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:36
namespace ns_hkgpConvexHullImpl_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpConvexHullImpl_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x1f0));
  return;
}
}   // namespace ns_hkgpConvexHullImpl_operator_new

// @f4 0x141824e90  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkVector4f_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkVector4f_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkVector4f_operator_delete

// @f4 0x141824ed0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:147
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpAbstractMesh_operator_delete_hkgpConvexHullImpl(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141824f20  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.h:154
namespace ns_hkgpConvexHull_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpConvexHull_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpConvexHull_operator_delete

// @f4 0x141824f70  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:36
namespace ns_hkgpConvexHullImpl_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t value);
};

struct ThreadState
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* unk58;
};

void hkgpConvexHullImpl_operator_delete(void* p)
{
    if (p == 0)
        return;

    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    state->unk58->blockFree(p, 0x1f0);
}
}   // namespace ns_hkgpConvexHullImpl_operator_delete

// @f4 0x1418251a0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:196
namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHullImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHullImpl(Object*);

Object* hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHullImpl(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHullImpl(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHullImpl

// @f4 0x141825240  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:141
namespace ns_hkgpConvexHullImpl_FanVolume_operator_call {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
    static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b,
                                                          const hkVector4f& c, const hkVector4f& d) {
        hkMatrix3f m;
        m.getColumn<0>().setSub(b, a);
        m.getColumn<1>().setSub(c, a);
        m.getColumn<2>().setSub(d, a);
        return m.getDeterminant();
    }
};

namespace hkgpTopology {
template<class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
    Triangle* m_triangle;
    unsigned m_index;
    int index() const { return static_cast<int>(m_index); }
    VertexRef start() const { return m_triangle->m_vertices[index()]; }
    VertexRef end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * index())) & 3]; }
    VertexRef apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * index())) & 3]; }
    Derived across() const {
        hkUlong link = m_triangle->m_links[index()];
        Derived other;
        other.m_index = static_cast<unsigned>(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        return other;
    }
};
}

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};


template<class Transform>
struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl* m_hull;
  float m_volume;

  bool operator()(Edge edge);
};

// src: PC_PDB_2019 0x141825240
template<> bool hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume = hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
}
}   // namespace ns_hkgpConvexHullImpl_FanVolume_operator_call

// @f4 0x1418254b0
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141825530
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHullImpl {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_hkgpConvexHullImpl[];
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(void*);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHullImpl(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpAbstractMesh_vftable_hkgpConvexHullImpl;
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Triangle(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHullImpl_Vertex(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->blockFree(apArg1, value5);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHullImpl

// @f4 0x1418255d0
namespace ns_hkgpConvexHull_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject {
public:
    class IUserObject;

    virtual ~hkgpConvexHull();
    void* hkgpConvexHull_scalar_deleting_dtor(unsigned int flags);

    hkgpConvexHullImpl* m_data;   // 10
    void* m_userData;             // 18
    IUserObject* m_userObject;    // 20
};

// hkgpConvexHull::`scalar deleting destructor' (src: PC_PDB_2019 0x1418255d0)
void* hkgpConvexHull::hkgpConvexHull_scalar_deleting_dtor(unsigned int flags)
{
    this->hkgpConvexHull::~hkgpConvexHull();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkgpConvexHull));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hkgpConvexHull_scalar_deleting_dtor

// @f4 0x141825630
namespace ns_hkgpConvexHullImpl_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkgpConvexHullImpl_dtor(void* object, uint32_t flag);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsData
{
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
    uint64_t unk50;
    hkMemoryAllocator* target;
};

void* hkgpConvexHullImpl_scalar_deleting_dtor(void* object, uint32_t flag)
{
    hkgpConvexHullImpl_dtor(object, flag);
    if ((flag & 1) != 0 && object != 0)
    {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->target->blockFree(object, 0x1f0);
    }
    return object;
}
}   // namespace ns_hkgpConvexHullImpl_scalar_deleting_dtor

// @f4 0x1418256b0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_int_append {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418256b0
template <>
void hkArrayBase<int>::_append(hkMemoryAllocator& alloc, const int* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    copy(m_data + m_size, a, numtoinsert);
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_int_append

// @f4 0x141825750  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate

// @f4 0x1418257b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate

// @f4 0x141825810  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825810)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_clearAndDeallocate

// @f4 0x141825870  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_EdgeCollapseData_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825870)


struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_EdgeCollapseData_clearAndDeallocate

// @f4 0x1418258d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_EdgeData_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1418258d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_EdgeData_clearAndDeallocate

// @f4 0x141825930  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_clearAndDeallocate {
// src: PC_PDB_2019 0x141825930

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_clearAndDeallocate

// @f4 0x141825980  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825980)


struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_clearAndDeallocate

// @f4 0x1418259e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_2 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkgpConvexHullImpl {
    struct Vertex {
        uint8_t pad[0x40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418259e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        int cap = m_capacityAndFlags & CAPACITY_MASK;
        alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_2

// @f4 0x141825a40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_VertexInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141825a40

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_VertexInfo_clearAndDeallocate

// @f4 0x141825a90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141571400 (twin 0x141825a90)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141825b60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkVector4f {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkVector4f(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVector4f

// @f4 0x141825c30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkFourTransposedPointsf_clearAndDeallocate {
// src: PC_PDB_2019 0x141825c30

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_clearAndDeallocate

// @f4 0x141825c80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSphere_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825c80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkSphere_clearAndDeallocate

// @f4 0x141825ce0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_EdgeData_expandOne {
struct EdgeData
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    EdgeData* data;
    int32_t size;
    uint32_t flags;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);

EdgeData* hkArrayBase_EdgeData_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x20);

    EdgeData* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = g_vectorfConstants_34_m128_f32_0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_EdgeData_expandOne

// @f4 0x141825d50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpConvexHullImpl
{
	struct SortedEdge
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141825d50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkgpConvexHullImpl::SortedEdge>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_expandOne

// @f4 0x141825da0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkSphere_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkSphere_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkSphere_expandOne

// @f4 0x141825df0  Havok/common/base/container/array/hkarray.inl:192
namespace ns_hkArrayBase_hkVector4f_optimizeCapacity {
struct ArrayHeader
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reduce(void* allocator, ArrayHeader* array, uint32_t newCapacity, uint32_t itemSize, int32_t shift);

void hkArrayBase_hkVector4f_optimizeCapacity(ArrayHeader* array, void* alloc, uint32_t numFreeElemsLeft, int32_t shrinkExact)
{
    uint32_t newCapacity;

    if (shrinkExact != 0)
    {
        newCapacity = numFreeElemsLeft + array->size;
    }
    else
    {
        uint32_t v = (numFreeElemsLeft - 1) + array->size;
        v |= v >> 0x10;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        uint32_t local = newCapacity;
        hkArrayUtil_reduce(alloc, array, 0x10, 0, (int32_t)local);
    }
}
}   // namespace ns_hkArrayBase_hkVector4f_optimizeCapacity

// @f4 0x141825e60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpConvexHullImpl { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825e60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHullImpl::Vertex* const& t);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_pushBack

// @f4 0x141825eb0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpConvexHull_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825eb0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHull*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHull* const& t);
}   // namespace ns_hkArrayBase_hkgpConvexHull_pushBack

// @f4 0x141825f00  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_pushBack {
struct Edge
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    Edge* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkgpConvexHullImpl_Edge_pushBack(TwoQwordEntryArray* array, void* alloc, const Edge* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    Edge* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_pushBack

// @f4 0x141825f60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkgpConvexHullImpl_Triangle_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_reserve

// @f4 0x141825fb0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkgpConvexHullImpl_Vertex_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve

// @f4 0x141826000  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_EdgeData_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_EdgeData_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_EdgeData_reserve

// @f4 0x141826050  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141826050
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_2

// @f4 0x1418260a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_VertexInfo_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260a0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_VertexInfo_reserve

// @f4 0x1418260f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260f0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_reserve

// @f4 0x141826140  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkSphere_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkSphere { public: __m128 m_pos; };

// src: PC_PDB_2019 0x141826140
template <>
hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSphere));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkSphere_reserve

// @f4 0x141826190  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        hkArrayUtil_reserve(slot, alloc, table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly

// @f4 0x1418261e0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly

// @f4 0x1418262f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_VertexInfo_setSize {

struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

extern __m128 g_vectorfConstants_2_m128_f32_0;

namespace
{
    struct VertexInfo
    {
        int index;
        int pad04;
        int pad08;
        int pad0c;
        __m128 value;
        unsigned __int64 pad20;
        unsigned __int64 pad28;
    };
}

class hkArrayBaseVertexInfo
{
public:
    void _setSize(hkMemoryAllocator& alloc, int n);

    VertexInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418262f0
void hkArrayBaseVertexInfo::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 0x30);
    }

    int count = n - m_size;
    VertexInfo* dst = m_data + m_size;
    __int64 remaining = count;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->index = 0;
                dst->value = g_vectorfConstants_2_m128_f32_0;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_VertexInfo_setSize

// @f4 0x141826380  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141826380)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize(alloc, n);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize

// @f4 0x1418264f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:34
// src: PC_PDB_2019 0x1418264f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHull(uint8_t* self, uint8_t* value)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* triangle;
    uint8_t* triangle2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            triangle = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(self);
            v0 = triangle;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        triangle2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(self);
        v1 = triangle2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(value + 0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = *(uint64_t*)(value + 0x18);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint64_t*)(value + 0x20);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint64_t*)(value + 0x28);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint64_t*)(value + 0x30);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = *(uint64_t*)(value + 0x38);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = *(uint64_t*)(value + 0x40);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x48) = *(uint64_t*)(value + 0x48);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50) = *(uint64_t*)(value + 0x50);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = *(uint64_t*)(value + 0x58);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x60) = *(uint32_t*)(value + 0x60);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = *(uint32_t*)(value + 0x64);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}

// @f4 0x1418265e0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:34
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_hkgpConvexHull_hkgpConvexHull {
// src: PC_PDB_2019 0x1418265e0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_hkgpConvexHull_hkgpConvexHull(uint8_t* self, uint8_t* value)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* vertex;
    uint8_t* vertex2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xa00) == (uint64_t)0)) {
            vertex = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(self);
            v0 = vertex;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        vertex2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(self);
        v1 = vertex2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0xa00);
        *(uint64_t*)(v1 + 0xa00) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0xa18) = (*(uint32_t*)(v1 + 0xa18) + 1);
        _mm_storeu_ps((float*)((uint8_t*)(uint8_t*)t3 + 0x10), *(__m128*)(value + 0x10));
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint32_t*)(value + 0x20);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = *(uint32_t*)(value + 0x24);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint32_t*)(value + 0x28);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x2c) = *(uint32_t*)(value + 0x2c);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint32_t*)(value + 0x30);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x34) = *(uint32_t*)(value + 0x34);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_hkgpConvexHull_hkgpConvexHull

// @f4 0x141826690  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:179
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHull {
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(const Triangle& value)
// src: PC_PDB_2019 0x141826690 (Havok/Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.cpp)
// Takes a free item from the first pool (or a new pool) and copy-constructs the value into it.

struct hkContainerHeapAllocator;

namespace hkgpConvexHull
{
    struct Triangle;
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (intrusive list links of mesh elements; copies keep their own links)
    template <typename T>
    struct Links
    {
        Links() {}
        Links(const Links&) {}

        T* m_next;      // 00
        T* m_prev;      // 08
    };

    // src: PC_PDB_2019 (base of hkgpConvexHullImpl::Triangle)
    template <typename T, typename BASE, typename VERTEX>
    struct Triangle : public Links<T>
    {
        VERTEX m_vertices[3];       // 10
        unsigned __int64 m_links[3];// 28
    };
}

namespace hkgpConvexHullImpl
{
    struct Vertex;

    // src: PC_PDB_2019 (32 bytes, exact integer plane)
    struct Plane
    {
        __int64 m_n[3];
        __int64 m_d;
    };

    // src: PC_PDB_2019
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;      // 40
        int m_pid;          // 60
        int m_index;        // 64
    };
}

namespace hkGeometryProcessing
{
    // src: PC_PDB_2019
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Pool;

        struct Item : public T
        {
            __declspec(align(16)) Pool* m_pool;     // 70
        };

        struct Pool
        {
            Item m_items[N];        // 0000
            Item* m_free;           // 1000
            Pool* m_prev;           // 1008
            Pool* m_next;           // 1010
            int m_used;             // 1018
        };

        T* allocate(const T& value);

    private:
        Pool* allocateNewPool();

    public:
        Pool* m_firstPool;
    };

    template <typename T, int N, typename ALLOCATOR>
    T* PoolAllocator<T, N, ALLOCATOR>::allocate(const T& value)
    {
        Pool* pool = m_firstPool;
        if (!pool || !pool->m_free)
            pool = allocateNewPool();
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = static_cast<Item*>(item->m_next);
            item->m_pool = pool;
            pool->m_used++;
            return new (item) T(value);
        }
        return 0;
    }

    template hkgpConvexHullImpl::Triangle* PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(
        const hkgpConvexHullImpl::Triangle& value);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHull

// @f4 0x141826740  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:179
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex_hkgpConvexHull {
struct Pool;

struct Node;

struct Vertex {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

struct Node {
    Node* next;
    uint64_t unk08;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    void* arena;
};

struct Arena {
    uint8_t unk000[0xa00];
    Node* freeList;
    uint8_t unka08[0x10];
    uint32_t count;
};

struct Context {
    Arena* arena;
};
Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(Pool**);

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHull(Context* context, Vertex* value)
{
    Arena* arena = context->arena;
    if (arena == 0 || arena->freeList == 0)
        arena = reinterpret_cast<Arena*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(reinterpret_cast<Pool**>(context)));
    if (arena != 0) {
        Node* node = arena->freeList;
        arena->freeList = node->next;
        node->arena = arena;
        ++arena->count;

        _mm_storeu_ps((float*)&node->unk10, value->unk10);
        node->unk20 = value->unk20;
        node->unk24 = value->unk24;
        node->unk28 = value->unk28;
        node->unk2c = value->unk2c;
        node->unk30 = value->unk30;
        node->unk34 = value->unk34;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex_hkgpConvexHull

// @f4 0x1418267c0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Triangle {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle();

Link* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Triangle(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Triangle

// @f4 0x141826810  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Vertex {
struct Pool;

struct Node
{
    Node* next;
    uint8_t unk08[0x38];
    Pool* owner;
};

struct Pool
{
    uint8_t unk00[0xa00];
    Node* freeList;
    uint8_t unkA08[0x10];
    uint32_t count;
};

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(Pool** handle);

Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Vertex(Pool** handle)
{
    Pool* pool = *handle;
    if (!pool || !pool->freeList)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(handle);
    if (pool)
    {
        Node* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        ++pool->count;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHullImpl_Vertex

// @f4 0x141826860  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Triangle
{
	Triangle* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool
{
	Triangle m_items[32];
	Triangle* m_free;
	Pool* m_next;
	Pool* m_prev;
	int m_used;
};

struct PoolAllocator
{
	Pool* m_pools;
	Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle();
};

// src: PC_PDB_2019 0x141826860
Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle()
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	Triangle* head = 0;
	Pool* pool = static_cast<Pool*>(allocator.blockAlloc(sizeof(Pool)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle

// @f4 0x141826900  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkgpConvexHullImpl {
    struct Vertex {
        char m_data[0x50];
    };
};

namespace hkGeometryProcessing {

// A pool allocator handing out items from fixed-size pools linked in a list.
template <class T, int N, class ALLOCATOR>
struct PoolAllocator {
    union Item {
        Item* m_next;
        char m_data[sizeof(T)];
    };
    struct Pool {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

private:
    Pool* allocateNewPool();

public:
    Pool* m_firstPool;
};

// src: PC_PDB_2019 0x141826900
// Allocates a pool, threads its items into a free list and pushes it in front of the pool list.
template <class T, int N, class ALLOCATOR>
typename PoolAllocator<T, N, ALLOCATOR>::Pool* PoolAllocator<T, N, ALLOCATOR>::allocateNewPool()
{
    Item* f = 0;
    Pool* p = (Pool*)ALLOCATOR::get().blockAlloc(sizeof(Pool));
    if (p) {
        for (__int64 i = N - 1; i >= 0; --i) {
            Item* it = &p->m_items[i];
            it->m_next = f;
            f = it;
        }
        p->m_used = 0;
        p->m_free = f;
        p->m_links[0] = 0;
        p->m_links[1] = m_firstPool;
        m_firstPool = p;
        if (p->m_links[1]) p->m_links[1]->m_links[0] = p;
    }
    return p;
}

template struct PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex

// @f4 0x141826e40  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1857
void hkgpConvexHullImpl_buildMassProperties_PositionAsTransform(void*, void*);

void* hkgpConvexHullImpl_buildMassProperties(void* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties_PositionAsTransform(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141826e60  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1324
namespace ns_VertexInfo_calculateDeterminant {


class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int index) const;
};

namespace {

struct VertexInfo
{
    int m_vertex;
    int m_planes[3];      // +0x04
    hkSimdFloat32 m_det;  // +0x10
    hkSimdFloat32 m_absDet; // +0x20
    void calculateDeterminant(const hkgpConvexHull* hull);
};

void VertexInfo::calculateDeterminant(const hkgpConvexHull* hull)
{
    const hkVector4f& a = hull->getPlane(m_planes[1]);
    const hkVector4f& b = hull->getPlane(m_planes[0]);
    __m128 diff = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad),
                             _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad));
    __m128 cross = _mm_shuffle_ps(diff, diff, 0xc9);
    const hkVector4f& c = hull->getPlane(m_planes[2]);
    __m128 x2 = _mm_mul_ps(cross, c.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
    __m128 det = _mm_add_ps(xy, _mm_shuffle_ps(x2, x2, 0xaa));
    m_det.m_real = det;
    m_absDet.m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(m_det.m_real), 1), 1));
}

}
}   // namespace ns_VertexInfo_calculateDeterminant

// @f4 0x141826f10  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:523
#pragma push_macro("g_vectorfConstants")
namespace ns_EdgeCollapseData_checkMatrixInversion {
#define g_vectorfConstants g_vectorfConstants_2


class EdgeCollapseData {
public:
    static bool checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon);
};
// src: PC_PDB_2019 0x141826f10
bool EdgeCollapseData::checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon) {
    hkMatrix4f check1, check2, id;
    check1.setMul(m, mInv);
    check2.setMul(mInv, m);
    id.setIdentity();
    check1.sub(id);
    check2.sub(id);
    hkMxVectorf<4> first, second, maximum;
    first.moveLoad(&check1.getColumn(0));
    second.moveLoad(&check2.getColumn(0));
    first.setAbs(first);
    second.setAbs(second);
    maximum.setMax(first, second);
    hkVector4f columns;
    maximum.horizontalMax<4>(columns);
    return columns.horizontalMax<4>().isLess(epsilon);
}
}   // namespace ns_EdgeCollapseData_checkMatrixInversion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141827280  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpConvexHullImpl_Triangle {
// Havok's memory allocator interface; the shared headers do not carry it yet.
class hkMemoryAllocator
{
public:
    virtual void vf0() = 0;
    virtual void* blockAlloc(int size) = 0;
    virtual void deallocate(void* p, int size) = 0;   // vtable slot 2
};

// One block of the pool: the free-list links sit at the end of the block.
struct hkgpTriangleNode
{
    uint8_t m_data[0x1008];    // 0x0000
    hkgpTriangleNode* m_prev;  // 0x1008
    hkgpTriangleNode* m_next;  // 0x1010
};

// The pool a convex hull's triangles come from.
class hkgpTrianglePool
{
public:
    void clear();

    hkgpTriangleNode* m_freeList;   // 0x0000
};

// The global allocator the pools use.
extern "C" char hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141827280
void hkgpTrianglePool::clear()
{
    while (m_freeList != 0)
    {
        hkgpTriangleNode* const p = m_freeList;
        if (p->m_prev != 0)
            p->m_prev->m_next = p->m_next;
        else
            m_freeList = p->m_next;
        if (p->m_next != 0)
            p->m_next->m_prev = p->m_prev;
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->deallocate(p, 0x1020);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpConvexHullImpl_Triangle

// @f4 0x1418272f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpConvexHullImpl_Vertex {
// src: PC_PDB_2019 0x1418272f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2();
};

PoolD2::~PoolD2()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpConvexHullImpl_Vertex

// @f4 0x141827400  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141827400
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clear

// @f4 0x1418274a0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkArray_hkVector4f_hkContainerHeapAllocator_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1418274a0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_hkArray_hkVector4f_hkContainerHeapAllocator_clear

// @f4 0x141827560  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpConvexHullImpl_Triangle {
// src: PC_PDB_2019 0x140060630 (twin 0x141827560)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkgpConvexHullImpl_Triangle

// @f4 0x1418275c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpConvexHull {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hkgpConvexHullImpl {
public:
    struct Vertex;
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418275c0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        Allocator::get(this).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}

template void hkArray<hkgpConvexHullImpl::Vertex*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkgpConvexHull

// @f4 0x141827620  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpConvexHullImpl_Edge {
// src: PC_PDB_2019 0x140060630 (twin 0x141827620)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkgpConvexHullImpl_Edge

// @f4 0x141827680  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141827680)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1418276e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418276e0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141827740  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SortedEdge {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827740)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_SortedEdge

// @f4 0x1418277a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SortedTriangle {
// src: PC_PDB_2019 0x140060630 (twin 0x1418277a0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_SortedTriangle

// @f4 0x141827800  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827800)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkgpConvexHull_2

// @f4 0x141827860  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827860)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418278c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_int_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x141572400 (twin 0x1418278c0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_int_hkContainerHeapAllocator

// @f4 0x141827980  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkVector4f {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkVector4f(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkVector4f

// @f4 0x141827a40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkFourTransposedPointsf {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827a40)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkFourTransposedPointsf

// @f4 0x141827aa0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141827aa0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141829c70  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_expandOne {
struct EdgeData
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    EdgeData* data;
    int32_t size;
    uint32_t flags;
};

extern void* hkContainerTempAllocator_s_alloc;
extern __m128 g_vectorfConstants_34_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);

EdgeData* hkArray_EdgeData_hkContainerTempAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, 0x20);

    EdgeData* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = g_vectorfConstants_34_m128_f32_0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_expandOne

// @f4 0x141829ce0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x141829ce0

class hkMemoryAllocator;

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

struct hkgpConvexHullImpl {
    struct SortedEdge {
        char data[0x18];
    };
};


template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    T& expandOne() {
        if (this->m_size == (this->m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, static_cast<int>(sizeof(T)));
        }
        return this->m_data[this->m_size++];
    }
};

template hkgpConvexHullImpl::SortedEdge&
hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_expandOne

// @f4 0x141829d30  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_expandOne {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSphere
{
    hkVector4f m_pos;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d30
template <>
hkSphere& hkArray<hkSphere, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkSphere));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_expandOne

// @f4 0x141829d80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_expandOne

// @f4 0x14182a720  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:263
namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpConvexHullImpl {
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge, Vertex, Triangle>::getEdgeIterator() const
// src: PC_PDB_2019 0x14182a720 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its Edge, Vertex and Triangle: the members and layouts; Vertex::compare)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        // lexicographic order of the three integer coordinates
        int compare(const Vertex& other) const
        {
            for (int i = 0; i < 3; ++i)
            {
                if (m_x[i] < other.m_x[i]) return -1;
                if (m_x[i] > other.m_x[i]) return +1;
            }
            return 0;
        }

        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle> ConvexHullMeshBase;

template <>
ConvexHullMeshBase::EdgeIterator ConvexHullMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpConvexHullImpl

// @f4 0x14182bdd0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:407
namespace ns_hkgpConvexHullImpl_makePlane {
// src: PC_PDB_2019 0x14182bdd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names and layouts of the stand-in types below); the class is in
// a source file the Havok 2014.1.0 SDK does not ship

// src: PDB 1.10.155 (class with its nested Vertex and Plane, makePlane)
class hkgpConvexHullImpl
{
public:
    // an integer point of the hull
    struct Vertex
    {
        unsigned char unknown000[0x20];
        int m_x[3];
        unsigned char unknown02c[0x14];
    };

    // an integer plane: the normal and the offset
    struct Plane
    {
        int m_c[3];
        unsigned char unknown00c[4];
        hkInt64 m_d;
        unsigned char unknown018[8];
    };

    static bool makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p);
};

// the plane through three points; false when they are on one line
bool hkgpConvexHullImpl::makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p)
{
    const int ab[3] = { b.m_x[0] - a.m_x[0], b.m_x[1] - a.m_x[1], b.m_x[2] - a.m_x[2] };
    const int ac[3] = { c.m_x[0] - a.m_x[0], c.m_x[1] - a.m_x[1], c.m_x[2] - a.m_x[2] };

    p.m_c[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_c[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_c[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;

    if ((p.m_c[0] | p.m_c[1] | p.m_c[2]) != 0)
    {
        p.m_d = -(static_cast<hkInt64>(a.m_x[0]) * p.m_c[0] + static_cast<hkInt64>(a.m_x[1]) * p.m_c[1] +
                  static_cast<hkInt64>(a.m_x[2]) * p.m_c[2]);
        return true;
    }
    return false;
}
}   // namespace ns_hkgpConvexHullImpl_makePlane

// @f4 0x14182beb0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1405
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_maxDistance {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
  };
  struct TriangleIterator {
    const HullTriangle *triangle;
    TriangleIterator(const HullTriangle *t) : triangle(t) {}
    operator const void *() const { return triangle ? this : 0; }
    void operator++() { triangle = triangle->m_next; }
    const HullTriangle *operator->() const { return triangle; }
  };
  hkSimdFloat32 maxDistance(const hkArray<hkVector4f> &points,
                            hkVector4f &planeOut) const;
  char m_config[16];
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions;
};

// src: PC_PDB_2019 0x14182beb0
hkSimdFloat32 hkgpConvexHullImpl::maxDistance(const hkArray<hkVector4f> &points,
                                              hkVector4f &planeOut) const {
  hkSimdFloat32 distance;
  distance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
  switch (m_dimensions) {
  case 2: {
    const HullVertex *last = m_mesh.vertices.first;
    if (!last)
      return distance;
    while (last->m_next)
      last = last->m_next;
    for (const HullVertex *current = m_mesh.vertices.first; current;
         current = current->m_next) {
      hkVector4f edge, plane;
      edge.setSub(current->m_source, last->m_source);
      plane.setCross(m_projectionPlane, edge);
      if (plane.normalizeIfNotZero<3>()) {
        plane.setW(-plane.dot<3>(last->m_source));
        for (int i = 0; i < points.getSize(); ++i) {
          hkSimdFloat32 d = plane.dot4xyz1(points[i]);
          hkVector4fComparison further = distance.less(d);
          distance.setSelect(further, d, distance);
          planeOut.setSelect(further, plane, planeOut);
        }
      }
      last = current;
    }
    break;
  }
  case 3: {
    for (TriangleIterator t = m_mesh.triangles.first; t; ++t) {
      const hkVector4f &a = t->m_vertices[0]->m_source;
      hkVector4f ab, ac, plane;
      ab.setSub(t->m_vertices[1]->m_source, a);
      ac.setSub(t->m_vertices[2]->m_source, a);
      plane.setCross(ab, ac);
      hkVector4f normal = plane;
      plane.setMul(normal, normal.lengthInverse<3>());
      plane.setW(-plane.dot<3>(a));
      for (int i = 0; i < points.getSize(); ++i) {
        hkSimdFloat32 d = plane.dot4xyz1(points[i]);
        hkVector4fComparison further = distance.less(d);
        distance.setSelect(further, d, distance);
        planeOut.setSelect(further, plane, planeOut);
      }
    }
    break;
  }
  }
  return distance;
}
}   // namespace ns_hkgpConvexHullImpl_maxDistance
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182c260  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:355
namespace ns_hkgpConvexHullImpl_mustHaveIndex {
extern char str_No_index_available;
extern char str_hkgpConvexHull_buildIndices_need_to_be_c;
extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;
void hkErrStream_ctor(void*,char*,uint32_t);
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void*,int32_t);
int hkError_messageError(uint32_t,char*,const char*,uint32_t);
void hkErrStream_dtor(void* buffer);

struct hkgpConvexHullImpl {
    uint8_t unk00[0x1e8];
    int m_uid;
    uint8_t m_hasMassProperties;
    uint8_t m_degeneratedMassProperties;
    uint8_t m_hasIndexing;
    void mustHaveIndex();
};

void hkgpConvexHullImpl::mustHaveIndex()
{
    if (m_hasIndexing == 0) {
        uint8_t assertBuf[0x200];
        uint8_t ostr[0x20];
        hkErrStream_ctor(ostr, (char*)assertBuf, 0x200);
        void* s = hkOstream_operator_shl_char_2(ostr, &str_No_index_available);
        s = hkOstream_operator_shl_uint(s, m_uid);
        hkOstream_operator_shl_char_2(s, &str_hkgpConvexHull_buildIndices_need_to_be_c);
        if (hkError_messageError(0x79f9d886, (char*)assertBuf, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x166)) {
            __debugbreak();
        }
        hkErrStream_dtor(ostr);
    }
}
}   // namespace ns_hkgpConvexHullImpl_mustHaveIndex

// @f4 0x14182c2f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:363
namespace ns_hkgpConvexHullImpl_mustHaveMassProperties {
struct hkgpConvexHullImpl {
    uint8_t unk00[0x1e8];
    int32_t m_uid;
    uint8_t m_hasMassProperties;
    void mustHaveMassProperties();
};

struct MessageBuilder {
    uint8_t unk00[0x20];
    char buffer[0x200];
};

extern char str_Y_NightlyJobs_06_23_Mon_05_Source_Common;
extern char str_hkgpConvexHull_buildMassProperties_need;

void hkErrStream_ctor(void* builder, char* buffer, uint32_t size);
void* hkOstream_operator_shl_char_2(void* cursor, const char* text);
void* hkOstream_operator_shl_uint(void* cursor, int32_t value);
int hkError_messageError(uint32_t code, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(void* builder);

void hkgpConvexHullImpl::mustHaveMassProperties()
{
    if (m_hasMassProperties == 0) {
        MessageBuilder ostr;
        hkErrStream_ctor(ostr.unk00, ostr.buffer, 0x200);
        void* cursor = hkOstream_operator_shl_char_2(ostr.unk00, "No mass properties available (");
        cursor = hkOstream_operator_shl_uint(cursor, m_uid);
        hkOstream_operator_shl_char_2(cursor, &str_hkgpConvexHull_buildMassProperties_need);
        if (hkError_messageError(0x79f9d887, ostr.buffer, &str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x16e)) {
            __debugbreak();
        }
        hkErrStream_dtor(ostr.unk00);
    }
}
}   // namespace ns_hkgpConvexHullImpl_mustHaveMassProperties

// @f4 0x14182c3f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:100
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHullImpl {
namespace hkgpConvexHullImpl
{
    struct __declspec(align(16)) Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        int m_x[3];

        int compare(const Vertex& other) const
        {
            for (int coordinate = 0; coordinate < 3; ++coordinate)
            {
                if (m_x[coordinate] < other.m_x[coordinate])
                    return -1;
                if (m_x[coordinate] > other.m_x[coordinate])
                    return 1;
            }
            return 0;
        }

        static bool isOrdered(const Vertex* a, const Vertex* b)
        {
            const int comparison = a->compare(*b);
            if (comparison < 0)
                return true;
            if (comparison > 0)
                return false;
            return true;
        }
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];

        Triangle* next() const { return m_next; }
        Vertex* vertex(int index) const { return m_vertices[index]; }
        Vertex*& vertex(int index) { return m_vertices[index]; }
        unsigned __int64 link(int index) const { return m_links[index]; }
        unsigned __int64& link(int index) { return m_links[index]; }
    };
}

class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;

    template <class TEdge, class TVertex, class TTriangle, class TVertexMember = TVertex*>
    struct Edge
    {
        typedef TVertex tVertex;
        typedef TVertexMember tMVertex;
        typedef TTriangle tTriangle;

    protected:
        static unsigned int ip1mod3(unsigned int index)
        {
            return (9 >> (index << 1)) & 3;
        }

    public:
        Edge() {}
        Edge(tTriangle* triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
        Edge(const Uid& uid) : m_triangle(reinterpret_cast<tTriangle*>(uid & ~Uid(3))), m_index(static_cast<unsigned int>(uid & 3)) {}
        TEdge next() const { return TEdge(m_triangle, ip1mod3(m_index)); }
        tTriangle* triangle() const { return m_triangle; }
        int index() const { return static_cast<int>(m_index); }
        tMVertex& start() const { return m_triangle->vertex(m_index); }
        tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        bool isValid() const { return triangle() != 0; }
        bool isMaster() const { return tVertex::isOrdered(start(), end()) || isNaked(); }
        bool isNaked() const { return !link().isValid(); }
        TEdge link() const { return TEdge(m_triangle->link(m_index)); }

    protected:
        tTriangle* m_triangle;
        unsigned int m_index;
    };
};

namespace hkgpConvexHullImpl
{
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> Base;

        Edge() {}
        Edge(Triangle* triangle, unsigned int index) : Base(triangle, index) {}
        Edge(const hkgpTopology::Uid& uid) : Base(uid) {}
    };
}

template <class TEdge, class TVertex, class TTriangle, class TAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TEdge Edge;

    struct EdgeIterator
    {
    private:
        TEdge m_edge;

    public:
        void next();
    };
};

// src: PC_PDB_2019 0x14182c3f0
void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster())
                break;
        }
        else
            break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHullImpl

// @f4 0x14182c610  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity {
struct ArrayHeader;

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reduce(void*, ArrayHeader*, uint32_t, uint32_t, int32_t);

struct Container
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity(Container* container, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t newCapacity;
    if (shrinkExact != 0)
    {
        newCapacity = numFreeElemsLeft + container->size;
    }
    else
    {
        uint32_t v = (numFreeElemsLeft - 1) + container->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(container->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(hkContainerHeapAllocator_s_alloc, reinterpret_cast<ArrayHeader*>(container), 0x10, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x14182c690  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:451
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_planeFromTriangle_hkVector4f {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf  hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

// src: PC_PDB_2019 0x14182c690
// hkgpConvexHullImpl::planeFromTriangle
class hkgpConvexHullImpl
{
public:
    static hkVector4f planeFromTriangle(
        hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize);
};

hkVector4f hkgpConvexHullImpl::planeFromTriangle(
    hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize)
{
    __m128 first = _mm_sub_ps(c.m_quad, a.m_quad);
    __m128 second = _mm_sub_ps(b.m_quad, a.m_quad);
    hkVector4f ac, ab;
    ac.m_quad = second; ab.m_quad = first;
    hkVector4f plane; plane.setCross(ac, ab);
    if (normalize)
        plane.normalizeIfNotZero<3>();

    hkSimdFloat32 negDist; negDist.setSub(hkSimdFloat32::convert(_mm_setzero_ps()), plane.dot<3>(a));
    plane.setW(negDist);
    return plane;
}
}   // namespace ns_hkgpConvexHullImpl_planeFromTriangle_hkVector4f
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182c7d0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_int_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerTempAllocator {
    struct Allocator : public hkMemoryAllocator {};
    static hkMemoryAllocator& get(const void* array);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

class hkArrayUtil {
public:
    template <class T> static void constructWithCopy(T* items, int count, const T& value) {
        for (int i = 0; i < count; ++i) {
            items[i] = value;
        }
    }
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// Appends e, growing the buffer from the temporary allocator when it is full.
template <> void hkArray<int, hkContainerTempAllocator>::pushBack(const int& e) // src: PC_PDB_2019 0x14182c7d0
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(hkContainerTempAllocator::get(this), this, sizeof(int));
    }
    hkArrayUtil::constructWithCopy<int>(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_pushBack

// @f4 0x14182c820  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_pushBack

// @f4 0x14182c880  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpConvexHull_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpConvexHull_hkContainerHeapAllocator_pushBack

// @f4 0x14182c8e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack {
struct Edge
{
    uint64_t m_triangle;
    uint64_t unknown008;
};

struct Array
{
    Edge* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack(Array* array, const Edge* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Edge));
    Edge* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->m_triangle = e->m_triangle;
        entry->unknown008 = e->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x14182c940  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x14182c940
template <>
void hkArray<hkVector4f, hkContainerTempAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_pushBack

// @f4 0x14182ce30  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:66
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0xa20-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block
{
    char cStorage[0xa08];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block* pPrev;          // a08
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block* pNext;          // a10
    int iUseCount;                       // a18
    int iPadA1C;                         // a1C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* pPrev;        // 08
    char cData[0x30];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block* pBlock;         // 40
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* apElement)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* pNext = apElement->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Block));
    }
}

// @f4 0x14182ceb0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:169
// Releases one element's hold on the 0x1020-byte block it was carved from. When the block's use count reaches zero
// the block is unlinked from the owner's block list and returned to the Havok container heap. Name unknown.
struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block
{
    char cStorage[0x1008];               // 0000
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block* pPrev;          // 1008
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Element
{
    char cData[0x70];                    // 00
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block* pBlock;         // 70
};

struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Owner
{
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block* pBlocks;        // 00

    void hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Element* apElement);
};

void hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Owner::hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Element* apElement)
{
    if (apElement)
    {
        hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block* pBlock = apElement->pBlock;
        if (--pBlock->iUseCount == 0)
        {
            if (pBlock->pPrev)
            {
                pBlock->pPrev->pNext = pBlock->pNext;
            }
            else
            {
                pBlocks = pBlock->pNext;
            }
            if (pBlock->pNext)
            {
                pBlock->pNext->pPrev = pBlock->pPrev;
            }
            hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Block));
        }
    }
}

// @f4 0x14182cf20  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:169
namespace ns_hkGeometryProcessing_PoolAllocator_release_Vertex {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
namespace hkgpConvexHullImpl { struct Vertex { uint8_t m_data[0x40]; }; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block;
    struct Item { T m_data; Block* m_block; };
    struct Block {
        uint8_t m_storage[0xa08];
        Block* m_prev;     // a08
        Block* m_next;     // a10
        int m_numUsed;     // a18
        int m_pad;
    };
    void release(T* item);
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator> HullVertexPool;

// src: PC_PDB_2019 0x14182cf20
template <>
void HullVertexPool::release(hkgpConvexHullImpl::Vertex* object) {
    if (object) {
        Block* b = reinterpret_cast<Item*>(object)->m_block;
        if (--b->m_numUsed == 0)
            releaseBlock(b);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_release_Vertex

// @f4 0x14182cf90  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:157
namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_Triangle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x1008];
    Object2* m1008; // +0x1008
    Object4* m1010; // +0x1010
};

struct Object2
{
    uint8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkGeometryProcessing_PoolAllocator_releasePool_Triangle(Object3* apArg1, Object* pool)
{
    if (pool->m1008 != 0)
    {
        pool->m1008->m1010 = pool->m1010;
    }
    else
    {
        apArg1->m0 = pool->m1010;
    }
    if (pool->m1010 != 0)
    {
        pool->m1010->m1008 = pool->m1008;
    }
    ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->blockFree(pool, 0x1020);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_Triangle

// @f4 0x14182cff0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:157
namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_Vertex {
struct Node
{
    uint64_t unk000;
    uint64_t unk008;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    Node* previous;
    Node* next;
};

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void deallocate(void* ptr, uint32_t size) = 0;
};

struct AllocatorObject
{
    void* vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

void hkGeometryProcessing_PoolAllocator_releasePool_Vertex(Node** head, Node* pool)
{
    Node* previous = pool->previous;
    Node* next = pool->next;
    if (previous != 0)
        previous->next = next;
    else
        *head = next;

    Node* following = pool->next;
    if (following != 0)
        following->previous = pool->previous;

    reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->deallocate(pool, 0xa20);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_Vertex

// @f4 0x14182d050  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_remove_uint64(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}

// @f4 0x14182d140  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d140
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserve

// @f4 0x14182d1a0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_unsigned_int_hkContainerTempAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerTempAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_reserve

// @f4 0x14182d200  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d200
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_reserve

// @f4 0x14182d260  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;
struct HashSlot;
struct HashTable;

struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

HashSlotCopy* hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve(HashTableCopy* table, HashSlotCopy* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>((HashSlot*)slot), hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>((HashTable*)table), size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve

// @f4 0x14182d2c0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d2c0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_reserve

// @f4 0x14182d320  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d320
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_reserve

// @f4 0x14182d3b0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_SortedEdge {
struct LocalHashSlot;
struct LocalHashTable;

extern uint8_t hkContainerHeapAllocator_s_alloc[];

struct SourceObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    int length;
};
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

int* hkArray_reserveExactly_hkgpConvexHullImpl(SourceObject* source, int* out, int size)
{
    int length = source->length & 0x3fffffff;
    if (length < size) {
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>(out), hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>(source), size, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace ns_hkArray_reserveExactly_SortedEdge

// @f4 0x14182d400  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_SortedTriangle {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkgpConvexHullImpl { public: struct SortedTriangle; };
// src: PC_PDB_2019 0x14182d400
template <>
hkResult hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, 16);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_SortedTriangle

// @f4 0x14182d450  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct hkMemoryAllocator;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull();
};

struct Object2
{
    uint8_t pad0[0x1008];
    Object3* m1008; // +0x1008
    void* m1010; // +0x1010
};

struct Object3
{
    int8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
    Object5* m1010; // +0x1010
};

struct Object5
{
    bool pad0[0x1008];
    void* m1008; // +0x1008
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

unsigned int Object::hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull()
{
    if ((&this->m0)[0] != 0)
    {
        do
        {
            Object4* value6;
            if (this->m0->m1008)
            {
                void* value = this->m0;
                this->m0->m1008->m1010 = this->m0->m1010;
                value6 = (Object4*)value;
            }
            else
            {
                void* value3 = this->m0;
                value6 = (Object4*)value3;
                this->m0 = (Object2*)this->m0->m1010;
            }
            if (value6->m1010 != 0)
            {
                value6->m1010->m1008 = value6->m1008;
            }
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->blockFree(value6, 4128);
        } while (this->m0);
        this->m8 = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull

// @f4 0x14182d4e0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct hkMemoryAllocator;

struct Object
{
    Object2* m0;
    void* m8;
    int m10;
    int hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl();
};

struct Object2
{
    uint8_t pad0[0xa08];
    Object3* ma08;
    void* ma10;
};

struct Object3
{
    uint8_t pad0[0xa10];
    void* ma10;
};

struct Object4
{
    uint8_t pad0[0xa08];
    void* ma08;
    Object5* ma10;
};

struct Object5
{
    uint8_t pad0[0xa08];
    void* ma08;
};

struct hkMemoryAllocator
{
    virtual void vf0() throw();
    virtual void blockAlloc();
    virtual void blockFree(void*, int32_t);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

int Object::hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl()
{
    if (this->m0)
    {
        do
        {
            Object4* value6;
            if (this->m0->ma08 != 0) {
                void* value = this->m0;
                value6 = (Object4*)value;
                this->m0->ma08->ma10 = this->m0->ma10;
            } else {
                void* value3 = this->m0;
                this->m0 = (Object2*)this->m0->ma10;
                value6 = (Object4*)value3;
            }
            if (0 != value6->ma10)
            {
                value6->ma10->ma08 = value6->ma08;
            }
            hkMemoryAllocator* t1 = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            t1->blockFree(value6, 0xa20);
        } while ((&this->m0)[0]);
        (&this->m8)[0] = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl

// @f4 0x14182d570  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:127
namespace ns_hkgpAbstractMesh_reset_hkgpConvexHullImpl {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(void*);

void hkgpAbstractMesh_reset_hkgpConvexHullImpl(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHullImpl_Triangle_hkgpConvexHull(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpConvexHullImpl

// @f4 0x14182d590  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:247
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_reset {
// Layout copy of the PDB types (PC_PDB_2019 via Geiger-1 hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    virtual void reset();   // hkgpAbstractMesh::reset, first virtual after hkReferencedObject (vtable +0x20)
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct BuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    BuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    void reset(bool keepPlane);
    template<class T0> void getFarthestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
    template<class T0> void getNearestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182d590, hkgpConvexHullImpl::reset(bool))
void hkgpConvexHullImpl::reset(bool keepPlane)
{
    this->m_mesh.reset();
    this->m_planes.clear();
    this->m_pendings.clear();
    this->m_supportCache.clear();
    this->m_centroids[0].setZero();
    this->m_centroids[0].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    this->m_centroids[1].setZero();
    this->m_centroids[1].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    hkAabb& b0 = m_boundingBoxes[0];
    hkAabb& b1 = m_boundingBoxes[1];
    b0.m_min.setConstant<HK_QUADREAL_MAX>();
    b0.m_max.setNeg<4>(b0.m_min);
    hkVector4f t; t.setConstant<HK_QUADREAL_MAX>();
    b1.m_min = t;
    b1.m_max.setNeg<4>(t);
    this->m_hasMassProperties = false;
    this->m_degeneratedMassProperties = false;
    this->m_hasIndexing = false;
    this->m_pid = 0;
    this->m_localTransform.setIdentity();
    this->m_inertia.setZero();
    this->m_inertiaMatrix.setIdentity();
    this->m_projectionAxis.setZero();
    this->m_volume.setZero();
    this->m_surface.setZero();
    this->m_dimensions = -1;
    this->m_scale.setZero();
    this->m_scaleInv.setZero();
    this->m_origin.setZero();
    if (!keepPlane)
    {
        this->m_projectionPlane.setZero();
    }
}
}   // namespace ns_hkgpConvexHullImpl_reset
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182d8f0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:562
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_EdgeCollapseData_setFromErrorMetrics {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHull
{
public:
    hkBool isPointInside(const hkVector4f& point, hkBool usePlanes, hkReal tolerance) const;
};

namespace {
struct EdgeCollapseData
{
    hkVector4f m_position;
    hkVector4f m_error;

    // Q14: error evaluation written at the end of each path
    void setErrorFromMetric(const hkMxVector<4>& m)
    {
        // Q14: copy of the metric scaled in place
        hkMxVector<4> t = m;
        hkMxSingle<4> pos; pos.setVector(m_position);
        t.mul(pos);
        hkVector4f adds;
        t.horizontalAdd<4>(adds);
        hkVector4f error; error.setAll(adds.dot<4>(m_position));
        m_error.setMax(hkVector4f::getZero(), error);
    }

    void setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps);
};
}

// src: PC_PDB_2019 0x14182d8f0
void EdgeCollapseData::setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps)
{
    // Q14: high index decoded and its vertex read first
    const unsigned int i1 = edge >> 16;
    const unsigned int i0 = edge & 0xffff;
    const hkVector4f v1 = verts[i1];
    const hkVector4f v0 = verts[i0];

    hkMxVector<4> m;
    m.setAdd(qems[i1], qems[i0]);

    hkVector4f lastRow;
    lastRow.setXYZ_W(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    // Q14: copy of the summed metric with its last row replaced, transposed into the matrix
    hkMxVector<4> matInv = m;
    matInv.setVector<3>(lastRow);
    hkMatrix4f mat;
    matInv.storeTransposed4(mat);

    hkMatrix4f mInv;
    hkResult inversionResult = mInv.setInverse(mat, eps);

    if (inversionResult == HK_SUCCESS)
    {
        hkMatrix4f a; a.setMul(mat, mInv);
        hkMatrix4f b; b.setMul(mInv, mat);
        hkMatrix4f identity; identity.setIdentity();
        a.sub(identity);
        b.sub(identity);

        // Q14: both residual matrices loaded before taking absolute values
        hkMxVector<4> errors; errors.load<4>(&a(0, 0));
        hkMxVector<4> errorsInv; errorsInv.load<4>(&b(0, 0));
        errors.setAbs(errors);
        errorsInv.setAbs(errorsInv);
        errors.setMax(errors, errorsInv);

        hkVector4f maxs;
        errors.horizontalMax<4>(maxs);
        if (maxs.horizontalMax<4>().isLess(eps))
        {
            m_position.setXYZ_W(mInv.getColumn<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            if (hull->isPointInside(m_position, true, tol.getReal()))
            {
                setErrorFromMetric(m);
                return;
            }
        }
    }

    m_position.setAdd(v0, v1);
    m_position.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    setErrorFromMetric(m);
}
}   // namespace ns_EdgeCollapseData_setFromErrorMetrics
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182df20  Havok/common/base/math/matrix/hkMatrix4f.inl:412
// src: PC_PDB_2019 0x14182df20

void hkMatrix4f_setMul( hkMatrix4f* self, const hkMatrix4f& a, const hkMatrix4f& b )
{
	hkVector4f col0, col1, col2, col3;

	col0.setMul( b.getColumn<0>().getComponent<0>(), a.getColumn<0>() );
	col1.setMul( b.getColumn<1>().getComponent<0>(), a.getColumn<0>() );
	col2.setMul( b.getColumn<2>().getComponent<0>(), a.getColumn<0>() );
	col3.setMul( b.getColumn<3>().getComponent<0>(), a.getColumn<0>() );

	col0.addMul( b.getColumn<0>().getComponent<1>(), a.getColumn<1>() );
	col1.addMul( b.getColumn<1>().getComponent<1>(), a.getColumn<1>() );
	col2.addMul( b.getColumn<2>().getComponent<1>(), a.getColumn<1>() );
	col3.addMul( b.getColumn<3>().getComponent<1>(), a.getColumn<1>() );

	col0.addMul( b.getColumn<0>().getComponent<2>(), a.getColumn<2>() );
	col1.addMul( b.getColumn<1>().getComponent<2>(), a.getColumn<2>() );
	col2.addMul( b.getColumn<2>().getComponent<2>(), a.getColumn<2>() );
	col3.addMul( b.getColumn<3>().getComponent<2>(), a.getColumn<2>() );

	col0.addMul( b.getColumn<0>().getComponent<3>(), a.getColumn<3>() );
	col1.addMul( b.getColumn<1>().getComponent<3>(), a.getColumn<3>() );
	col2.addMul( b.getColumn<2>().getComponent<3>(), a.getColumn<3>() );
	col3.addMul( b.getColumn<3>().getComponent<3>(), a.getColumn<3>() );

	self->setColumn<0>( col0 );
	self->setColumn<1>( col1 );
	self->setColumn<2>( col2 );
	self->setColumn<3>( col3 );
}

// @f4 0x14182e110  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};


struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern __m128 g_vectorfConstants_2_m128_f32_0;

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    struct VertexInfo
    {
        int field00;
        uint8_t field04[0x2c];
    };
}

template <class T, class A>
class hkArray
{
public:
    void setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14182e110
template <>
void hkArray<VertexInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 0x30);
    }
    int count = size - m_size;
    __int64 remaining = count;
    VertexInfo* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->field00 = 0;
                *(__m128*)((uint8_t*)dst + 0x10) = g_vectorfConstants_2_m128_f32_0;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_setSize

// @f4 0x14182ec10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:309
void hkMatrix3f_getDeterminant(__m128* diffs, void* object);

void* hkGeometryProcessing_tetrahedronVolume6(void* object, __m128* base, __m128* a, __m128* b, __m128* d)
{
    __m128 diffs[3];
    diffs[0] = _mm_sub_ps(*a, *base);
    diffs[1] = _mm_sub_ps(*b, *base);
    diffs[2] = _mm_sub_ps(*d, *base);
    hkMatrix3f_getDeterminant(diffs, object);
    return object;
}

// @f4 0x14182ee10  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1824
namespace ns_hkgpConvexHullImpl_translateInertia {

struct PackedVector3;
void AccumulateScaledPackedVector3(PackedVector3* apOut, const __m128* apScale, const PackedVector3* apIn);


class hkgpConvexHullImpl
{
public:
	static void translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x14182ee10
void hkgpConvexHullImpl::translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia)
{
	hkMatrix3f b, w, a, q;
	a.setCrossSkewSymmetric(oldcom);
	b.setCrossSkewSymmetric(newcom);
	w.setMul(a, a);
	q.setMul(b, b);
	q.transpose();
	w.sub(q);
	AccumulateScaledPackedVector3(reinterpret_cast<PackedVector3*>(&inertia), &mass.m_real, reinterpret_cast<const PackedVector3*>(&w));
}
}   // namespace ns_hkgpConvexHullImpl_translateInertia
