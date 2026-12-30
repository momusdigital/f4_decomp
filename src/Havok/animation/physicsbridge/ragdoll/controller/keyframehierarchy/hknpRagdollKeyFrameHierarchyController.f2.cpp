// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/hknpRagdollKeyFrameHierarchyController.h"

// @f4 0x141a76a80  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:104
extern void hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpRagdollKeyFrameHierarchyController_driveToPose(int64_t self)
{
  if (((0.0 < ((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_strength) &&
      (*(int64_t *)(*(int64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_ragdollControl_m_ragdoll + 0x18) != 0)) &&
     (0.0 < ((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_ragdollControl_m_deltaTime)) {
    *(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_keyFrameData_m_desiredPoseLocalSpace = *(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_desiredPose_m_data;
    *(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_ragdollControl_m_boneWeights = *(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_boneStrengths_m_data;
    hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame((uint64_t)(self + 0x80), (uint64_t)(self + 0x50), (uint64_t)(*(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_controlDatas_m_data), (uint64_t)(*(uint64_t *)&((fields::hknpRagdollKeyFrameHierarchyController *)self)->m_latestOutput_m_data));
    return;
  }
  return;
}
