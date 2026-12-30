// AITimer.h: AITimer (game/ai/aitimer.h, class, 0x8)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class AITimer
{
public:
    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Reset(float);
    bool Check() const;
    float ElapsedTime() const;
    void SetTargetTime(float);
    void Start();
    void Clear();
    bool IsSet() const;
    bool IsForced() const;
    bool IsStarted() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float ElapsedTimePercent() const;
    float QEndTime() const;
    static float QTimer();
};
