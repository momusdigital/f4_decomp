// Functions of Havok/behavior/utilities/physics/hkbRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbPhysicsInterface.h"

// @f4 0x1418a8610  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:457
extern "C" const float real_3f800000;

struct hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

void getThisMass(const hkbPhysicsInterface& physicsInterface, float& mass, const hkReferencedObject* rigidBody, int type);
void getCenterOfMass(const hkbPhysicsInterface& physicsInterface, const hkReferencedObject* rigidBody, hkVector4f& com);

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject* getRigidBodyOfBone(int) const;
    virtual hkReferencedObject* getConstraintOfBone(int) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;

    short getNumBones() const {
        return static_cast<short>(getSkeleton()->m_bones.getSize());
    }
};

class hkbRagdollUtils {
public:
    static void accumulateRagdollBoneCenterOfMassFromModelPose(int, hkbPhysicsInterface&,
        const hkbRagdollInterface&, const hkQsTransformf*, const hkQsTransformf&, hkVector4f&, float&);
    static float computeRagdollSubtreeCenterOfMassFromModelPose(int, hkbPhysicsInterface*,
        const hkbRagdollInterface*, const hkQsTransformf*, const hkQsTransformf&, hkVector4f&);
};

// src: PC_PDB_2019 0x1418a87f0
void hkbRagdollUtils::accumulateRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface& physicsInterface,
    const hkbRagdollInterface& ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel,
    hkVector4f& comAccumulator, float& massAccumulator)
{
    const hkReferencedObject* rigidBody = ragdollInterface.getRigidBodyOfBone(boneIndex);
    if (!rigidBody)
        return;

    float thisMass;
    getThisMass(physicsInterface, thisMass, rigidBody, 0x1403);
    hkVector4f modelCom;
    getCenterOfMass(physicsInterface, rigidBody, modelCom);

    hkVector4f worldCom;
    worldCom.setTransformedPos(modelPose[boneIndex], modelCom);
    hkVector4f localCom;
    localCom.setTransformedPos(worldFromModel, worldCom);

    comAccumulator.addMul(localCom, hkSimdFloat32::fromFloat(thisMass));
    massAccumulator += thisMass;
}

// src: PC_PDB_2019 0x1418a8610
float hkbRagdollUtils::computeRagdollSubtreeCenterOfMassFromModelPose(int subtreeRootBoneIndex,
    hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
    const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com)
{
    com.setZero();
    if (!ragdollInterface || !physicsInterface)
        return 0.0f;

    float mass = 0.0f;
    const int numBones = ragdollInterface->getNumBones();
    hkBool* visited = hkAllocateStack<hkBool>(numBones);
    for (int i = 0; i < numBones; ++i)
        visited[i] = false;

    const short* parents = ragdollInterface->getSkeleton()->m_parentIndices.begin();

    for (int i = subtreeRootBoneIndex; i < numBones; ++i) {
        if (i == subtreeRootBoneIndex || visited[parents[i]]) {
            accumulateRagdollBoneCenterOfMassFromModelPose(i, *physicsInterface, *ragdollInterface,
                modelPose, worldFromModel, com, mass);
            visited[i] = true;
        }
    }

    if (mass != 0.0f) {
        __m128 factor = _mm_set1_ps(real_3f800000 / mass);
        com.m_quad = _mm_mul_ps(factor, com.m_quad);
    }

    hkDeallocateStack(visited, numBones);
    return mass;
}
