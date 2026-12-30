// Functions of Havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpRagdollRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbRagdollController.h"
#include "types/hknpPhysicsSystem.h"

// @f4 0x1419c1380  Havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpRagdollRigidBodyController.cpp:76
class hkaBone;
class hknpPhysicsSystemData;
class hknpWorld;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr uiUnknown10;  // meaning unknown
    hkArray<hkInt16> uiUnknown18;  // meaning unknown
    hkArray<hkaBone> uiUnknown28;  // meaning unknown
};


class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkRefPtr<hkaSkeleton> uiUnknown40;  // meaning unknown
};

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct ControlData
    {
        ControlData()
            : uiUnknown00(0.17f),
              uiUnknown04(0.0f),
              uiUnknown08(1.0f),
              uiUnknown0C(0.6f),
              uiUnknown10(0.05f),
              uiUnknown14(1.4f),
              uiUnknown18(1.8f),
              uiUnknown1C(0.1f),
              uiUnknown20(0.3f),
              uiUnknown24(0.3f),
              uiUnknown28(0.03f),
              uiUnknown2C(0.1f)
        {
        }

        hkReal uiUnknown00;  // meaning unknown
        hkReal uiUnknown04;  // meaning unknown
        hkReal uiUnknown08;  // meaning unknown
        hkReal uiUnknown0C;  // meaning unknown
        hkReal uiUnknown10;  // meaning unknown
        hkReal uiUnknown14;  // meaning unknown
        hkReal uiUnknown18;  // meaning unknown
        hkReal uiUnknown1C;  // meaning unknown
        hkReal uiUnknown20;  // meaning unknown
        hkReal uiUnknown24;  // meaning unknown
        hkReal uiUnknown28;  // meaning unknown
        hkReal uiUnknown2C;  // meaning unknown
    };
}

// The source control records have a 64-byte stride.
struct __declspec(align(16)) hkbRigidBodyRagdollControlData
{
    hknpRagdollKeyFrameHierarchyUtility::ControlData uiUnknown00;  // meaning unknown
    hkReal uiUnknown30;  // meaning unknown
};

// src: PC_PDB_2019 layout
struct hkbRagdollControllerData
{
    const hkbRigidBodyRagdollControlData* m_rigidBodyControlData;
    char m_numControlDatas;
    const int* m_boneIndexToDataIndex;
    const float* m_boneWeights;
    const hkQsTransformf* m_poseLocalSpace;
    const hkQsTransformf* m_worldFromModel;
};

class hknpRagdollController : public hkReferencedObject
{
public:
    virtual void UnknownVirtual04() = 0;

    hkRefPtr<hknpRagdoll> uiUnknown10;  // meaning unknown
    float uiUnknown18;  // meaning unknown
    hkArray<hkQsTransformf> uiUnknown20;  // meaning unknown
    hkArray<hkReal> uiUnknown30;  // meaning unknown
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void reinitialize(int boneIndex);

    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> uiUnknown40;  // meaning unknown
    hknpRagdoll* uiUnknown50;  // meaning unknown
    hknpWorld* uiUnknown58;  // meaning unknown
    hkReal uiUnknown60;  // meaning unknown
    const int* uiUnknown68;  // meaning unknown
    const float* uiUnknown70;  // meaning unknown
    hkQsTransformf uiUnknown80;  // meaning unknown
};


class hkbnpRagdollRigidBodyController : public hkbRagdollController
{
public:
    virtual void driveToPose(hkbRagdollControllerData const& data, float deltaTime);

    hknpRagdollKeyFrameHierarchyController* m_controller;
};

// src: PC_PDB_2019 0x1419c1380
void hkbnpRagdollRigidBodyController::driveToPose(hkbRagdollControllerData const& data, float deltaTime)
{
    if (deltaTime > 0.0f)
    {
        const int numBones = m_controller->uiUnknown10->uiUnknown40->uiUnknown28.getSize();

        hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlDatas = m_controller->uiUnknown40;
        controlDatas.clear();
        controlDatas.expandBy(data.m_numControlDatas);
        for (int i = 0; i < data.m_numControlDatas; i++)
        {
            controlDatas[i] = data.m_rigidBodyControlData[i].uiUnknown00;
        }

        m_controller->uiUnknown68 = data.m_boneIndexToDataIndex;
        m_controller->uiUnknown60 = deltaTime;

        hkArray<hkReal>& boneWeights = m_controller->uiUnknown30;
        for (int i = 0; i < boneWeights.getSize(); i++)
        {
            if (boneWeights[i] == 0.0f && data.m_boneWeights[i] != 0.0f)
            {
                m_controller->reinitialize(i);
            }
        }

        const hkQsTransformf* const& poseLocalSpace = data.m_poseLocalSpace;
        m_controller->uiUnknown20.setDataUserFree(const_cast<hkQsTransformf*>(poseLocalSpace), numBones, numBones);
        hkReal* oldBoneWeights = boneWeights.begin();
        const int oldCapacity = boneWeights.getCapacity();
        boneWeights.setDataUserFree(const_cast<hkReal*>(data.m_boneWeights), numBones, numBones);

        hknpRagdollKeyFrameHierarchyController* controller = m_controller;
        controller->uiUnknown80 = *data.m_worldFromModel;
        controller->uiUnknown60 = deltaTime;
        m_controller->UnknownVirtual04();

        m_controller->uiUnknown20._setDataUnchecked(nullptr, 0, 0);
        boneWeights._setDataUnchecked(oldBoneWeights, 0, oldCapacity);
        boneWeights.setSize(numBones);
        hkString::memCpy(boneWeights.begin(), data.m_boneWeights, numBones * sizeof(hkReal));
    }
}
