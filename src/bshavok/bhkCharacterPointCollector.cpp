// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <atomic>
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSContainer.h"

// @f4 0x141e1ac00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_bhkCharacterPointCollector {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos_bhkCharacterPointCollector(__m128 inX)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_quadCos_bhkCharacterPointCollector

// @f4 0x141e1ad30  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_bhkCharacterPointCollector {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos_bhkCharacterPointCollector(float r)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&r));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_cos_bhkCharacterPointCollector

// @f4 0x141e1ae70  bshavok/bhkCharacterPointCollector.cpp:27
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCharacterPointCollector_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define BSTARRAY_SPECIAL_MEMBERS

extern const hkSingleFloat32 g_vectorfConstants_34_m128_f32_0;


struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult() : m_hitResult(0)
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline hknpCollisionQueryCollector() throw() : m_hints(0) { m_earlyOutThreshold.m_real = g_vectorfConstants_34_m128_f32_0; }
    virtual void reset() throw() = 0;
    virtual void addHit(const hknpCollisionResult& arResult) = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() throw() { reset(); }
    virtual void reset() throw()
    {
        m_earlyOutThreshold.m_real = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
    virtual void addHit(const hknpCollisionResult& arResult);

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase() throw();
    ~BSTAlignedHeapArrayAllocatorBase() throw();

    void* pBuffer;
    hkUint32 uiBufferSize;
};

template <int Align>
struct BSTAlignedHeapArrayAllocator
{
    typedef BSTAlignedHeapArrayAllocatorBase Allocator;
};


class bhkWorld;

class bhkCharacterPointCollector : public hknpAllHitsCollector
{
public:
    struct CollisionData;

    bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld* apWorld, bhkCharacterPointCollector* apStartCollector) throw();

    hknpBodyId CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
};

// src: PC_PDB_2019 0x141e1ae70
bhkCharacterPointCollector::bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld* apWorld,
    bhkCharacterPointCollector* apStartCollector) throw()
    : CharBodyId(aCharBodyId), pStartCollector(apStartCollector), pWorld(apWorld)
{
    reset();
}
}   // namespace ns_bhkCharacterPointCollector_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e1b0d0  bshavok/bhkCharacterPointCollector.cpp:69
void bhkCharacterPointCollector_addHit_bool(void*, void*, unsigned char);

void bhkCharacterPointCollector_addHit(void* apArg1, void* apArg2)
{
    bhkCharacterPointCollector_addHit_bool(apArg1, apArg2, 1);
}

// @f4 0x141e1b900  bshavok/bhkCharacterPointCollector.cpp:51
namespace ns_bhkCharacterPointCollector_reset {
extern "C" __m128 g_vectorfConstants_34_m128_f32_0;

struct bhkCharacterPointCollector {
    uint8_t unk00[0x10];
    __m128 field_10;
    uint8_t unk20[8];
    uint32_t m_hits_m_size;
};

extern "C" void bhkCharacterPointCollector_reset(bhkCharacterPointCollector* self)
{
    __m128 v = g_vectorfConstants_34_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->field_10 = v;
    self->m_hits_m_size = 0;
}
}   // namespace ns_bhkCharacterPointCollector_reset

// @f4 0x141e1bae0  bshavok/bhkCharacterPointCollector.cpp:333
namespace ns_bhkCharacterPointCollector_GatherCollisionObjects {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x408.  src: reasoned name
struct bhkCharacterPointCollector {
    char unknown000[0x408];
    Member CollisionA;

    void bhkCharacterPointCollector_GatherCollisionObjects(Arg* arg);
};

void BSTArray_ForEach_lambda_3bb9f513(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void bhkCharacterPointCollector::bhkCharacterPointCollector_GatherCollisionObjects(Arg* arColObjA)
{
    Arg* copy = arColObjA;
    BSTArray_ForEach_lambda_3bb9f513(&CollisionA, &copy);
}
}   // namespace ns_bhkCharacterPointCollector_GatherCollisionObjects

// @f4 0x141e1bb10  bshavok/bhkCharacterPointCollector.cpp:346
namespace ns_bhkCharacterPointCollector_ClearCollisionData {
struct bhkCharacterPointCollector;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

struct bhkCharacterPointCollector
{
    uint8_t pad0[0x408];
    unsigned char m408; // +0x408
    void ClearCollisionData();
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object4
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object2*);

void bhkCharacterPointCollector::ClearCollisionData()
{
    Object2* sub = (Object2*)&m408;
    Object4* value8 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value7 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m70;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(sub);
        sub->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_bhkCharacterPointCollector_ClearCollisionData

// @f4 0x141e1be40  bshavok/bhkCharacterPointCollector.cpp:247
namespace ns_bhkCharacterPointCollector_CollisionHandlerFunc_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1  // src: reasoned from the collision visitor's return value
};
}

template <class T>
class NiPointer  // src: PC_PDB_2019 0x141e1be40
{
public:
    T* object;  // src: reasoned intrusive pointer storage
};

struct __declspec(align(16)) hknpCollisionResult  // src: PC_PDB_2019 0x141e1be40
{
    std::aligned_storage<0x60, 16>::type resultData;
};

class CFilter  // src: PC_PDB_2019 0x141d80640
{
public:
    unsigned int collisionLayerAndFlags;  // src: reasoned from the layer mask
};

class bhkNPCollisionObject  // src: PC_PDB_2019 0x141d80640
{
public:
    CFilter GetCollisionFilterInfo() const;  // src: PC_PDB_2019 0x141d80640
};

class bhkTrapListener  // src: PC_PDB_2019 0x141d6e910
{
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& point);    // src: derived callbacks at 0x1406412a0
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& point);  // src: derived callbacks at 0x140641380
};

class bhkWorld  // src: PC_PDB_2019 0x141d6e910
{
public:
    std::aligned_storage<0x160, 16>::type worldData;
    bhkTrapListener* trapListener;  // src: reasoned from the contact callbacks
};

class hknpBSWorld  // src: PC_PDB_2019 0x141d83d90
{
public:
    std::aligned_storage<0x6d0, 16>::type physicsWorldData;
    bhkWorld* world;  // src: reasoned back pointer to the owning world
};

hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* collisionObject);

class bhkCharacterPointCollector  // src: PC_PDB_2019 0x141e1be40
{
public:
    enum bhkCollisionObjectState
    {
        kContactAdded,
        kContactRemoved
    };  // src: reasoned from the contact callbacks

    struct CollisionData
    {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiPointer<bhkNPCollisionObject> spColObj;
    };

    struct CollisionHandlerFunc
    {
        BSContainer::ForEachResult operator()(CollisionData& arData);
    };
};

// Q14: Keep each address comparison local to the lookup that needs it.
template <class T>
inline bool HasAddress(T* pointer)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
    const uintptr_t nullAddress = 0;
    return memcmp(&address, &nullAddress, sizeof(address)) != 0;
}

// src: PC_PDB_2019 0x141e1be40
BSContainer::ForEachResult bhkCharacterPointCollector::CollisionHandlerFunc::operator()(CollisionData& arData)
{
    hknpBSWorld* physicsWorld = bhkNPCollisionObject_GetWorld(arData.spColObj.object);
    bhkWorld* missingWorld;
    // Q14: Share the null representation between the world and listener lookups.
    memset(&missingWorld, 0, sizeof(missingWorld));
    bhkTrapListener* listener = reinterpret_cast<bhkTrapListener*>(missingWorld);
    bhkWorld* world = physicsWorld ? physicsWorld->world : missingWorld;

    if (HasAddress(world)) {
        const CFilter filter = arData.spColObj.object->GetCollisionFilterInfo();
        const unsigned int layer = filter.collisionLayerAndFlags & 0x7f;
        // src: modding community collision layer names
        const unsigned int trapLayer = 14;
        const unsigned int cloudTrapLayer = 16;
        if (layer == trapLayer || layer == cloudTrapLayer) {
            listener = world->trapListener;
        }

        if (HasAddress(listener)) {
            if (arData.eColState == kContactAdded) {
                listener->contactPointAddedCallback(arData.Point);
            } else if (arData.eColState == kContactRemoved) {
                listener->contactPointRemovedCallback(arData.Point);
            }
        }
    } else if (HasAddress(physicsWorld)) {
        arData.eColState = kContactRemoved;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_bhkCharacterPointCollector_CollisionHandlerFunc_operator_call

// @f4 0x141e1bfb0  bshavok/bhkCharacterPointCollector.cpp:335
namespace ns_bhkCharacterPointCollector_lambda_3bb9f513_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int bhkCharacterPointCollector_lambda_3bb9f513_operator_call(__int64 obj, __int64 arCollisionData)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)(ptr + 8);
    __int64 value2 = (__int64)&locals;
    __int64 value3 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int addUninitialized = BSTArrayBase_AddUninitialized(value3, value2, value, 8);
    if (addUninitialized != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)addUninitialized << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)(arCollisionData + 0x70);
            ptr3 = *(__int64*)(arCollisionData + 0x70);
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)(ptr3 + 8));
            }
            *(__int64*)ptr2 = ptr3;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_bhkCharacterPointCollector_lambda_3bb9f513_operator_call

// @f4 0x141e1c190  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_bhkCharacterPointCollector {
typedef __m128 Vector4;

enum bhkCollisionObjectState : uint32_t
{
    kCollisionStateNone = 0
};

struct hknpCollisionResult
{
    Vector4 Position;
    Vector4 Normal;
    uint32_t uiField20;
    uint64_t uiKey0;
    uint64_t uiKey1;
    uint64_t uiKey2;
    uint64_t uiKey3;
    uint64_t uiKey4;
    uint64_t uiKey5;
    uint32_t uiField58;
    uint32_t uiField5c;
};

struct bhkNPCollisionObject
{
    void* vtable;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    bhkNPCollisionObject* m_pObject;
};

struct CollisionData
{
    uint32_t eColState;
    hknpCollisionResult Point;
    NiPointer spColObj;
};

void BSTArray_ConstructItems_bhkCharacterPointCollector(BSTArrayHeapAllocator* array, unsigned int aiStartIndex,
                   unsigned int aiCount, const CollisionData& aP0)
{
    bhkCollisionObjectState* state =
        (bhkCollisionObjectState*)((char*)array->data + (size_t)aiStartIndex * sizeof(CollisionData));
    if (aiCount != 0)
    {
        bhkCollisionObjectState* fields = state + 12;
        for (__int64 i = aiCount; i != 0; --i)
        {
            if (state != nullptr)
            {
                *state = (bhkCollisionObjectState)aP0.eColState;
                *(Vector4*)(fields - 8) = aP0.Point.Position;
                *(Vector4*)(fields - 4) = aP0.Point.Normal;
                *(uint32_t*)(fields + 0) = aP0.Point.uiField20;
                *(uint64_t*)(fields + 2) = aP0.Point.uiKey0;
                *(uint64_t*)(fields + 4) = aP0.Point.uiKey1;
                *(uint64_t*)(fields + 6) = aP0.Point.uiKey2;
                *(uint64_t*)(fields + 8) = aP0.Point.uiKey3;
                *(uint64_t*)(fields + 10) = aP0.Point.uiKey4;
                *(uint64_t*)(fields + 12) = aP0.Point.uiKey5;
                *(uint32_t*)(fields + 14) = aP0.Point.uiField58;
                *(uint32_t*)(fields + 15) = aP0.Point.uiField5c;
                *(bhkNPCollisionObject**)(fields + 16) = aP0.spColObj.m_pObject;
                bhkNPCollisionObject* object = aP0.spColObj.m_pObject;
                if (object != nullptr)
                    _InterlockedIncrement(&object->m_uiRefCount);
                *(bhkNPCollisionObject**)(fields + 16) = object;
            }
            state += 32;
            fields += 32;
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_bhkCharacterPointCollector

// @f4 0x141e1c240  bscore/bstarrayalg.h:197
namespace ns_Find_bhkCharacterPointCollector {
struct Entry {
    char unused0[0x50];
    uint32_t id;
    char unused54[0x2C];
};

struct Array {
    Entry* data;
    void* unused8;
    uint32_t count;
};

// Returns the index of the first entry from `start` on whose id (+0x50) is the key, or -1.
int Find_bhkCharacterPointCollector(const Array* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int found = -1;
    for (uint32_t i = aiStartIndex; i < arArray->count && found == -1; ++i) {
        if (arArray->data[i].id == *arValue) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_bhkCharacterPointCollector

// @f4 0x141e1c290  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CollisionHandlerFunc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

namespace bhkCharacterPointCollector
{
    struct CollisionData
    {
        uint8_t unknown000[0x80];
    };

    class CollisionHandlerFunc
    {
    public:
        BSContainer::ForEachResult operator()(CollisionData& data);
    };
}

class BSTArray
{
public:
    BSContainer::ForEachResult ForEach(bhkCharacterPointCollector::CollisionHandlerFunc& functor);

    bhkCharacterPointCollector::CollisionData* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::ForEach(bhkCharacterPointCollector::CollisionHandlerFunc& functor)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    bhkCharacterPointCollector::CollisionData* begin = count == 0 ? 0 : data;
    bhkCharacterPointCollector::CollisionData* end = count == 0 ? 0 : data + count;
    for (bhkCharacterPointCollector::CollisionData* element = begin; element != end; ++element)
    {
        result = functor(*element);
        if (result != BSContainer::ForEachResult_Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CollisionHandlerFunc

// @f4 0x141e1c300  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_3bb9f513 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// One body of a collision result.  src: PC_PDB_2019 hknpCollisionResult::BodyInfo
struct Unknown_BodyInfo {
    uint32_t m_bodyId;
    uint16_t m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

// A collision query result.  src: PC_PDB_2019 hknpCollisionResult
struct Unknown_CollisionResult {
    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    Unknown_BodyInfo m_queryBodyInfo;
    Unknown_BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;
};

// One collected collision.  src: PC_PDB_2019 bhkCharacterPointCollector::CollisionData
struct Unknown_CollisionData {
    uint32_t eColState;
    Unknown_CollisionResult Point;
    NiPointer<bhkNPCollisionObject> spColObj;
};

// A BSTArray<NiPointer<bhkNPCollisionObject> > on the heap allocator.
class Unknown_ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef NiPointer<bhkNPCollisionObject> Item;

    void Add(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Item));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Item*>(data) + index) Item(item);
        }
    }
};

// The lambda: collects the collision object of every collision.
struct Unknown_Lambda {
    Unknown_ObjectArray& rObjects;

    BSContainer::ForEachResult operator()(const Unknown_CollisionData& data) const
    {
        rObjects.Add(data.spColObj);
        return BSContainer::kContinue;
    }
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// The 16-byte aligned heap block of a BSTArray.  src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
class Unknown_Allocator {
public:
    void* data;
    uint32_t capacity;
};

// A BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>.
class Unknown_Array : public Unknown_Allocator, public BSTArrayBase {
public:
    typedef Unknown_CollisionData Item;

    Unknown_Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = static_cast<const Item*>(data);
        }
        return Unknown_Iterator<const Item>(first);
    }
    Unknown_Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Item*>(data) + size;
        }
        return Unknown_Iterator<const Item>(last);
    }

    // Calls the lambda on every item until it asks to stop.
    // src: PC_PDB_2019 0x141e1c300 (BSTArray<bhkCharacterPointCollector::CollisionData>::ForEach<lambda>)
    BSContainer::ForEachResult BSTArray_ForEach_lambda_3bb9f513(const Unknown_Lambda& functor) const;
};

BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_3bb9f513(const Unknown_Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Item& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_3bb9f513

// @f4 0x141e1c440  bscore/BSTArray.inl:43
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_bhkCharacterPointCollector(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}

// @f4 0x141e1c580  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharacterPointCollector {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object3
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);
void BSTAlignedHeapArrayAllocatorBase_dtor(Object*);

void BSTArray_dtor_bhkCharacterPointCollector(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value6 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m70;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_bhkCharacterPointCollector

// @f4 0x141e1c6c0
namespace ns_bhkCharacterPointCollector_CollisionData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct CollisionData
{
	char pad00[0x70];
	NiRefObject* p70;
};


CollisionData* bhkCharacterPointCollector_CollisionData_scalar_deleting_dtor(CollisionData* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p70 = apThis->p70)
	{
		if (_InterlockedDecrement(&p70->m_uiRefCount) == 0)
			p70->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_bhkCharacterPointCollector_CollisionData_scalar_deleting_dtor

// @f4 0x141e1c730
namespace ns_bhkCharacterPointCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void bhkCharacterPointCollector_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* bhkCharacterPointCollector_scalar_deleting_dtor(void* p, uint32_t flags) {
    bhkCharacterPointCollector_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x3f0);
    }
    return p;
}
}   // namespace ns_bhkCharacterPointCollector_scalar_deleting_dtor

// @f4 0x141e1c780  bscore/BSTArray.inl:584
extern void BSTArray_ConstructItems_bhkCharacterPointCollector(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSize80(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_bhkCharacterPointCollector(fields, index, 1, value);
    }
    return index;
}

// @f4 0x141e1c7f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bhkCharacterPointCollector {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharacterPointCollector

// @f4 0x141e1c830  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharacterPointCollector {


class bhkCharacterPointCollector
{
public:
    // An element of the array; its fields are not identified yet.
    struct CollisionData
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
        NiPointer<NiRefObject> unk70;
        uint64_t unk78;
    };
};

// The block of a BSTArray with aligned elements.  src: PC_PDB_2019 (class name)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator : public BSTAlignedHeapArrayAllocatorBase
    {
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141e1c830
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_bhkCharacterPointCollector

// @f4 0x141e1c8b0  bscore/BSTArray.inl:1452
struct RefObj {
    virtual ~RefObj();
    virtual void DeleteThis();
    long refCount;
};

struct Elem {
    uint64_t head[14];
    RefObj* ptr;
    uint64_t tail;
    ~Elem() {
        RefObj* o = ptr;
        if (o && _InterlockedDecrement(&o->refCount) == 0) {
            o->DeleteThis();
        }
    }
};

struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t extra;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x141e1c8b0
void Arr::DestructItems(uint32_t idx, uint32_t count) {
    Elem* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem();
        ++p;
    }
}

// @f4 0x141e1c910  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_bhkCharacterPointCollector {
// A 128-byte element.
struct Item {
    char bytes[0x80];
};

// A BSTArray of 128-byte items: the heap block, then the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void BSTArray_MoveItems_bhkCharacterPointCollector(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// BSTArray<T>::MoveItems for 128-byte items: move `count` items from `srcIndex` to `destIndex`.
void ItemArray::BSTArray_MoveItems_bhkCharacterPointCollector(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    base.MoveItems(allocator.data, aiDestIndex, aiSrcIndex, aiCount, sizeof(Item));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharacterPointCollector

// @f4 0x141e1c940  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_bhkCharacterPointCollector {


// A 0x80-byte element that holds a counted reference at 0x70.
struct Element {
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
    NiPointer<NiRefObject> object;
    uint64_t unk78;
};

// An array of such elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    Element* Elements() { return static_cast<Element*>(data); }

    // Destroys `count` elements starting at index `start`.
    void DestroyItems(uint32_t start, uint32_t count)
    {
        Element* items = Elements() + start;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Element();
        }
    }

    void BSTArray_Remove_bhkCharacterPointCollector(uint32_t index, uint32_t count);
};

// Removes `count` elements starting at `index`: destroys them and closes the gap. Removing every element just
// empties the array.
void ElementArray::BSTArray_Remove_bhkCharacterPointCollector(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            DestroyItems(0, size);
            size = 0;
        }
    } else {
        DestroyItems(aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Element));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_bhkCharacterPointCollector

// @f4 0x141e1ca30  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_bhkCharacterPointCollector {
typedef uint64_t code_t(...);


void* BSTArray_Remove_bhkCharacterPointCollector(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * BSTArray_RemoveAt_bhkCharacterPointCollector(int64_t *a1,int64_t *a2,int64_t *aWhere)
{

  union { uint64_t u1; unsigned char pad_1[8]; };

    u1 = (*aWhere - *a1) >> 7;
    BSTArray_Remove_bhkCharacterPointCollector(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; return ret_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  return ret_p2;
}
}   // namespace ns_BSTArray_RemoveAt_bhkCharacterPointCollector

// @f4 0x141e1caa0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_BSTArrayIterator {
typedef uint64_t code_t(...);


void* BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_uint(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_BSTArrayIterator(int64_t *a1,int64_t *a2,int64_t *aWhere)
{

  union { uint64_t u1; unsigned char pad_1[8]; };

    u1 = (*aWhere - *a1) >> 7;
    BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_uint(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; return ret_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  return ret_p2;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_BSTArrayIterator

// @f4 0x141e1cb10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_uint {
struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CollisionData
{
    uint8_t pad0[0x70];
    NiRefObject* pntr;
    uint8_t pad78[8];
};

class CollisionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);
};

void CollisionArray::RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t rest = size - aiIndex - aiHowMany;
    uint32_t count = (rest < aiHowMany) ? rest : aiHowMany;

    CollisionData* pItem = (CollisionData*)data + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
    {
        NiRefObject* obj = pItem[i].pntr;
        if (obj)
        {
            long refs = _InterlockedDecrement(&obj->m_uiRefCount);
            if (refs == 0)
                obj->DeleteThis();
        }
    }

    MoveItems(data, aiIndex, size - count, count, 0x80);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterPointCollector_CollisionData_BSTAlignedHeapArrayAllocator_16_Allocator_uint

// @f4 0x141e1cbc0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpCollisionResult_expandOne {
struct BodyInfo
{
    uint32_t m_bodyId;
    uint16_t m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

struct hknpCollisionResult
{
    __m128 unk00;
    __m128 unk10;
    uint32_t m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t unk58;
};

struct EntryArray
{
    hknpCollisionResult* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t count);

static inline void InitSubHead(BodyInfo* sub)
{
    sub->m_bodyId = 0x7fffffff;
    sub->m_shapeKey = 0xffffffffu;
}

static inline void InitSubTail(BodyInfo* sub)
{
    sub->m_shapeMaterialId = 0xffff;
    sub->m_shapeCollisionFilterInfo = 0;
    sub->m_shapeUserData = 0;
}

hknpCollisionResult* hkArrayBase_hknpCollisionResult_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x60);

    hknpCollisionResult* entry = array->data + array->size;
    if (entry != 0)
    {
        uint64_t zero = 0;
        entry->m_fraction = 0x7f7fffee;
        entry->unk58 = zero;
        uint16_t ones = 0xffff;
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = _mm_setzero_ps();
        InitSubHead(&entry->m_queryBodyInfo);
        entry->m_queryBodyInfo.m_shapeMaterialId = ones;
        entry->m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        entry->m_queryBodyInfo.m_shapeUserData = zero;
        InitSubHead(&entry->m_hitBodyInfo);
        entry->m_hitBodyInfo.m_shapeMaterialId = ones;
        entry->m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        entry->m_hitBodyInfo.m_shapeUserData = zero;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpCollisionResult_expandOne

// @f4 0x141e1ccf0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_expandOne {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    int m20;
    uint8_t pad24[0x4];
    int m28;
    unsigned short m2c;
    uint8_t pad2e[0x2];
    unsigned int m30;
    int m34;
    void* m38;
    int m40;
    unsigned short m44;
    uint8_t pad46[0x2];
    unsigned int m48;
    int m4c;
    void* m50;
    void* m58;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void* hkArray_hknpCollisionResult_hkContainerHeapAllocator_expandOne(Object* apArg1)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x60);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96));
    if (sub != 0)
    {
        sub->m20 = 0x7f7fffee;
        (&sub->m58)[0] = 0;
        (&sub->m0)[0] = _mm_setzero_ps();
        sub->m10 = _mm_setzero_ps();
        (&sub->m28)[0] = 0x7fffffff;
        sub->m30 = 0xffffffff;
        sub->m2c = 0xffff;
        sub->m34 = 0;
        sub->m38 = 0;
        sub->m40 = 0x7fffffff;
        sub->m48 = 0xffffffff;
        sub->m44 = 0xffff;
        sub->m4c = 0;
        sub->m50 = 0;
    }
    void* value4 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96);
    apArg1->m8 = apArg1->m8 + 1;
    return value4;
}
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_expandOne

// @f4 0x142b14b50  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkCharacterPointCollector;
extern float fBS2HkScaleSC_bhkCharacterPointCollector;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterPointCollector()
{
    fBS2HkScaleSC_bhkCharacterPointCollector = 1.0f / fHk2BSScaleSC_bhkCharacterPointCollector;
}

// @f4 0x142b14b70  bshavok/bhkCharacterPointCollector.cpp:22
namespace ns_init_fCosAngleToleranceG {
extern float real_3c0efa35;
extern float fCosAngleToleranceG;
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128i hkMath_hkSse_intOne;

void init_fCosAngleToleranceG()
{
    float degValue = real_3c0efa35;
    __m128 deg = _mm_load_ss(&degValue);
    __m128 c0 = hkMath_hkSse_signMask;
    __m128 c1 = hkMath_hkSse_fourOverPi;
    __m128 c2 = hkMath_hkSse_DP1;
    __m128i magic = hkMath_hkSse_intOne;
    __m128 v0 = _mm_andnot_ps(c0, deg);
    __m128 v1 = _mm_mul_ps(c1, v0);
    __m128i q = _mm_add_epi32(_mm_cvttps_epi32(v1), magic);
    __m128 c4 = hkMath_hkSse_DP2;
    __m128i magic2 = _mm_add_epi32(magic, magic);
    __m128i part = _mm_andnot_si128(magic, q);
    __m128 c5 = hkMath_hkSse_DP3;
    __m128 f = _mm_cvtepi32_ps(part);
    __m128i part2 = _mm_sub_epi32(part, magic2);
    __m128i part3 = _mm_and_si128(part2, magic2);
    __m128i magic4 = _mm_add_epi32(magic2, magic2);
    __m128 acc0 = _mm_mul_ps(c4, f);
    __m128 acc1 = _mm_mul_ps(c5, f);
    __m128 angle = _mm_mul_ps(c2, f);
    angle = _mm_add_ps(angle, v0);
    __m128i sign = _mm_andnot_si128(part2, magic4);
    angle = _mm_add_ps(angle, acc0);
    __m128 zero = _mm_setzero_ps();
    sign = _mm_slli_epi32(sign, 29);
    angle = _mm_add_ps(angle, acc1);
    __m128i eq = _mm_cmpeq_epi32(part3, _mm_castps_si128(zero));
    __m128 mask = _mm_castsi128_ps(eq);
    __m128 sq = _mm_mul_ps(angle, angle);
    __m128 polyB = _mm_mul_ps(sq, hkMath_hkSse_floatHalf);
    __m128 polyC = _mm_mul_ps(sq, hkMath_hkSse_cosCoeff0);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_cosCoeff1);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_cosCoeff2);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_sub_ps(polyC, polyB);
    __m128 polyD = _mm_mul_ps(sq, hkMath_hkSse_sinCoeff0);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_floatOne);
    polyD = _mm_add_ps(polyD, hkMath_hkSse_sinCoeff1);
    mask = _mm_andnot_ps(mask, polyC);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_add_ps(polyD, hkMath_hkSse_sinCoeff2);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_mul_ps(polyD, angle);
    polyD = _mm_add_ps(polyD, angle);
    polyD = _mm_and_ps(polyD, _mm_castsi128_ps(eq));
    mask = _mm_or_ps(mask, polyD);
    mask = _mm_min_ps(mask, hkMath_hkSse_floatOne);
    mask = _mm_xor_ps(mask, _mm_castsi128_ps(sign));
    _mm_store_ss(&fCosAngleToleranceG, mask);
}
}   // namespace ns_init_fCosAngleToleranceG

// @f4 0x142b14cb0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkCharacterPointCollector;
extern float vBS2HkScaleSC_bhkCharacterPointCollector;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterPointCollector;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterPointCollector;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterPointCollector()
{
	vBS2HkScaleSC_bhkCharacterPointCollector = fBS2HkScaleSC_bhkCharacterPointCollector;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterPointCollector = fBS2HkScaleSC_bhkCharacterPointCollector;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterPointCollector = fBS2HkScaleSC_bhkCharacterPointCollector;
}
