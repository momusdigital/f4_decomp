// Functions of Havok/behavior/utilities/physics/hkbRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbRagdollUtils.h"

// @f4 0x1418a7250  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:71
namespace ns_hkbRagdollUtils_scaleCharacter {
// src: PC_PDB_2019 0x1418a7250

typedef float				hkReal;
typedef int					hkInt32;
typedef short				hkInt16;
typedef unsigned __int64	hkUint64;


class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();
	hkInt16	m_memSizeAndFlags;
	hkInt16	m_referenceCount;
};

template< typename T, typename Allocator = hkContainerHeapAllocator >
class hkArray
{
public:
	hkInt32	m_size;
	hkInt32	m_capacityAndFlags;
	T*		m_data;

	int getSize() const { return m_size; }
	T& operator[]( int index ) const { return m_data[ index ]; }
};


class hkVector4
{
public:
	__m128 m_quad;

	void mul( hkReal scale ) { m_quad = _mm_mul_ps( m_quad, _mm_set1_ps( scale ) ); }
};

class hkQuaternion
{
public:
	__m128 m_vec;
};


typedef char* hkStringPtr;

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr											m_name;				// 0x10
	hkArray< hkInt16, hkContainerHeapAllocator >		m_parentIndices;	// 0x18
	hkUint64											m_reserved;			// 0x28
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_referencePose;	// 0x30
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_poseA;	// 0x10
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_poseB;	// 0x20
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual void initRagdoll( hkaSkeleton* ragdollSkeleton ) = 0;
	virtual void getRagdollPose( hkQsTransformf* poseOut ) const = 0;
	virtual void setRagdollPose( const hkQsTransformf* poseIn ) = 0;
	virtual void getRagdollVelocities( hkVector4* linearOut, hkVector4* angularOut ) const = 0;
	virtual bool isRagdollActive() const = 0;
	virtual void scaleRagdoll( hkReal scale ) = 0;	// vtable offset 0x30
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
	hkArray< hkRefPtr< hkaSkeletonMapper >, hkContainerHeapAllocator >	m_retargetingSkeletonMappers;		// 0x10
	hkRefPtr< hkaSkeleton >												m_animationSkeleton;				// 0x20
	hkRefPtr< hkaSkeletonMapper >										m_ragdollToAnimationSkeletonMapper;	// 0x28
	hkRefPtr< hkaSkeletonMapper >										m_animationToRagdollSkeletonMapper;	// 0x30
};

class hkaSampleAndCombineUtils
{
public:
	static void scaleTranslations( hkReal scale, hkQsTransformf* pose, hkInt32 numTransforms );
};

class hkaSkeletonMapperUtils
{
public:
	static void scaleMapping( hkaSkeletonMapper& mapping, hkReal scale );
};

class hkbRagdollUtils
{
public:
	static void scaleCharacter( hkbCharacterSetup& setup, hkbRagdollInterface* ragdollInterface, hkaSkeleton* ragdollSkeleton, hkReal oldScaleFactor, hkReal newScaleFactor );
};

// Scale a character from one uniform scale factor to another: the animation skeleton's reference pose, the ragdoll
// skeleton's reference pose, the ragdoll itself and both skeleton mappers all move to the new factor.
void hkbRagdollUtils::scaleCharacter( hkbCharacterSetup& setup, hkbRagdollInterface* ragdollInterface, hkaSkeleton* ragdollSkeleton, hkReal oldScaleFactor, hkReal newScaleFactor )
{
	hkaSkeleton* const animationSkeleton = setup.m_animationSkeleton;
	if ( !animationSkeleton )
	{
		return;
	}
	if ( newScaleFactor == oldScaleFactor )
	{
		return;
	}

	const hkReal scaleFactor = newScaleFactor / oldScaleFactor;

	hkaSampleAndCombineUtils::scaleTranslations( scaleFactor, animationSkeleton->m_referencePose.m_data, animationSkeleton->m_referencePose.m_size );

	if ( animationSkeleton->m_referencePose.m_size > 0 )
	{
		animationSkeleton->m_referencePose[ 0 ].m_scale.mul( scaleFactor );
	}

	if ( !ragdollInterface )
	{
		return;
	}

	hkaSampleAndCombineUtils::scaleTranslations( scaleFactor, ragdollSkeleton->m_referencePose.m_data, ragdollSkeleton->m_referencePose.m_size );
	ragdollInterface->scaleRagdoll( scaleFactor );

	hkaSkeletonMapper* const ragdollToAnimationSkeletonMapper = setup.m_ragdollToAnimationSkeletonMapper;
	hkaSkeletonMapper* const animationToRagdollSkeletonMapper = setup.m_animationToRagdollSkeletonMapper;

	if ( ragdollToAnimationSkeletonMapper )
	{
		hkaSkeletonMapperUtils::scaleMapping( *ragdollToAnimationSkeletonMapper, scaleFactor );
	}
	if ( animationToRagdollSkeletonMapper )
	{
		hkaSkeletonMapperUtils::scaleMapping( *animationToRagdollSkeletonMapper, scaleFactor );
	}
}
}   // namespace ns_hkbRagdollUtils_scaleCharacter

// @f4 0x1418a8510  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:424
namespace ns_hkbRagdollUtils_computeRagdollCenterOfMassFromModelPose {
class hkaBone;

// src: RTTI and the skeleton's bone array (m_bones.m_size read at +0x30)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI (vtable 0x142dc2948) and the ragdoll interface overrides
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;

    inline hkInt16 getNumBones() const
    {
        return static_cast<hkInt16>(getSkeleton()->m_bones.getSize());
    }
};

class hkbRagdollUtils
{
public:
    // src: PC_PDB_2019 0x1418a8510
    static float computeRagdollCenterOfMassFromModelPose(
        hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
        const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com);

    // Q14: noalias stands in for the callee's body, which this unit compiles without: the callee only adds to mass
    // through its reference and keeps no pointer to it, so mass is still zero when the ragdoll has no bones.
    // src: PC_PDB_2019 0x1418a87f0
    static __declspec(noalias) void accumulateRagdollBoneCenterOfMassFromModelPose(
        int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface,
        const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com, float& mass);
};

float hkbRagdollUtils::computeRagdollCenterOfMassFromModelPose(
    hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
    const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com)
{
    com.setZero();

    if (ragdollInterface && physicsInterface)
    {
        float mass = 0.0f;
        const int numBones = ragdollInterface->getNumBones();

        for (int boneIndex = 0; boneIndex < numBones; ++boneIndex)
        {
            accumulateRagdollBoneCenterOfMassFromModelPose(
                boneIndex, *physicsInterface, *ragdollInterface, modelPose, worldFromModel, com, mass);
        }

        if (mass != 0.0f)
        {
            com.mul(hkSimdFloat32(1.0f / mass));
        }

        return mass;
    }

    return 0.0f;
}
}   // namespace ns_hkbRagdollUtils_computeRagdollCenterOfMassFromModelPose

// @f4 0x1418a88f0  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:541
// src: PC_PDB_2019 0x1418a88f0




extern "C" void hkbRagdollUtils_computeRagdollBoneCenterOfMassFromModelPose(int boneIdx, hkbPhysicsInterface* physics, const hkbRagdollInterface* ragdoll, const hkQsTransformf* pose, const hkQsTransformf& worldFromModel, hkVector4f* comOut);
extern "C" void hkVector4f_setTransformedPos_hkQsTransformf(hkVector4f* out, const hkQsTransformf* a, const hkVector4f* b);


void hkbRagdollUtils::computeRagdollBalancedCom(hkbPhysicsInterface* physics, const hkbRagdollInterface* ragdoll, const hkQsTransformf* poseModelSpace, const hkQsTransformf& worldFromModel, int leftFootBoneIdx, int rightFootBoneIdx, float poseWeight, hkVector4f& balancedComOut) {
    balancedComOut.m_quad = _mm_setzero_ps();
    if (!ragdoll || !physics) {
        return;
    }
    if (poseWeight < 1.0f) {
        hkVector4f comL;
        hkVector4f comR;
        hkbRagdollUtils_computeRagdollBoneCenterOfMassFromModelPose(leftFootBoneIdx, physics, ragdoll, poseModelSpace, worldFromModel, &comL);
        hkbRagdollUtils_computeRagdollBoneCenterOfMassFromModelPose(rightFootBoneIdx, physics, ragdoll, poseModelSpace, worldFromModel, &comR);
        __m128 avg = _mm_mul_ps(_mm_add_ps(comL.m_quad, comR.m_quad), _mm_set1_ps(0.5f));
        __m128 w = _mm_set1_ps(1.0f - poseWeight);
        balancedComOut.m_quad = _mm_add_ps(_mm_mul_ps(avg, w), balancedComOut.m_quad);
    }
    if (poseWeight > 0.0f) {
        hkVector4f posL;
        hkVector4f posR;
        hkVector4f_setTransformedPos_hkQsTransformf(&posL, &worldFromModel, &poseModelSpace[leftFootBoneIdx].m_translation);
        hkVector4f_setTransformedPos_hkQsTransformf(&posR, &worldFromModel, &poseModelSpace[rightFootBoneIdx].m_translation);
        __m128 avg = _mm_mul_ps(_mm_add_ps(posL.m_quad, posR.m_quad), _mm_set1_ps(0.5f));
        __m128 w = _mm_set1_ps(poseWeight);
        balancedComOut.m_quad = _mm_add_ps(_mm_mul_ps(avg, w), balancedComOut.m_quad);
    }
}
