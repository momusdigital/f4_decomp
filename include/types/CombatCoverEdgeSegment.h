// CombatCoverEdgeSegment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatCoverData.h"

class BGSSaveGameBuffer;

class BGSLoadGameBuffer;
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float QOffset(unsigned int) const;
    float QLOSOffset(unsigned int) const;
    float QCenter() const;
    float QLength() const;
    void SaveGame(BGSSaveGameBuffer *) const;

    float fOffsetArray[2];   // 0x8
    float fLOSOffsetArray[2];   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x18
