// BoundAnimationData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"

class BSFixedString;
class NiPoint3;
class NiQuaternion;

class BoundAnimationData : public BSIntrusiveRefCounted
{
public:
    void GetTranslationAtTime(float, NiPoint3 &) const;
    void GetRotationAtTime(float, NiQuaternion &) const;
    bool GetBoundAnimationEvent(const BSFixedString &, float &) const;

    __declspec(align(8)) uint8_t Translation[0x10];   // BSTInterpolatorData<NiPoint3>, 0x8
    __declspec(align(8)) uint8_t Rotation[0x10];   // BSTInterpolatorData<NiQuaternion>, 0x18
    BSFixedString AnimationFilepath;   // 0x28
    float Duration;   // 0x30
    unsigned char EventCount;   // 0x34
    bool bBindingsAddedToSingleton;   // 0x35

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QDuration() const;
    const BSFixedString &QAnimationFilepath() const;
    void AttachToSingleton();
};   // 0x38
