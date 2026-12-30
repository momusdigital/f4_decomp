// Functions of bsmain/BSLagBoneController in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141cff370  bsmain/BSLagBoneController.cpp:350
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS


class NiQuaternion {
public:
    float w, x, y, z;
    void FromRotation(const NiMatrix3& rotation);

    void Normalize() {
        const float scale = 1.0f / sqrtf(w * w + x * x + y * y + z * z);
        w *= scale;
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiAVObject {
public:
    char base[0x30];
    NiTransform local;
};

class NiTimeController {
protected:
    char base[0x38];
    NiAVObject* target;
    char tail[8];
};

class BSLagBoneController : public NiTimeController {
protected:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity, fRotVelocity, fMaxDistance;
    void SetTargetLocalData();
};

// src: PC_PDB_2019 0x141cff370
void BSLagBoneController::SetTargetLocalData() {
    if (target) {
        const NiPoint3& position = target->local.translate;
        // Q14: Construct the point from its components to load all three before storing.
        LocalPosition = NiPoint3(position.x, position.y, position.z);
        LocalRotation.FromRotation(target->local.rotate);
        LocalRotation.Normalize();
    }
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
