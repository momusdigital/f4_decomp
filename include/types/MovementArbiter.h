// MovementArbiter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IMovementDebugRenderingInterface;
struct IMovementState;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;

class MovementArbiter : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString &GetPipelineStage() const;
    virtual const BSFixedString &GetArbiterType() const;
    virtual unsigned char GetArbiterSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta &);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual void AddAgent();
    virtual void RemoveAgent();
    virtual void RemoveAllAgents();
    static void RegisterSaveType(unsigned char, const BSFixedString &);
    static bool GetTypeFromSaveType(unsigned char, BSFixedString &);

    const IMovementState *pMovementState;   // 0x10
};   // 0x18
