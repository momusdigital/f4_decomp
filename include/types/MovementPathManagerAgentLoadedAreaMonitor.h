// MovementPathManagerAgentLoadedAreaMonitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementPathManagerAgent.h"

class BSPathingStreamWrite;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;

class BSFixedString;
class MovementPathManagerAgentLoadedAreaMonitor : public MovementPathManagerAgent
{
public:
    virtual ~MovementPathManagerAgentLoadedAreaMonitor();
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void SaveGame(BSPathingStreamWrite &) const;

    unsigned int MyID;   // 0x20
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x28
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x38
