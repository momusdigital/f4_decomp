// BSPathingNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

class BSPathingLocation;
class BSPathingStreamRead;
class NiPoint3;

class BSPathingStreamWrite;
class BSPathingNode
{
public:
    void Read(BSPathingStreamRead &);
    BSPathingNode *Copy() const;
    const BSPathingLocation &GetLocation() const;
    const NiPoint3 &GetTangent() const;
    bool IsTeleportDoorNode() const;

    BSPathingLocation Location;   // 0x0
    __declspec(align(8)) uint8_t spActionAtNode[0x8];   // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, 0x30
    NiPoint3 Tangent;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    bool HasActionAtNode() const;
    bool IsWaypointNode() const;
};   // 0x48
