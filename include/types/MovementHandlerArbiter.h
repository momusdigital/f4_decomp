// MovementHandlerArbiter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/IMovementHandlerAgent.h"
#include "types/MovementArbiter.h"

class BSFixedString;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementUpdateDataSmallDelta;
class NiNode;

struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerUpdateDataLargeDelta;
class MovementHandlerArbiter : public MovementArbiter
{
public:
    virtual ~MovementHandlerArbiter();
    static const BSFixedString &QClassArbiterType();
    virtual void Init(BSPathingStreamRead &);
    void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta &, MovementHandlerOutputDataSmallDelta &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &);

    __declspec(align(8)) uint8_t State[0x2c];   // MovementHandlerArbiter::StateData, 0x18
    unsigned int MyID;   // 0x44
    BSTArray<IMovementHandlerAgent *,BSTArrayHeapAllocator> pAgentsA;   // 0x48
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x60
    NiPointer<NiNode> spDebugGeometry;   // 0x68
    void *pInDataTracker;   // IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta> *, 0x70
    void *pOutDataTracker;   // IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerOutputDataSmallDelta> *, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassArbiterSaveType();
    void UpdateLargeDelta(const MovementHandlerUpdateDataLargeDelta &, MovementHandlerOutputDataLargeDelta &);
};   // 0x80
