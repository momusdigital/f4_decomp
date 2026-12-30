// PathingCoverLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class NiPoint3;
class PathingCoverLocation : public BSPathingLocation
{
public:
    virtual ~PathingCoverLocation();
    virtual void Read(BSPathingStreamRead &);
    virtual void Write(BSPathingStreamWrite &) const;
    void SetCoverData(unsigned short, unsigned short, unsigned short, bool, bool, unsigned char);
    unsigned __int64 GetDynamicCoverObstacleTimeStamp();
    bool CheckDynamicCoverValid(unsigned int);

    NiPoint3 LeftVertex;   // 0x38
    NiPoint3 RightVertex;   // 0x44
    NiPoint3 EdgeDirection;   // 0x50
    unsigned char cCoverHeight;   // 0x5c
    bool bStandCover;   // 0x5d
    bool bHigherThanCrouch;   // 0x5e
    bool bLeftEdgeOpen;   // 0x5f
    bool bRightEdgeOpen;   // 0x60
    unsigned char cEdge;   // 0x61
    unsigned char cState;   // 0x62

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsLeftSideClosest(const NiPoint3 &) const;
    unsigned int GetKey();
};   // 0x68
