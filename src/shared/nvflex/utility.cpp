// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include "shared/CountedList.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/Point3.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SortedRange.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/BSIntToType.h"
#include "shared/ScatterEntry.h"
#include "types/FlexCollisionGeometry.h"

// @f4 0x1402745e0  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1154
namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility {
// src: reasoned (Shared/NVFlex/utility.cpp): out = A * B for a 3-column matrix A (three SSE columns) and four SSE
// columns of B, each output column the combination of A's columns by B's x, y and z.

void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility(const __m128* mat, const __m128* vIn, __m128* vOut)
{
    const __m128 a0 = mat[0], a1 = mat[1], a2 = mat[2];
    const __m128 b0 = vIn[0], b1 = vIn[1], b2 = vIn[2], b3 = vIn[3];
    vOut[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xaa), a2));
    vOut[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xaa), a2));
    vOut[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xaa), a2));
    vOut[3] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0xaa), a2));
}
}   // namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility

// @f4 0x1402746e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_utility_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool utility_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_utility_lambda_3917b636_operator_call

// @f4 0x140274730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_utility_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool utility_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_utility_lambda_4b841932_operator_call

// @f4 0x140274780  shared/nvflex/utility.cpp:170
namespace ns_NVFlex_errorCallback {
extern "C" __declspec(dllimport) int __cdecl printf(const char*, ...);
extern const char str_Flex_s_s_d[];

void NVFlex_errorCallback()
{
    printf(str_Flex_s_s_d);
}
}   // namespace ns_NVFlex_errorCallback

// @f4 0x1402747a0  shared/nvflex/utility.cpp:176
namespace ns_NVFlex_expandPredictedAabb {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

namespace NVFlex {
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt);

// src: PC_PDB_2019 0x1402747a0
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt) {
  NiPoint3 hi = pos;
  NiPoint3 lo = pos;
  hi.x += vel.x > 0.0f ? vel.x * dt + pad : pad;
  hi.y += vel.y > 0.0f ? vel.y * dt + pad : pad;
  hi.z += vel.z > 0.0f ? vel.z * dt + pad : pad;
  lo.x += !(vel.x >= 0.0f) ? vel.x * dt - pad : -pad;
  lo.y += !(vel.y >= 0.0f) ? vel.y * dt - pad : -pad;
  lo.z += !(vel.z >= 0.0f) ? vel.z * dt - pad : -pad;
  float lx = Min(lower.x, lo.x);
  float ly = Min(lower.y, lo.y);
  float lz = Min(lower.z, lo.z);
  lower.x = lx;
  lower.y = ly;
  lower.z = lz;
  float ux = Max(upper.x, hi.x);
  float uy = Max(upper.y, hi.y);
  float uz = Max(upper.z, hi.z);
  upper.x = ux;
  upper.y = uy;
  upper.z = uz;
}
} // namespace NVFlex
}   // namespace ns_NVFlex_expandPredictedAabb

// @f4 0x140274b10  shared/nvflex/utility.cpp:202
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void* pPlayer_2;

extern "C" void* NVFlex_getHavokWorld()
{
    void* global = pPlayer_2;
    if (global == nullptr) {
        return nullptr;
    }
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xB8);
    if (cell == nullptr) {
        return nullptr;
    }
    void* world = TESObjectCELL_GetbhkWorld(cell);
    if (world == nullptr) {
        return nullptr;
    }
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x60);
}

// @f4 0x140279ac0  shared/nvflex/utility.cpp:534
namespace ns_NVFlex_convertSphereShape {
extern const float fHk2BSScaleSC_utility;

// src: RTTI
class hknpSphereShape
{
public:
	char pad00[0x14];
	float m_convexRadius;
};


// src: PC_PDB_2019 BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Grow()
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, this->uiAllocSize, sizeof(T));
	}

	T& operator[](uint32_t auiIndex)
	{
		return static_cast<T*>(this->pBuffer)[auiIndex];
	}
};

namespace NVFlex
{
	// src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
	class PinnedArrayAllocator
	{
	public:
		void* pBuffer;
		unsigned int uiAllocSize;
	};

	// src: PC_PDB_2019 NVFlex::CollisionObjectInfo
	struct CollisionObjectInfo
	{
		uint32_t ng;
		uint32_t ns;
		uint32_t g0;
		uint32_t s0;
		uint32_t idx;
		uint32_t bodyId;
		bool keepInCache;
		bool isStatic;
	};

	void convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags);
}

// src: PC_PDB_2019 0x140279ac0
void NVFlex::convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags)
{
	const uint32_t shapeIndex = objectInfo.s0 + objectInfo.ns++;
	const uint32_t geometryIndex = objectInfo.g0 + objectInfo.ng;

	if (!bodyIsInCache)
	{
		geometries.Grow();
		flags.Grow();
		++objectInfo.ng;

		FlexCollisionGeometry g;
		g.mSphere.mRadius =scale * shape.m_convexRadius * fHk2BSScaleSC_utility;
		geometries[geometryIndex] = g;
		flags[shapeIndex] = 0;
	}
}
}   // namespace ns_NVFlex_convertSphereShape

// @f4 0x14027a0a0  shared/nvflex/utility.cpp:1421
namespace ns_NVFlex_isEmpty_hkAabb16 {
struct hkAabb16
{
    uint16_t minimum[4];
    uint16_t maximum[4];
};

bool NVFlex_isEmpty_hkAabb16(const hkAabb16& aabb)
{
    return aabb.maximum[0] < aabb.minimum[0] ||
           aabb.maximum[1] < aabb.minimum[1] ||
           aabb.maximum[2] < aabb.minimum[2];
}
}   // namespace ns_NVFlex_isEmpty_hkAabb16

// @f4 0x14027a0d0  shared/nvflex/utility.cpp:1425
namespace ns_NVFlex_isEmpty_hkAabb {
struct hkAabb
{
    __m128 unknown000;
    __m128 unknown010;
};

bool NVFlex_isEmpty_hkAabb(const hkAabb& aabb)
{
    __m128 second = aabb.unknown010;
    __m128 first = aabb.unknown000;
    return _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0), _mm_shuffle_ps(first, first, 0))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0x55), _mm_shuffle_ps(first, first, 0x55))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0xaa), _mm_shuffle_ps(first, first, 0xaa));
}
}   // namespace ns_NVFlex_isEmpty_hkAabb

// @f4 0x14027a330  shared/nvflex/utility.cpp:1446
namespace ns_NVFlex_printInt {
struct hkAabb16 {
    uint16_t minX;
    uint16_t minY;
    uint16_t minZ;
    uint16_t m_key;
    uint16_t maxX;
    uint16_t maxY;
    uint16_t maxZ;
};

int NVFlex_printInt(const hkAabb16& a)
{
    return printf("[(%i, %i, %i), (%i, %i, %i)]",
                  a.minX, a.minY, a.minZ,
                  a.maxX, a.maxY, a.maxZ);
}
}   // namespace ns_NVFlex_printInt

// @f4 0x14027b8e0  shared/nvflex/utility.cpp:1745
extern const char str_LOD[];

const char* NVFlex_shapeString(int32_t index)
{
    switch (index)
    {
    case 0: return "CONVEX";
    case 1: return "CONVEX_POLYTOPE";
    case 2: return "SPHERE";
    case 3: return "CAPSULE";
    case 4: return "TRIANGLE";
    case 5: return "COMPRESSED_MESH";
    case 6: return "EXTERN_MESH";
    case 7: return "STATIC_COMPOUND";
    case 8: return "DYNAMIC_COMPOUND";
    case 9: return "HEIGHT_FIELD";
    case 10: return "COMPRESSED_HEIGHT_FIELD";
    case 11: return "SCALED_CONVEX";
    case 12: return "MASKED";
    case 13: return "MASKED_COMPOUND";
    case 14: return str_LOD;
    case 15: return "DUMMY";
    case 16: return "USER_0";
    case 17: return "USER_1";
    case 18: return "USER_2";
    case 19: return "USER_3";
    default: return "INVALID";
    }
}

// @f4 0x14027ba00  shared/nvflex/utility.cpp:1779
namespace ns_NVFlex_NiPoint3Max {
namespace NVFlex
{
// src: PC_PDB_2019 0x14027ba00
NiPoint3 NiPoint3Max(NiPoint3 const& a, NiPoint3 const& b)
{
    NiPoint3 result;
    result.x = a.x > b.x ? a.x : b.x;
    result.y = a.y > b.y ? a.y : b.y;
    result.z = a.z > b.z ? a.z : b.z;
    return result;
}
}
}   // namespace ns_NVFlex_NiPoint3Max

// @f4 0x14027bac0  shared/nvflex/utility.cpp:1796
namespace ns_NVFlex_NiPoint3Neg1To1 {
float BSRandom_FloatNeg1To1();

// Returns the point moved along each axis by a fresh number from the routine times `amount`.
Point3 NVFlex_NiPoint3Neg1To1(const Point3& base, float offset)
{
    Point3 result = base;
    result.x += BSRandom_FloatNeg1To1() * offset;
    result.y += BSRandom_FloatNeg1To1() * offset;
    result.z += BSRandom_FloatNeg1To1() * offset;
    return result;
}
}   // namespace ns_NVFlex_NiPoint3Neg1To1

// @f4 0x14027bb30  shared/nvflex/utility.cpp:1804
namespace ns_NVFlex_NiPoint3Neg10To10 {
extern float real_41200000;

float BSRandom_FloatNeg1To1();

struct NiPoint3 {
    Point3 position;           // 0x00

    NiPoint3* NVFlex_NiPoint3Neg10To10(const Point3* source);
};

NiPoint3* NiPoint3::NVFlex_NiPoint3Neg10To10(const Point3* offset)
{
    this->position.x = offset->x;
    this->position.y = offset->y;
    this->position.z = offset->z;
    this->position.x += BSRandom_FloatNeg1To1() * real_41200000;
    this->position.y += BSRandom_FloatNeg1To1() * real_41200000;
    this->position.z += BSRandom_FloatNeg1To1() * real_41200000;
    return this;
}
}   // namespace ns_NVFlex_NiPoint3Neg10To10

// @f4 0x14027cd90  shared/nvflex/utility.cpp:1450
namespace ns_NVFlex_printBipedPart {
// src: strings (returns the BIPED_PART enum value names P_OTHER..P_ADDONARM, NUMFILTERPARTS)
enum BIPED_PART {
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2,
    P_SPINE1 = 3,
    P_SPINE2 = 4,
    P_LUPPERARM = 5,
    P_LFOREARM = 6,
    P_LHAND = 7,
    P_LTHIGH = 8,
    P_LCALF = 9,
    P_LFOOT = 10,
    P_RUPPERARM = 11,
    P_RFOREARM = 12,
    P_RHAND = 13,
    P_RTHIGH = 14,
    P_RCALF = 15,
    P_RFOOT = 16,
    P_TAIL = 17,
    P_SHIELD = 18,
    P_QUIVER = 19,
    P_WEAPON = 20,
    P_PONYTAIL = 21,
    P_WING = 22,
    P_PACK = 23,
    P_CHAIN = 24,
    P_ADDONHEAD = 25,
    P_ADDONCHEST = 26,
    P_ADDONLEG = 27,
    P_ADDONARM = 28,
    NUMFILTERPARTS = 32
};
const char* GetBipedPartName(BIPED_PART part)
{
    switch (part) {
    case P_OTHER:
        return "P_OTHER";
    case P_HEAD:
        return "P_HEAD";
    case P_BODY:
        return "P_BODY";
    case P_SPINE1:
        return "P_SPINE1";
    case P_SPINE2:
        return "P_SPINE2";
    case P_LUPPERARM:
        return "P_LUPPERARM";
    case P_LFOREARM:
        return "P_LFOREARM";
    case P_LHAND:
        return "P_LHAND";
    case P_LTHIGH:
        return "P_LTHIGH";
    case P_LCALF:
        return "P_LCALF";
    case P_LFOOT:
        return "P_LFOOT";
    case P_RUPPERARM:
        return "P_RUPPERARM";
    case P_RFOREARM:
        return "P_RFOREARM";
    case P_RHAND:
        return "P_RHAND";
    case P_RTHIGH:
        return "P_RTHIGH";
    case P_RCALF:
        return "P_RCALF";
    case P_RFOOT:
        return "P_RFOOT";
    case P_TAIL:
        return "P_TAIL";
    case P_SHIELD:
        return "P_SHIELD";
    case P_QUIVER:
        return "P_QUIVER";
    case P_WEAPON:
        return "P_WEAPON";
    case P_PONYTAIL:
        return "P_PONYTAIL";
    case P_WING:
        return "P_WING";
    case P_PACK:
        return "P_PACK";
    case P_CHAIN:
        return "P_CHAIN";
    case P_ADDONHEAD:
        return "P_ADDONHEAD";
    case P_ADDONCHEST:
        return "P_ADDONCHEST";
    case P_ADDONLEG:
        return "P_ADDONLEG";
    case P_ADDONARM:
        return "P_ADDONARM";
    case NUMFILTERPARTS:
        return "NUMFILTERPARTS";
    default:
        return "BIPED_PART";
    }
}
}   // namespace ns_NVFlex_printBipedPart

// @f4 0x14027cf40  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* utility_lambda_1677e483_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14027cf50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_utility_lambda_1677e483_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool utility_lambda_1677e483_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_utility_lambda_1677e483_operator_call

// @f4 0x14027cfd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_utility_lambda_c6306509_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool utility_lambda_c6306509_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_utility_lambda_c6306509_operator_call

// @f4 0x14027d060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_utility_lambda_c4e2bb52_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool utility_lambda_c4e2bb52_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_utility_lambda_c4e2bb52_operator_call

// @f4 0x14027d0b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_utility_lambda_c4e2bb52_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool utility_lambda_c4e2bb52_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_utility_lambda_c4e2bb52_helper_func_cdecl

// @f4 0x14027d130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_utility_lambda_c96a1296_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool utility_lambda_c96a1296_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_utility_lambda_c96a1296_operator_call

// @f4 0x14027d150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_utility_lambda_c96a1296_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool utility_lambda_c96a1296_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_utility_lambda_c96a1296_helper_func_cdecl

// @f4 0x14027d3d0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_NVFlex {
unsigned int ArrayPartitionRecursive_NVFlex(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_NVFlex(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_NVFlex(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_NVFlex(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_NVFlex

// @f4 0x14027d460  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_NiPoint3 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC_NiPoint3(Object* aData, uint32_t aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, aData, 12, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_NiPoint3

// @f4 0x14027d490  bscore/BSCRC32.h:71

// class key unknown (no RTTI)

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<NiPoint3, 12>(NiPoint3& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 12, seed);
    return result;
}

// @f4 0x14027d4f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other)
        : x(other.x), y(other.y), z(other.z) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14027d4f0
void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ConstructItems_NiPoint3

// @f4 0x14027d6d0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_NiPoint3_uint(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 12);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14027d790  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_NVFlex {
uint32_t ArrayPartitionRecursive_NVFlex(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_NVFlex(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_NVFlex(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_NVFlex(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_NVFlex(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_NVFlex(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_NVFlex

// @f4 0x14027d9c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableKernel {
struct A {
    uint8_t pad0[0x20];
    uint64_t x;
};

void BSCRC32_GenerateCRC(void* dst, uint64_t src, uint32_t size, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(A* a, uint64_t x, uint32_t c, uint64_t d, uint64_t e, uint64_t f);
void BSTScatterTableBase_Rehash_NiPoint3_uint(A* a);

void BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableKernel(A* self, uint64_t aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t v;
    BSCRC32_GenerateCRC(&v, aKey, 0xc, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(self, self->x, n, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_NiPoint3_uint(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableKernel

// @f4 0x14027da50  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_char {
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void* allocate(int&);
 unsigned char* hkMemoryAllocator_bufAlloc_unsigned_char(int& count);
};
// Returns byte storage and the actual allocated capacity.
unsigned char* hkMemoryAllocator::hkMemoryAllocator_bufAlloc_unsigned_char(int& reqNumInOut) {
 int n=reqNumInOut; void* data=allocate(n); reqNumInOut=n; return static_cast<unsigned char*>(data);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_char

// @f4 0x14027da80  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkVector4f {
typedef __m128 Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_hkVector4f(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* hkMemoryAllocator::hkMemoryAllocator_bufAlloc_hkVector4f(int& reqNumInOut)
{
    const int stride = sizeof(Element);
    int n = reqNumInOut * stride;
    void* buffer = AllocateBufferWithSize(n);
    reqNumInOut = n / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkVector4f

// @f4 0x14027dc30  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1314
namespace ns_hkMxVectorUtil_rotateDirection_4_utility {
struct hkMxVectorf4 { __m128 m_vec[4]; };
namespace hkMxVectorUtil
{
// src: PC_PDB_2019 0x14027dc30
void rotateDirection(const hkMxVectorf4& mat, const hkMxVectorf4& vIn, hkMxVectorf4& vOut)
{
    __m128 m0 = mat.m_vec[0];
    __m128 m1 = mat.m_vec[1];
    __m128 m2 = mat.m_vec[2];
    __m128 v0 = vIn.m_vec[0];
    __m128 v1 = vIn.m_vec[1];
    __m128 v2 = vIn.m_vec[2];
    __m128 v3 = vIn.m_vec[3];
    {
        __m128 x = _mm_shuffle_ps(v0, v0, 0x00);
        __m128 y = _mm_shuffle_ps(v0, v0, 0x55);
        __m128 z = _mm_shuffle_ps(v0, v0, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[0] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v1, v1, 0x00);
        __m128 y = _mm_shuffle_ps(v1, v1, 0x55);
        __m128 z = _mm_shuffle_ps(v1, v1, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[1] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v2, v2, 0x00);
        __m128 y = _mm_shuffle_ps(v2, v2, 0x55);
        __m128 z = _mm_shuffle_ps(v2, v2, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[2] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v3, v3, 0x00);
        __m128 y = _mm_shuffle_ps(v3, v3, 0x55);
        __m128 z = _mm_shuffle_ps(v3, v3, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[3] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
}
}
}   // namespace ns_hkMxVectorUtil_rotateDirection_4_utility

// @f4 0x14027dd80  bscore/BSTArray.inl:43
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor

// @f4 0x14027dda0  bscore/BSTArray.inl:72
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_uint {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);

struct BSTArrayAllocatorFunctorVtbl {
    void* entry0;
};

extern "C" BSTArrayAllocatorFunctorVtbl BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct LocalBSTArray {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" LocalBSTArray* BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_uint(LocalBSTArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);

    void* vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    uint32_t count = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    self->size = 0;

    struct {
        void* vtable;
        LocalBSTArray* allocator;
    } functor;
    functor.vtable = vtable;
    functor.allocator = self;

    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, count, 0xc);

    if (ok && aiInitialSize != 0) {
        self->size = aiInitialSize;
    }
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_uint

// @f4 0x14027e230  Havok/common/base/math/quaternion/hkQuaternionf.inl:44
void hkQuaternionf_set(void* apThis);

void* hkQuaternionf_ctor_hkRotationf(void* apThis)
{
	hkQuaternionf_set(apThis);
	return apThis;
}

// @f4 0x14027e290  Havok/physics/physics/collide/shape/hknpShapeCollector.inl:107
namespace ns_hknpShapeCollectorWithInplaceTriangle_ctor {


class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_storage); }
    char m_storage[0xf0];
};

class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    int32_t m_size;
};

template <class T, int N> class FixedArray
{
public:
    FixedArray() : m_size(0) {}
    T m_storage[N];
    int32_t m_size;
};
class hknpShapeCollector
{
public:
    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
    {
        m_triangleShapePrototype = triangleShapePrototype;
    }
    char pad00[0x68];
    hknpTriangleShape* m_triangleShapePrototype;   // 0x68
    char pad70[8];
    hknpShapeKeyPath m_shapeKeyPath;               // 0x78
    FixedArray<uint32_t, 64> m_x80;  // 0x80, size at 0x180
    char pad184[0xc50 - 0x184];
};

class hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
public:
    hknpShapeCollectorWithInplaceTriangle();
    hknpInplaceTriangleShape m_inplaceTriangleShape;   // 0xc50
};

// src: PC_PDB_2019 0x14027e290
hknpShapeCollectorWithInplaceTriangle::hknpShapeCollectorWithInplaceTriangle()
    : hknpShapeCollector(m_inplaceTriangleShape.getTriangleShape()), m_inplaceTriangleShape(0.01f)
{
}
}   // namespace ns_hknpShapeCollectorWithInplaceTriangle_ctor

// @f4 0x14027e2d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_TriangleArray::BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor

// @f4 0x14027e350  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiPoint3_uint {
// BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint destroys one element's embedded subobject.
void BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint(void* element, void* subobject);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* ptr10;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Element* elements;
};

void BSTScatterTableBase_dtor_NiPoint3_uint(Owner* owner)
{
    Element* element = owner->elements;
    if (element)
    {
        uint32_t count = owner->count;
        if (count)
        {
            do
            {
                --count;
                if (element->ptr10)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint(element, &element->unk0c);
                    element->ptr10 = nullptr;
                }
                element = reinterpret_cast<Element*>(reinterpret_cast<char*>(element) + 0x18);
            } while (count);
        }

        Element* base = owner->elements;
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, base, false);

        owner->count = 0;
        owner->unk08 = 0;
        owner->elements = nullptr;
        owner->unk0c = 0;
        return;
    }

    owner->count = 0;
    owner->unk08 = 0;
    owner->unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiPoint3_uint

// @f4 0x14027e450  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_utility {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// Frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
hkArray<uint8_t, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(uint8_t)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_utility

// @f4 0x14027e4b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_int_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void FreeBuffer(void* buffer, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArray_int_hkContainerHeapAllocator_dtor(HavokIndexArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->FreeBuffer(array->entries, capacity * sizeof(*array->entries));
    }
    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_dtor

// @f4 0x14027e510  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 16-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Triangle
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor();

    Triangle* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Triangle));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x14027e570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkVector4f_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_dtor

// @f4 0x14027e610
namespace ns_hkGeometry_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hkBaseObject_vftable[];struct hkGeometry{void* vtable;void* field08;ArrayStorage first;ArrayStorage second;void hkGeometry_dtor();};void hkGeometry::hkGeometry_dtor(){second.release(16);first.release(16);vtable=hkBaseObject_vftable;}
}   // namespace ns_hkGeometry_dtor

// @f4 0x14027e6c0  Havok/common/base/types/geometry/hkGeometry.h:30
namespace ns_hkGeometry_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkGeometry_operator_delete(uint64_t a2);
};

void Cls::hkGeometry_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hkGeometry_operator_delete

// @f4 0x14027e8c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPoint3_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_NiPoint3_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPoint3_BSTScatterTableDefaultKVStorage

// @f4 0x14027e910
namespace ns_hkGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkGeometry : public hkReferencedObject {
public:
    virtual ~hkGeometry();
    void* hkGeometry_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hkArray<float> m_vertices;    // 10 (hkVector4f)
    hkArray<int> m_triangles;     // 20 (Triangle)
};

// unnamed: hkGeometry scalar deleting destructor
void* hkGeometry::hkGeometry_scalar_deleting_dtor(unsigned flags) {
    this->hkGeometry::~hkGeometry();
    if (flags & 1)
        hkGeometry::operator delete(this, sizeof(hkGeometry));
    return this;
}
}   // namespace ns_hkGeometry_scalar_deleting_dtor

// @f4 0x14027e970  bscore/BSTArray.inl:602
namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArray::Add(int&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(amValue);
    return index;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility

// @f4 0x14027e9d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility_2 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_int_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* aValue)
{
    return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility_2

// @f4 0x14027ea30  bscore/BSTArray.inl:616
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Add {
namespace NVFlex
{
// src: RTTI (the pinned-memory block of a BSTArray)
class PinnedArrayAllocator
{
public:
    void*    data;
    uint32_t capacity;
};
}

// src: modding community (BSTArray of 4-byte elements on pinned memory)
class LocalBSTArray : public NVFlex::PinnedArrayAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_int_NVFlex_PinnedArrayAllocator_Add();
};

// Adds one uninitialised element; returns its index (0xFFFFFFFF on failure).
uint32_t LocalBSTArray::BSTArray_int_NVFlex_PinnedArrayAllocator_Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> functor(this);
    return AddUninitialized(functor, currentCapacity, 4);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027ea70  bscore/BSTArray.inl:616
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027eab0  bscore/BSTArray.inl:616
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Add {
// src: modding community (Buffout 4 PDB)
namespace NVFlex {
// A BSTArray block in pinned memory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (like the
// heap allocator: the data at +0, the capacity at +8)
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}

// NVFlex::Quaternion  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct NVFlexQuaternion {
    NVFlexQuaternion() : first(0), second(0) {}

    uint64_t first;  // src: reasoned (16 bytes, cleared)
    uint64_t second;
};

// BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>
struct NVFlexQuaternionArray : NVFlex::PinnedArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t NVFlexQuaternionArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlexQuaternion));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlexQuaternion*>(data)[index]) NVFlexQuaternion;
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027eb10  bscore/BSTArray.inl:602
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Triangle {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array {
    Triangle* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add(Array* self, Triangle* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    Triangle* dest = reinterpret_cast<Triangle*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = amValue->unk00;
        dest->unk04 = amValue->unk04;
        dest->unk08 = amValue->unk08;
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add

// @f4 0x14027eb80  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_utility {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3Array::Add(const NiPoint3& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_utility

// @f4 0x14027ec00  bscore/BSTArray.inl:616
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027ec40  bscore/BSTArray.inl:731
namespace ns_BSTArray_int_BSTArrayHeapAllocator_AddUninitialized {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14027ec80  bscore/BSTArray.inl:731
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027ecc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FlexCollisionGeometry {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_FlexCollisionGeometry

// @f4 0x14027ed00  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027ed40  bscore/BSTArray.inl:731
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_TriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NVFlex::Triangle) */);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14027ed80  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027edc0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPoint3_BSTScatterTableDefaultKVStorage {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPoint3_BSTScatterTableDefaultKVStorage

// @f4 0x14027ee10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Clear {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_TriangleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Clear

// @f4 0x14027ee70  bscore/BSTArray.inl:1313
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems {
namespace NVFlex
{
    struct Triangle
    {
        int vertices[3];     // -1: not set

        Triangle()
        {
            vertices[0] = -1;
            vertices[1] = -1;
            vertices[2] = -1;
        }
    };
}

struct TriangleArrayData
{
    NVFlex::Triangle* items;     // 0x00
};

// Builds new triangles in place; called by the SetSize function of the triangle array when it grows.
void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(TriangleArrayData* triangles, unsigned int aiStartIndex, unsigned int aiCount)
{
    NVFlex::Triangle* triangle = triangles->items + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++triangle)
        new (triangle) NVFlex::Triangle();
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14027eee0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPoint3_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPoint3_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPoint3_uint

// @f4 0x14027ef40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_NiPoint3_uint {
void BSCRC32_GenerateCRC(uint32_t& hash, const void* data, uint32_t size, uint32_t seed) throw();   // BSCRC32::GenerateCRC

struct Entry;

struct ScatterTable
{
    bool BSTScatterTableKernel_GetAt_NiPoint3_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const NiPoint3& key, uint32_t& value) const throw();   // GetAt

    char pad00[0x20];
    Entry* entries;           // 0x20
};

class HashMap
{
public:
    bool BSTHashMapBase_GetAt_NiPoint3_uint(const NiPoint3& key, uint32_t& value) const;

    char pad00[8];
    ScatterTable table;       // 0x08
};

bool HashMap::BSTHashMapBase_GetAt_NiPoint3_uint(const NiPoint3& aKey, uint32_t& aValue) const
{
    const ScatterTable* scatter = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, &aKey, sizeof(NiPoint3), 0);
    return scatter->BSTScatterTableKernel_GetAt_NiPoint3_BSTScatterTableHeapAllocator(scatter->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_NiPoint3_uint

// @f4 0x14027f010  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiPoint3_uint {
extern "C" void BSCRC32_GenerateCRC(void* out, void* a, uint32_t b, uint32_t c);
extern "C" void BSTScatterTableKernel_GetAt_NiPoint3_BSTScatterTableHeapAllocator(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl_NiPoint3_uint(void* self, void* aKey, void* aValue)
{
    uint32_t local;
    void* saved = aKey;
    BSCRC32_GenerateCRC(&local, saved, 0xC, 0);
    BSTScatterTableKernel_GetAt_NiPoint3_BSTScatterTableHeapAllocator(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, saved, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPoint3_uint

// @f4 0x14027f080  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPoint3_uint {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPoint3_uint

// @f4 0x14027f180  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiPoint3_Hash {
void BSCRC32_GenerateCRC(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_NiPoint3_Hash(void* object, void* aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, aKey, 12, 0);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPoint3_Hash

// @f4 0x14027f1f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 12);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14027f230  bscore/BSTArray.inl:1495
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialSetup

// @f4 0x14027f3f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPoint3_uint

// @f4 0x14027f690  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiPoint3_uint {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_NiPoint3_uint
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* next;
};

struct Table_BSTScatterTableBase_Rehash_NiPoint3_uint
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* entries;
};

void BSTScatterTableKernel_SetAt_NiPoint3_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_NiPoint3_uint* table, Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* source);

void BSTScatterTableBase_Rehash_NiPoint3_uint(Table_BSTScatterTableBase_Rehash_NiPoint3_uint* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* entries = (Entry_BSTScatterTableBase_Rehash_NiPoint3_uint*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_NiPoint3_uint), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_NiPoint3_uint* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_NiPoint3_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPoint3_uint

// @f4 0x14027f7d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPoint3_BSTScatterTableHeapAllocator {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_NiPoint3_uint(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0xc, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPoint3_BSTScatterTableHeapAllocator

// @f4 0x14027f930  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableHeapAllocator {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_NiPoint3_uint(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableHeapAllocator(Owner* owner, void* aKey, void* aValue) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, aKey, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(owner, owner->field_20, value, aKey, aValue, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_NiPoint3_uint(owner);
        done = BSTScatterTableKernel_SetAt_NiPoint3_NoOpPreviousValueFunctor(owner, owner->field_20, value, aKey, aValue, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_uint_BSTScatterTableHeapAllocator

// @f4 0x14027f9c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_SetSize {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NVFlex_TriangleArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(NVFlex::Triangle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(NVFlex::Triangle) */);
        }
        if (result) {
            BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_SetSize

// @f4 0x14027fad0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Swap {
struct TripleWordEntry {
  uint32_t first;
  uint32_t second;
  uint32_t third;
};
extern void BSTArrayInternal_SwapElements(void *first, void *second, void *temporary,
                         uint32_t itemSize);
// src: reasoned swapping of two twelve-byte entries through scratch storage.
void SwapTripleWordEntries(TripleWordEntry *const *owner, uint32_t aiIndex1,
                           uint32_t aiIndex2) {
  TripleWordEntry temporary;
  BSTArrayInternal_SwapElements(*owner + aiIndex1, *owner + aiIndex2, &temporary,
                sizeof(TripleWordEntry));
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Swap

// @f4 0x14027fb10  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_NiPoint3_12_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_NiPoint3_12_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 12);
}
}   // namespace ns_BSTArrayInternal_SwapItems_NiPoint3_12_Swap

// @f4 0x14027fb30  WindowsKits/8.0/include/um/directxmathmatrix.inl:1646
namespace ns_DirectX_XMMatrixRotationAxis {
extern "C"
{
    extern const __m128 DirectX_g_XMInfinity;
    extern const __m128 DirectX_g_XMQNaN;
}

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

extern "C" void DirectX_XMMatrixRotationNormal(XMMATRIX* result, __m128 const& Normal, float Angle);

// src: PC_PDB_2019 0x14027fb30
XMMATRIX XMMatrixRotationAxis(__m128 const& Axis, float Angle)
{
    XMMATRIX result;
    __m128 axis = Axis;
    __m128 mask = DirectX_g_XMInfinity;
    __m128 sq = _mm_mul_ps(axis, axis);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    mask = _mm_cmpneq_ps(mask, sq);
    __m128 Normal = _mm_div_ps(axis, len);
    __m128 zero = _mm_setzero_ps();
    __m128 nonzero = _mm_cmpneq_ps(len, zero);
    Normal = _mm_and_ps(Normal, nonzero);
    Normal = _mm_and_ps(Normal, mask);
    mask = _mm_andnot_ps(mask, DirectX_g_XMQNaN);
    Normal = _mm_or_ps(Normal, mask);
    DirectX_XMMatrixRotationNormal(&result, Normal, Angle);
    return result;
}
}
}   // namespace ns_DirectX_XMMatrixRotationAxis

// @f4 0x14027fba0  WindowsKits/8.0/include/um/directxmathmatrix.inl:1555
namespace ns_DirectX_XMMatrixRotationNormal {
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

void XMScalarSinCos(float* pSin, float* pCos, float Value);

extern const float real_3f800000;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 0x14027fba0
XMMATRIX XMMatrixRotationNormal(const __m128& NormalAxis, float Angle)
{
    float fSinAngle;
    float fCosAngle;
    XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 C2 = _mm_set_ps1(real_3f800000 - fCosAngle);
    __m128 C1 = _mm_set_ps1(fCosAngle);
    __m128 C0 = _mm_set_ps1(fSinAngle);

    __m128 N0 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 N1 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 1, 0, 2));

    __m128 V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    __m128 R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    __m128 R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    __m128 R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0, R2);

    V0 = _mm_and_ps(R0, DirectX_g_XMMask3);

    __m128 V1 = _mm_shuffle_ps(R1, R2, 0x98);
    V1 = _mm_shuffle_ps(V1, V1, 0x39);
    __m128 V2 = _mm_shuffle_ps(R1, R2, 0x05);
    V2 = _mm_shuffle_ps(V2, V2, 0x88);

    XMMATRIX M;
    M.r[0] = _mm_shuffle_ps(V0, V1, 0x4c);
    M.r[0] = _mm_shuffle_ps(M.r[0], M.r[0], 0x78);
    M.r[1] = _mm_shuffle_ps(V0, V1, 0xed);
    M.r[1] = _mm_shuffle_ps(M.r[1], M.r[1], 0x72);
    M.r[2] = _mm_shuffle_ps(V2, V0, 0xe4);
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}
}
}   // namespace ns_DirectX_XMMatrixRotationNormal

// @f4 0x14027fc90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_utility {
struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct BufferArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_unsigned_char_clearAndDeallocate_utility(hkMemoryAllocator* allocator);
};

void BufferArray::hkArrayBase_unsigned_char_clearAndDeallocate_utility(hkMemoryAllocator* alloc)
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        alloc->FreeBuffer(data, capacity & 0x3fffffff);
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_utility

// @f4 0x14027fcf0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_int_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct IndexArray
{
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_int_clearAndDeallocate(hkMemoryAllocator* allocator);
};

void IndexArray::hkArrayBase_int_clearAndDeallocate(hkMemoryAllocator* alloc)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const uint32_t bytes = (capacity & 0x3fffffffu) * sizeof(*data);
        alloc->FreeBuffer(data, static_cast<int32_t>(bytes));
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_int_clearAndDeallocate

// @f4 0x14027fd50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkGeometry_Triangle_clearAndDeallocate {
// Empties an hkArray of 16-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Triangle
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hkGeometry_Triangle_clearAndDeallocate(hkMemoryAllocator& allocator);

    Triangle* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hkGeometry_Triangle_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        alloc.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Triangle));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_clearAndDeallocate

// @f4 0x14027fdb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVector4f_clearAndDeallocate {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.


struct hkVector4f
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void hkArrayBase_hkVector4f_clearAndDeallocate(hkMemoryAllocator* a_allocator);

	hkVector4f* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::hkArrayBase_hkVector4f_clearAndDeallocate(hkMemoryAllocator* alloc)
{
	size = 0;
	if (capacityAndFlags >= 0)
		alloc->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4f)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkVector4f_clearAndDeallocate

// @f4 0x14027fe10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_int_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_int_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_int_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_int_pushBack

// @f4 0x14027fe80  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.inl:78
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpTriangleShape_setVertices_utility {
// Sets the four vertices of a triangle shape and its four planes: the plane is the normalised
// triangle plane through the first three vertices, stored as planes 0, 2 and 3 and negated as plane 1.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Container/RelArray/hkRelArray.h and .inl (the two begin members, declared HK_FORCE_INLINE there);
// src: PDB 1.10.155 (class and member names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    __forceinline const T* begin() const { return (reinterpret_cast<const char*>(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h (assign, declared HK_FORCE_INLINE there);
// src: PDB 1.10.155 (class, base, getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const;
};


// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PC_PDB_2019 0x14027fe80 (function name and parameters)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d);
};

void hknpTriangleShape::_setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
{
    // __restrict on a local pointer is the idiom of the shipped Havok 2014.1 source (T* HK_RESTRICT name = ...); the hknp source is not shipped to cite,
    // and the bytes need it on verts: without it the function compiles to 315 bytes against 355
    hkcdVertex* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();
    hkVector4f normal;
    hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
    // Q14: the inverse length of the normal, taken before the plane's w is rewritten, kept for the bytes (the PDB lists no such local)
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
    normal.setXYZ_W(normal, -a.dot<3>(normal));
    normal.mul(invNormalLen);
    verts[0].assign(a);
    verts[1].assign(b);
    verts[2].assign(c);
    verts[3].assign(d);
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(3);
    planes[0] = normal;
    planes[1].setNeg<4>(normal);
    planes[2] = normal;
    planes[3] = normal;
}
}   // namespace ns_hknpTriangleShape_setVertices_utility
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140280270  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_utility {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate(Cls* self)
{
    uint32_t cap = self->capacity;
    self->size = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, cap & 0x3FFFFFFFU);
    }
    self->data = nullptr;
    self->capacity = 0x80000000U;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_utility

// @f4 0x1402802d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280330  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct Triangle
{
    float m_a;
    float m_b;
    float m_c;
    float m_material;
};

struct PlaneArray
{
    Triangle* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate();
};

void PlaneArray::hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Triangle)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280620  Havok/physics/physics/collide/shape/hknpShapeCollector.inl:69
namespace ns_hknpShapeCollector_prepareShape {
// Prepares the collector's triangle shape prototype from the indexed quad of vertices: sets the
// prototype's vertices and plane, copies the collector's radius, the triangle flag and the parent
// shape's user data onto it, and publishes it with its shape tag.

// src: PDB 1.10.155 (class, member and method names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return (T*)(hkUlong(this) + m_offset); }
    __forceinline const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (class, base, the assignment, assign and getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt24W(); }
};


// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and _setVertices); a private stand-in until include/ has the class
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // __forceinline: measured need; the function differs on both unit flag sets without it
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        // Restrict-qualified, as in this helper's own stand-alone copy; without it that copy differs.
        // __restrict on both pointers: the game's own stand-alone copy of this helper differs without it (measured)
        hkcdVertex* __restrict verts = m_vertices.begin();
        hkVector4f* __restrict planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);
        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(d);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};


// src: PC_PDB_2019 0x140280620 (function name and parameter)
// src: PDB 1.10.155 (struct, members and layout; the shape tag path and the padding before the shape buffer are gaps named by their offsets)
struct hknpShapeCollector
{
    void prepareShape(int index);

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    unsigned char unknown080[0x110];
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown043c[4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

void hknpShapeCollector::prepareShape(int index)
{
    if ((m_flags & 0x10) != 0)
    {
        // The shipped SDK writes restrict on local pointers of this kind; without it the text differs (528 vs 556 bytes).
        hknpTriangleShape* __restrict prototype = m_triangleShapePrototype;
        int vertexIndex = index * 4; // Q14: first vertex of the indexed quad, kept for the bytes (556 B with it, 542 B without, writing the index times four at the call; the PDB lists no such local)
        unsigned short triangleFlags = m_trianglesFlags[index]; // Q14: the indexed triangle's flags, kept for the bytes (556 B with it, 553 B without, reading the flags again at each use; the PDB lists no such local)
        prototype->_setVertices(m_vertices[vertexIndex], m_vertices[vertexIndex + 1], m_vertices[vertexIndex + 2], m_vertices[vertexIndex + 3]);
        prototype->m_flags = triangleFlags;
        prototype->m_convexRadius = m_convexRadius;
        prototype->m_userData = m_parentShape->m_userData;
        if ((triangleFlags & 0x1000) == 0)
        {
            hkcdVertex* verts = prototype->m_vertices.begin();
            verts[3] = verts[0];
        }
        m_shapeOut = prototype;
        m_shapeTagOut = m_shapeTags[index];
    }
    else
    {
        m_shapeTagOut = m_shapeTags[0];
    }
}
}   // namespace ns_hknpShapeCollector_prepareShape

// @f4 0x140280850  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_int_hkContainerHeapAllocator_pushBack {
// src: reasoned name unknown; kept as the placeholder.

class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
    template <class T>
    static void constructWithCopy(T* destination, int count, const T& value)
    {
        for (int i = 0; i < count; ++i)
            destination[i] = value;
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A Havok array of ints: data, size, capacity with flag bits.
struct IntArray {
    int* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void hkArray_int_hkContainerHeapAllocator_pushBack(const int& e);
};

// Appends one value, growing the storage when it is full.
void IntArray::hkArray_int_hkContainerHeapAllocator_pushBack(const int& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(int));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_pushBack

// @f4 0x1402808b0  Havok/physics/physics/collide/shape/hknpShapeCollector.inl:24
namespace ns_hknpShapeCollector_reset {
struct hkTransformf {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

struct hkSimdFloat32 {
    __m128 value;
};

struct hknpShapeCollector {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t m_flags;
    uint8_t unk54[4];
    uint64_t m_shapeOut;
    uint64_t unk60;
    uint64_t m_triangleShapePrototype;
    uint64_t m_parentShape;
    int32_t m_parentShapeKeyPath_m_key;
    int32_t m_parentShapeKeyPath_m_size;
    uint8_t unk80[0x100];
    int32_t m_shapeTagPath_m_size;
    uint8_t unk184[0x28c];
    uint16_t entries[1];
    void reset(const hkTransformf& source, int count);
};

extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_35_m128_f32_0;
extern uint8_t g_vectorfConstants_29_m128_f32_0;

bool hkMatrix3f_isApproximatelyEqualSimd(const hkTransformf* source, const uint8_t* param, hkSimdFloat32* local);

void hknpShapeCollector::reset(const hkTransformf& transform, int numTriangles)
{
    m_shapeOut = 0;
    (&m_parentShape)[0] = 0;
    m_parentShapeKeyPath_m_key = -1;
    m_parentShapeKeyPath_m_size = 0;

    hkSimdFloat32 local;
    hkSimdFloat32* localArg = &local;

    unk00 = transform.unk00;
    unk10 = transform.unk10;
    unk20 = transform.unk20;
    __m128 last = transform.unk30;
    const uint8_t* param = &g_vectorfConstants_29_m128_f32_0;
    unk30 = last;
    __m128 vec4 = g_vectorfConstants_3_m128_f32_0;
    m_shapeTagPath_m_size = 0;
    m_flags = 8;
    unk40 = vec4;

    __m128 localValue = g_vectorfConstants_35_m128_f32_0;
    local.value = localValue;

    if (hkMatrix3f_isApproximatelyEqualSimd(&transform, param, localArg))
    {
        m_flags |= 4;
        __m128 diff = _mm_sub_ps(transform.unk30, g_vectorfConstants_2_m128_f32_0);
        __m128 absdiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 mask = _mm_cmple_ps(absdiff, g_vectorfConstants_35_m128_f32_0);
        if ((_mm_movemask_ps(mask) & 7) == 7)
            m_flags |= 1;
    }

    uint16_t fill = 0xffff;
    for (int i = 0; i < numTriangles; ++i)
        entries[i] = fill;
}
}   // namespace ns_hknpShapeCollector_reset

// @f4 0x1429be630  bscore/bscoremath.h:47
namespace ns_init_DEG_15_utility {
extern float DEG_1_utility;
extern float real_41700000;
extern float DEG_15_utility;

void init_DEG_15_utility()
{
	DEG_15_utility = real_41700000 * DEG_1_utility;
}
}   // namespace ns_init_DEG_15_utility

// @f4 0x1429be650  bscore/bscoremath.h:44
namespace ns_init_DEG_1_utility {
extern float DEG_TO_RAD_utility;
extern float DEG_1_utility;

void init_DEG_1_utility()
{
    DEG_1_utility = DEG_TO_RAD_utility;
}
}   // namespace ns_init_DEG_1_utility

// @f4 0x1429be670  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_utility[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_utility()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_utility, 0);
}

// @f4 0x1429be680  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_utility {
extern float fHk2BSScaleSC_utility;
extern float fBS2HkScaleSC_utility;

float init_bhkConvert_fBS2HkScaleSC_utility()
{
    fBS2HkScaleSC_utility = 1.0f / fHk2BSScaleSC_utility;
    return 1.0f / fHk2BSScaleSC_utility;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_utility

// @f4 0x1429be6a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_utility {
extern float DEG_15_utility;
extern float fMaxAngleToConsiderForwardC_utility;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_utility()
{
    fMaxAngleToConsiderForwardC_utility = DEG_15_utility;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_utility

// @f4 0x1429be6c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_utility {
extern float DEG_1_utility;
extern float fSmallAngleS_utility;

void init_Movement_Constants_fSmallAngleS_utility()
{
    fSmallAngleS_utility = DEG_1_utility;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_utility

// @f4 0x1429be6e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_utility {
extern float DEG_1_utility;
extern float fSmallAngleSpeedS_utility;

void init_Movement_Constants_fSmallAngleSpeedS_utility()
{
    fSmallAngleSpeedS_utility = DEG_1_utility;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_utility

// @f4 0x1429be700  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_utility {
extern "C" float fBS2HkScaleSC_utility;
extern "C" float vBS2HkScaleSC_utility;
extern "C" float vBS2HkScaleSC_m128_f32_1_utility;
extern "C" float vBS2HkScaleSC_m128_f32_2_utility;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_utility()
{
    float v = fBS2HkScaleSC_utility;
    vBS2HkScaleSC_utility = v;
    vBS2HkScaleSC_m128_f32_1_utility = v;
    vBS2HkScaleSC_m128_f32_2_utility = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_utility

// @f4 0x1429be730  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_utility {
extern "C" float fHk2BSScaleSC_utility;
extern "C" float vHk2BSScaleSC_utility;
extern "C" float vHk2BSScaleSC_m128_f32_1_utility;
extern "C" float vHk2BSScaleSC_m128_f32_2_utility;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_utility()
{
    float v = fHk2BSScaleSC_utility;
    vHk2BSScaleSC_utility = v;
    vHk2BSScaleSC_m128_f32_1_utility = v;
    vHk2BSScaleSC_m128_f32_2_utility = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_utility

// @f4 0x142b61690
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}

// @f4 0x142b61750
namespace ns_atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char vertexToIndexMap_at_8;
void BSTScatterTableBase_dtor_NiPoint3_uint(void *object);

void atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap() { BSTScatterTableBase_dtor_NiPoint3_uint(&vertexToIndexMap_at_8); }
}   // namespace ns_atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap
