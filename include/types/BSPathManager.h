// BSPathManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/NiNode.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "f4_common.h"
#include "shared/BSPrecisionTimer.h"
#include "types/BSPerformanceTimer.h"

class PathManagerImpl;

class BSPathManager
{
public:
    static BSPathManager *QInstance();
    bool Initialize();
    void RequestPause();
    void Pause();
    bool QPaused();
    bool Resume();
    bool QIdle();
    void SetUpdateTime(float);
    bool CheckUpdateTime() const;
    float QUpdateTimeRemaining() const;
    void CancelCurrentPathsAndPause();
    void CompleteAllBackgroundPaths();

    PathManagerImpl *pImpl;   // 0x0
    BSPrecisionTimer UpdateTimer;   // 0x8
    BSPerformanceTimer PerformanceTimer;   // 0x18
    bool bForceImmediate;   // 0x19

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Release();
    bool DrawPath(NiPointer<NiNode> &, bool);
    bool DrawPath(NiPointer<NiAVObject> &, bool);
};   // 0x20
