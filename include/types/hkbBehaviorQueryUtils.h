// hkbBehaviorQueryUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;
class hkbClipGenerator;

class hkbBehaviorQueryUtils
{
public:
    static bool isNodeActive(const hkbBehaviorGraph *, const char *);
    static bool isStateActive(const hkbBehaviorGraph *, const char *, bool);
    static bool isClipInRange(const hkbBehaviorGraph *, const hkbClipGenerator *, int, int, bool);
};   // 0x1
