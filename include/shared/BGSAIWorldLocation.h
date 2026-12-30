#pragma once
#include "f4_common.h"

// A location the AI can be sent to.  src: PC_PDB_2019 BGSAIWorldLocation
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SaveLocation(const IAIWorldLocation *, BGSSaveFormBuffer *);
    static IAIWorldLocation *LoadLocation(BGSLoadFormBuffer *);
};
