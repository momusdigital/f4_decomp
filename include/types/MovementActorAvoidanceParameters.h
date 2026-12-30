// MovementActorAvoidanceParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingStreamWrite;
class MovementAvoidancePriority;

class BSPathingStreamRead;
class MovementActorAvoidanceParameters
{
public:
    // src: PC_PDB_2019
    enum AVOIDANCE_TYPE
    {
        AVOID_ALL_ACTORS,
        AVOID_NO_ACTORS,
        AVOID_SELECTED,
        IGNORE_SELECTED,
        AVOIDANCE_TYPE_MASK = 3,
    };

    bool ShouldAvoidActor(unsigned int, const MovementAvoidancePriority &, unsigned int, const MovementAvoidancePriority &) const;
    bool ShouldAvoidActor(unsigned int, unsigned int) const;
    void AddActor(unsigned int);
    void Write(BSPathingStreamWrite &) const;
    void CopyTo(MovementActorAvoidanceParameters &) const;

    __declspec(align(8)) uint8_t Actors[0x18];   // BSTSmallArray<unsigned int,1>, 0x0
    unsigned int uiFlags;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetActorAvoidanceType(int);
    void RemoveActor(unsigned int);
    void Read(BSPathingStreamRead &);
};   // 0x20
