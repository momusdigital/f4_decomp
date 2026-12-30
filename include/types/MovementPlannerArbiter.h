// MovementPlannerArbiter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IMovementPlannerAgent.h"
#include "types/IMovementPlannerSetArbitration.h"
#include "types/MovementArbiter.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementPlannerUpdateDataSmallDelta;
struct MovementUpdateDataSmallDelta;
class MovementVector;

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration
{
public:
    virtual ~MovementPlannerArbiter();
    static const BSFixedString &QClassArbiterType();
    void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementHandlerUpdateDataSmallDelta &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &);
    void ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta &, const MovementVector &);

    __declspec(align(8)) uint8_t State[0x8];   // MovementPlannerArbiter::StateData, 0x20
    unsigned int MyID;   // 0x28
    BSTArray<IMovementPlannerAgent *,BSTArrayHeapAllocator> pAgentsA;   // 0x30
    __declspec(align(8)) uint8_t spTranslationArbitrationScheme[0x8];   // BSTSmartPointer<MovementArbitrationScheme<MovementVector>,BSTSmartPointerIntrusiveRefCount, 0x48
    __declspec(align(8)) uint8_t spAngleArbitrationScheme[0x8];   // BSTSmartPointer<MovementArbitrationScheme<NiPoint3>,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t spParametersArbitrationScheme[0x8];   // BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters,BSTSmartPoin, 0x58
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x60
    void *pDataTracker;   // IMovementAgentDataTracker<IMovementPlannerAgent,MovementPlannerAgentReturnDataSmallDelta> *, 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassArbiterSaveType();
};   // 0x70
