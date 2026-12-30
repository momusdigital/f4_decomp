// Functions of bspathfinding/MovementTweenerAgentFixedDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/MovementAgent.h"
#include "shared/IMovementSetCorrectionData.h"
#include "shared/IMovementQueryTweenerState.h"

// @f4 0x1424f83e0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:192
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3(const NiPoint3 &from) : x(from.x), y(from.y), z(from.z) {}
    NiPoint3 &operator=(const NiPoint3 &from) {
        x = from.x;
        y = from.y;
        z = from.z;
        return *this;
    }
    void Set(float x_, float y_, float z_) {
        z = z_;
        y = y_;
        x = x_;
    }
    NiPoint3 operator*(float time) const { return NiPoint3(x * time, y * time, z * time); }
};
extern const NiPoint3 NiPoint3_ZERO;
extern __declspec(align(16)) const float MatHermite_MovementTweenerAgentFixedDelta[16];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
void BSTArrayBase_dtor(BSTArrayBase *);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct BSSpline {
    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[16];
    BSSpline() {
        BSTArrayHeapAllocator_ctor(&ControlPoints);
        BSTArrayBase_ctor(&ControlPoints);
        eSplineType = 1;
        memcpy(fBasisMatrix, MatHermite_MovementTweenerAgentFixedDelta, sizeof(fBasisMatrix));
    }
    ~BSSpline() {
        if (ControlPoints.data) {
            ControlPoints.Deallocate();
            ControlPoints.size = 0;
        }
        BSTArrayBase_dtor(&ControlPoints);
        BSTArrayHeapAllocator_dtor(&ControlPoints);
    }
    void Interpolate(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                       float, NiPoint3 &, NiPoint3 &) const;
};
struct MovementHandlerOutputDataSmallDelta {
    NiPoint3 translation, rotation, velocity, angularVelocity;
    float deltaTime;
};
struct MovementTweenerAgentOutputData {
    NiPoint3 translation, rotation;
};
struct IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta &,
                        MovementTweenerAgentOutputData &) = 0;
};
struct MovementTweenerAgent : MovementAgent, IMovementTweenerAgent {};
class MovementTweenerAgentFixedDelta : public MovementTweenerAgent,
                                       public IMovementSetCorrectionData,
                                       public IMovementQueryTweenerState {
  public:
    struct {
        float time;
    } State;
    unsigned MyID;
    NiPoint3 NormalizedTranslation, StartVelocity, EndVelocity;
    NiPoint3 NormalizedRotation, StartRotSpeed, EndRotSpeed;
    float fStartTime, fEndTime, fStartRotateTime, fEndRotateTime, fClipTime;
    void *pRegisterInterface;
    virtual void Update(const MovementHandlerOutputDataSmallDelta &,
                        MovementTweenerAgentOutputData &);
};

// src: PC_PDB_2019 0x1424f83e0
void MovementTweenerAgentFixedDelta::Update(const MovementHandlerOutputDataSmallDelta &arUpdateData,
                                            MovementTweenerAgentOutputData &arRetData) {
    NiPoint3 worldOutVel = NiPoint3_ZERO, worldOutRotVel = NiPoint3_ZERO;
    NiPoint3 sampledVel = worldOutVel, sampledRot = worldOutRotVel;
    const float moveStart = fStartTime;
    const float turnStart = fStartRotateTime;
    if ((turnStart < moveStart ? turnStart : moveStart) <= State.time) {
        BSSpline spline;
        float time = State.time;
        if (time >= fStartTime) {
            if (time < fEndTime) {
                NiPoint3 ignorePos;
                spline.Interpolate(NiPoint3_ZERO, NormalizedTranslation, StartVelocity,
                                     EndVelocity, (time - fStartTime) / (fEndTime - fStartTime),
                                     ignorePos, sampledVel);
                worldOutVel.Set(sampledVel.x, sampledVel.y, sampledVel.z);
            } else {
                worldOutVel = EndVelocity;
            }
        }
        if (time >= fStartRotateTime) {
            if (time < fEndRotateTime) {
                NiPoint3 ignoreRot;
                spline.Interpolate(NiPoint3_ZERO, NormalizedRotation, StartRotSpeed, EndRotSpeed,
                                     (time - fStartRotateTime) /
                                         (fEndRotateTime - fStartRotateTime),
                                     ignoreRot, sampledRot);
                worldOutRotVel.Set(sampledRot.x, sampledRot.y, sampledRot.z);
            } else {
                worldOutRotVel = EndRotSpeed;
            }
        }
    }
    State.time += arUpdateData.deltaTime;
    arRetData.translation = worldOutVel * arUpdateData.deltaTime;
    arRetData.rotation = worldOutRotVel * arUpdateData.deltaTime;
}
