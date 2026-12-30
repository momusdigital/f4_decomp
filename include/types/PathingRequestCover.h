// PathingRequestCover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/PathingRequest.h"

class BSPathingRequest;

class PathingRequestCover : public PathingRequest
{
public:
    virtual ~PathingRequestCover();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest *) const;

    NiPoint3 Threat;   // 0x140
    float fMaxCoverDistance;   // 0x14c
    float fActorCrouchHeight;   // 0x150
    float fMaxHeightChange;   // 0x154
    unsigned int iMaxResults;   // 0x158
    bool bCanCrouch;   // 0x15c
    bool bFindBothSides;   // 0x15d
    bool bFindBehindTarget;   // 0x15e
    bool bSortFarthestFirst;   // 0x15f
    bool bSortDistanceFromTarget;   // 0x160
    bool bHideCover;   // 0x161
    NiPoint3 DistanceProjectionVector;   // 0x164
    NiPoint3 ActorLocation;   // 0x170

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCrouchHeight(float);
    void SetMaxCoverDistance(float);
    void SetMaxHeightChange(float);
    void SetMaxResults(unsigned int);
    static unsigned int GetClassType();
    void SetFindBothSides(bool);
    void SetFindBehindTarget(bool);
    void SetSortFarthestFirst(bool);
    void SetSortDistanceFromTarget(bool);
    void SetHideCover(bool);
};   // 0x180
