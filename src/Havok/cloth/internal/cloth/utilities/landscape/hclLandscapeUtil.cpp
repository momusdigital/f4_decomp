// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>
#include "shared/hclConstraintSet.h"

// @f4 0x141fb8170  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:545
namespace ns_hclLandscapeUtil_computeContactPlanesBegin {

template <typename T>
class hkFixedArray
{
public:
	T* m_data;
	int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
};

class hclSimClothData
{
public:
	struct ParticleData;

	struct OverridableSimulationInfo
	{
		hkVector4f m_gravity;
		float m_globalDampingPerSecond;
		float m_collisionTolerance;
	};

	hkUint8 m_pad00[0x38];
	hkArray<ParticleData> m_particleDatas;
	hkUint8 m_pad48[0xf8 - 0x48];
	hkArray<unsigned int> m_landscapeCollisionParticleIndices;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkUint8 m_pad38[0x90 - 0x38];
	hkAabb m_landscapeCollisionParticlesAabb;
};

int sortParticleAabbs(const hkAabb& particlesAabb, const hkAabb& collidablesAabb, const hkVector4f* __restrict positions, const hkVector4f* __restrict previousPositions,
	const hclSimClothData::ParticleData* particleDatas, const unsigned int* __restrict particleIndices, int numParticles, const hkSimdFloat32& tolerance, hkAabb16* __restrict aabbsOut);

class hclLandscapeUtil
{
public:
	static void computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles);
};

// Clears the contact planes and builds the sorted particle aabbs that overlap the landscape.
void hclLandscapeUtil::computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles)
{
	const int numParticles = simClothInstance->m_particlePositions.getSize();
	for (int i = 0; i < numParticles; i++)
	{
		contactPlanes[i].setZero();
	}

	if (collidablesAabb.isEmpty())
	{
		numActiveParticles = 0;
		return;
	}

	const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(simClothInstance->getSimulationInfo().m_collisionTolerance);
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	const unsigned int* indices = simClothData->m_landscapeCollisionParticleIndices.begin();
	const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
	hkAabb16* aabbs = particleAabbs.m_data;
	const hkSimdFloat32 collisionTolerance = hkSimdFloat32::convert(tolerance.m_real);
	hkAabb collidablesAabbExtended = collidablesAabb;
	collidablesAabbExtended.expandBy(tolerance);

	numActiveParticles = sortParticleAabbs(simClothInstance->m_landscapeCollisionParticlesAabb, collidablesAabbExtended,
		simClothInstance->m_particlePositions.begin(), simClothInstance->m_particlePositionsPrevious.begin(),
		particleDatas, indices, numParticles, collisionTolerance, aabbs);
}
}   // namespace ns_hclLandscapeUtil_computeContactPlanesBegin

// @f4 0x141fb8290  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:573
namespace ns_hclLandscapeUtil_computeContactPlanesAddTriangles {
// src: PC_PDB_2019, fixed buffer base and element storage
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }

protected:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    T* m_data;
    int m_size;
};

// src: PC_PDB_2019, fixed buffer allocated from the thread stack
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    // Q14: The constructor and destructor use the exception specifications needed for this cleanup.
    explicit hkLocalBuffer(int size, const char* description = nullptr) throw()
        : hkFixedArray<T>(hkAllocateStack<T>(size, description), size)
    {}
    ~hkLocalBuffer() throw()
    {
        hkDeallocateStack(this->m_data, this->m_size);
    }
};

// src: PC_PDB_2019, simulation data and the collision tolerance used here.
// Opaque members preserve the layout of fields whose types remain unresolved.
class hclSimClothData
{
public:
    struct ParticleData;

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
    };

    std::aligned_storage<0x38, 8>::type m_particleDataPrefix;
    hkArray<ParticleData> m_particleDatas;
    std::aligned_storage<0xb0, 8>::type m_particleDataSuffix;
    hkArray<unsigned int> m_landscapeCollisionParticleIndices;
    std::aligned_storage<0x18, 8>::type m_simulationInfoPrefix;
    OverridableSimulationInfo m_simulationInfo;
};

// src: PC_PDB_2019
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019
class hclCollisionTriangles
{
public:
    struct Triangle;
};

// src: PC_PDB_2019
// Q14: These calls use the exception specifications of the surrounding cleanup.
void sortTriangleAabbs(const hkAabb& particlesAabb,
                       const hclCollisionTriangles::Triangle* __restrict triangles,
                       int numTriangles, hkAabb16* __restrict aabbsOut) throw();
void collideParticlesAndTriangles(const hkVector4f* __restrict positions,
                                 const hkVector4f* __restrict previousPositions,
                                 int numParticles,
                                 hkAabb16* __restrict particleAabbs,
                                 const hclCollisionTriangles::Triangle* __restrict triangles,
                                 int numTriangles,
                                 const hkAabb16* __restrict triangleAabbs,
                                 const hkSimdFloat32& tolerance,
                                 hkVector4f* __restrict contactPlanes) throw();

class hclLandscapeUtil
{
public:
    static void computeContactPlanesAddTriangles(
        const hclSimClothInstance* __restrict simClothInstance,
        const hclCollisionTriangles::Triangle* __restrict triangles,
        int numTriangles,
        hkLocalBuffer<hkAabb16>& particleAabbs,
        int numActiveParticles,
        hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8290
void hclLandscapeUtil::computeContactPlanesAddTriangles(
    const hclSimClothInstance* __restrict simClothInstance,
    const hclCollisionTriangles::Triangle* __restrict triangles,
    int numTriangles,
    hkLocalBuffer<hkAabb16>& particleAabbs,
    int numActiveParticles,
    hkVector4f* __restrict contactPlanes)
{
    if (numTriangles == 0)
    {
        return;
    }

    const hkAabb& particlesAabb = simClothInstance->m_landscapeCollisionParticlesAabb;
    // Q14: Bind the position arrays before allocating the triangle buffer.
    const hkArray<hkVector4f>& positions = simClothInstance->m_particlePositions;
    const hkArray<hkVector4f>& previousPositions = simClothInstance->m_particlePositionsPrevious;
    const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(
        simClothInstance->m_simClothData->m_simulationInfo.m_collisionTolerance);
    hkLocalBuffer<hkAabb16> triangleAabbs(numTriangles + 4);
    sortTriangleAabbs(particlesAabb, triangles, numTriangles, triangleAabbs.begin());
    const hkVector4f* __restrict positionData = positions.begin();
    const hkVector4f* __restrict previousPositionData = previousPositions.begin();
    hkAabb16* __restrict particleAabbData = particleAabbs.begin();
    collideParticlesAndTriangles(
        positionData, previousPositionData,
        numActiveParticles, particleAabbData, triangles, numTriangles,
        triangleAabbs.begin(), radius, contactPlanes);
}
}   // namespace ns_hclLandscapeUtil_computeContactPlanesAddTriangles

// @f4 0x141fb83e0  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:592
namespace ns_hclLandscapeUtil_computeContactPlanesAddConvex {
class hkVector4f;
// Collision of cloth particles against one convex; the resulting contact
// planes are appended. Real name: hclLandscapeUtil::computeContactPlanesAddConvex // src: PDB 1.10.155

struct LandscapeCollisionData
{
    char pad0[0x134];
    float m_landscapeRadius; // 0x134
};

struct OverridableSimulationInfo
{
    char pad0[0x14];
    float m_collisionTolerance; // 0x14
};

struct hclSimClothData
{
    LandscapeCollisionData m_landscapeCollisionData;
};

struct ParticlePositions
{
    void* m_data;
};

struct hclSimClothInstance
{
    char pad0[0x10];
    hclSimClothData* m_simClothData;                    // 0x10
    ParticlePositions m_particlePositions;            // 0x18
    char pad1[8];
    ParticlePositions m_particlePositionsPrevious;    // 0x28
};

struct hclShape
{
    char pad0[0x10];
    int m_type; // 0x10
};

struct Convex
{
    hclShape* m_convex; // 0x00
};

struct ParticleAabbs
{
    void* m_data; // 0x00
};

struct SimdFloat
{
    __m128 m_real;
};

extern "C"
{
    const OverridableSimulationInfo* hclSimClothInstance_getSimulationInfo(const hclSimClothInstance* instance); // getSimulationInfo
    void collideParticlesAndConvex_hclSphereShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclCapsuleShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclTaperedCapsuleShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclConvexHeightFieldShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclConvexGeometryShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclConvexPlanesShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_hclPlaneShape(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
}

void hclLandscapeUtil_computeContactPlanesAddConvex(const hclSimClothInstance* simClothInstance, const Convex* convex, const ParticleAabbs* particleAabbs, int numActiveParticles, hkVector4f* contactPlanes)
{
    if (convex == nullptr)
        return;

    SimdFloat radius;
    radius.m_real = _mm_set1_ps(simClothInstance->m_simClothData->m_landscapeCollisionData.m_landscapeRadius);

    const OverridableSimulationInfo* info = hclSimClothInstance_getSimulationInfo(simClothInstance);

    void* positions = simClothInstance->m_particlePositions.m_data;
    void* previousPositions = simClothInstance->m_particlePositionsPrevious.m_data;

    SimdFloat collisionTolerance;
    collisionTolerance.m_real = _mm_set1_ps(info->m_collisionTolerance);

    const hclShape* shape = convex->m_convex;

    switch (shape->m_type)
    {
    case 0: // hclSphereShape
        collideParticlesAndConvex_hclSphereShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 2: // hclCapsuleShape
        collideParticlesAndConvex_hclCapsuleShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 3: // hclTaperedCapsuleShape
        collideParticlesAndConvex_hclTaperedCapsuleShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 5: // hclConvexHeightFieldShape
        collideParticlesAndConvex_hclConvexHeightFieldShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 9: // hclConvexGeometryShape
        collideParticlesAndConvex_hclConvexGeometryShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 11: // hclConvexPlanesShape
        collideParticlesAndConvex_hclConvexPlanesShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    case 1: // hclPlaneShape
        collideParticlesAndConvex_hclPlaneShape(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &collisionTolerance, contactPlanes);
        break;
    default:
        break;
    }
}
}   // namespace ns_hclLandscapeUtil_computeContactPlanesAddConvex

// @f4 0x141fb8620  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:662
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

static inline void Help_1(__int64& v1012, __int64& v1008, __int64& a1)
{
    v1012 = (__int64)(v1008 - (__int64)(a1));
}

void hclLandscapeUtil_computeContactPlanesEnd(__int64 simClothInstance, __int64 contactPlanes)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __int64 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 v1028;
    __m128 v1029;
    __m128 v1030;
    __m128 v1031;
    __m128 v1032;
    __m128 v1033;
    __m128 v1034;
    __m128 v1035;
    __m128 v1036;
    __m128 v1037;
    __m128 v1038;
    __m128 v1039;
    __m128 v1040;
    __m128 v1041;
    __m128 v1042;
    __m128 v1043;
    __m128 v1044;
    __m128 v1045;
    __m128 v1046;
    __m128 v1047;
    __m128 v1048;
    __m128 v1049;
    __m128 v1050;
    __m128 v1051;
    __m128 v1052;
    __m128 v1053;
    __m128 v1054;
    __m128 v1055;
    __m128 v1056;
    __m128 v1057;
    __m128 v1058;
    __m128 v1059;
    __m128 v1060;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(simClothInstance)) + 16));
    v1007 = (__int64)(*(int*)((char*)((__int64)(simClothInstance)) + 32));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(simClothInstance)) + 24));
    v1009 = (float)(*(float*)((char*)(v1006) + 308));
    t5001 = _mm_set1_ps(v1009);
    v1010 = (__m128)(t5001);
    if (v1007 > (__int64)0) {
        v1011 = _mm_setzero_ps();
        {
            __int64& v1012_in1 = v1012;
            __int64& v1008_in1 = v1008;
            __int64& a1_in1 = contactPlanes;
            v1012_in1 = (__int64)(v1008_in1 - (__int64)(a1_in1));
        }
        v1013 = hkMath_hkSse_floatHalf;
        v1014 = hkMath_hkSse_floatThree;
        do {
            v1015 = (__m128)(*(__m128*)((char*)((__int64)(contactPlanes))));
            v1016 = (__m128)(v1011);
            v1017 = (__m128)(v1015);
            v1018 = _mm_mul_ps(v1015, v1017);
            v1019 = (__m128)(v1018);
            v1020 = (__m128)(v1018);
            v1021 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1022 = _mm_shuffle_ps(v1019, v1018, (int)85);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1022, v1021);
            v1025 = _mm_add_ps(v1024, v1023);
            v1026 = (__m128)(v1014);
            v1027 = _mm_sub_ps(v1016, v1025);
            v1028 = _mm_rsqrt_ps(v1025);
            v1029 = (__m128)(v1025);
            v1030 = _mm_cmple_ps(v1029, v1011);
            v1031 = _mm_cmplt_ps(v1027, v1011);
            v1032 = (__m128)(v1028);
            v1033 = _mm_mul_ps(v1032, v1025);
            v1034 = _mm_mul_ps(v1033, v1028);
            v1035 = _mm_mul_ps(v1028, v1013);
            v1006 = _mm_movemask_ps(v1031);
            v1036 = _mm_sub_ps(v1026, v1034);
            v1037 = (__m128)(v1031);
            v1038 = _mm_mul_ps(v1036, v1035);
            v1039 = _mm_andnot_ps(v1037, v1015);
            v1040 = _mm_andnot_ps(v1030, v1038);
            v1041 = _mm_mul_ps(v1040, v1015);
            v1042 = _mm_and_ps(v1041, v1031);
            v1043 = _mm_or_ps(v1042, v1039);
            if ((unsigned int)(v1006) != (unsigned int)0) {
                v1044 = (__m128)(*(__m128*)((char*)(v1012) + (__int64)(contactPlanes)));
                v1045 = _mm_mul_ps(v1044, v1043);
                v1046 = (__m128)(v1045);
                v1047 = _mm_unpackhi_ps(v1046, v1043);
                v1048 = _mm_shuffle_ps(v1045, v1047, (int)196);
                v1049 = (__m128)(v1048);
                v1050 = _mm_shuffle_ps(v1049, v1048, (int)78);
                v1051 = _mm_add_ps(v1050, v1048);
                v1052 = (__m128)(v1051);
                v1053 = _mm_shuffle_ps(v1052, v1051, (int)177);
                v1054 = _mm_add_ps(v1053, v1051);
                v1055 = (__m128)(v1011);
                v1056 = _mm_add_ps(v1054, v1010);
                v1057 = _mm_sub_ps(v1055, v1056);
                v1058 = (__m128)(v1043);
                v1059 = _mm_unpackhi_ps(v1058, v1057);
                v1060 = _mm_shuffle_ps(v1043, v1059, (int)196);
                *(__m128*)((char*)((__int64)(contactPlanes))) = (__m128)(v1060);
            }
            contactPlanes = (__int64)((__int64)(contactPlanes) + (__int64)16);
            v1007 = (__int64)(v1007 - (__int64)1);
        } while (v1007 != (__int64)0);
        (__int64)(v1006);
    }
}

// @f4 0x141fb8810  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:351
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSetMx {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

class hclSimClothData;
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
};


class hclStandardLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_restLengths[16];
        hkReal m_stiffnessesA[16];
        hkReal m_stiffnessesB[16];
        hkUint16 m_particlesA[16];
        hkUint16 m_particlesB[16];
    };
    struct Single
    {
        hkReal m_restLength;
        hkReal m_stiffnessA;
        hkReal m_stiffnessB;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
    };
    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
};

class hclLandscapeUtil
{
public:
    static void releaseStuckParticles(const hclSimClothInstance* __restrict simClothInstance,
        const hclStandardLinkConstraintSetMx* constraintSet, hkSimdFloat32Parameter stretchFactorSquared,
        hkVector4f* __restrict contactPlanes);
};

extern const hkVector4f zeroVector_hclLandscapeUtil;

// Q14: four links of a batch, as the Mx solvers process them; the parameter order (particlesA, positions,
// particlesB) decides the scheduling and spill slots of the batch loop
inline void findStretchedLinks(const hkUint16* particlesA, const hkVector4f* positions, const hkUint16* particlesB, const hkReal* restLengths, hkSimdFloat32Parameter stretchFactorSquared, hkVector4fComparison& stretchedOut)
{
    const hkVector4f& positionA0 = positions[particlesA[0]]; const hkVector4f& positionB0 = positions[particlesB[0]];
    const hkVector4f& positionA1 = positions[particlesA[1]]; const hkVector4f& positionB1 = positions[particlesB[1]];
    const hkVector4f& positionA2 = positions[particlesA[2]]; const hkVector4f& positionB2 = positions[particlesB[2]];
    const hkVector4f& positionA3 = positions[particlesA[3]]; const hkVector4f& positionB3 = positions[particlesB[3]];
    hkVector4f delta0; delta0.setSub(positionB0, positionA0);
    hkVector4f delta1; delta1.setSub(positionB1, positionA1);
    hkVector4f delta2; delta2.setSub(positionB2, positionA2);
    hkVector4f delta3; delta3.setSub(positionB3, positionA3);
    hkVector4f lengthsSquared;
    hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, lengthsSquared);
    hkVector4f maxLengthsSquared;
    maxLengthsSquared.load<4,HK_IO_NATIVE_ALIGNED>(restLengths);
    maxLengthsSquared.mul(maxLengthsSquared);
    maxLengthsSquared.mul(stretchFactorSquared);
    stretchedOut = lengthsSquared.greater(maxLengthsSquared);
}

// Q14: clears the contact planes of the stretched links among four
inline void releaseLinks(const hkUint16* particlesA, const hkUint16* particlesB,
    hkVector4fComparisonParameter stretched, hkVector4f* contactPlanes)
{
    const int mask = stretched.getMask();
    if (mask)
    {
        if (mask & 1) { contactPlanes[particlesA[0]].setZero(); contactPlanes[particlesB[0]].setZero(); }
        if (mask & 2) { contactPlanes[particlesA[1]].setZero(); contactPlanes[particlesB[1]].setZero(); }
        if (mask & 4) { contactPlanes[particlesA[2]].setZero(); contactPlanes[particlesB[2]].setZero(); }
        if (mask & 8) { contactPlanes[particlesA[3]].setZero(); contactPlanes[particlesB[3]].setZero(); }
    }
}

// src: PC_PDB_2019 0x141fb8810
void hclLandscapeUtil::releaseStuckParticles(const hclSimClothInstance* __restrict simClothInstance,
    const hclStandardLinkConstraintSetMx* constraintSet, hkSimdFloat32Parameter stretchFactorSquared,
    hkVector4f* __restrict contactPlanes)
{
    const hkVector4f* positions = simClothInstance->m_particlePositions.begin();

    const int numBatches = constraintSet->m_batches.getSize();
    const hclStandardLinkConstraintSetMx::Batch* batch = constraintSet->m_batches.begin();
    for (int b = 0; b < numBatches; b++, batch++)
    {
        const hkUint16* particlesB = batch->m_particlesB;
        const hkUint16* particlesA = batch->m_particlesA;
        const hkReal* restLengths = batch->m_restLengths;
        hkVector4fComparison stretched0; findStretchedLinks(particlesA + 0, positions, particlesB + 0, restLengths + 0, stretchFactorSquared, stretched0);
        hkVector4fComparison stretched1; findStretchedLinks(particlesA + 4, positions, particlesB + 4, restLengths + 4, stretchFactorSquared, stretched1);
        hkVector4fComparison stretched2; findStretchedLinks(particlesA + 8, positions, particlesB + 8, restLengths + 8, stretchFactorSquared, stretched2);
        hkVector4fComparison stretched3; findStretchedLinks(particlesA + 12, positions, particlesB + 12, restLengths + 12, stretchFactorSquared, stretched3);
        hkVector4fComparison stretched01; stretched01.setOr(stretched1, stretched0);
        hkVector4fComparison stretched23; stretched23.setOr(stretched3, stretched2);
        hkVector4fComparison anyStretched; anyStretched.setOr(stretched23, stretched01);
        if (anyStretched.anyIsSet())
        {
            releaseLinks(particlesA + 0, particlesB + 0, stretched0, contactPlanes);
            releaseLinks(particlesA + 4, particlesB + 4, stretched1, contactPlanes);
            releaseLinks(particlesA + 8, particlesB + 8, stretched2, contactPlanes);
            releaseLinks(particlesA + 12, particlesB + 12, stretched3, contactPlanes);
        }
    }

    const int numSingles = constraintSet->m_singles.getSize();
    const hclStandardLinkConstraintSetMx::Single* single = constraintSet->m_singles.begin();
    for (int s = 0; s < numSingles; s++, single++)
    {
        // Q14: copy then in-place sub (not setSub) gives the original's vector registers
        hkVector4f delta = positions[single->m_particleB]; delta.sub(positions[single->m_particleA]);
        hkVector4f lengthSquared; lengthSquared.setAll(delta.lengthSquared<3>());
        hkVector4f maxLengthSquared; maxLengthSquared.setAll(single->m_restLength * single->m_restLength);
        maxLengthSquared.mul(stretchFactorSquared);
        const hkVector4fComparison stretched = lengthSquared.greater(maxLengthSquared);
        hkVector4f& planeA = contactPlanes[single->m_particleA];
        hkVector4f& planeB = contactPlanes[single->m_particleB];
        planeA.setSelect(stretched, zeroVector_hclLandscapeUtil, planeA);
        planeB.setSelect(stretched, zeroVector_hclLandscapeUtil, planeB);
    }
}
}   // namespace ns_hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSetMx
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141fb9460  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:439
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_pointTriangleDistance_VectorCode {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f clampVector;
extern const hkVector4f maxVector;
extern const hkSimdFloat32 maxLength;

struct _TriangleCache
{
	hkVector4f m_e01;
	hkVector4f m_e02;
	hkVector4f m_e12;
	hkVector4f m_normal;
	hkVector4f m_lengths;
	hkVector4f m_b0;
	hkVector4f m_b1;
	hkVector4f m_b2;
};

// src: PC_PDB_2019 0x141fb9460
void pointTriangleDistance_VectorCode(const hkVector4f& pos, const hkVector4f* __restrict v, const _TriangleCache& cache,
	hkVector4f& normalDists, hkVector4f& posAndDistanceOut)
{
	const hkVector4f v0 = v[0];
	hkVector4f d0; d0.setSub(pos, v0);
	hkVector4f d1; d1.setSub(pos, v[1]);

	hkVector4fUtil::dot3_4vs4(cache.m_e01, d0, cache.m_e02, d0, cache.m_e12, d1, cache.m_normal, d0, normalDists);

	hkVector4f sideDists;
	hkVector4fUtil::dot3_3vs3(cache.m_b0, d0, cache.m_b1, d0, cache.m_b2, d1, sideDists);
	sideDists.zeroComponent<3>();

	hkVector4f maxParams; maxParams.setXYZ_W(cache.m_lengths, maxLength);
	hkVector4f params; params.setMax(normalDists, clampVector);
	params.setMin(params, maxParams);

	hkVector4f p0; p0.setAddMul(v0, cache.m_e01, params.getComponent<0>());
	hkVector4f p1; p1.setAddMul(v0, cache.m_e02, params.getComponent<1>());
	hkVector4f p2; p2.setAddMul(v[1], cache.m_e12, params.getComponent<2>());
	hkVector4f p3; p3.setSubMul(pos, cache.m_normal, params.getComponent<3>());

	hkVector4f e0; e0.setSub(p0, pos);
	hkVector4f e1; e1.setSub(p1, pos);
	hkVector4f e2; e2.setSub(p2, pos);
	hkVector4f e3; e3.setSub(p3, pos);
	hkVector4f distances;
	hkVector4fUtil::dot3_4vs4(e0, e0, e1, e1, e2, e2, e3, e3, distances);

	hkVector4f dist0; dist0.setBroadcast<0>(distances);
	hkVector4f dist1; dist1.setBroadcast<1>(distances);
	hkVector4f dist2; dist2.setBroadcast<2>(distances);
	hkVector4f dist3; dist3.setBroadcast<3>(distances);

	p3.setW(dist3);
	const hkVector4fComparison inside = sideDists.horizontalMax<4>().lessEqualZero();
	// Q14: match Havok select mask/register reuse
	dist3.m_quad = _mm_or_ps(_mm_and_ps(dist3.m_quad, inside.m_mask), _mm_andnot_ps(inside.m_mask, maxVector.m_quad));

	const hkVector4fComparison use0 = dist0.less(dist1);
	const hkVector4fComparison use2 = dist2.less(dist3);
	hkVector4f best01; best01.m_quad = _mm_or_ps(_mm_andnot_ps(use0.m_mask, dist1.m_quad), _mm_and_ps(use0.m_mask, dist0.m_quad));
	const __m128& mask2 = use2.m_mask;
	const __m128& val2 = dist2.m_quad;
	const __m128& val3 = dist3.m_quad;
	hkVector4f best23; best23.m_quad = hkVector4_AdvancedInterface::quadSelect(mask2, val2, val3);
	const hkVector4fComparison use01 = best01.less(best23);

	p0.setW(dist0);
	p1.setW(dist1);
	p2.setW(dist2);
	hkVector4f r01; r01.setSelect(use0, p0, p1);
	hkVector4f r23; r23.setSelect(use2, p2, p3);
	posAndDistanceOut.setSelect(use01, r01, r23);
}
}   // namespace ns_pointTriangleDistance_VectorCode
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fb9730  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:498
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndTriangles {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCollisionTriangles {
public:
    struct Triangle {
        hkVector4f m_a, m_b, m_c;
    };
};

extern const hkSimdFloat32 xmm_38d1b71738d1b71738d1b71738d1b717, g_vectorfConstants_4_m128_f32_0, g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f clampVector;
extern const hkSimdFloat32 maxLength, maxVector;
extern const float real_4b38aa3b, real_4e7ddeae;

class ParticleTriangleIterator {
    int m_flipped;
    const hkAabb16 *__restrict m_current, *__restrict m_other;
    const hkAabb16 *__restrict m_particles, *__restrict m_triangles;
    int m_numParticles, m_numTriangles;

    static __forceinline unsigned yz(const unsigned short *bounds) {
        return *reinterpret_cast<const unsigned *>(&bounds[1]);
    }

    __forceinline void selectRange() {
        m_flipped = m_particles->m_min[0] > m_triangles->m_min[0];
        if (m_flipped) {
            m_current = m_triangles;
            m_other = m_particles;
        } else {
            m_current = m_particles;
            m_other = m_triangles;
        }
    }

    __forceinline void findOverlap() {
        const hkAabb16 *other = m_other;
        const hkAabb16 *current = m_current;
        int flipped = m_flipped;
        do {
            while (other->m_min[0] < current->m_max[0]) {
                unsigned lower = yz(other->m_max) - yz(current->m_min);
                unsigned upper = yz(current->m_max) - yz(other->m_min);
                if (!((upper | lower) & 0x80008000u)) {
                    m_current = current;
                    m_other = other;
                    m_flipped = flipped;
                    return;
                }
                ++other;
            }
            ++(flipped ? m_triangles : m_particles);
            --(flipped ? m_numTriangles : m_numParticles);
            flipped = m_particles->m_min[0] > m_triangles->m_min[0];
            if (flipped) {
                current = m_triangles;
                other = m_particles;
            } else {
                current = m_particles;
                other = m_triangles;
            }
        } while (isValid());
    }

public:
    __forceinline ParticleTriangleIterator(const hkAabb16 *particles, int numParticles,
                                            const hkAabb16 *triangles, int numTriangles)
        : m_particles(particles), m_triangles(triangles),
          m_numParticles(numParticles), m_numTriangles(numTriangles) {
        selectRange();
        findOverlap();
    }

    __forceinline bool isValid() const { return m_numParticles > 0 && m_numTriangles > 0; }
    __forceinline void next() {
        ++m_other;
        findOverlap();
    }
    __forceinline void getKeys(unsigned &particle, unsigned &triangle) const {
        const hkAabb16 *p, *t;
        if (m_flipped) {
            p = m_other;
            t = m_triangles;
        } else {
            p = m_particles;
            t = m_other;
        }
        triangle = t->m_key;
        particle = p->m_key;
    }
};

static __forceinline float contactWeight(float exponent) {
    union { int bits; float weight; } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * real_4b38aa3b + real_4e7ddeae);
    return result.weight;
}

struct TriangleCache {
    unsigned lastTriangle;
    hkVector4f ab, ac, bc, normal, sideAB, sideAC, sideBC, lengths;
    hkSimdFloat32 areaWeight;
    __forceinline TriangleCache() : lastTriangle(~0u) {
        ab.setZero();
        ac.setZero();
        bc.setZero();
        normal.setZero();
        lengths.setZero();
        sideAB.setZero();
        sideAC.setZero();
        sideBC.setZero();
        areaWeight = g_vectorfConstants_3_m128_f32_0;
    }
    __forceinline void update(const hclCollisionTriangles::Triangle &triangle, unsigned triangleIndex,
                  const hkSimdFloat32 &areaLimit, const hkSimdFloat32 &invAreaLimit) {
        if (lastTriangle != triangleIndex) {
            ab.setSub(triangle.m_b, triangle.m_a);
            ac.setSub(triangle.m_c, triangle.m_a);
            bc.setSub(triangle.m_c, triangle.m_b);
            normal.setCross(ab, bc);
            hkVector4f squared, inverse;
            hkVector4Util::dot3_4vs4(ab, ab, ac, ac, bc, bc, normal, normal, squared);
            inverse.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(squared);
            lengths.setMul(squared, inverse);
            ab.mul(inverse.getComponent<0>());
            ac.mul(inverse.getComponent<1>());
            bc.mul(inverse.getComponent<2>());
            normal.mul(inverse.getComponent<3>());
            sideAB.setCross(ab, normal);
            sideAC.setCross(normal, ac);
            sideBC.setCross(bc, normal);
            areaWeight.setMin(lengths.getComponent<3>(), areaLimit);
            areaWeight.mul(invAreaLimit);
            lastTriangle = triangleIndex;
        }
    }
};

// src: PC_PDB_2019 0x141fb9730
void collideParticlesAndTriangles(const hkVector4f *__restrict particlePositions,
    const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
    hkAabb16 *__restrict particleAabbs, const hclCollisionTriangles::Triangle *__restrict triangles,
    int numTriangles, const hkAabb16 *__restrict triangleAabbs, const hkSimdFloat32 &radius,
    hkVector4f *__restrict contactPlanes) {
    const hkSimdFloat32 radiusSq = radius * radius + xmm_38d1b71738d1b71738d1b71738d1b717;
    const hkSimdFloat32 areaLimit = radiusSq * g_vectorfConstants_4_m128_f32_0;
    hkSimdFloat32 invAreaLimit;
    invAreaLimit.setReciprocal(areaLimit);
    const hkSimdFloat32 scale = -g_vectorfConstants_4_m128_f32_0 / radiusSq;
    TriangleCache cache;
    ParticleTriangleIterator iter(particleAabbs, numActiveParticles, triangleAabbs, numTriangles);
    for (; iter.isValid(); iter.next()) {
        unsigned particleIndex, triangleIndex;
        iter.getKeys(particleIndex, triangleIndex);
        const hclCollisionTriangles::Triangle triangle = triangles[triangleIndex];
        cache.update(triangle, triangleIndex, areaLimit, invAreaLimit);
        const hkVector4f &position = particlePositions[particleIndex];
        hkVector4f fromA, fromB, projection, sides;
        fromA.setSub(position, triangle.m_a);
        fromB.setSub(position, triangle.m_b);
        hkVector4Util::dot3_4vs4(cache.ab, fromA, cache.ac, fromA, cache.bc, fromB, cache.normal, fromA, projection);
        hkVector4Util::dot3_3vs3(cache.sideAB, fromA, cache.sideAC, fromA, cache.sideBC, fromB, sides);
        sides.setXYZ_0(sides);
        hkVector4f upper, clamped;
        upper.setXYZ_W(cache.lengths, maxLength);
        clamped.setMax(projection, clampVector);
        clamped.setMin(clamped, upper);
        hkVector4f onAB, onAC, onBC, onFace;
        onAB.setAddMul(triangle.m_a, cache.ab, clamped.getComponent<0>());
        onAC.setAddMul(triangle.m_a, cache.ac, clamped.getComponent<1>());
        onBC.setAddMul(triangle.m_b, cache.bc, clamped.getComponent<2>());
        onFace.setSubMul(position, cache.normal, clamped.getComponent<3>());

        hkVector4f dAB, dAC, dBC, dFace, distances;
        dAB.setSub(onAB, position);
        dAC.setSub(onAC, position);
        dBC.setSub(onBC, position);
        dFace.setSub(onFace, position);
        hkVector4Util::dot3_4vs4(dAB, dAB, dAC, dAC, dBC, dBC, dFace, dFace, distances);
        const hkSimdFloat32 distAB = distances.getComponent<0>();
        const hkSimdFloat32 distAC = distances.getComponent<1>();
        const hkSimdFloat32 distBC = distances.getComponent<2>();
        hkSimdFloat32 distFace;
        distFace = distances.getComponent<3>();
        onAB.setW(distAB);
        onAC.setW(distAC);
        onBC.setW(distBC);
        onFace.setW(distFace);
        distFace.setSelect(sides.horizontalMax<4>().lessEqualZero(), distFace, maxVector);
        const hkVector4fComparison first = distAB.less(distAC);
        const hkVector4fComparison second = distBC.less(distFace);
        hkSimdFloat32 firstDistance, secondDistance;
        firstDistance.setSelect(first, distAB, distAC);
        secondDistance.setSelect(second, distBC, distFace);
        hkVector4f firstPoint, secondPoint, closest;
        firstPoint.setSelect(first, onAB, onAC);
        secondPoint.setSelect(second, onBC, onFace);
        closest.setSelect(firstDistance.less(secondDistance), firstPoint, secondPoint);
        const float contribution = contactWeight((closest.getComponent<3>() * scale).getReal());
        hkVector4f plane;
        plane.setXYZ_W(cache.normal, -projection.getComponent<3>());
        hkSimdFloat32 weight;
        weight.load<1>(&contribution);
        contactPlanes[particleIndex].addMul(plane, weight * cache.areaWeight);
    }
}
}   // namespace ns_collideParticlesAndTriangles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbaf80  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexHeightFieldShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};

class hclConvexHeightFieldShape : public hclShape {
  public:
    hclConvexHeightFieldShape *createTransformedShape(const hkTransformf &,
                                                      hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const unsigned short *const,
                          hkVector4f *const, hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
                         hkVector4f &, hkSimdFloat32 &) const;
};

class hclCollisionConvexes {
  public:
    struct Convex {
        const hclShape *m_convex;
        hkTransformf m_transform;
    };
};

extern const hkSimdFloat32 xmm_38d1b71738d1b71738d1b71738d1b717;

static __forceinline float contactWeight(float exponent) {
    union {
        int bits;
        float weight;
    } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * 12102203.0f + 1064807296.0f);
    return result.weight;
}

static __forceinline hkSimdFloat32 broadcastWeight(float exponent) {
    hkSimdFloat32 weight;
    const float f = contactWeight(exponent);
    weight.m_real = _mm_set1_ps(f);
    return weight;
}

// src: PC_PDB_2019 0x141fbaf80
template <class Shape>
void collideParticlesAndConvex(const hkVector4f *__restrict particlePositions,
                               const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
                               hkAabb16 *__restrict particleAabbs, const hclCollisionConvexes::Convex *convex,
                               const hkSimdFloat32 &radius, const hkSimdFloat32 &collisionTolerance,
                               hkVector4f *__restrict contactPlanes) {
    hclShape::hclShapeBufferStorage buffer;
    const hkSimdFloat32 scale =
        -hkSimdFloat32::getConstant<HK_QUADREAL_2>() / (radius * radius + xmm_38d1b71738d1b71738d1b71738d1b717);
    const Shape *shape =
        static_cast<const Shape *>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);
    const int groupEnd = numActiveParticles - numActiveParticles % 4;
    int i = 0;
    for (; i < groupEnd; i += 4) {
        unsigned short particleIndex[4];
        hkVector4f dists, tolerance;
        hkMxVectorf<4> curs;
        hkMxVectorf<4> poss;
        hkMxVectorf<4> normals;
        particleIndex[0] = particleAabbs[i + 0].m_key;
        particleIndex[1] = particleAabbs[i + 1].m_key;
        particleIndex[2] = particleAabbs[i + 2].m_key;
        particleIndex[3] = particleAabbs[i + 3].m_key;
        curs.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
        hkMxSinglef<4> zero;
        zero.setZero();
        curs.setW(zero);
        poss = curs;
        normals.m_vec.v[0].setZero();
        normals.m_vec.v[1].setZero();
        normals.m_vec.v[2].setZero();
        normals.m_vec.v[3].setZero();
        tolerance.setAll(collisionTolerance);
        shape->getClosestPoint4(curs.m_vec.v, tolerance, particleIndex, poss.m_vec.v, normals.m_vec.v, dists);
        dists.mul(dists);
        dists.mul(scale);
        hkMxRealf<4> weights;
        weights.setReal<0>(broadcastWeight(dists.getComponent<0>().getReal()));
        weights.setReal<1>(broadcastWeight(dists.getComponent<1>().getReal()));
        weights.setReal<2>(broadcastWeight(dists.getComponent<2>().getReal()));
        weights.setReal<3>(broadcastWeight(dists.getComponent<3>().getReal()));
        hkMxVectorf<4> offsets;
        hkVector4f depths;
        offsets.setSub(poss, curs);
        hkVector4Util::dot3_4vs4(offsets.getVector<0>(), normals.getVector<0>(), offsets.getVector<1>(),
                                 normals.getVector<1>(), offsets.getVector<2>(), normals.getVector<2>(),
                                 offsets.getVector<3>(), normals.getVector<3>(), depths);
        hkMxRealf<4> planeDists;
        planeDists.setBroadcast(depths);
        normals.setW(planeDists);

        normals.m_vec.v[0].mul(weights.getReal<0>());
        hkVector4f &plane0 = contactPlanes[particleIndex[0]];
        normals.m_vec.v[1].mul(weights.getReal<1>());
        normals.m_vec.v[2].mul(weights.getReal<2>());
        normals.m_vec.v[3].mul(weights.getReal<3>());
        plane0.add(normals.getVector<0>());
        contactPlanes[particleIndex[1]].add(normals.getVector<1>());
        contactPlanes[particleIndex[2]].add(normals.getVector<2>());
        contactPlanes[particleIndex[3]].add(normals.getVector<3>());
    }
    for (i = groupEnd; i < numActiveParticles; ++i) {
        unsigned short particleIndex = particleAabbs[i].m_key;
        hkSimdFloat32 dist;
        hkVector4f cur;
        const hkVector4f &position = particlePositions[particleIndex];
        cur.setXYZ_0(position);
        hkVector4f pos = cur;
        hkVector4f normal;
        normal.setZero();
        shape->getClosestPoint(cur, collisionTolerance, particleIndex, pos, normal, dist);
        dist = dist * dist * scale;
        hkVector4f weight;
        weight.setAll(contactWeight(dist.getReal()));
        hkVector4f offset;
        offset.setSub(pos, cur);
        hkVector4f plane = normal;
        plane.setW(offset.dot<3>(normal));
        plane.mul(weight);
        contactPlanes[particleIndex].add(plane);
    }
}

template void collideParticlesAndConvex<hclConvexHeightFieldShape>(
    const hkVector4f *__restrict, const hkVector4f *__restrict, int, hkAabb16 *__restrict,
    const hclCollisionConvexes::Convex *, const hkSimdFloat32 &, const hkSimdFloat32 &,
    hkVector4f *__restrict);
}   // namespace ns_collideParticlesAndConvex_hclConvexHeightFieldShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbcaf0  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclTaperedCapsuleShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkQuadFloat32 xmm_38d1b71738d1b71738d1b71738d1b717;   // 1e-4 in all four lanes

struct hclShape
{
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) char m_storage[512];
	};
};

struct hclCollisionConvexes
{
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	hclTaperedCapsuleShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;

	void getClosestPoint(const hkVector4f& pos, const hkSimdFloat32& tolerance, unsigned short particleIndex,
		hkVector4f& point, hkVector4f& normal, hkSimdFloat32& dist) const;

	void getClosestPoint4(const hkVector4f positions[4], const hkVector4f& tolerance, const unsigned short particleIndices[4],
		hkVector4f points[4], hkVector4f normals[4], hkVector4f& dists) const;
};

// exp(x) for x clamped at -87, with the bias constants folded into one
static inline hkFloat32 computeFactor(hkFloat32 x)
{
	const hkFloat32 v = hkMath::max2(-87.0f, x);
	union { float f; int i; } u; u.i = (int)(12102203 * v + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdFloat32 eps; eps.m_real = xmm_38d1b71738d1b71738d1b71738d1b717;
	const hkSimdFloat32 radiusSquared = radius * radius + eps;
	hkSimdFloat32 zero; zero.setZero();
	const hkSimdFloat32 negTwo = zero - hkSimdFloat32::getConstant<HK_QUADREAL_2>();
	hkSimdFloat32 invRadiusSquared; invRadiusSquared.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radiusSquared);
	hkSimdFloat32 scale = negTwo; scale.mul(invRadiusSquared);

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);


	const int numGrouped = numActiveParticles - numActiveParticles % 4;
	for (int i = 0; i < numGrouped; i += 4)
	{
		unsigned short particleIndex[4];
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkVector4f curs[4];
		curs[0] = *hkAddByteOffsetConst(particlePositions, particleIndex[0] * hkUint32(sizeof(hkVector4f)));
		curs[1] = *hkAddByteOffsetConst(particlePositions, particleIndex[1] * hkUint32(sizeof(hkVector4f)));
		curs[2] = *hkAddByteOffsetConst(particlePositions, particleIndex[2] * hkUint32(sizeof(hkVector4f)));
		curs[3] = *hkAddByteOffsetConst(particlePositions, particleIndex[3] * hkUint32(sizeof(hkVector4f)));
		curs[0].setW(zero);
		curs[1].setW(zero);
		curs[2].setW(zero);
		curs[3].setW(zero);

		hkVector4f poss[4];
		poss[0] = curs[0];
		poss[1] = curs[1];
		poss[2] = curs[2];
		poss[3] = curs[3];

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		hkVector4f normals[4];
		normals[0].setZero();
		normals[1].setZero();
		normals[2].setZero();
		normals[3].setZero();
		hkVector4f dists;
		shape->getClosestPoint4(curs, tolerance, particleIndex, poss, normals, dists);

		dists.mul(dists);
		dists.mul(scale);

		const hkSimdFloat32 f0 = hkSimdFloat32::fromFloat(computeFactor(dists.getComponent<0>().getReal()));
		hkVector4f f1; f1.setAll(computeFactor(dists.getComponent<1>().getReal()));
		hkVector4f f2; f2.setAll(computeFactor(dists.getComponent<2>().getReal()));
		hkVector4f f3; f3.setAll(computeFactor(dists.getComponent<3>().getReal()));

		hkVector4f deltas[4];
		deltas[0].setSub(poss[0], curs[0]);
		deltas[1].setSub(poss[1], curs[1]);
		deltas[2].setSub(poss[2], curs[2]);
		deltas[3].setSub(poss[3], curs[3]);
		hkVector4f dots;
		hkVector4Util::dot3_4vs4(deltas[0], normals[0], deltas[1], normals[1], deltas[2], normals[2], deltas[3], normals[3], dots);

		hkSimdFloat32 offsets[4] = { dots.getComponent<0>(), dots.getComponent<1>(), dots.getComponent<2>(), dots.getComponent<3>() };
		normals[0].setW(offsets[0]);
		normals[1].setW(offsets[1]);
		normals[2].setW(offsets[2]);
		normals[3].setW(offsets[3]);
		normals[0].mul(f0);
		normals[1].mul(f1);
		normals[2].mul(f2);
		normals[3].mul(f3);

		contactPlanes[particleIndex[0]].add(normals[0]);
		contactPlanes[particleIndex[1]].add(normals[1]);
		hkVector4f& plane2 = contactPlanes[particleIndex[2]];
		plane2.add(normals[2]);
		hkVector4f& plane3 = contactPlanes[particleIndex[3]];
		plane3.add(normals[3]);
	}

	for (int i = numGrouped; i < numActiveParticles; i++)
	{
		const unsigned short particleIndex = particleAabbs[i].m_key;
		const hkVector4f& position = particlePositions[particleIndex];
		hkVector4f cur; cur.setXYZ_0(position);
		hkVector4f normal; normal.setZero();
		hkSimdFloat32 dist;
		hkVector4f pos = cur;
		shape->getClosestPoint(cur, collisionTolerance, particleIndex, pos, normal, dist);

		hkVector4f diff; diff.setSub(pos, cur);
		dist = dist * dist * scale;
		hkVector4f f; f.setAll(computeFactor(dist.getReal()));
		hkVector4f plane; plane.setXYZ_W(normal, diff.dot<3>(normal));
		plane.mul(f);
		contactPlanes[particleIndex].add(plane);
	}
}

// src: PC_PDB_2019 0x141fbcaf0
template void collideParticlesAndConvex<hclTaperedCapsuleShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclTaperedCapsuleShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbd220  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_unsigned_short_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the size threshold, the bump pointer and the end of
// the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

// The 16-bit run handed back to the caller.  src: reasoned name
struct ScrapHeapRun
{
    uint16_t* m_pData;    // 0x00
    uint32_t m_uiCount;   // 0x08
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap* heap, int32_t size);

// Allocates a run of 16-bit values from the thread's scrap heap, rounded up to
// 128-byte units; asks the heap to grow when the run is too large or does not
// fit.  src: reasoned name
ScrapHeapRun* ScrapHeap_AllocateRun(ScrapHeapRun* pRun, uint32_t capacity)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);

    int32_t iSize = (int32_t)(capacity * sizeof(uint16_t) + 0x7F) & ~0x7F;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + iSize;
    uint16_t* pData;
    if (iSize > heap->m_iThreshold || pNew > heap->m_pEnd)
        pData = (uint16_t*)hkLifoAllocator_allocateFromNewSlab(heap, iSize);
    else
    {
        heap->m_pBump = pNew;
        pData = (uint16_t*)pOld;
    }

    pRun->m_pData = pData;
    pRun->m_uiCount = capacity;
    return pRun;
}
}   // namespace ns_hkLocalBuffer_unsigned_short_ctor

// @f4 0x141fbd2a0  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:186

// src: PC_PDB_2019 0x141fbd2a0
struct IteratorAB
{
    IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB);

    unsigned int m_aIsBigger;
    const hkAabb16* m_currentPtr;
    const hkAabb16* m_potentialPtr;
    const hkAabb16* m_pa;
    const hkAabb16* m_pb;
    int m_numA;
    int m_numB;
};

// src: PC_PDB_2019 0x141fbd2a0
IteratorAB::IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB)
{
    m_pa = pa;
    m_pb = pb;
    m_numA = numA;
    m_numB = numB;

    m_aIsBigger = pa->m_min[0] > pb->m_min[0];
    const hkAabb16* current = pa;
    if (m_aIsBigger)
    {
        current = pb;
    }
    m_currentPtr = current;
    const hkAabb16* potential = m_aIsBigger ? pa : pb;
    m_potentialPtr = potential;
    unsigned int aIsBigger = m_aIsBigger;

    do
    {
        const int maxX = current->m_max[0];
        if (potential->m_min[0] < maxX)
        {
            unsigned int currentMinYZ;
            unsigned int currentMaxYZ;
            memcpy(&currentMinYZ, &current->m_min[1], sizeof(currentMinYZ));
            memcpy(&currentMaxYZ, &current->m_max[1], sizeof(currentMaxYZ));
            do
            {
                unsigned int potentialMinYZ;
                unsigned int potentialMaxYZ;
                memcpy(&potentialMinYZ, &potential->m_min[1], sizeof(potentialMinYZ));
                memcpy(&potentialMaxYZ, &potential->m_max[1], sizeof(potentialMaxYZ));
                if (((currentMaxYZ - potentialMinYZ) | (potentialMaxYZ - currentMinYZ)) & 0x80008000u)
                {
                    ++potential;
                }
                else
                {
                    m_potentialPtr = potential;
                    m_currentPtr = current;
                    m_aIsBigger = aIsBigger;
                    return;
                }
            } while (potential->m_min[0] < maxX);
        }

        ++(aIsBigger ? m_pb : m_pa);
        --(aIsBigger ? m_numB : m_numA);
        aIsBigger = m_pa->m_min[0] > m_pb->m_min[0];
        current = aIsBigger ? m_pb : m_pa;
        potential = aIsBigger ? m_pa : m_pb;
    } while (m_numA > 0 && m_numB > 0);
}

// @f4 0x141fbd4a0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_unsigned_short_dtor {
// Kernel32 thread-local slot lookup (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok stack (LIFO) allocator, the first member of the per-thread memory router.
struct hkLifoAllocator
{
    void* vtable;
    uint64_t m_impl;
    int m_slabSize;            // 0x10
    char* m_cur;               // 0x18
    char* m_end;               // 0x20
    void* m_firstNonLifoEnd;   // 0x28

    // Frees a block: pops it when it is the top of the current slab, otherwise takes the slow path.
    void blockFree(void* p, int numBytesIn);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* p, int numBytes);

inline void hkLifoAllocator::blockFree(void* p, int numBytesIn)
{
    int numBytes = (numBytesIn + 15) & ~15;
    if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
        m_cur = static_cast<char*>(p);
    else
        hkLifoAllocator_slowBlockFree(this, p, numBytes);
}

// Local array of 16-bit values whose buffer came from the thread's stack allocator.
struct LocalUInt16Array
{
    uint16_t* m_data;
    int m_size;  // 0x08

    void hkLocalBuffer_unsigned_short_dtor();
};

// Returns the buffer (rounded up to 128 bytes) to the thread's stack allocator.
void LocalUInt16Array::hkLocalBuffer_unsigned_short_dtor()
{
    int numBytes = (m_size * (int)sizeof(uint16_t) + 127) & ~127;
    uint16_t* data = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(data, numBytes);
}
}   // namespace ns_hkLocalBuffer_unsigned_short_dtor

// @f4 0x141fbd6c0  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:223
__int64 IteratorAB_next(__int64 self)
{
    unsigned int v1004;
    __int64 v1003;

    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    unsigned int v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    unsigned int t2;
    *(__int64*)((char*)((__int64)(self)) + 16) += (__int64)16;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 8));
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(self))));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 16));
    v1006 = (__int64)((__int64)(self));
    do {
        v1007 = (unsigned int)(*(unsigned short*)((char*)(v1003) + 8));
        v1008 = (unsigned int)(*(unsigned short*)((char*)(v1005)));
        if ((int)(v1008) < (int)(v1007)) {
            v1009 = (unsigned int)(*(int*)((char*)(v1003) + 2));
            v1010 = (unsigned int)(*(int*)((char*)(v1003) + 10));
            do {
                v1011 = (unsigned int)(*(int*)((char*)(v1005) + 10));
                v1012 = (unsigned int)(v1010);
                v1013 = (unsigned int)(v1012 - (unsigned int)*(int*)((char*)(v1005) + 2));
                v1014 = (unsigned int)(v1011 - v1009);
                v1015 = (unsigned int)(v1013 | v1014);
                t2 = (unsigned int)(v1015 & (unsigned int)(-2147450880));
                if (t2 == (unsigned int)0) goto LocalL;
                v1005 = (__int64)(v1005 + (__int64)16);
                v1016 = (unsigned int)(*(unsigned short*)((char*)(v1005) + 0));
            } while ((int)(v1016) < (int)(v1007));
        }
        v1017 = (__int64)(v1006 + (__int64)32);
        if (v1004 == (unsigned int)0) {
            v1017 = (__int64)(v1006 + (__int64)24);
        }
        *(__int64*)((char*)(v1017)) += (__int64)16;
        v1018 = (__int64)(v1006 + (__int64)44);
        if (v1004 == (unsigned int)0) {
            v1018 = (__int64)(v1006 + (__int64)40);
        }
        *(int*)((char*)(v1018)) -= (int)1;
        v1019 = (__int64)(*(__int64*)((char*)(v1006) + 32));
        v1005 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1020 = (unsigned int)(*(unsigned short*)((char*)(v1019)));
        v1021 = (unsigned int)((unsigned int)0);
        v1004 = (unsigned char)((unsigned short)*(unsigned short*)((char*)(v1005)) > (unsigned short)(v1020));
        if (v1004 != (unsigned int)0) {
            v1003 = (__int64)(v1019);
        } else {
            v1003 = (__int64)(v1005);
            v1005 = (__int64)(v1019);
        }
        if ((int)*(int*)((char*)(v1006) + 40) <= (int)0) goto LCopy;
    } while ((int)*(int*)((char*)(v1006) + 44) > (int)0);
    return (__int64)(v1005);
    LocalL:;
    *(__int64*)((char*)(v1006) + 16) = (__int64)(v1005);
    *(__int64*)((char*)(v1006) + 8) = (__int64)(v1003);
    *(int*)((char*)(v1006)) = (int)(v1004);
    LCopy:;
    return (__int64)(v1005);
}

// @f4 0x141fbd8b0  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:316
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NDEBUG")
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS

inline hkVector4fComparison stretchedLinks(
    const hkVector4f* particlePositions, const unsigned short* indexAs, const unsigned short* indexBs,
    const float* restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4f delta0;
    delta0.setSub(particlePositions[indexBs[0]], particlePositions[indexAs[0]]);
    hkVector4f delta1;
    delta1.setSub(particlePositions[indexBs[1]], particlePositions[indexAs[1]]);
    hkVector4f delta2;
    delta2.setSub(particlePositions[indexBs[2]], particlePositions[indexAs[2]]);
    hkVector4f delta3;
    delta3.setSub(particlePositions[indexBs[3]], particlePositions[indexAs[3]]);
    hkVector4f distanceSquared;
    hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, distanceSquared);
    hkVector4f threshold;
    threshold.load<4, HK_IO_NATIVE_ALIGNED>(restLengths);
    threshold.mul(threshold);
    threshold.mul(stretchFactorSquared);
    return threshold.less(distanceSquared);
}

inline void releaseStretchedLinks(hkVector4f* contactPlanes, const unsigned short* indexAs, const unsigned short* indexBs, const hkVector4fComparison& release)
{
    const int bits = release.getMask();
    if (bits != 0) {
        if (bits & 1) {
            contactPlanes[indexAs[0]].setZero();
            contactPlanes[indexBs[0]].setZero();
        }
        if (bits & 2) {
            contactPlanes[indexAs[1]].setZero();
            contactPlanes[indexBs[1]].setZero();
        }
        if (bits & 4) {
            contactPlanes[indexAs[2]].setZero();
            contactPlanes[indexBs[2]].setZero();
        }
        if (bits & 8) {
            contactPlanes[indexAs[3]].setZero();
            contactPlanes[indexBs[3]].setZero();
        }
    }
}

// src: PC_PDB_2019 0x141fbd8b0
void releaseStuckLinkParticlesBatch(
    const hkVector4f* __restrict particlePositions, hkVector4f* __restrict contactPlanes,
    const unsigned short* __restrict indexAs, const unsigned short* __restrict indexBs,
    const float* __restrict restLengths, const hkSimdFloat32& stretchFactorSquared)
{
    hkVector4fComparison release0 = stretchedLinks(particlePositions, indexAs, indexBs, restLengths, stretchFactorSquared);
    hkVector4fComparison release1 = stretchedLinks(particlePositions, indexAs + 4, indexBs + 4, restLengths + 4, stretchFactorSquared);
    hkVector4fComparison release2 = stretchedLinks(particlePositions, indexAs + 8, indexBs + 8, restLengths + 8, stretchFactorSquared);
    hkVector4fComparison release3 = stretchedLinks(particlePositions, indexAs + 12, indexBs + 12, restLengths + 12, stretchFactorSquared);
    hkVector4fComparison firstHalf, secondHalf, any;
    firstHalf.setOr(release1, release0);
    secondHalf.setOr(release3, release2);
    any.setOr(secondHalf, firstHalf);
    if (!any.anyIsSet())
        return;
    releaseStretchedLinks(contactPlanes, indexAs, indexBs, release0);
    releaseStretchedLinks(contactPlanes, indexAs + 4, indexBs + 4, release1);
    releaseStretchedLinks(contactPlanes, indexAs + 8, indexBs + 8, release2);
    releaseStretchedLinks(contactPlanes, indexAs + 12, indexBs + 12, release3);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NDEBUG")

// @f4 0x141fbde30  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:96

class hclAabb16Sorter {
public:
	void setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16);

	hkAabb m_clothAabb;
	int m_majorAxis;
	int m_pad24;
	int m_pad28;
	int m_pad2c;
	hkVector4f m_factor;
};

// src: PC_PDB_2019 0x141fbde30
void hclAabb16Sorter::setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16)
{
	const int axis0 = m_majorAxis;
	const int axis1 = (m_majorAxis + 1) % 3;
	const int axis2 = (m_majorAxis + 2) % 3;
	{
		hkVector4f v;
		v.setMax(aabb_item.m_min, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_min[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()));
		aabb16.m_min[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()));
		aabb16.m_min[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()));
	}
	{
		hkVector4f v;
		v.setMax(aabb_item.m_max, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_max[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()) + 1);
		aabb16.m_max[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()) + 1);
		aabb16.m_max[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()) + 1);
	}
	aabb16.m_key = key;
}

// @f4 0x141fbdfe0  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:417
namespace ns_setupCacheInternal {
extern const __m128 hkMath_hkSse_floatThree;   // 3.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane

struct hkVector4f
{
    __m128 vertices[3];
};

// Edge directions, normal, their lengths and the in-plane edge perpendiculars of a triangle.
struct _TriangleCache
{
    __m128 edges[3];        // 0x00: b-a, c-a, c-b (normalized at the end)
    __m128 normal;          // 0x30
    __m128 lengths;         // 0x40: |b-a|, |c-a|, |c-b|, |normal|
    __m128 perpendiculars[3];   // 0x50
};

static inline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 cross0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 cross1 = _mm_mul_ps(b, _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 difference = _mm_sub_ps(cross0, cross1);
    return _mm_shuffle_ps(difference, difference, _MM_SHUFFLE(3, 0, 2, 1));
}

static inline __m128 Dot3x4(__m128 a, __m128 b, __m128 c, __m128 d)
{
    __m128 m0 = _mm_mul_ps(a, a);
    __m128 m1 = _mm_mul_ps(b, b);
    __m128 m2 = _mm_mul_ps(c, c);
    __m128 m3 = _mm_mul_ps(d, d);
    _MM_TRANSPOSE4_PS(m0, m1, m2, m3);
    return _mm_add_ps(_mm_add_ps(m0, m1), m2);
}

static inline __m128 InvSqrt(__m128 r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree));
}

void setupCacheInternal(const hkVector4f* tri, _TriangleCache& cache)
{
    const __m128 e0 = _mm_sub_ps(tri->vertices[1], tri->vertices[0]);
    const __m128 e2 = _mm_sub_ps(tri->vertices[2], tri->vertices[1]);
    const __m128 e1 = _mm_sub_ps(tri->vertices[2], tri->vertices[0]);
    cache.edges[0] = e0;
    cache.edges[1] = e1;
    cache.edges[2] = e2;
    const __m128 normal = Cross(e0, e2);
    cache.normal = normal;

    const __m128 lengthsSquared = Dot3x4(e0, e1, e2, normal);
    const __m128 inverse = InvSqrt(lengthsSquared);
    cache.lengths = _mm_mul_ps(inverse, lengthsSquared);

    const __m128 n0 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(0, 0, 0, 0)), e0);
    const __m128 n1 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(1, 1, 1, 1)), e1);
    const __m128 n2 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(2, 2, 2, 2)), e2);
    const __m128 nn = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(3, 3, 3, 3)), normal);
    cache.edges[0] = n0;
    cache.edges[1] = n1;
    cache.edges[2] = n2;
    cache.normal = nn;

    cache.perpendiculars[0] = Cross(n0, nn);
    cache.perpendiculars[1] = Cross(nn, n1);
    cache.perpendiculars[2] = Cross(n2, nn);
}
}   // namespace ns_setupCacheInternal

// @f4 0x141fbe170  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:124
namespace ns_hclAabb16Sorter_sort {
// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int numEntries, hkAabb16* __restrict aabbs);
};

// src: PC_PDB_2019 0x141fbe170
void hclAabb16Sorter::sort(int numEntries, hkAabb16* __restrict aabbs)
{
    const int bucketShift = 7;
    const int numBuckets = 256;

    hkMath::prefetch128(aabbs);
    hkMath::prefetch128(aabbs + 8);
    hkMath::prefetch128(aabbs + 16);
    hkMath::prefetch128(aabbs + 24);

    hkUint16* bucketOffsets = hkAllocateStack<hkUint16>(numBuckets + 1);
    hkString::memSet(bucketOffsets, 0, (numBuckets + 1) * sizeof(*bucketOffsets));

    // Q14: Keep separate views for the shifted histogram and the bucket offsets.
    hkUint16* bucketCounts = bucketOffsets + 1;

    // Count entries by the upper bits of their minimum coordinate.
    for (int index = 0; index < numEntries; ++index) {
        ++bucketCounts[aabbs[index].m_min[0] >> bucketShift];
    }
    for (int bucket = 1; bucket < numBuckets; ++bucket) {
        bucketOffsets[bucket] += bucketOffsets[bucket - 1];
    }

    hkUint16* sourceIndices = hkAllocateStack<hkUint16>(numEntries);
    for (hkUint16 index = 0; index < numEntries; ++index) {
        const hkLong bucket = static_cast<hkUlong>(aabbs[index].m_min[0]) >> bucketShift;
        const hkUint16 destination = bucketOffsets[bucket];
        aabbs[index].m_key1 = destination;
        ++bucketCounts[bucket - 1];
        sourceIndices[destination] = index;
    }

    // Apply the permutation in place and track each entry's current index.
    hkIntVector* packedEntries = reinterpret_cast<hkIntVector*>(aabbs);
    for (hkUint16 index = 0; index < numEntries;) {
        const hkUint16 entryIndex = index;
        const hkUint16 sourceIndex = sourceIndices[entryIndex];
        hkAabb16& sourceEntry = aabbs[sourceIndex];
        hkAabb16& entry = aabbs[entryIndex];
        hkMath::swapAligned(packedEntries[entryIndex], packedEntries[sourceIndex]);

        sourceIndices[entry.m_key1] = index;
        const hkUint16 sourceDestination = sourceEntry.m_key1;
        ++index;
        sourceIndices[sourceDestination] = sourceIndex;
    }

    hkDeallocateStack(sourceIndices, numEntries);
    hkDeallocateStack(bucketOffsets, numBuckets + 1);
}
}   // namespace ns_hclAabb16Sorter_sort

// @f4 0x142b14e70  Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil.cpp:48
extern __m128 xmm_49742400497424004974240049742400;
extern __m128 maxLength;

// src: REASONED; Copies the static scalar value.
void init_maxLength() {
    maxLength = xmm_49742400497424004974240049742400;
}
