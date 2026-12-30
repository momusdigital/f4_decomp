// hkbSyncUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbGenerator;
class hkbGeneratorSyncInfo;

class hkbSyncUtils
{
public:
    static int computeCommonSyncPoints(hkbGeneratorSyncInfo **, int, int *);
    static void computePlaybackSpeeds(hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo *);
    static void computePlaybackSpeedsVelocityBased(hkbGenerator **, hkbGeneratorSyncInfo **, float *, int, hkbGenerator **, hkbGeneratorSyncInfo **, float *, int, hkbGeneratorSyncInfo *);
};   // 0x1
