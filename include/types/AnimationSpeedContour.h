// AnimationSpeedContour: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"

class BSFixedString;
class NiBinaryStream;

class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();
    virtual void GetGraphSpeedForRequestedSpeedAndDirectionImpl();
    virtual void GetOptimalSpeedsForDirectionImpl();
    virtual void CreateDirectionalMinAndMaxArraysImpl();
    virtual const BSFixedString &GetContourTypeImpl() const;
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int);
    bool AreDirectionsCloseEnoughToUseAsBin(const float, const float) const;

    __declspec(align(8)) uint8_t DirectionMinA[0x18];   // BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAlloca, 0x10
    __declspec(align(8)) uint8_t DirectionMaxA[0x18];   // BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAlloca, 0x28
    BSFixedString EventToReachNode;   // 0x40
    BSFixedString StateVariableToSet;   // 0x48
    int iStateToSet;   // 0x50
    float fMoveStopDistanceSpeedFactor;   // 0x54
};   // 0x58
