#pragma once
#include "f4_common.h"

class BSPrecisionTimer { public: __int64 iStartTime,iTargetTime;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Initialize();
    static __int64 GetTimer();
    void Reset(float);
    bool Check() const;
    float RemainingTime() const;
    void Clear();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float ElapsedTime() const;
};
