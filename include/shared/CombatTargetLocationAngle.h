#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatTargetLocationAngle {
public:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckAngle(float, float) const;
    bool CheckAngle(float) const;
    bool CheckAngle(const CombatTargetLocationAngle &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QAngle() const;
    float QWidth() const;
    float QStart() const;
    float QEnd() const;
};
