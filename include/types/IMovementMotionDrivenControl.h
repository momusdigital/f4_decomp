// IMovementMotionDrivenControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
class IMovementMotionDrivenControl : public IMovementInterface
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool GetMotionDriven() const;
    virtual bool GetAnimationDriven() const;
    virtual bool GetAllowRotation() const;
    virtual bool GetGraphDriven() const;
    virtual void SetAnimationDrivenMotionFeedbackAllowed(bool);
    virtual bool GetAnimationDrivenMotionFeedbackAllowed() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
