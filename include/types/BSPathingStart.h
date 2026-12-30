// BSPathingStart: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"

class BSPathingLocation;
class BSPathingStreamWrite;

class BSPathingStreamRead;
class BSPathingStart
{
public:
    void Write(BSPathingStreamWrite &) const;
    void SetLocation(const BSPathingLocation &);
    void SetTangent(const float);
    void SetTangentType(int);
    void SetStartsMoving(bool);

    BSPathingLocation Location;   // 0x0
    float Tangent;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
    float QTangent() const;
    int QTangentType() const;
};   // 0x38
