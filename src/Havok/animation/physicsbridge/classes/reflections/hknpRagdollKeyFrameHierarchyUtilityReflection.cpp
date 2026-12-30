// Functions of Havok/animation/physicsbridge/classes/reflections/hknpRagdollKeyFrameHierarchyUtilityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf540  Havok/animation/physicsbridge/classes/reflections/hknpRagdollKeyFrameHierarchyUtilityReflection.cpp:268
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData() {
}

// @f4 0x141ddf550  Havok/animation/physicsbridge/classes/reflections/hknpRagdollKeyFrameHierarchyUtilityReflection.cpp:274
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData() {
}

// @f4 0x141ddf560  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.h:147
// src: PC_PDB_2019 0x141ddf560
struct hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor
{
    hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor();
};

hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor::hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor()
{
}

// @f4 0x141ddf570  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility.h:41
// src: PC_PDB_2019 0x141ddf570  static void* hknpRagdollKeyFrameHierarchyUtility::ControlData::operator new(unsigned __int64, void* p)
void* hknpRagdollKeyFrameHierarchyUtility_ControlData_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142af9550  Havok/animation/physicsbridge/classes/reflections/hknpRagdollKeyFrameHierarchyUtilityReflection.cpp:258
extern unsigned char hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members[];
extern const char hknpRagdollKeyFrameHierarchyUtilityControlData_Default[];
extern unsigned char hknpRagdollKeyFrameHierarchyUtilityControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hknpRagdollKeyFrameHierarchyUtilityControlDataClass()
{
    hkClass_ctor(hknpRagdollKeyFrameHierarchyUtilityControlDataClass, "hknpRagdollKeyFrameHierarchyUtilityControlData", 0, 48, 0, 0, 0, 0, hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members, 12, hknpRagdollKeyFrameHierarchyUtilityControlData_Default, 0, 0, 0);
}
