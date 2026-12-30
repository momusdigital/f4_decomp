// DisguiseEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class BGSSaveFormBuffer;

class DisguiseEffect : public ActiveEffect
{
public:
    virtual ~DisguiseEffect();
    virtual void EvaluateActiveStatus(float, bool);
    virtual void SaveGame(BGSSaveFormBuffer *) const;

    int eState;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitiateDetectionCheck();
};   // 0xa0
