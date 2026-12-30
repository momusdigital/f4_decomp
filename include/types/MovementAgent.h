// MovementAgent: class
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
struct IPipelineStageInterface;

class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString &GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface *GetPipelineStageInterface(const BSFixedString &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual void FinishLoadGame();
    const IMovementState &QMovementState() const;
    static void RegisterSaveType(unsigned char, const BSFixedString &);
    static bool GetTypeFromSaveType(unsigned char, BSFixedString &);

    const IMovementState *pMovementState;   // 0x10
};   // 0x18
