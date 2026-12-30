// BSTimer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSTimer
{
public:
    void Update();
    void Update(unsigned int);
    float QDeltaSeconds() const;
    unsigned __int64 QTimeMS() const;
    void SetGlobalTimeMultiplier(float, bool);
    static void UpdateGlobalTimeMultiplier();
    void Enable();
    void Disable();
    void Init(unsigned int);
    __int64 GetHighPrecisionTime() const;

    __int64 iHighPrecisionInitTime;   // 0x0
    float fClamp;   // 0x8
    float fClampRemainder;   // 0xc
    float fDelta;   // 0x10
    float fRealTimeDelta;   // 0x14
    unsigned __int64 uiLastTime;   // 0x18
    unsigned __int64 uiFirstTime;   // 0x20
    unsigned __int64 uiDisabledLastTime;   // 0x28
    unsigned __int64 uiDisabledFirstTime;   // 0x30
    unsigned int uiDisableCounter;   // 0x38
    bool bUseGlobalTimeMultiplierTarget;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetHighPrecisionTickCount() const;
    unsigned __int64 GetHighPrecisionTickCountMicroseconds() const;
};   // 0x40
