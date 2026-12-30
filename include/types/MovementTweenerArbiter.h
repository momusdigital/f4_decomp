// MovementTweenerArbiter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IMovementSetTweener.h"
#include "shared/IMovementTweenerAgent.h"
#include "types/IMovementQueryTweener.h"
#include "types/MovementArbiter.h"
#include "types/MovementCorrection.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerOutputData;
class NiTransform;

class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    virtual ~MovementTweenerArbiter();
    static const BSFixedString &QClassArbiterType();
    virtual bool GetCCTransform(NiTransform &) const;
    virtual float GetTweenerTimeRemaining() const;
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerOutputData &);

    __declspec(align(8)) uint8_t State[0x28];   // MovementTweenerArbiter::StateData, 0x28
    MovementCorrection ErrorCorrection;   // 0x50
    unsigned int MyID;   // 0xe0
    BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator> pAgentsA;   // 0xe8
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x100
    void *pDataTracker;   // IMovementAgentDataTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData> *, 0x108

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassArbiterSaveType();
};   // 0x110
