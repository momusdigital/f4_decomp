extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"


struct ControlData;
namespace hknpRagdollKeyFrameHierarchyUtility { struct ControlData {     float m_hierarchyGain;     float m_velocityDamping;     float m_accelerationGain;     float m_velocityGain;     float m_positionGain;     float m_positionMaxLinearVelocity;     float m_positionMaxAngularVelocity;     float m_snapGain;     float m_snapMaxLinearVelocity;     float m_snapMaxAngularVelocity;     float m_snapMaxLinearDistance;     float m_snapMaxAngularDistance; }; }

// src: PC_PDB_2019 0x141a76f40
template void  hkArrayBase<struct hknpRagdollKeyFrameHierarchyUtility::ControlData>::_append(class hkMemoryAllocator &,struct hknpRagdollKeyFrameHierarchyUtility::ControlData const *,int);