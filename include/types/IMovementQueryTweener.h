// IMovementQueryTweener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class MovementCorrection;
class NiPoint3;
class NiTransform;

class IMovementQueryTweener : public IMovementInterface
{
public:
    virtual ~IMovementQueryTweener();
    virtual bool GetTransform(NiTransform &) const;
    virtual bool GetCCTransform(NiTransform &) const;
    virtual bool GetSpeeds(NiPoint3 &, float &) const;
    virtual const MovementCorrection &GetCorrection() const;
    virtual bool GetTweenerActive() const;
    virtual float GetTweenerTimeRemaining() const;
};   // 0x8
