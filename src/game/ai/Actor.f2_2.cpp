// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "OBJ_REFR.h"
#include "TESObjectREFR.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_Actor[16 * 4]; }

// @f4 0x140d77fd0  game/ai/Actor.cpp:35925
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor



class BSPathingLocation {
public:
    ~BSPathingLocation();
    NiPoint3 Location;
    const class BSNavmeshInfo *pNavMesh;
    const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *pNavMeshes;
    class BSPathingCell *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
extern void hkVector4f_setRotatedInverseDir_hkMatrix3f(hkVector4f *, const hkMatrix3f &, const hkVector4f &) throw();
extern void hkQuaternionf_setAxisAngle_float(hkQuaternionf *, const hkVector4f &, float) throw();
class Actor;
class BSPathing {
public:
    bool GetNavmeshNormalForLocation(BSPathingLocation &aLocation, NiPoint3 &aRetNormal) throw();
};
class Pathing : public BSPathing {
public:
    BSPathingLocation MakePathingLocation(const Actor *apActor);
};
class bhkCharacterController {
public:
    struct VTable {
        void (*baseMethods[55])();
        void (*GetTransform)(bhkCharacterController *, hkTransformf &);
    };
    const VTable *vtable;
    char motionState[0x1e0 - sizeof(void *)];
    hkVector4f hkSupportNorm;
    char collisionState[0x300 - 0x1f0];
    unsigned iFlags;
    char movementTimers[0x314 - 0x304];
    float fCalculatePitchTimer;
    char movementState[0x334 - 0x318];
    float fPitchAngle, fRollAngle;
    void GetTransform(hkTransformf &transf) throw() { vtable->GetTransform(this, transf); }
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    void ApplyRotation(const hkQuaternionf &arRotZ, bool abForceWarp) throw();
};
class AIProcess {
public:
    bhkCharacterController *GetCharController();
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - sizeof(TESObjectREFR)];
    AIProcess *currentProcess;
    void ForceUpdateCCPitchAndRollUsingNavmesh();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern float bhkCharacterController_fMaxSlopeDefaultS, bhkCharacterController_fCalculatePitchTimeOut, DEG_TO_RAD_Actor;
extern const hkVector4f bhkCharacterController_UpVecSC;
inline float ClampAngle(float value, float low, float high) {
    if (value > high) value = high;
    else if (value < low) value = low;
    return value;
}

// src: PC_PDB_2019 0x140d77fd0
void Actor::ForceUpdateCCPitchAndRollUsingNavmesh() {
    if (!currentProcess) return;
    bhkCharacterController *controller = currentProcess->GetCharController();
    if (!controller || !(controller->iFlags & 0x6000000)) return;
    BSPathingLocation loc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(this);
    NiPoint3 navmeshNorm;
    if (BSTSingletonSDMBase_pinstanceS_Pathing->GetNavmeshNormalForLocation(loc, navmeshNorm)) {
        hkVector4f navmeshNormHK;
        navmeshNormHK(0) = navmeshNorm.x;
        navmeshNormHK(1) = navmeshNorm.y;
        navmeshNormHK(2) = navmeshNorm.z;
        navmeshNormHK(3) = 0.0f;
        controller->hkSupportNorm = navmeshNormHK;
        controller->fCalculatePitchTimer = bhkCharacterController_fCalculatePitchTimeOut;
        hkTransformf transf;
        controller->GetTransform(transf);
        float maxTilt = DEG_TO_RAD_Actor * bhkCharacterController_fMaxSlopeDefaultS;
        hkVector4f rotDir;
        hkVector4f_setRotatedInverseDir_hkMatrix3f(&rotDir, transf.getRotation(), navmeshNormHK);
        if (controller->HasFlag(26)) {
            float roll = -1.0f * rotDir.getComponent(0).getReal();
            float low = -maxTilt;
            if (roll > maxTilt) roll = maxTilt;
            else if (roll < low) roll = low;
            controller->fRollAngle = roll;
        }
        if (controller->HasFlag(25))
            controller->fPitchAngle = ClampAngle(rotDir.getComponent(1).getReal(), -maxTilt, maxTilt);
        hkQuaternionf hkrot;
        hkQuaternionf_setAxisAngle_float(&hkrot, bhkCharacterController_UpVecSC, -data.Angle.z);
        bool wasSet = controller->HasFlag(17);
        controller->iFlags |= 1u << 17;
        controller->ApplyRotation(hkrot, true);
        if (!wasSet) controller->iFlags &= ~(1u << 17);
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
