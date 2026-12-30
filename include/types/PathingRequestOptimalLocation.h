// PathingRequestOptimalLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequestOptimalLocation : public PathingRequest
{
public:
    virtual ~PathingRequestOptimalLocation();
    void SetMinDistance(float);
    void SetMaxDistance(float);
    void SetAbsoluteMinDistance(float);
    void SetAbsoluteMaxDistance(float);
    float GetMinDistance() const;
    float GetMaxDistance() const;
    float GetAbsoluteMinDistance() const;
    float GetAbsoluteMaxDistance() const;
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    float fMinDistance;   // 0x140
    float fMaxDistance;   // 0x144
    float fAbsoluteMinDistance;   // 0x148
    float fAbsoluteMaxDistance;   // 0x14c
};   // 0x150
