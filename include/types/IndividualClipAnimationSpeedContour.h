// IndividualClipAnimationSpeedContour: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "types/AnimationSpeedContour.h"

class NiBinaryStream;

class IndividualClipAnimationSpeedContour : public AnimationSpeedContour
{
public:
    virtual ~IndividualClipAnimationSpeedContour();
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int);

    NiPoint3 MovementDirection;   // 0x58
    BSFixedString PlaybackSpeedVariable;   // 0x68
    float fSpeed;   // 0x70
};   // 0x78
