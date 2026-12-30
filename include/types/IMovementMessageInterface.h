// IMovementMessageInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
class BSPathingLocation;
class MovementMessage;
class NiPoint3;

class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual ~IMovementMessageInterface();
    virtual void PostWarpToMessage(const BSPathingLocation &, const NiPoint3 &);
    virtual void PostMessageA();
    virtual void SendMessageA(const MovementMessage &);
    static const BSFixedString &QClassType();
};   // 0x8
