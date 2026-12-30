// Functions of bspathfinding/BSPathingFaceTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1425345b0  bspathfinding/BSPathingFaceTarget.cpp:28
class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingFaceTarget_Write(uint64_t self, uint64_t arStream)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self);
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(self + 0x10);
    reinterpret_cast<DispatchInterface_26*>(arStream)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(self + 0x4);
    reinterpret_cast<DispatchInterface_34*>(arStream)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(self + 0x8);
    reinterpret_cast<DispatchInterface_42*>(arStream)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(self + 0xc);
    reinterpret_cast<DispatchInterface_50*>(arStream)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(self + 0x14);
    reinterpret_cast<DispatchInterface_5e*>(arStream)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(self + 0x18);
    return reinterpret_cast<DispatchInterface_76*>(arStream)->Invoke(value20);
}

// @f4 0x142534630  bspathfinding/BSPathingFaceTarget.cpp:40
class BSPathingStreamRead
{
public:
    virtual void unk00();
    virtual void Read(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void ReadType(uint32_t* value);
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE : uint32_t
    {
        FACE_TARGET_TYPE_NONE = 0
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    void Read(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x142534630
void BSPathingFaceTarget::Read(BSPathingStreamRead& arStream)
{
    uint32_t type;
    arStream.ReadType(&type);
    eType = static_cast<FACE_TARGET_TYPE>(type);
    NiPoint3* pPoint = &Point;
    arStream.Read(&fAngle);
    arStream.Read(&pPoint->x);
    arStream.Read(&pPoint->y);
    arStream.Read(&pPoint->z);
    arStream.Read(&fAngleToleranceCCW);
    arStream.Read(&fAngleToleranceCW);
}

// @f4 0x1425346c0  bspathfinding/BSPathingFaceTarget.cpp:53
struct Object
{
    bool BSPathingFaceTarget_HasFaceTarget() const;

    uint32_t value; // 0x00
};

// Compares the field with zero.
bool Object::BSPathingFaceTarget_HasFaceTarget() const
{
    return value != 0;
}

// @f4 0x1425346d0  bspathfinding/BSPathingFaceTarget.cpp:62
struct IMovementState {
    virtual void unk00() = 0;
    virtual void DoGetNumericID() = 0;
    virtual void DoGetPathingLocation() = 0;
    virtual void DoGetLocation(void* out) = 0;
    virtual void DoGetEulerAngles(void* out, void* tag) = 0;
    virtual void DoGetMovementSpeed() = 0;
    virtual void DoGetAnimationSpeed() = 0;
    virtual void DoGetCurrentSpeed() = 0;
    virtual void DoGetRotationSpeed() = 0;
    virtual void DoGetMovementRotation() = 0;
    virtual void DoGetCurrentMaxSpeeds() = 0;
    virtual void DoGetMovementRadius() = 0;
    virtual void DoGetMovementWidth() = 0;
    virtual void DoGetMovementLength() = 0;
    virtual void DoGetMovementHeight() = 0;
    virtual void DoGetMovementPitch() = 0;
    virtual float DoGetLookingHeight() = 0;
    virtual void DoGetPathingRadius() = 0;
    virtual void DoMakeDefaultMovementParameters() = 0;
    virtual void DoGetDefaultMovementParameters() = 0;
    virtual void DoGetFlightAngleGain() = 0;
    virtual void DoGetCharacterState() = 0;
    virtual void DoGetUseVelocityObstacles() = 0;
    virtual void DoGetCollisionFilter() = 0;
    virtual void DoCanRotate() = 0;
    virtual void DoUpdatePathingRequest() = 0;
    virtual void DoGetFaceTargetSource(void* out1, void* out2) = 0;
    virtual bool DoGetFaceTargetAllowRoll() = 0;
};

struct FloatData {
    uint64_t unk00;
    float value;
};

struct OpaqueData {
    uint64_t unk00;
    uint64_t unk08;
};

void BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A(void* result, void* out1, void* out2, void* out3, void* out4, void* tag, bool valid);

void BSPathingFaceTarget_ComputeTargetAngle_IMovementState(void* result, IMovementState* arState, void* arRetAngle)
{
    FloatData actorLoc;
    OpaqueData actorEuler;
    OpaqueData sourceOrientation;
    OpaqueData sourceLoc;

    arState->DoGetEulerAngles(&actorEuler, arRetAngle);
    arState->DoGetLocation(&actorLoc);
    actorLoc.value += arState->DoGetLookingHeight();
    arState->DoGetFaceTargetSource(&sourceLoc, &sourceOrientation);
    bool valid = arState->DoGetFaceTargetAllowRoll();

    BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A(result, &sourceLoc, &sourceOrientation, &actorLoc, &actorEuler, arRetAngle, valid);
}

// @f4 0x142b3c2b0  bscore/bscoremath.h:47
extern float DEG_1_BSPathingFaceTarget;
extern float real_41700000;
extern float DEG_15_BSPathingFaceTarget;

void init_DEG_15_BSPathingFaceTarget()
{
	DEG_15_BSPathingFaceTarget = real_41700000 * DEG_1_BSPathingFaceTarget;
}

// @f4 0x142b3c2d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingFaceTarget;
extern float DEG_1_BSPathingFaceTarget;

void init_DEG_1_BSPathingFaceTarget()
{
    DEG_1_BSPathingFaceTarget = DEG_TO_RAD_BSPathingFaceTarget;
}

// @f4 0x142b3c2f0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingFaceTarget;
extern float fMaxAngleToConsiderForwardC_BSPathingFaceTarget;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingFaceTarget()
{
    fMaxAngleToConsiderForwardC_BSPathingFaceTarget = DEG_15_BSPathingFaceTarget;
}

// @f4 0x142b3c380  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathingFaceTarget;
extern float fSmallAngleS_BSPathingFaceTarget;

void init_Movement_Constants_fSmallAngleS_BSPathingFaceTarget()
{
    fSmallAngleS_BSPathingFaceTarget = DEG_1_BSPathingFaceTarget;
}

// @f4 0x142b3c3a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingFaceTarget;
extern float fSmallAngleSpeedS_BSPathingFaceTarget;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingFaceTarget()
{
    fSmallAngleSpeedS_BSPathingFaceTarget = DEG_1_BSPathingFaceTarget;
}
