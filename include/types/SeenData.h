// SeenData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;

class SeenData
{
public:
    virtual ~SeenData();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    bool IsSeenBitTrue(unsigned int);
    bool IsSeenBitTrue(unsigned int, unsigned int);
    bool SetSeenBit(unsigned int, bool);
    bool SetSeenBit(unsigned int, unsigned int, bool);
    bool UpdateSeenData(const NiPoint3 &, const NiPoint3 &);
    static void ShiftCoordToSeenPos(NiPoint3 &);
    static void GetPosForCoord(const NiPoint3 &, bool, int &, int &);

    unsigned int pSeenBits[8];   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int *GetBits();
};   // 0x28
