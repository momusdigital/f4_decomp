// IMovementPlannerSetArbitration: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class IMovementPlannerSetArbitration : public IMovementInterface
{
public:
    virtual ~IMovementPlannerSetArbitration();
    virtual void SetTranslationArbitration();
    virtual void SetAngleArbitration();
    virtual void SetMovementParametersArbitration();
    virtual void DoNotArbitrateNextFrame();
    virtual bool GetArbitrateNextFrame() const;
    virtual float GetTimeSinceLastUnblockedTranslation() const;
};   // 0x8
