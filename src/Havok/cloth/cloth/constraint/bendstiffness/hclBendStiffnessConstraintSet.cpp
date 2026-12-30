// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclClothInstance.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f7b190  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:35
void hclConstraintSet_ctor_hclConstraintSetType(void* object, int flags);

extern const char hclBendStiffnessConstraintSet_vftable;

struct ConstraintSetTail {
    uint8_t enabled;
};

struct ConstraintSetObject {
    const void* vtable;
    uint8_t unk08[0x18];
    uint64_t* slot20;
    uint32_t words[2];
    ConstraintSetTail tail;
};

static inline void ClearWord(uint32_t* word, uint32_t value)
{
    *word = value;
}

ConstraintSetObject* hclBendStiffnessConstraintSet_ctor(ConstraintSetObject* object)
{
    hclConstraintSet_ctor_hclConstraintSetType(object, HCL_CONSTRAINTSET_BEND_STIFFNESS);
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&hclBendStiffnessConstraintSet_vftable;
    ClearWord(&object->words[1], 0x80000000u);
    object->slot20 = 0;
    ClearWord(&object->words[0], 0);
    object->tail.enabled = 0;
    return object;
}

// @f4 0x141f7b1d0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:39
unsigned char* hclBendStiffnessConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f7b1e0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:45
class hclBendStiffnessConstraintSet;

unsigned int hclBendStiffnessConstraintSet_spuElfsSupported(const hclBendStiffnessConstraintSet*)
{
    return 0x1u;
}

// @f4 0x141f7b1f0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:185
namespace ns_hclBendStiffnessConstraintSet_apply {
// src: symbol map
class hkVector4f;

// src: symbol map
class hkSimdFloat32;

// src: RTTI
class hclSimClothData
{
public:
	struct ParticleData;
};

struct SimClothDataView
{
	char pad00[0x38];
	const hclSimClothData::ParticleData* particleDatas;
};

// src: RTTI
class hclSimClothInstance
{
public:
	char pad00[0x10];
	const SimClothDataView* m_simClothData;
	hkVector4f* m_particlePositions;
};

// src: RTTI

struct ProfilerContext
{
	char pad00[8];
	char* current;
	char pad10[8];
	char* end;
};

struct ProfilerEntry
{
	const char* name;
	unsigned int time;
	unsigned int pad0C;
};

extern DWORD hkMonitorStream_m_instance;
extern const char str_Et[];

// src: symbol map 0x141f7b310
void solveBendStiffnessBatch(int, hkVector4f*, const hclSimClothData::ParticleData*, const void*, const hkSimdFloat32&);
// src: symbol map 0x141f7b4b0
void solveBendStiffnessRestPoseConfigBatch(int, hkVector4f*, const hclSimClothData::ParticleData*, const void*, const hkSimdFloat32&);

// src: RTTI
class hclBendStiffnessConstraintSet
{
public:
	virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

	char pad08[0x18];
	const void* m_links;
	int m_numLinks;
	int m_linksCapacity;
	bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b1f0
void hclBendStiffnessConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
	if (constraintStiffness > 0.0f)
	{
		hkVector4f* positions = simClothInstance->m_particlePositions;
		const hclSimClothData::ParticleData* particles = simClothInstance->m_simClothData->particleDatas;

		ProfilerContext* context = static_cast<ProfilerContext*>(TlsGetValue(hkMonitorStream_m_instance));
		if (context->current < context->end)
		{
			ProfilerEntry* entry = reinterpret_cast<ProfilerEntry*>(context->current);
			entry->name = "TtSolve Bend Stiffness";
			entry->time = static_cast<unsigned int>(__rdtsc());
			context->current = reinterpret_cast<char*>(entry + 1);
		}

		const __m128 stiffness = _mm_set1_ps(constraintStiffness);

		if (!m_useRestPoseConfig)
		{
			solveBendStiffnessBatch(m_numLinks, positions, particles, m_links, reinterpret_cast<const hkSimdFloat32&>(stiffness));
		}
		else
		{
			solveBendStiffnessRestPoseConfigBatch(m_numLinks, positions, particles, m_links, reinterpret_cast<const hkSimdFloat32&>(stiffness));
		}

		if (context->current < context->end)
		{
			ProfilerEntry* entry = reinterpret_cast<ProfilerEntry*>(context->current);
			entry->name = str_Et;
			entry->time = static_cast<unsigned int>(__rdtsc());
			context->current = reinterpret_cast<char*>(entry + 1);
		}
	}
}
}   // namespace ns_hclBendStiffnessConstraintSet_apply

// @f4 0x141f7b310  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:52
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_solveBendStiffnessBatch {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7b310
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// src: PC_PDB_2019 0x141f7b310
class hclBendStiffnessConstraintSet
{
public:
    // src: Reasoned from the four weighted positions and the per-link stiffness.
    struct Link
    {
        float m_weightA;
        float m_weightB;
        float m_weightC;
        float m_weightD;
        float m_stiffness;
        float m_restCurvature;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
        hkUint16 m_particleC;
        hkUint16 m_particleD;
    };
};

// src: PC_PDB_2019 0x141f7b310
void solveBendStiffnessBatch(int batchSize, hkVector4f* positions,
                             hclSimClothData::ParticleData const* datas, void const* linkData,
                             hkSimdFloat32 const& constraintStiffness)
{
    typedef hclBendStiffnessConstraintSet::Link BendStiffnessLink;
    const BendStiffnessLink* links = static_cast<const BendStiffnessLink*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const BendStiffnessLink& link = links[i];
        // Q14: Keep the particle and weight calculations in this order.
        const int a = link.m_particleA;
        const int b = link.m_particleB;
        const int c = link.m_particleC;
        const int d = link.m_particleD;

        hkVector4f* __restrict positionA = &positions[a];
        hkVector4f* __restrict positionB = &positions[b];
        hkVector4f* __restrict positionC = &positions[c];
        hkVector4f* __restrict positionD = &positions[d];

        const hkSimdFloat32 weightA = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightA));
        const hkSimdFloat32 weightB = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightB));
        const hkSimdFloat32 weightC = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightC));
        const hkSimdFloat32 weightD = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightD));

        hkVector4f bend;
        bend.setMul(*positionA, weightA);
        bend.addMul(*positionB, weightB);
        bend.addMul(*positionC, weightC);
        bend.addMul(*positionD, weightD);

        hkSimdFloat32 stiffness;
        stiffness.m_real = _mm_set1_ps(link.m_stiffness);
        stiffness.mul(constraintStiffness);

        const hkSimdFloat32 scaleA = weightA * stiffness;
        const hkSimdFloat32 scaleB = weightB * stiffness;
        const hkSimdFloat32 scaleC = weightC * stiffness;
        const hkSimdFloat32 scaleD = weightD * stiffness;

        positionA->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[a].m_invMass)) * scaleA);
        positionB->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[b].m_invMass)) * scaleB);
        positionC->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[c].m_invMass)) * scaleC);
        positionD->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[d].m_invMass)) * scaleD);
    }
}
}   // namespace ns_solveBendStiffnessBatch
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f7b4b0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.cpp:109
namespace ns_solveBendStiffnessRestPoseConfigBatch {
extern "C" const __m128 xmm_3f8000003f8000003f8000003f800000;  // Packed 1.0f.

class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

struct BendStiffnessLink
{
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
    float fUnknown14;  // meaning unknown
    hkUint16 uiUnknown18;  // meaning unknown
    hkUint16 uiUnknown1A;  // meaning unknown
    hkUint16 uiUnknown1C;  // meaning unknown
    hkUint16 uiUnknown1E;  // meaning unknown
};

// src: PC_PDB_2019 0x141f7b4b0
void solveBendStiffnessRestPoseConfigBatch(int batchSize, hkVector4f* positions,
    hclSimClothData::ParticleData const* datas, void const* linkData,
    hkSimdFloat32 const& constraintStiffness)
{
    hkVector4f* __restrict output = positions;
    const BendStiffnessLink* links = static_cast<const BendStiffnessLink*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const BendStiffnessLink& link = links[i];
        const int particleA = link.uiUnknown18;
        const int particleB = link.uiUnknown1A;
        const int particleC = link.uiUnknown1C;
        const int particleD = link.uiUnknown1E;

        const hclSimClothData::ParticleData& dataA = datas[particleA];
        const hclSimClothData::ParticleData& dataB = datas[particleB];
        const hclSimClothData::ParticleData& dataC = datas[particleC];
        const hclSimClothData::ParticleData& dataD = datas[particleD];

        const hkVector4f posA = output[particleA];
        const hkVector4f posC = output[particleC];
        const hkVector4f posB = output[particleB];
        const hkVector4f posD = output[particleD];

        hkVector4f edgeA;
        edgeA.setSub(posA, posC);
        hkVector4f edgeB;
        edgeB.setSub(posB, posC);
        hkVector4f edgeD;
        edgeD.setSub(posD, posC);

        hkVector4f normalA;
        normalA.setCross(edgeD, edgeA);
        hkVector4f normalB;
        normalB.setCross(edgeB, edgeD);
        const hkSimdFloat32 lengthA = normalA.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        const hkSimdFloat32 lengthB = normalB.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        hkVector4f normal;
        normal.setAdd(normalB, normalA);
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        const hkSimdFloat32 invEdgeLengthSquared =
            hkSimdFloat32::convert(xmm_3f8000003f8000003f8000003f800000) / edgeD.lengthSquared<3>();

        const hkSimdFloat32 weightA(link.fUnknown00);
        const hkSimdFloat32 weightB(link.fUnknown04);
        const hkSimdFloat32 weightC(link.fUnknown08);
        const hkSimdFloat32 weightD(link.fUnknown0C);

        hkVector4f curvature;
        curvature.setMul(posB, weightB);
        curvature.addMul(posA, weightA);
        curvature.addMul(posC, weightC);
        curvature.addMul(posD, weightD);

        const hkSimdFloat32 restCurvature(link.fUnknown14);
        hkVector4f restPose;
        restPose.setMul(lengthB * lengthA * invEdgeLengthSquared, normal);
        curvature.addMul(restPose, restCurvature);

        const hkSimdFloat32 stiffness(constraintStiffness.getReal() * link.fUnknown10);
        output[particleA].setAddMul(posA, curvature, stiffness * weightA * hkSimdFloat32(dataA.m_invMass));
        output[particleB].setAddMul(posB, curvature, stiffness * weightB * hkSimdFloat32(dataB.m_invMass));
        output[particleC].setAddMul(posC, curvature, stiffness * weightC * hkSimdFloat32(dataC.m_invMass));
        output[particleD].setAddMul(posD, curvature, stiffness * weightD * hkSimdFloat32(dataD.m_invMass));
    }
}
}   // namespace ns_solveBendStiffnessRestPoseConfigBatch
