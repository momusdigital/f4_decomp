// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hknpRagdoll.h"

// @f4 0x141a766e0  Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController.cpp:22
struct hkArrayBase {
    __forceinline hkArrayBase() : data(0), size(0), capacityAndFlags(0x80000000) {}

    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct hknpWorld;
struct ControllerSetup;
class hknpRagdollController;
void hknpRagdollController_ctor(hknpRagdollController* controller, hknpWorld* world, bool active);
class hknpRagdollKeyFrameHierarchyController;
void hknpRagdollKeyFrameHierarchyController_init(hknpRagdollKeyFrameHierarchyController* controller, hknpWorld* world, hknpRagdoll* ragdoll, bool reset);
void hknpRagdollKeyFrameHierarchyController_updateControlData(hknpRagdollKeyFrameHierarchyController* controller, ControllerSetup* setup);

class __declspec(novtable) hknpRagdollController {
public:
    __forceinline hknpRagdollController(hknpWorld* world) {
        hknpRagdollController_ctor(this, world, true);
    }
    virtual ~hknpRagdollController();

    uint8_t unk08[0x38];
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
public:
    __forceinline hknpRagdollKeyFrameHierarchyController(hknpWorld* world, hknpRagdoll* ragdoll, ControllerSetup* setup)
        : hknpRagdollController(world), m_ragdollControl_m_boneIndexToDataIndexMap(0), m_ragdollControl_m_boneWeights(0) {
        hknpRagdollKeyFrameHierarchyController_init(this, world, ragdoll, true);
        hknpRagdollKeyFrameHierarchyController_updateControlData(this, setup);
    }
    virtual ~hknpRagdollKeyFrameHierarchyController();

    hkArrayBase unk40;
    uint64_t m_ragdollControl_m_ragdoll;
    uint64_t m_ragdollControl_m_rwWorld;
    uint64_t unk60;
    uint64_t m_ragdollControl_m_boneIndexToDataIndexMap;
    uint64_t m_ragdollControl_m_boneWeights;
    uint8_t unk78[0x48];
    hkArrayBase unkc0;
    hkArrayBase unkd0;
};

// src: RTTI (hknpRagdollKeyFrameHierarchyController ctor)
hknpRagdollKeyFrameHierarchyController hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdollKeyFrameHierarchyUtility(hknpWorld* ragdoll, hknpRagdoll* world, ControllerSetup* data) {
    return hknpRagdollKeyFrameHierarchyController(ragdoll, world, data);
}
