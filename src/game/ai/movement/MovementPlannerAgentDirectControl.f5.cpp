// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <math.h>
#include "IMovementState.h"
#include "types/BSPathingFaceTarget.h"

// @f4 0x140f3c3a0  game/ai/movement/MovementPlannerAgentDirectControl.cpp:195
// MovementPlannerAgentDirectControl::CanIgnoreFaceTarget
// src: PDB 1.10.155


extern float fBackPedalAngle_uValue_str;
extern float DEG_TO_RAD_MovementPlannerAgentDirectControl;
extern float real_40490fdb;
extern float real_c0490fdb;
extern float real_40c90fdb;




template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct MovementPlannerAgentDirectControl {
    bool CanIgnoreFaceTarget() const;

    const IMovementState* movementState() const
    {
        return *reinterpret_cast<const IMovementState* const*>(reinterpret_cast<const uint8_t*>(this) - 0x10);
    }

    uint8_t unk000[0x10];            // 0x00
    BSReadWriteLock lock;            // 0x10
    uint8_t unk018[0x10];            // 0x18
    float faceTargetAngle;           // 0x28
    uint8_t unk02C[0x14];            // 0x2C
    BSPathingFaceTarget faceTarget;  // 0x40
};

bool MovementPlannerAgentDirectControl::CanIgnoreFaceTarget() const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(*const_cast<BSReadWriteLock*>(&this->lock));

    bool ignore = true;
    if (this->faceTarget.HasFaceTarget()) {
        ignore = !this->movementState()->CanStrafe();
        if (ignore && this->movementState()->CanMoveBackwards()) {
            NiPoint3 targetAngle;
            const float maxAngle = DEG_TO_RAD_MovementPlannerAgentDirectControl * fBackPedalAngle_uValue_str;
            this->faceTarget.ComputeTargetAngle(*this->movementState(), targetAngle);

            float delta = targetAngle.z - this->faceTargetAngle;
            if (delta > real_40490fdb) {
                delta = fmodf(delta - real_c0490fdb, real_40c90fdb) - real_40490fdb;
            } else if (delta < real_c0490fdb) {
                delta = fmodf(delta - real_c0490fdb, real_40c90fdb) + real_40490fdb;
            }
            ignore = maxAngle > fabsf(delta);
        }
    }

    return ignore;
}
